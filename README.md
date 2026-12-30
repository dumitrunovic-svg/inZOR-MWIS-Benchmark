# `inZOR-MWIS` — Large-Scale Maximum-Weight Independent Set Benchmarks

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25726240.svg)](https://doi.org/10.5281/zenodo.25726240)
[![License: CC BY 4.0](https://img.shields.io/badge/License-CC%20BY%204.0-lightgrey.svg)](https://creativecommons.org/licenses/by/4.0/)

Empirical benchmarking report, raw `.jsonl` logs, graph manifests, and standalone independent 64-bit verifier for **`inZOR-MWIS`**, a proprietary single-threaded C++17 solver for the Maximum-Weight Independent Set (MWIS) problem evaluated across **48 public benchmark graphs spanning seven application domains**:
- **Amazon Vehicle Routing (38 instances):** all 38 public MWIS conflict graphs (19 small-to-medium, 19 large-scale up to `383M` edges; `360 s`, 3 seeds).
- **Non-Amazon real-world graphs (6 instances, 5 domains):** `fe_rotor`, `fe_ocean` (3D FEM meshes), `ga2010` (U.S. census adjacency), `web-BerkStan` (web graph), `roadNet-PA` (road network), and `as-Skitter` (internet AS topology, `1.70M` vertices; `360 s`, 3 seeds).
- **Held-out non-Amazon graphs (4 instances):** `fe_tooth`, `com-Youtube` (social network, `1.13M` vertices), `roadNet-CA` (road network, `1.97M` vertices), and `web-Google` (`876k` vertices; `60 s`, 3 seeds), selected strictly after freezing the solver.

All local runs execute on a single pinned CPU core (`OMP_NUM_THREADS=1`, cold start, identical wall-clock limits) against official locally compiled reference implementations of `CHILS` (`-s 1` and `-s 10`), `EpicCO`, and `MMWIS` (KaMIS), with every solution independently verified on 64-bit integer arithmetic (`0` conflicts, `0` failed runs).

> **Proprietary software notice:** `inZOR-MWIS` is proprietary software; its source code is not publicly distributed. All 153 verified solution certificates (`.sol`), raw `.jsonl` logs, graph manifests, and the standalone 64-bit verifier (`verify_mwis.cpp`) are openly released under CC-BY-4.0 so every reported weight can be independently confirmed on the public input graphs.

---

## Links & Artifacts

- **Zenodo Record (v1.0 — PDF + 153 verified `.sol` certificates + raw logs):** [doi:10.5281/zenodo.25726240](https://doi.org/10.5281/zenodo.25726240) (Concept DOI: [doi:10.5281/zenodo.25726239](https://doi.org/10.5281/zenodo.25726239))
- **Interactive 4-Way 6-Minute Trace & Memory (`CR-S-L-4`, vs. EpicCO, CHILS, Heidelberg BS):** [Live visualization](https://dumitrunovic-svg.github.io/inZOR-ND/tests/inzor_mwis/cr_s_l_4_6min_race.html)
- **Technical Report PDF:** [`inZOR-MWIS_Benchmarking_2026_Novic.pdf`](./inZOR-MWIS_Benchmarking_2026_Novic.pdf)
- **Verified Summary JSON:** [`paper_verified_metrics.json`](./paper_verified_metrics.json)
- **Standalone 64-bit Verifier:** [`verify_mwis.cpp`](./verify_mwis.cpp)
- **153 Verified `.sol` Certificates (32.15 MB `.tar.gz`):** [Download from Zenodo](https://zenodo.org/records/25726240/files/inZOR-MWIS_verified_solutions.tar.gz?download=1)

---

## Summary of Verified Results

### 1. Amazon Vehicle Routing (38 Instances, `360 s`, 3 seeds)

| Subset | Reference | W–T–L | Mean Δ | Two-sided Wilcoxon `p` |
|---|---|---:|---:|---:|
| **All 38** | `CHILS -s 1` | 32–3–3 | `+0.1264%` | `5.0e-6` |
| **All 38** | `EpicCO` (local) | 28–4–6 | `+0.1063%` | `5.0e-6` |
| **All 38** | `EpicCO` (paper ref.) | 28–5–5 | `+0.1118%` | `5.0e-6` |
| **Large 19** (`43.7M–383.1M` edges) | `CHILS -s 1` | 19–0–0 | `+0.1930%` | `3.8e-6` |
| **Large 19** (`43.7M–383.1M` edges) | `EpicCO` (local) | 19–0–0 | `+0.1708%` | `3.8e-6` |
| **Large 19** (`43.7M–383.1M` edges) | `EpicCO` (paper ref.) | 19–0–0 | `+0.1807%` | `3.8e-6` |

A dedicated 3-regime Amazon VR non-regression guard (`360 s` × 3 seeds) confirms that enabling the guarded exact reduction front-end preserves dense/marginal behavior while improving sparse `MW-D-01` by `+0.0155%` (`MR-D-FN`: `-0.0031%` via `skip_y=1`; `CR-S-L-4` 383M edges: `-0.0251%` via `skip_d=1`, `0.0000 s` overhead, identical `5,569 MB` RSS).

![Amazon VR 38 instances relative weight difference](./figures/fig1_amazon38_delta.png)

---

### 2. Non-Amazon Real-World Graphs (6 at `360 s` + 4 Held-Out at `60 s`, 3 seeds)

| Suite | Reference | W–T–L | Mean Δ | Stratified Perm. `p` |
|---|---|---:|---:|---:|
| **6 graphs (`360 s`)** | `CHILS -s 1` | 6–0–0 | `+0.1359%` | `< 1e-4` |
| **6 graphs (`360 s`)** | `CHILS -s 10` | 5–1–0 | `+0.1890%` | `< 1e-4` |
| **6 graphs (`360 s`)** | `EpicCO` | 5–1–0 | `+0.1054%` | `< 1e-4` |
| **6 graphs (`360 s`)** | `MMWIS` (KaMIS) | 2–4–0 | `+1.1530%` | `0.0050` |
| **4 held-out (`60 s`)** | `CHILS -s 1` | 3–1–0 | `+0.0732%` | `0.0003` |
| **4 held-out (`60 s`)** | `CHILS -s 10` | 4–0–0 | `+0.1266%` | `< 1e-4` |
| **4 held-out (`60 s`)** | `EpicCO` | 3–1–0 | `+0.1174%` | `0.0003` |
| **4 held-out (`60 s`)** | `MMWIS` (KaMIS) | 0–4–0 | `+0.0000%` | `1.0000` |
| **All 10 pooled** | `CHILS -s 1` / `-s 10` / `EpicCO` / `MMWIS` | **0 losses** | `+0.110%` to `+0.692%` | `≤ 0.0054` |

Peak RSS across all 10 non-Amazon graphs is `2.00×–8.23×` (median `3.1×`) lower than `MMWIS` and `2.83×–9.50×` (median `7.0×`) lower than `CHILS` and `EpicCO`.

![Cross-regime non-Amazon results](./figures/fig2_non_amazon_cross_regime.png)

![Peak memory and time-to-best](./figures/fig3_memory_and_speed.png)

![Component ablation](./figures/fig4_ablation_progression.png)

---

## Independent Solution Verification

Every `.sol` certificate archived on Zenodo can be independently verified against the official public graphs using the included standalone C++17 streaming verifier:

```bash
g++ -std=c++17 -O3 verify_mwis.cpp -o verify_mwis
./verify_mwis <graph_dir> <solution.sol>
```

Input graph URLs, deterministic weighting seed (`20261228`, uniform integers in `[1, 200]` for unweighted SuiteSparse/SNAP graphs), and SHA-256 digests are recorded in [`manifests/`](./manifests/).

---

## Related Work

- **Quaternary edit-distance codes `E_4(n, 3)` (`n = 7..10`):** Lower bounds obtained with `inZOR-NwinsPack` (developed from `inZOR-MWIS`): `E_4(7, 3) >= 370`, `E_4(8, 3) >= 1,168`, `E_4(9, 3) >= 3,786`, `E_4(10, 3) >= 12,625`. [GitHub Repo (`inZOR-NwinsPack-EditCodes`)](https://github.com/dumitrunovic-svg/inZOR-NwinsPack-EditCodes) · [Zenodo DOI (`10.5281/zenodo.25793483`)](https://doi.org/10.5281/zenodo.25793483) · [Interactive Page](https://dumitrunovic-svg.github.io/inZOR-ND/tests/inzor_mwis/edit_codes_e4_n3_10_race.html)
