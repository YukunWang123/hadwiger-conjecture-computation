"""Run the reproducible stdlib checks and retain actual outputs and timings."""
import datetime
import json
import platform
import subprocess
import sys
import time
from pathlib import Path

root = Path(__file__).resolve().parents[1]
report = {'started_utc': datetime.datetime.now(datetime.timezone.utc).isoformat(),
          'python': sys.version, 'platform': platform.platform(), 'commands': []}
for args in (['scripts/filter13.py'], ['scripts/test_verify.py'],
             ['scripts/verify.py', '--full', '--report', 'reports/verification.json']):
    start = time.perf_counter()
    result = subprocess.run([sys.executable] + args, cwd=root, capture_output=True, text=True)
    entry = {'command': ['python'] + args, 'exit_code': result.returncode,
             'elapsed_seconds': round(time.perf_counter() - start, 3),
             'stdout': result.stdout, 'stderr': result.stderr}
    report['commands'].append(entry)
    (root / 'reports/test_run.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(entry['command'], entry['exit_code'], entry['elapsed_seconds'], flush=True)
    if result.returncode:
        raise SystemExit(result.returncode)
