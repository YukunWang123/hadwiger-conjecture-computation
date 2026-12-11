# Hadwiger's Inequality — Computational Investigation Through Order 14

Research code, finite graph data, certificates, and reproducibility materials for a computational investigation of the smallest potential counterexample to Hadwiger's inequality,
\(\chi(G)\le h(G)\), through graphs of order fourteen.

**Start here:** the **November 2026 order-14 generator** lives in [`generator/`](generator/). The older [`src/`](src/) contains code from the earlier undergraduate research phase; it is **not** the production `gencrit` generator used for the 32,768-shard order-14 study.

## Repository map

| Path | Purpose |
|---|---|
| [`generator/`](generator/) | Supplied adapted `gencrit` + `nauty/geng` source, Visual Studio build scripts, order-14 profile, and cloud partition scheduler. |
| [`generator/README.md`](generator/README.md) | Build instructions, exact generator options, profile, and partition commands. |
| [`generator/docs/GENCRIT_CHANGES.md`](generator/docs/GENCRIT_CHANGES.md) | Adaptations to the upstream `gencrit` implementation, including bit width and colouring-cache handling. |
| [`order14-revision/`](order14-revision/) | November 17 paper/verification snapshot, order-13 catalogue and filtered data, order-14 graph6 outputs, and row-linked `K_7` minor certificates. |
| [`order14-revision/scripts/verify.py`](order14-revision/scripts/verify.py) | Independent certificate and graph-property verifier (Python standard library). |
| [`order14-revision/source-audit/COVERAGE.md`](order14-revision/source-audit/COVERAGE.md) | Earlier source-level coverage audit; read together with the subsequently supplied full source in `generator/`. |
| [`src/`](src/) and [`results/`](results/) | Earlier undergraduate research-phase code and results, retained for provenance. |

## Finite data and verification

The archived order-13 edge-7-critical catalogue contains **25,355** graph6 records. Filtering to **47–50 edges** and minimum degree seven yields **56** records. The archived order-14 run contains **206** graph6 records (6 with 53 edges, 30 with 54, 170 with 55). Independent checks recorded in the accompanying package verify an explicit `K_7` minor model for **each of these 262 graph records**.

From `order14-revision/`, with Python 3.10+:

```sh
python scripts/check_hashes.py
python scripts/filter13.py
python scripts/verify.py --full
python scripts/test_verify.py
```

For the generation software itself, see [the generator README](generator/README.md) and [source archive status](generator/ARCHIVE_STATUS.md). The 32,768-shard computation and historical binary have not been freshly reproduced in this repository; historical counts are not a substitute for source-to-binary provenance or an independent completeness check.

## Paper version and statement scope

**Version notice (December 2026):** the committed [`order14-revision/paper/paper.tex`](order14-revision/paper/paper.tex) and [PDF](order14-revision/paper/paper.pdf) are the **November 17 repository snapshot**, not necessarily the author's latest locally revised PDF. The later draft's Theorem 6.1 and other changes have **not** been synchronized to these files. Avoid treating this repository snapshot as the final manuscript.

The verified finite data establish the `K_7`-minor claims for the listed graph6 records. Extending that verification to a universal bound on counterexample order requires that every necessary graph be covered by the generation and filtering pipeline; this is discussed in the paper and audit.

## Third-party software and provenance

The `generator/vendor/` folder contains source files for `nauty` and upstream `gencrit` with their attribution and license notices. See [`generator/docs/`](generator/docs/) and [`order14-revision/PROVENANCE.md`](order14-revision/PROVENANCE.md). No new blanket license is asserted over third-party code, research data, or the manuscript.

For a research citation or reproduction, please specify the exact Git commit and data hashes, rather than referring only to the moving default branch.
