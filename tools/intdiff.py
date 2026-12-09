"""Functions verdiff calls 'same' whose integer immediates (cmp/sub/mov) differ between two versions.
Usage: python -I tools/intdiff.py A/all.dis B/all.dis B/diff.txt [B/done.txt] > B/int_changed.txt"""
import re, sys
from collections import Counter
LIB = re.compile(r'^(b2|fmt|llvm|cocos2d|CocosDenshion|std|__|_|non-virtual|virtual|vtable|typeinfo|guard|operator|OpenSL|SimpleAudioEngineOpenSL|pugi|tinyxml|Json|CSJson|cJSON|cp[A-Z]|unz|zip|png|jpeg|xml|ft|FT_|km)')
PAT = [re.compile(r'\bcmp\s+(?:e[a-d]x|e[sd]i|ebp|[a-d][lx]|DWORD PTR \[[^\]]*\]|BYTE PTR \[[^\]]*\]),(0x[0-9a-f]+)$'),
       re.compile(r'\bsub\s+e(?:[a-d]x|[sd]i|bp),(0x[0-9a-f]+)$'),
       re.compile(r'\bmov\s+DWORD PTR \[esp\+0x[0-9a-f]+\],(0x[0-9a-f]+)$'),
       re.compile(r'\bmov\s+e(?:[a-d]x|[sd]i|bp),(0x[0-9a-f]+)$')]
def load(p):
    fn = {}; cur = None
    for l in open(p, encoding='utf-8', errors='replace'):
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', l)
        if m:
            n = m.group(1); cur = fn.setdefault(n, Counter()) if '::' in n and not LIB.match(n) else None; continue
        if cur is None: continue
        ins = l.split('\t')[-1].split(';')[0].strip()
        for p_ in PAT:
            mm = p_.search(ins)
            if mm:
                v = int(mm.group(1), 16)
                if v < 0x100000 and not 0x3f000000 <= v: cur[v] += 1
    return fn
a = load(sys.argv[1]); b = load(sys.argv[2])
done = {l.strip() for l in open(sys.argv[4], encoding='utf-8')} if len(sys.argv) > 4 else set()
listed = set()
for l in open(sys.argv[3], encoding='utf-8'):
    m = re.match(r'^  [~+-] (.+)$', l)
    if m: listed.add(m.group(1).strip())
for n in sorted(set(a) & set(b)):
    if n in listed or n in done or a[n] == b[n]: continue
    lost = sorted((a[n] - b[n]).elements()); got = sorted((b[n] - a[n]).elements())
    print(f'{n}\n    -{[hex(x) for x in lost][:12]} +{[hex(x) for x in got][:12]}')
