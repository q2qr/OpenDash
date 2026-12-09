"""Engine (cocos2d / CocosDenshion) functions added, removed or changed between two versions' annotated dumps,
by calls / strings / floats (as verdiff) plus the number of virtual calls (verdiff can't see those).
Usage: python -I tools/engdiff.py A/all.dis B/all.dis B/engine_addrem.txt B/engine_changed.txt"""
import re, sys, os
sys.path.insert(0, os.path.dirname(__file__))
from verdiff import parse

ENG = re.compile(r'^(cocos2d|CocosDenshion)::')


def vcalls(path):
    n, cur = {}, None
    for l in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'^[0-9a-f]+ <(.+)>:\s*$', l)
        if m:
            cur = re.sub(r'\s+', '', m.group(1))
            continue
        if cur and re.search(r'\bcall\s+DWORD PTR', l):
            n[cur] = n.get(cur, 0) + 1
    return n


a, b = parse(sys.argv[1]), parse(sys.argv[2])
va, vb = vcalls(sys.argv[1]), vcalls(sys.argv[2])
ea = {k for k, v in a.items() if ENG.match(v['name'])}
eb = {k for k, v in b.items() if ENG.match(v['name'])}
with open(sys.argv[3], 'w', encoding='utf-8') as f:
    for k in sorted(eb - ea):
        f.write(f'+ {b[k]["name"]}\n')
    for k in sorted(ea - eb):
        f.write(f'- {a[k]["name"]}\n')
with open(sys.argv[4], 'w', encoding='utf-8') as f:
    n = 0
    for k in sorted(ea & eb):
        x, y = a[k], b[k]
        d = [f'-call {c}' for c in sorted(x['calls'] - y['calls'])] + [f'+call {c}' for c in sorted(y['calls'] - x['calls'])]
        d += [f'-str {s}' for s in sorted(x['strs'] - y['strs'])] + [f'+str {s}' for s in sorted(y['strs'] - x['strs'])]
        d += [f'-float {v}' for v in sorted(x['floats'] - y['floats'])] + [f'+float {v}' for v in sorted(y['floats'] - x['floats'])]
        if va.get(k, 0) != vb.get(k, 0):
            d.append(f'virtual calls {va.get(k, 0)} -> {vb.get(k, 0)}')
        if d:
            n += 1
            f.write(f'~ {y["name"]}\n    ' + ' '.join(d) + '\n')
print(f'engine: +{len(eb - ea)} -{len(ea - eb)} ~{n}')
