"""Optional NetworkX cross-check of parsing and nonisomorphism."""
import itertools
import json
from pathlib import Path
import networkx as nx
from verify import decode

root = Path(__file__).resolve().parents[1]
result = {'networkx': nx.__version__, 'families': []}
for filename in ('crit_13_7.g6', 'order13.g6', 'order14.g6'):
    rows = (root / 'data' / filename).read_bytes().splitlines()
    graphs = []
    for row in rows:
        g = nx.from_graph6_bytes(row)
        if [set(g[v]) for v in g] != decode(row.decode('ascii')):
            raise ValueError('independent parser mismatch')
        graphs.append(g)
    checks = 0
    if filename != 'crit_13_7.g6':
        for g, h in itertools.combinations(graphs, 2):
            if sorted(dict(g.degree()).values()) == sorted(dict(h.degree()).values()):
                checks += 1
                if nx.is_isomorphic(g, h):
                    raise ValueError('isomorphic duplicate')
    result['families'].append({'file': filename, 'parsed': len(rows),
                              'pairwise_nonisomorphism_checked': filename != 'crit_13_7.g6',
                              'equal_degree_sequence_pairs_tested': checks})
(root / 'reports/crosscheck.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
print(json.dumps(result, indent=2))
