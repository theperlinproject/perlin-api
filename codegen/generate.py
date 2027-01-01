import argparse
import os
import hashlib
from pathlib import Path
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from perlin_codegen.model import SchemaError
from perlin_codegen.parser import load
from perlin_codegen.strip import strip_c
from perlin_codegen.backends import c, cpp, docs, host, json_ir, luau

BACKENDS = {'c': c, 'cpp': cpp, 'json': json_ir, 'docs': docs, 'host': host, 'luau': luau}

def main():
    here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser(description='Generate the Perlin mod ABI from api/**/*.papi')
    ap.add_argument('--root', default=here)
    ap.add_argument('--check', action='store_true', help='fail if any generated file is out of date')
    ap.add_argument('--only', action='append', choices=sorted(BACKENDS))
    ap.add_argument('--ensure', action='store_true', help='skip unchanged local builds')
    args = ap.parse_args()
    root = Path(args.root)
    stamp = root / 'sdk/perlin/gen/.inputs'
    if not args.only and not args.check:
        inputs = [*(root / 'api').rglob('*.papi'), *(root / 'codegen').rglob('*.py')]
        digest = hashlib.sha256()
        for path in sorted(inputs):
            digest.update(path.relative_to(root).as_posix().encode())
            digest.update(path.read_bytes())
        if args.ensure and stamp.is_file():
            lines = stamp.read_text(encoding='utf-8').splitlines()
            if len(lines) > 1 and lines[0] == digest.hexdigest() and all((root / f).is_file() for f in lines[1:]):
                return 0
    try:
        api = load(os.path.join(args.root, 'api'))
    except SchemaError as e:
        print('schema error:', e, file=sys.stderr)
        return 2
    files = {}
    for name in args.only or sorted(set(BACKENDS) - {'json'}):
        files.update(BACKENDS[name].generate(api))
    stale = []
    for rel, text in sorted(files.items()):
        if rel.endswith(('.h', '.hpp', '.c', '.cpp')):
            text = strip_c(text)
        path = os.path.join(args.root, rel)
        old = None
        if os.path.exists(path):
            with open(path, encoding='utf-8') as fh:
                old = fh.read()
        if old == text:
            continue
        stale.append(rel)
        if not args.check:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'w', encoding='utf-8', newline='\n') as fh:
                fh.write(text)
    if args.check and stale:
        print('out of date (run codegen/generate.py):', *stale, sep='\n  ', file=sys.stderr)
        return 1
    if not args.only and not args.check:
        stamp.write_text('\n'.join([digest.hexdigest(), *sorted(files)]), encoding='utf-8')
    for rel in stale:
        print('wrote', rel)
    return 0

if __name__ == '__main__':
    sys.exit(main())
