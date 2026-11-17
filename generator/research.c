#include "research.h"
#include "gencrit.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

int crit_enabled = 0;
static unsigned long long calls, forbidden_rejected, connectivity_rejected;
static unsigned long long crit_calls, crit_rejected, pre_calls, pre_rejected;
static unsigned long long pre_entries, passed_callbacks;
static ULONGLONG started_ms, last_report_ms;

/* One setword per row, 0 <= n <= 64. Do not modify g.
   A disconnected partial graph may become connected after extension:
   do not reject partial geng graphs solely on this result. */
int ConnectedCheck(graph *g, int n)
{
    setword active, visited, pending;
    if (n <= 0) return 1;
    active = ALLMASK(n);
    visited = pending = bit[0];
    while (pending) {
        int v = FIRSTBIT(pending);
        setword discovered;
        pending &= ~bit[v];
        discovered = g[v] & active & ~visited;
        visited |= discovered;
        pending |= discovered;
    }
    return visited == active ? 0 : 1;
}

/* Vertex connectivity via vertex splitting and integral max flow.
   Each vertex has in=2*v and out=2*v+1, joined with capacity 1.
   Graph edges become capacity-n arcs. Source/target are out(s)/in(t),
   so their own unit-capacity arcs do not restrict the flow.
   For nonadjacent s,t, max flow equals the minimum separating vertex cut.
   This function tests an arbitrary graph; no geng parent assumption. */
int GetConnectivity(graph *g, int n)
{
    int (*base)[128], (*residual)[128];
    int s, t, v, u, best, nodes;
    setword active;
    if (n < 0 || n > 64 || (n > 0 && !g)) return -1;
    if (n <= 1) return 0;
    if (ConnectedCheck(g, n)) return 0;
    active = ALLMASK(n);
    best = n - 1;
    for (v = 0; v < n; ++v) {
        int degree = POPCOUNT(g[v] & active & ~bit[v]);
        if (degree < best) best = degree;
    }
    /* Complete graph: kappa(K_n)=n-1; connected minimum degree 1: kappa=1. */
    if (best == n - 1 || best == 1) return best;
    nodes = 2 * n;
    base = calloc((size_t)nodes, sizeof(*base));
    residual = malloc((size_t)nodes * sizeof(*residual));
    if (!base || !residual) { free(base); free(residual); return -1; }
    for (v = 0; v < n; ++v) {
        base[2 * v][2 * v + 1] = 1;
        for (u = 0; u < n; ++u)
            if (u != v && (g[v] & bit[u])) base[2 * v + 1][2 * u] = n;
    }
    for (s = 0; s < n; ++s)
        for (t = s + 1; t < n; ++t) {
            int flow = 0, source = 2 * s + 1, sink = 2 * t;
            if (g[s] & bit[t]) continue;
            memcpy(residual, base, (size_t)nodes * sizeof(*base));
            /* Once flow reaches best, this pair cannot improve the minimum. */
            while (flow < best) {
                int parent[128], queue[128], head = 0, tail = 1, amount;
                for (v = 0; v < nodes; ++v) parent[v] = -1;
                parent[source] = source; queue[0] = source;
                while (head < tail && parent[sink] < 0) {
                    u = queue[head++];
                    for (v = 0; v < nodes; ++v)
                        if (parent[v] < 0 && residual[u][v] > 0) {
                            parent[v] = u; queue[tail++] = v;
                            if (v == sink) break;
                        }
                }
                if (parent[sink] < 0) break;
                amount = best - flow;
                for (v = sink; v != source; v = parent[v])
                    if (residual[parent[v]][v] < amount)
                        amount = residual[parent[v]][v];
                for (v = sink; v != source; v = parent[v]) {
                    residual[parent[v]][v] -= amount;
                    residual[v][parent[v]] += amount;
                }
                flow += amount;
            }
            if (flow < best) best = flow;
            if (best == 1) { free(base); free(residual); return 1; }
        }
    free(base); free(residual);
    return best;
}

