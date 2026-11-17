"""Search for positive K7 models with singleton/edge branch sets (not exhaustive
for arbitrary K7 minors). Failure is not a minor-nonexistence certificate.
This search is separate from verify.py and uses NetworkX for graph6 decoding.
"""
import argparse
import hashlib
import itertools
import json
from pathlib import Path
import networkx as nx

def find(g):
    n = len(g)
    candidates = [(v,) for v in g] + list(g.edges())
    masks = [sum(1 << v for v in s) for s in candidates]
    neighbours = [sum(1 << v for v in set().union(*(set(g[u]) for u in s))) for s in candidates]
    def search(available, chosen, used):
        if len(chosen) == 7:
            return [list(candidates[i]) for i in chosen]
        need = 7 - len(chosen)
        if len(available) < need or n - used.bit_count() < need:
            return None
        for pos, i in enumerate(available):
            remaining = [j for j in available[pos + 1:] if not masks[i] & masks[j] and neighbours[i] & masks[j]]
            ans = search(remaining, chosen + [i], used | masks[i])
            if ans is not None:
                return ans
        return None
    return search(list(range(len(candidates))), [], 0)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--order', type=int, choices=(13, 14), required=True)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    raw = (root / f'data/order{args.order}.g6').read_bytes()
    models = []
    for i, row in enumerate(raw.splitlines(), 1):
        branch_sets = find(nx.from_graph6_bytes(row))
        if branch_sets is None:
            raise RuntimeError(f'no small-branch model found for row {i}; no negative conclusion')
        models.append({'row': i, 'graph6': row.decode('ascii'), 'branch_sets': branch_sets})
        print('found', args.order, i, flush=True)
    result = {'graph_file_sha256': hashlib.sha256(raw).hexdigest(), 'models': models}
    (root / f'certificates/order{args.order}.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')

if __name__ == '__main__':
    main()
