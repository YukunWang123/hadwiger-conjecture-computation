# Scope of the coverage audit

The full production-engineering recovery was deferred at the user's request.
This is a mathematical and partial source review, not a certification of the
historical executable. T14 coverage remains an explicit premise.

## Available evidence

The supplied `geng_bridge.c` defines PRUNE as `research_prune`, PREPRUNE as
`research_preprune`, and OUTPROC as `research_output`, and includes `geng.c`
and `research.h`. The output routine creates a separate complement buffer;
it does not visibly mutate the generator graph. But `make_complement`, both
callback bodies, and the production build configuration are absent here.

The reference `gencrit-upstream/gencrit.c` is upstream material, not the
production adaptation. It provides the specific rules analysed below.
Do not compile its unmodified word operations into a 64-bit production
configuration: e.g. `__builtin_popcount` consumes unsigned int and
`pop_bit`/`expand_bit` use an `int` temporary. This is a portability concern
in the upstream reference; it is not evidence of a bug in the unavailable
production adaptation.

## Soundness of the intended rejection rules

For an N-vertex edge-k-critical completion G with no isolated vertices and
prefix H of order r<N:

* `k-(N-r) <= chi(H) <= k-1`: omitted vertices need at most N-r new colours;
  each proper induced subgraph is (k-1)-colourable by edge-criticality.
* `d_H(v)+(N-r) >= k-1`: necessary to reach the minimum degree of a critical
  completion. A stronger final degree requirement needs its own bound.
* For any edge uv of H, H/uv must be (k-1)-colourable. In a (k-1)-colouring
  of G-uv, u and v must receive the same colour, so this gives a colouring of
  G/uv. H/uv is its induced subgraph. This argument does not assert that
  every further minor of an arbitrary edge-critical graph is colourable.
* At r=N-1 the parent has chromatic number k-1. A recorded parent colour
  class missed by the new vertex's neighbourhood gives an extending
  colouring, so rejection is justified by even a partial cache of valid
  classes. Dropping classes only reduces pruning power.
* For a cached edge contraction of that parent, if **all** its (k-1)-colourings
  have every class hit by the new neighbourhood, the final contraction is
  not (k-1)-colourable and the completion cannot be edge-critical. This
  rejection needs an exhaustive cache, unlike the previous positive witness
  test. In the inspected upstream routine an overflowing contraction list
  is not counted among the cached contractions used for this rejection.
* At a leaf, non-(k-1)-colourability plus (k-1)-colourability after every edge
  deletion suffices to prove edge-k-criticality and chi=k.

These arguments describe the intent of upstream `prune_crit` (depths N-2,
N-1, N) and `preprune_crit` (depth N). They do not prove its colouring
enumerator, clique hints, array bounds, bit arithmetic or the production
wrapper correct. In particular `base_clique`, `base_chromatic_number`,
`coloring_anticliques`, and `contracted_colorings` are global state and must
refer to the actual ancestor/parent under the current labels. Backtracking,
early returns and changes in callback order cannot be ignored.

## Canonical generation argument and missing bridge to implementation

Take a graph G in T14 and a canonical construction path to J=complement(G)
in the unmodified complete generator. Complementation commutes with induced
restriction and relabelling. Every prefix avoids the forbidden configurations
and satisfies kappa(G[U]) >= |U|-7 for |U|>=8. Every edge-critical prefix
also satisfies the rules above. Thus if each implemented rejection is one
of these sound tests and the wrapper preserves the generator's canonical
state, the path survives. Native bounds must be completion-feasible; final
connectedness of J must not be imposed on every prefix.

To turn this sufficient argument into a proof for the historical output:

1. Inspect **every** actual PRUNE/PREPRUNE rejection in the production source.
2. Prove exactness of colouring and graph tests with production word sizes.
3. Establish cache ownership/lifetime for geng's actual callback schedule,
   including backtracking, early rejection and all supported flags.
4. Confirm the wrapper never changes geng's graph, canonical labels or orbit
   machinery, and that pruning predicates do not lose a required path.
5. Rebuild and tie the audited source, compiler/flags and dependencies to
   the production binary, then audit partition identities and completion.

The summary's binary hash and the smaller n9 test do not discharge these
obligations. New safe callback code would require new generation; it would
not certify the previous 206-output run.