/* Threshold-only vertex connectivity for simple undirected graphs.
   Menger: every nonadjacent pair needs MinConnectivity internally
   vertex-disjoint paths. Complete graphs are handled before the loop.
   Does not modify g. 0: pass; 1: reject; -1: argument/allocation error. */
int ConnectivityCheck(graph *g, int n, int MinConnectivity)
{
    int (*base)[128], (*residual)[128];
    int s, t, v, u, best, nodes;
    setword active;
    if (n < 0 || n > 64 || (n > 0 && !g) || MinConnectivity < 0) return -1;
    if (MinConnectivity == 0) return 0;
    if (n <= 1 || MinConnectivity > n - 1) return 1;
    if (ConnectedCheck(g, n)) return 1;
    if (MinConnectivity == 1) return 0;
    active = ALLMASK(n);
    best = n - 1;
    for (v = 0; v < n; ++v) {
        int degree = POPCOUNT(g[v] & active & ~bit[v]);
        if (degree < best) best = degree;
    }
    /* Minimum degree is an upper bound; complete graphs pass. */
    if (best < MinConnectivity) return 1;
    if (best == n - 1) return 0;
    nodes = 2 * n;
    base = calloc((size_t)nodes, sizeof(*base));
    residual = malloc((size_t)nodes * sizeof(*residual));
    if (!base || !residual) { free(base); free(residual); return -1; }
    for (v = 0; v < n; ++v) {
        base[2 * v][2 * v + 1] = 1;
        for (u = 0; u < n; ++u)
            if (u != v && (g[v] & bit[u])) base[2 * v + 1][2 * u] = n;
    }
    for (s = 0; s < n; ++s)
        for (t = s + 1; t < n; ++t) {
            int flow = 0, source = 2 * s + 1, sink = 2 * t;
            if (g[s] & bit[t]) continue;
            memcpy(residual, base, (size_t)nodes * sizeof(*base));
            /* Stop this pair as soon as the required threshold is reached. */
            while (flow < MinConnectivity) {
                int parent[128], queue[128], head = 0, tail = 1, amount;
                for (v = 0; v < nodes; ++v) parent[v] = -1;
                parent[source] = source; queue[0] = source;
                while (head < tail && parent[sink] < 0) {
                    u = queue[head++];
                    for (v = 0; v < nodes; ++v)
                        if (parent[v] < 0 && residual[u][v] > 0) {
                            parent[v] = u; queue[tail++] = v;
                            if (v == sink) break;
                        }
                }
                if (parent[sink] < 0) break;
                amount = MinConnectivity - flow;
                for (v = sink; v != source; v = parent[v])
                    if (residual[parent[v]][v] < amount)
                        amount = residual[parent[v]][v];
                for (v = sink; v != source; v = parent[v]) {
                    residual[parent[v]][v] -= amount;
                    residual[v][parent[v]] += amount;
                }
                flow += amount;
            }
            if (flow < MinConnectivity) { free(base); free(residual); return 1; }
        }
    free(base); free(residual);
    return 0;
}

/* geng uses one setword per row (n <= WORDSIZE).
   Return 1 if four pairwise nonadjacent vertices exist, otherwise 0.
   An independent set survives vertex extensions, so partial graphs can
   also be rejected. maxn is retained for the PRUNE/PREPRUNE signature. */
int Reject_Independent4(graph *g, int n, int maxn)
{
    int a, b, c;
    setword later = 0;
    (void)maxn;
    if (n < 4) return 0;

    /* Build the active vertex mask without shifting by WORDSIZE at n=64. */
    for (a = 0; a < n; ++a) later |= bit[a];
    for (a = 0; a < n - 3; ++a) {
        setword candidates;
        later &= ~bit[a];
        candidates = later & ~g[a];
        for (b = a + 1; b < n - 2; ++b) {
            setword common;
            if (!(candidates & bit[b])) continue;
            candidates &= ~bit[b];
            common = candidates & ~g[b];
            for (c = b + 1; c < n - 1; ++c) {
                if (!(common & bit[c])) continue;
                common &= ~bit[c];
                /* Every remaining vertex is > c and nonadjacent to a,b.
                   A nonneighbor of c completes the independent set. */
                if (common & ~g[c]) return 1;
            }
        }
    }
    return 0;
}

