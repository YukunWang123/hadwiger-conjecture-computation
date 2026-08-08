# Computational Results

This directory summarises the main computational results obtained during the investigation of Hadwiger's Conjecture.

## General Case: t = 7

For the general case of Hadwiger's Conjecture with \(t=7\), the computational investigation shows that there is no minimal counterexample with

\[
n \leq 13.
\]

Therefore, any minimal counterexample to the \(t=7\) case, if one exists, must contain at least 14 vertices.

## Graphs with Independence Number 2

The project also investigates the restricted case

\[
\alpha(G)=2.
\]

The computational results obtained are:

| Case | Result |
| --- | --- |
| \(t=7,\ \alpha(G)=2\) | No minimal counterexample exists |
| \(t=8,\ \alpha(G)=2\) | No minimal counterexample exists |
| \(t=9,\ \alpha(G)=2,\ n\leq15\) | No minimal counterexample exists |

For \(t=9\), these computations therefore show that any minimal counterexample with independence number 2, if one exists, must have at least 16 vertices.

## Summary

The computational investigation establishes the following within the studied cases:

- for \(t=7\), there is no minimal counterexample on at most 13 vertices;
- for graphs with independence number 2, there is no minimal counterexample for \(t=7\) or \(t=8\);
- for \(t=9\) and independence number 2, there is no minimal counterexample on at most 15 vertices.

The computations were performed using the C programs contained in the `src/` directory.
