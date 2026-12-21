#!/usr/bin/env python3
"""Comprueba enlaces Markdown mantenidos y aliases; no interpreta historia ni URLs."""
from pathlib import Path
import re
import sys
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[2]
HISTORICAL = {
    ROOT / 'Docs/analysis' / name
    for name in (
        '00-triage-totalcmd64.md', '01-function-inventory.md',
        '02-functional-surface.md', '03-vertical-slice.md', 'BITACORA.md',
    )
}
paths = [ROOT / 'README.md', ROOT / 'AGENTS.md', ROOT / 'rustcommander/README.md']
paths += [p for p in (ROOT / 'Docs').rglob('*.md')
          if p not in HISTORICAL
          and ('archive' not in p.relative_to(ROOT / 'Docs').parts or p.name == 'README.md')
          and (not p.is_relative_to(ROOT / 'Docs/analysis/verification') or p.name == 'README.md')]
errors = []
links = 0
for path in sorted(set(paths)):
    if not path.is_file():
        errors.append(f'Falta documento: {path.relative_to(ROOT)}')
        continue
    content = re.sub(r'```.*?```', '', path.read_text(), flags=re.S)
    for target in re.findall(r'\[[^\]]+\]\(([^)]+)\)', content):
        target = target.strip()
        if re.match(r'^[a-zA-Z][a-zA-Z0-9+.-]*:', target) or target.startswith('#'):
            continue
        target = unquote(target.split('#', 1)[0])
        links += 1
        if not (path.parent / target).exists():
            errors.append(f'{path.relative_to(ROOT)} -> {target}')

aliases = {
    'analysis': 'Docs/analysis',
    'CLAUDE.md': 'AGENTS.md',
    'rustcommander/spec/SPEC.md': 'Docs/spec/SPEC.md',
    'rustcommander/spec/RULES.md': 'Docs/spec/RULES.md',
}
for alias, target in aliases.items():
    path = ROOT / alias
    if not path.is_symlink() or path.resolve() != (ROOT / target).resolve() or not path.exists():
        errors.append(f'Alias inválido: {alias} -> {target}')

if len((ROOT / 'AGENTS.md').read_text().splitlines()) >= 60:
    errors.append('AGENTS.md debe permanecer debajo de 60 líneas')
if errors:
    print('\n'.join(errors), file=sys.stderr)
    sys.exit(1)
print(f'OK: {len(set(paths))} documentos, {links} enlaces locales y {len(aliases)} aliases')