/* Search a clique, or an independent set when independent != 0.
   candidates contains only active vertices compatible with every vertex
   already chosen. Remove each vertex before descending to avoid repeats. */
static int contains_six_search(const graph *g, setword candidates,
                               int needed, int independent)
{
    int available = POPCOUNT(candidates);
    if (available < needed) return 0;
    if (needed == 1) return 1;
    while (available >= needed) {
        int v = FIRSTBIT(candidates);
        setword compatible = independent ? ~g[v] : g[v];
        candidates &= ~bit[v];
        --available;
        if (contains_six_search(g, candidates & compatible,
                                needed - 1, independent)) return 1;
    }
    return 0;
}

/* Incremental geng PRUNE predicates, with one setword per row (n <= 64).
   REQUIRED: the parent on vertices 0..n-2 passed the same predicate.
   geng adds vertex n-1, so any NEW forbidden six-set must contain it.
   Call at every order, not only when n == maxn. These are not general
   whole-graph detectors when the parent is already forbidden. */
int Reject_Independent6(graph *g, int n, int maxn)
{
    setword candidates;
    (void)maxn;
    if (n < 6) return 0;
    candidates = ALLMASK(n - 1) & ~g[n - 1];
    return contains_six_search(g, candidates, 5, 1);
}

int Reject_K4(graph *g, int n, int maxn)
{
    (void)maxn;
    if (n < 4) return 0;
    /* Every new K4 contains n-1; find a triangle in its old neighbors. */
    return contains_six_search(g, ALLMASK(n - 1) & g[n - 1], 3, 0);
}

int Reject_K6(graph *g, int n, int maxn)
{
    setword candidates;
    (void)maxn;
    if (n < 6) return 0;
    candidates = ALLMASK(n - 1) & g[n - 1];
    return contains_six_search(g, candidates, 5, 0);
}


void make_complement(const graph *g, graph *complement, int n)
{
    setword mask = ALLMASK(n);
    for (int v = 0; v < n; ++v)
        complement[v] = mask & ~g[v] & ~bit[v];
}

/* Debug builds check cache ownership, not just whether a cache exists.
   State is private to one process; native geng res/mod traversal is retained. */
#ifdef CRIT_VERIFY_STATE
static graph base_owner[MAXN], color_owner[MAXN];
static int base_order = -1, color_order = -1;
static void verify_owner(const graph *g, const graph *owner, int n, int owner_n)
{
    if (owner_n != n) {
        fputs("[crit] Missing parent cache.\n", stderr); exit(EXIT_FAILURE);
    }
    for (int i = 0; i < n; ++i)
        if ((g[i] & ALLMASK(n)) != owner[i]) {
            fputs("[crit] Parent cache does not match this graph.\n", stderr);
            exit(EXIT_FAILURE);
        }
}
#endif

void research_init(int enable)
{
    crit_enabled = enable;
    calls = forbidden_rejected = connectivity_rejected = 0;
    pre_entries = passed_callbacks = 0;
    crit_calls = crit_rejected = pre_calls = pre_rejected = 0;
    started_ms = last_report_ms = GetTickCount64();
    gencrit_reset();
#ifdef CRIT_VERIFY_STATE
    base_order = color_order = -1;
#endif
}

/* Count callback visits, not distinct graphs. PREPRUNE runs before some
   native/canonical checks, so a pass is not necessarily a final output. */
