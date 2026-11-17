"""Independent graph6/K7 certificate checker. Python 3.10+, standard library only.

No generator, minor-search or third-party graph library is imported.
Vertex labels follow graph6 upper-triangle order, starting at zero.
"""
import argparse
import hashlib
import itertools
import json
from collections import Counter
from pathlib import Path


def require(condition, message):
    if not condition:
        raise ValueError(message)


def decode(row):
    row = row.removeprefix('>>graph6<<')
    require(bool(row), 'empty graph6')
    data = [ord(c) - 63 for c in row]
    require(all(0 <= v <= 63 for v in data), 'invalid graph6 character')
    n = data[0]
    require(1 <= n <= 62, 'only small graph6 orders supported')
    bits = [(v >> b) & 1 for v in data[1:] for b in range(5, -1, -1)]
    size = n * (n - 1) // 2
    require(len(data) == 1 + (size + 5) // 6, 'wrong graph6 length')
    require(not any(bits[size:]), 'nonzero graph6 padding')
    adj = [set() for _ in range(n)]
    t = 0
    for v in range(1, n):
        for u in range(v):
            if bits[t]:
                adj[u].add(v)
                adj[v].add(u)
            t += 1
    return adj


def connected(adj, vertices):
    vertices = set(vertices)
    if not vertices:
        return False
    seen = {next(iter(vertices))}
    todo = list(seen)
    while todo:
        for w in adj[todo.pop()] & vertices - seen:
            seen.add(w)
            todo.append(w)
    return seen == vertices


def check_model(adj, model):
    require(isinstance(model, list) and len(model) == 7, 'need seven branch sets')
    used = set()
    sets = []
    for branch in model:
        require(isinstance(branch, list) and bool(branch), 'empty or invalid branch')
        require(all(type(v) is int and 0 <= v < len(adj) for v in branch), 'invalid vertex')
        s = set(branch)
        require(len(s) == len(branch), 'duplicate within branch')
        require(not used & s, 'overlapping branches')
        require(connected(adj, s), 'disconnected branch')
        used |= s
        sets.append(s)
    for a, b in itertools.combinations(sets, 2):
        require(any(adj[v] & b for v in a), 'nonadjacent branch sets')


def colourable(adj, k):
    colours = {}
    def visit():
        if len(colours) == len(adj):
            return True
        v = max((v for v in range(len(adj)) if v not in colours),
                key=lambda v: (len({colours[u] for u in adj[v] if u in colours}), len(adj[v])))
        banned = {colours[u] for u in adj[v] if u in colours}
        for c in range(min(k, max(colours.values(), default=-1) + 2)):
            if c not in banned:
                colours[v] = c
                if visit():
                    return True
                del colours[v]
        return False
    return visit()


def properties(adj, n):
    require(len(adj) == n, 'wrong order')
    degrees = list(map(len, adj))
    edges = sum(degrees) // 2
    require((47 <= edges <= 50) if n == 13 else (51 <= edges <= 55), 'edge window')
    require(min(degrees) >= 7, 'minimum degree')
    require(not colourable(adj, 6) and colourable(adj, 7), 'chromatic number')
    for u in range(n):
        for v in list(adj[u]):
            if u < v:
                adj[u].remove(v)
                adj[v].remove(u)
                ok = colourable(adj, 6)
                adj[u].add(v)
                adj[v].add(u)
                require(ok, 'not edge-7-critical')
    if n == 14:
        vertices = set(range(n))
        comp = [vertices - a - {v} for v, a in enumerate(adj)]
        require(max(degrees) <= 11 and connected(comp, vertices), 'complement restriction')
        require(any(all(v in comp[u] for u, v in itertools.combinations(s, 2))
                    for s in itertools.combinations(range(n), 3)), 'no independent triple')
        require(not any(all(v in comp[u] for u, v in itertools.combinations(s, 2))
                        for s in itertools.combinations(range(n), 4)), 'independent four-set')
        require(not any(all(v in adj[u] for u, v in itertools.combinations(s, 2))
                        for s in itertools.combinations(range(n), 6)), 'K6 subgraph')
        for size in range(7):
            for cut in itertools.combinations(range(n), size):
                require(connected(adj, vertices - set(cut)), 'not 7-connected')
    return edges


def verify(graph_file, certificate_file, n, full=False):
    raw = graph_file.read_bytes()
    rows = raw.decode('ascii').splitlines()
    require(len(rows) == len(set(rows)), 'duplicate graph6 records')
    certificates = json.loads(certificate_file.read_text('utf-8'))
    require(certificates['graph_file_sha256'] == hashlib.sha256(raw).hexdigest(), 'file hash mismatch')
    models = certificates['models']
    require(len(models) == len(rows), 'certificate count mismatch')
    histogram = Counter()
    for index, (row, record) in enumerate(zip(rows, models), 1):
        require(record['row'] == index and record['graph6'] == row, 'row association mismatch')
        adj = decode(row)
        require(len(adj) == n, 'wrong order')
        check_model(adj, record['branch_sets'])
        edges = properties(adj, n) if full else sum(map(len, adj)) // 2
        histogram[edges] += 1
    return {'order': n, 'records': len(rows), 'valid_K7_models': len(rows),
            'sha256': hashlib.sha256(raw).hexdigest(), 'edges': dict(sorted(histogram.items())),
            'full_graph_property_checks': full}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--full', action='store_true', help='also check colouring, criticality and n14 structural restrictions')
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[1]
    result = [verify(root / 'data' / f'order{n}.g6', root / 'certificates' / f'order{n}.json', n, args.full) for n in (13, 14)]
    text = json.dumps(result, indent=2) + '\n'
    if args.report:
        args.report.write_text(text, encoding='utf-8')
    print(text)


if __name__ == '__main__':
    main()
