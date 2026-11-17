# Computational Investigation of Hadwiger's Conjecture

## Overview

This repository contains the computational component of my undergraduate research project on Hadwiger's Conjecture.

Hadwiger's Conjecture states that every graph with chromatic number at least t contains the complete graph Kt as a minor. The conjecture is known for t<=6, while the case t=7 remains open.

This project investigates small cases of the conjecture computationally. The main approach combines graph generation, colouring algorithms, clique detection, and clique-minor detection, with the computational tools implemented primarily in C.

## Research Objectives

The main objectives of the project are to:

- investigate small potential counterexamples to Hadwiger's Conjecture computationally;
- generate graphs satisfying relevant theoretical constraints;
- use colouring algorithms to identify and eliminate graphs that do not satisfy the required chromatic conditions;
- detect complete subgraphs and complete graph minors;
- investigate restricted cases of the conjecture, including graphs with independence number 2.

## Computational Methods

The project uses several graph-theoretic and computational techniques, including:

- graph generation using `nauty/geng`;
- graph representation and processing in `graph6` format;
- colouring algorithms;
- clique detection;
- clique-minor detection;
- computational enumeration of large collections of graphs.

## Implementation

The computational tools are implemented primarily in C.

`nauty/geng` is used to generate graphs efficiently, while custom C programs are used to process the generated graphs, apply colouring algorithms, detect cliques, and search for clique minors.

The programs are designed to handle large collections of graphs and to reduce the search space by eliminating graphs that cannot satisfy the required conditions.

## Research Scope

A major focus of the project is the t=7 case of Hadwiger's Conjecture, which is the first unresolved case of the conjecture.

The project also investigates cases with independence number α(G)=2 where additional structural information can be used to study higher values of t.

## Repository Structure

- `src/` — C source code for graph processing, colouring, clique detection, and minor detection
- `results/` — computational results and summary tables
- `docs/` — mathematical background and computational methodology
- `examples/` — small example graphs and input files

## Tools and Technologies

- C
- `nauty/geng`
- graph6
- Visual Studio

## Status

This repository is currently being organised and documented as part of an undergraduate research project.

## Revised order-13/14 paper and verification package

See [order14-revision](order14-revision/) for the revised PDF and complete LaTeX, corrected order-13 filtering (56 graphs), the supplied 206 order-14 graphs, all 262 independently verified K7 branch-set certificates, verification scripts, provenance and actual test reports.

The order-14 theorem remains conditional on generator coverage. The source archive has now been supplied and is available in [generator/](generator/), including adapted gencrit, upstream gencrit, nauty dependencies and licenses, build scripts and the n14 profile. See [archive status](generator/ARCHIVE_STATUS.md). Fresh build validation and source-to-production-binary identification remain pending.


The paper and verification bundle under `order14-revision/` are the earlier dated snapshot; statements there about unavailable source are superseded by `generator/ARCHIVE_STATUS.md`. The coverage assumption remains unchanged.