static void emit_report(int final)
{
    double seconds = (GetTickCount64() - started_ms) / 1000.0;
    unsigned long long C = calls + pre_entries;
    unsigned long long C1 = connectivity_rejected;
    unsigned long long C2 = crit_rejected + pre_rejected;
    unsigned long long C3 = forbidden_rejected;
    unsigned long long C4 = passed_callbacks;
    fprintf(stderr, "[hadwiger %s] crit=%s target=%d independent_limit=%d elapsed=%.2fs "
        "C=%llu C1=%llu C2=%llu C3=%llu C4=%llu "
        "balanced=%s unit=callback_visits prune_entries=%llu preprune_entries=%llu "
        "crit_calls=%llu pre_calls=%llu\n",
        final ? "summary" : "progress", crit_enabled ? "on" : "off",
        TARGET_CHI, INDEPENDENT_LIMIT, seconds, C, C1, C2, C3, C4,
        C == C1 + C2 + C3 + C4 ? "yes" : "NO",
        calls, pre_entries, crit_calls, pre_calls);
    fflush(stderr);
}

void research_report(void)
{
    emit_report(1);
}

/* Called only after a callback has been assigned exactly one outcome. */
static int finish_callback(int rejected)
{
    if (!rejected) ++passed_callbacks;
    if (GetTickCount64() - last_report_ms >= 1000) {
        emit_report(0); last_report_ms = GetTickCount64();
    }
    return rejected;
}

static int prune_impl(graph *J, int n, int maxn)
{
    graph G[MAXN];
    int rejected;
    ++calls;
    if (crit_enabled && maxn < TARGET_CHI) { ++crit_rejected; return TRUE; }
    /* Incremental tests must run at EVERY retained parent, including n=maxn.
       The explicit K4 test also enforces the condition if -k is omitted. */
    #if INDEPENDENT_LIMIT == 4
    if (Reject_K4(J, n, maxn) || Reject_Independent4(J, n, maxn)) {
#else
    if (Reject_K4(J, n, maxn) || Reject_Independent6(J, n, maxn)) {
#endif
        ++forbidden_rejected; return TRUE;
    }
    if (n < 8 && !crit_enabled) return FALSE;
    make_complement(J, G, n);
    if (n >= 8) {
        rejected = ConnectivityCheck(G, n, n - 7);
        if (rejected < 0) {
            fputs("[hadwiger] Connectivity computation failed.\n", stderr);
            exit(EXIT_FAILURE);
        }
        if (rejected) { ++connectivity_rejected; return TRUE; }
    }
    if (!crit_enabled) return FALSE;
    /* A critical graph without isolated vertices has minimum degree K-1.
       Each remaining vertex can increase an old vertex's degree by at most 1. */
    for (int v = 0; v < n; ++v)
        if (POPCOUNT(G[v]) + maxn - n < TARGET_CHI - 1) {
            ++crit_rejected; return TRUE;
        }
#ifdef CRIT_VERIFY_STATE
    if (n == maxn - 1) verify_owner(G, base_owner, n - 1, base_order);
#endif
    ++crit_calls;
    rejected = prune_crit(G, n, maxn);
    if (rejected) { ++crit_rejected; return TRUE; }
#ifdef CRIT_VERIFY_STATE
    if (n == maxn - 2) {
        memcpy(base_owner, G, n * sizeof(graph)); base_order = n;
    }
    if (n == maxn - 1) {
        memcpy(color_owner, G, n * sizeof(graph)); color_order = n;
    }
#endif
    return FALSE;
}

static int preprune_impl(graph *J, int n, int maxn)
{
    graph G[MAXN];
    int rejected;
    if (!crit_enabled || n != maxn) return FALSE;
    if (maxn < TARGET_CHI) { ++pre_rejected; return TRUE; }
    make_complement(J, G, n);
#ifdef CRIT_VERIFY_STATE
    verify_owner(G, color_owner, n - 1, color_order);
#endif
    ++pre_calls;
    rejected = preprune_crit(G, n, maxn);
    if (rejected) ++pre_rejected;
    return rejected;
}

int research_prune(graph *J, int n, int maxn)
{
    return finish_callback(prune_impl(J, n, maxn));
}

int research_preprune(graph *J, int n, int maxn)
{
    ++pre_entries;
    return finish_callback(preprune_impl(J, n, maxn));
}
