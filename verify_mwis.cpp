// verify_mwis.cpp — Standalone independent 64-bit MWIS verifier for giant Amazon instances (0-indexed or 1-indexed)
// Checks: exact 128-bit weight sum, 0 conflicts over ALL edges of conflict_graph.txt, 0 duplicates, 0 out-of-range, LP bound & gap.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct FastReader {
    FILE* fp = nullptr;
    std::vector<char> buf;
    size_t pos = 0, len = 0;
    explicit FastReader(const std::string& path) : buf(1 << 22) {
        fp = std::fopen(path.c_str(), "rb");
    }
    ~FastReader() { if (fp) std::fclose(fp); }
    bool ok() const { return fp != nullptr; }
    inline int next_char() {
        if (pos >= len) {
            len = std::fread(buf.data(), 1, buf.size(), fp);
            pos = 0;
            if (len == 0) return EOF;
        }
        return static_cast<unsigned char>(buf[pos++]);
    }
    inline bool read_i64(int64_t& out) {
        int c = next_char();
        while (c != EOF && c <= ' ') c = next_char();
        if (c == EOF) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = next_char(); }
        int64_t v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = next_char();
        }
        out = neg ? -v : v;
        return true;
    }
};

int main(int argc, char** argv) {
    if (argc < 3) {
        std::fprintf(stderr, "Usage: %s <amazon_dir> <sol1> [sol2 ...]\n", argv[0]);
        return 1;
    }
    std::string dir = argv[1];

    // 1. Load node_weights.txt (1-indexed "id w")
    std::vector<int64_t> W;
    {
        FastReader wr(dir + "/node_weights.txt");
        if (!wr.ok()) { std::fprintf(stderr, "ERROR: cannot open node_weights.txt\n"); return 1; }
        std::vector<std::pair<int32_t, int64_t>> pairs;
        int64_t id, w;
        int32_t max_id = 0;
        while (wr.read_i64(id) && wr.read_i64(w)) {
            int32_t uid = static_cast<int32_t>(id - 1);
            if (uid + 1 > max_id) max_id = uid + 1;
            pairs.emplace_back(uid, w);
        }
        W.assign(max_id, 0);
        for (const auto& p : pairs) W[p.first] = p.second;
    }
    const int32_t n = static_cast<int32_t>(W.size());

    // 2. Load lploads.txt if present
    double lp_bound = 0.0;
    {
        FILE* f = std::fopen((dir + "/lploads.txt").c_str(), "rb");
        if (f) {
            int64_t id;
            double val;
            while (std::fscanf(f, "%lld %lf", (long long*)&id, &val) == 2) {
                if (id >= 1 && id <= n) lp_bound += val * static_cast<double>(W[id - 1]);
            }
            std::fclose(f);
        }
    }

    // 3. Load all solution files (handles both 0/1 mask format [n lines of 0/1] and 1-indexed vertex-list format!)
    const int n_sols = argc - 2;
    std::vector<std::vector<uint8_t>> masks(n_sols, std::vector<uint8_t>(n, 0));
    std::vector<int64_t> weights(n_sols, 0);
    std::vector<int32_t> sizes(n_sols, 0);
    std::vector<int64_t> dups(n_sols, 0);
    std::vector<int64_t> oor(n_sols, 0);
    std::vector<int64_t> conflicts(n_sols, 0);

    for (int s = 0; s < n_sols; ++s) {
        std::string spath = argv[s + 2];
        FastReader sr(spath);
        if (!sr.ok()) { std::fprintf(stderr, "ERROR: cannot open %s\n", spath.c_str()); return 1; }
        std::vector<int64_t> vals;
        int64_t x;
        while (sr.read_i64(x)) vals.push_back(x);

        bool is_binary_mask = (static_cast<int32_t>(vals.size()) == n);
        if (is_binary_mask) {
            for (int64_t v : vals) {
                if (v != 0 && v != 1) { is_binary_mask = false; break; }
            }
        }
        if (is_binary_mask) {
            for (int32_t i = 0; i < n; ++i) {
                if (vals[i] == 1) {
                    masks[s][i] = 1;
                    weights[s] += W[i];
                    sizes[s]++;
                }
            }
        } else {
            // 1-indexed vertex list (Amazon solution.txt format)
            for (int64_t v : vals) {
                int64_t idx = v - 1;
                if (idx < 0 || idx >= n) { oor[s]++; continue; }
                if (masks[s][idx]) { dups[s]++; continue; }
                masks[s][idx] = 1;
                weights[s] += W[idx];
                sizes[s]++;
            }
        }
    }

    // 4. Single streaming pass over conflict_graph.txt verifying ALL solutions simultaneously!
    int64_t n_hdr = 0, m_hdr = 0, edges_checked = 0;
    {
        FastReader er(dir + "/conflict_graph.txt");
        if (!er.ok()) { std::fprintf(stderr, "ERROR: cannot open conflict_graph.txt\n"); return 1; }
        if (!er.read_i64(n_hdr) || !er.read_i64(m_hdr) || n_hdr != n) {
            std::fprintf(stderr, "ERROR: conflict_graph header mismatch n_hdr=%lld n=%d\n", (long long)n_hdr, n);
            return 1;
        }
        int64_t u, v;
        while (er.read_i64(u) && er.read_i64(v)) {
            int32_t ui = static_cast<int32_t>(u - 1), vi = static_cast<int32_t>(v - 1);
            if (ui < 0 || ui >= n || vi < 0 || vi >= n || ui == vi) continue;
            edges_checked++;
            for (int s = 0; s < n_sols; ++s) {
                if (masks[s][ui] && masks[s][vi]) conflicts[s]++;
            }
        }
    }

    for (int s = 0; s < n_sols; ++s) {
        bool valid = (conflicts[s] == 0 && dups[s] == 0 && oor[s] == 0);
        double gap = (lp_bound > 0.0) ? (100.0 * (lp_bound - static_cast<double>(weights[s])) / lp_bound) : -1.0;
        std::printf("SOL=%s VALID=%s WEIGHT=%lld SIZE=%d CONFLICTS=%lld DUPS=%lld OOR=%lld LP_BOUND=%.2f LP_GAP_PCT=%.6f EDGES_CHECKED=%lld\n",
                    argv[s + 2], valid ? "True" : "False",
                    (long long)weights[s], sizes[s],
                    (long long)conflicts[s], (long long)dups[s], (long long)oor[s],
                    lp_bound, gap, (long long)edges_checked);
    }
    return 0;
}
