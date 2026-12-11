# Hadwiger orders 13 and 14: revised paper and verification package

> **Repository status update (11 December 2026).** This folder is a **17 November 2026 verification and paper snapshot**. The **complete supplied adapted generator source and vendored nauty/gencrit build dependencies** were added separately under [`../generator/`](../generator/) later that day, superseding statements below that the full generator source was unavailable. See [the generator archive status](../generator/ARCHIVE_STATUS.md). A fresh compiler build and proof that the supplied source corresponds exactly to the historical production binary remain outstanding. This repository's manuscript may not match later locally edited author drafts; do not confuse this snapshot with the final paper. The finite certificates validate the 56 + 206 archived graph6 records, not automatically the universe of all qualifying graphs.

Revision date: 17 November 2026. This directory supplements the pre-existing
repository; it does not replace the C programs in the repository's `src/`.

**The order-14 conclusion remains conditional.** We verified the finite graph
files, not coverage of all of T14 by the historical production generator.
The full production engineering archive is deferred at the owner's request.

## Results actually reproduced

| Family | Records | K7 certificates verified | Edge counts |
|---|---:|---:|---|
| Order 13, corrected filter | 56 | 56 | 47: 2; 48: 17; 49: 15; 50: 22 |
| Order 14, supplied output | 206 | 206 | 53: 6; 54: 30; 55: 170 |

The full order-13 input catalogue has 25,355 records. The old 46--50 edge
window with minimum degree 7 selects 57; the corrected 47--50 window selects
56. `reports/filter13.json` identifies the excluded row. Both selected
families are pairwise nonisomorphic and edge-7-critical. All new certificates
have only singleton or two-vertex branch sets. Unused vertices are allowed.

## Verify without third-party software

Use Python 3.10 or later, from this directory:

```sh
python scripts/check_hashes.py
python scripts/filter13.py
python scripts/verify.py
python scripts/verify.py --full
python scripts/test_verify.py
```

The first command checks file identity. Filtering rewrites `data/order13.g6`
and `reports/filter13.json` deterministically. `verify.py` independently
decodes graph6, checks exact row association and graph-file SHA-256, then checks
seven nonempty, disjoint connected branch sets and all 21 cross-adjacencies.
`--full` additionally checks exact chromatic number and every edge deletion;
for order 14 it checks the edge/degree windows, complement connectedness,
independence number 3, absence of K6, and connectivity after every deletion
of at most six vertices. It does not test T14 coverage.

Validation raises exceptions and remains active under `python -O`.
The verifier does not import the search program, nauty, gencrit or NetworkX.

## Regenerate certificates and optional independent cross-checks

The optional search and isomorphism cross-check use NetworkX 3.6.1:

```sh
python -m pip install -r requirements-optional.txt
python scripts/find_models.py --order 13
python scripts/find_models.py --order 14
python scripts/verify.py --full
python scripts/crosscheck.py
```

The search only tries singleton/edge branch sets; failure would **not** prove
absence of a K7 minor. It succeeds on every supplied record. Certificates are
JSON with one-based file row numbers and zero-based vertex labels.
`crosscheck.py` compares our parser with NetworkX for the full catalogue and
both selected files, and tests nonisomorphism within degree-sequence groups.

`python scripts/run_checks.py` reruns the standard-library filter, tests and
full verifier and saves command output, exit codes and elapsed times.

## Compile the paper

The complete, self-contained source is `paper/paper.tex`; no external figures
or bibliography file is required. With TeX Live or MiKTeX installed:

```sh
pdflatex -interaction=nonstopmode -halt-on-error -output-directory=paper paper/paper.tex
pdflatex -interaction=nonstopmode -halt-on-error -output-directory=paper paper/paper.tex
```

Required LaTeX packages: geometry, amsmath, amssymb, amsthm, booktabs,
longtable, hyperref (standard TeX distributions). `paper/paper.pdf` is the
compiled revision. The earlier 434-output comparison is now in Appendix A.

## Historical generation is not reproduced by these commands

`reports/production_summary_historical.json` and `reports/n9_historical.json`
are supplied historical reports, not results of new generation in this
revision. The 32,768-shard production enumeration and nine-vertex generator
test were not rerun. The production binary, individual logs, complete adapted
callbacks and build dependencies were unavailable in the inspected workspace.

`source-audit/` contains the available bridge, an upstream reference source
and a mathematical analysis of sound pruning conditions. These files are
**not** a buildable replacement for the production project. See
`source-audit/COVERAGE.md` for the exact outstanding obligations. Theorem 6.1
still assumes completeness of the order-13 catalogue and coverage of T14.

The repository is private at the time of this revision. A reader needs access
from its owner; a URL in the paper does not itself make the materials public.

## Provenance and rights

See `PROVENANCE.md` for original data URLs, source versions, licenses and
which records were copied versus newly computed. No blanket license is
applied to third-party data or to the owner's existing paper and code.
