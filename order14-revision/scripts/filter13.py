"""Reproduce both old and revised order-13 filters, using only Python stdlib."""
import hashlib
import json
from collections import Counter
from pathlib import Path
from verify import decode

def main():
    root = Path(__file__).resolve().parents[1]
    source = root / 'data/crit_13_7.g6'
    raw = source.read_bytes()
    expected = '2ec8eafd16e48434890278a23476586182f4b138ccf4b9fe0dc2bad2146b1208'
    if hashlib.sha256(raw).hexdigest() != expected:
        raise ValueError('unexpected catalogue hash')
    selected, old, removed = [], [], []
    hist, window = Counter(), Counter()
    rows = raw.decode('ascii').splitlines()
    for index, row in enumerate(rows, 1):
        adj = decode(row)
        if len(adj) != 13:
            raise ValueError('wrong catalogue order')
        degrees = list(map(len, adj))
        edges = sum(degrees) // 2
        if 46 <= edges <= 50:
            window[edges] += 1
            if min(degrees) >= 7:
                old.append(row)
                if edges >= 47:
                    selected.append(row)
                    hist[edges] += 1
                else:
                    removed.append({'catalogue_row': index, 'graph6': row, 'edges': edges, 'degrees': degrees})
    (root / 'data/order13.g6').write_bytes(('\n'.join(selected) + '\n').encode('ascii'))
    result = {'catalogue_count': len(rows), 'catalogue_sha256': expected,
              'edge_window_only': dict(sorted(window.items())), 'old_46_50_min_degree_7': len(old),
              'revised_47_50_min_degree_7': len(selected), 'revised_edges': dict(sorted(hist.items())),
              'removed': removed}
    (root / 'reports/filter13.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(result, indent=2))

if __name__ == '__main__':
    main()
