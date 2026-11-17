# Provenance, versions and rights

## Data

* `data/crit_13_7.g6`: downloaded on 17 November 2026 from
  https://users.cecs.anu.edu.au/~bdm/data/crit/crit_13_7.g6 .
  Brendan McKay hosts the catalogue; the graph generation is credited to
  Olivier Lalonde on https://users.cecs.anu.edu.au/~bdm/data/graphs.html .
  The unmodified file contains 25,355 mathematical graph records and has
  SHA-256 `2ec8eafd16e48434890278a23476586182f4b138ccf4b9fe0dc2bad2146b1208`.
  No software license is inferred for this data file. It is distributed as
  research input with attribution; the authors' webpage and documentation
  are linked, not republished. Its generation completeness was not re-proved.
* `data/order13.g6`: newly and deterministically filtered by `filter13.py`.
* `data/order14.g6`: supplied historical output recovered from the earlier
  9 November workspace, originally named `HadwigerResearch_Crit_CHI7.g6`.
  Its 206 records and SHA-256 match the previous paper. It was not regenerated.
* Both certificate files: new singleton/edge branch-set searches in this
  revision, checked by a separate implementation. These are complete
  certificates for the two selected files, not for all order-14 graphs.

## Source and dependencies

* `source-audit/geng_bridge.c`: supplied fragment recovered from the earlier
  workspace. It is not the full production project. Its owner retains its
  existing rights; no license is invented for missing files.
* `source-audit/gencrit-upstream/gencrit.c`: local upstream reference copy,
  compared against `lalondeo/gencrit` commit
  `6bf7a836ec832b08c5053273b80b2ef240bd56ec` using the connected GitHub tool.
  The comparison found only line-ending/trailing-blank-line differences.
  GitHub's source blob SHA is `42d5ed2dbbd2c6661b944b0017123830bd784951`;
  the distributed file's exact bytes are instead covered by SHA256SUMS.
  Source URL:
  https://github.com/lalondeo/gencrit/blob/6bf7a836ec832b08c5053273b80b2ef240bd56ec/gencrit.c .
  Copyright (c) 2023 Olivier Lalonde; the original MIT license is included.
  This is reference code, not the unavailable production adaptation.
* Standard verification/filter/test scripts use only Python's standard
  library. No third-party source is needed to run them.
* Optional model search and parser/isomorphism cross-checks use NetworkX
  3.6.1, under its BSD-3-Clause license. Project:
  https://networkx.org/ ; license:
  https://github.com/networkx/networkx/blob/networkx-3.6.1/LICENSE.txt .
  NetworkX itself is not vendored in this deferred production-source package.
* TeX Live 2026 pdfTeX 1.40.29 compiled the paper. TeX binaries and fonts are
  not vendored. Standard distribution licenses remain applicable.

## Historical versus current evidence

The two `*_historical.json` files preserve prior run reports. Their paths
refer to the original machines. They are not proof of newly run generation.
`test_run.json`, `filter13.json`, `verification.json`, `certificates.json`
and `crosscheck.json` record work performed in this revision.
`paper_build.json` records the current compilation/layout checks.

The revised paper is based on `hadwiger_order14_revised.tex` from the
9 November workspace. This revision retains Yukun Wang's authorship and
does not grant a new blanket license over the paper or existing project.
