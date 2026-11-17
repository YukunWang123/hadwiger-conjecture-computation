"""Check the shipped SHA-256 manifest using Python's standard library."""
import hashlib
from pathlib import Path

root = Path(__file__).resolve().parents[1]
count = 0
for line in (root / 'SHA256SUMS').read_text('utf-8').splitlines():
    digest, name = line.split('  ', 1)
    path = (root / name).resolve()
    if not path.is_relative_to(root):
        raise ValueError('path outside package')
    if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
        raise ValueError(f'hash mismatch: {name}')
    count += 1
print(f'PASS: {count} file hashes')
