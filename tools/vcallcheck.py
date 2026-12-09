"""Per function: virtual calls in the binary vs call sites in our source.
A virtual call is a vtable slot; every class's method name at that slot is a candidate. A function is
flagged when the binary calls a slot more times than our body calls any of its candidates (e.g. our
setScaleX where the binary calls setRScaleX). Complements callcheck.py, which only sees direct calls.
Usage (from gdDECOMP): python -I tools/vcallcheck.py apk193/all.dis apk193/extracted/lib/x86/libcocos2dcpp.so > out.txt"""
import re, os, sys, struct
from collections import defaultdict, Counter
from elftools.elf.elffile import ELFFile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # for paths.py under python -I
from paths import REPO

dis, so = sys.argv[1], sys.argv[2]
names = {}
for l in open(dis, encoding='utf-8', errors='replace'):
    m = re.match(r'^([0-9a-f]{8}) <(.*)>:$', l)
    if m:
        names[int(m.group(1), 16)] = m.group(2)

# slot -> candidate method names, from every vtable in the library
f = open(so, 'rb'); e = ELFFile(f)
segs = [s for s in e.iter_segments() if s['p_type'] == 'PT_LOAD']
def word(a):
    for s in segs:
        if s['p_vaddr'] <= a < s['p_vaddr'] + s['p_filesz']:
            f.seek(s['p_offset'] + a - s['p_vaddr']); return struct.unpack('<I', f.read(4))[0]
slots = defaultdict(set)
for sym in e.get_section_by_name('.dynsym').iter_symbols():
    if not sym.name.startswith('_ZTV') or sym['st_size'] < 12:
        continue
    for off in range(0, sym['st_size'] - 8, 4):
        n = names.get(word(sym['st_value'] + 8 + off))
        if n is None:
            continue
        short = n.split('(')[0].rsplit('::', 1)[-1]
        slots[off].add(short)

# the game's call macros, expanded so the calls inside them are seen
MACROS = {'PLAY_LAYER': 'GameManager::sharedState()->getPlayLayer()', 'WIN_SIZE': 'CCDirector::sharedDirector()->getWinSize()',
          'GM': 'GameManager::sharedState()', 'SCREEN_SCALE_F_W': 'CCDirector::sharedDirector()->getScreenScaleFactorW()'}
IGNORE = {'retain', 'release', 'autorelease', 'copyWithZone', 'isEqual', 'acceptVisitor', 'update'}
binc = defaultdict(Counter)
cur, regs = None, {}
for l in open(dis, encoding='utf-8', errors='replace'):
    m = re.match(r'^[0-9a-f]+ <(.*)>:$', l)
    if m:
        n = m.group(1)
        cur = n.split('(')[0] if '(' in n and not n.startswith(('cocos2d::', 'std::', 'pugi::', 'FMOD')) else None
        regs = {}
        continue
    if not cur:
        continue
    m = re.search(r'\bcall\s+DWORD PTR \[e[a-z]x\+(0x[0-9a-f]+)\]', l)
    if m:
        binc[cur][int(m.group(1), 16)] += 1
        continue
    m = re.search(r'\bmov\s+(e[a-z]{2}),DWORD PTR \[e[a-z]x\+(0x[0-9a-f]+)\]', l)
    if m:
        regs[m.group(1)] = int(m.group(2), 16)
        continue
    m = re.search(r'\bcall\s+(e[a-z]{2})\s*$', l)
    if m and m.group(1) in regs:
        binc[cur][regs.pop(m.group(1))] += 1

body = defaultdict(str)
hdr = re.compile(r'^[^\s#/][^;{}()]*?\b(\w+)::(~?\w+)\s*\([^;{]*\)\s*(?:const)?\s*\{', re.M)
for root, _, fs in os.walk(os.path.join(REPO, 'Classes')):
    for fn in fs:
        if fn.endswith('.cpp'):
            s = re.sub(r'//[^\n]*', '', open(os.path.join(root, fn), encoding='utf-8', errors='ignore').read())
            for k, v in MACROS.items():
                s = re.sub(r'\b' + k + r'\b', v, s)
            for m in hdr.finditer(s):
                i, d = m.end(), 1
                while d and i < len(s):
                    d += {'{': 1, '}': -1}.get(s[i], 0)
                    i += 1
                body[f'{m.group(1)}::{m.group(2)}'] += s[m.end():i]

out = []
for k, calls in binc.items():
    if k not in body:
        continue
    b = body[k]
    miss = []
    for off, n in sorted(calls.items()):
        cands = slots.get(off, set()) - IGNORE
        if not cands or len(cands) > 40:  # unknown slot, or too generic to judge
            continue
        have = max(len(re.findall(r'\b' + re.escape(c) + r'\s*\(', b)) for c in cands)
        if have < n:
            pick = sorted(cands, key=lambda c: (c.startswith('get') or c.startswith('is'), c))[:3]
            miss.append((hex(off), '/'.join(pick), have, n))
    if miss:
        out.append((sum(n - h for *_, h, n in miss), k, miss))
for score, k, m in sorted(out, reverse=True):
    print(f'{score:3} {k} | ' + ' '.join(f'{o}:{c} {h}/{n}' for o, c, h, n in m))
print(len(out), 'of', len([k for k in binc if k in body]), 'functions differ', file=sys.stderr)
