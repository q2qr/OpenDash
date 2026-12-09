"""Per function: direct calls in the binary vs call sites in our source.
Flags callees our body calls fewer times than the binary does (dropped lines, missing calls).
Usage (from gdDECOMP): python -I tools/callcheck.py apk193/all.dis > out.txt"""
import re, os, sys
from collections import defaultdict, Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # for paths.py under python -I
from paths import REPO

NOISE = re.compile(r'^(__|operator|std::|memset|memcpy|memcmp|strlen|_Unwind|abort|dl_|cocos2d::CCObject::(~CCObject|retain|release|autorelease|CCObject))')
SKIP = {'sharedDirector', 'sharedState', 'sharedFileUtils', 'sharedSpriteFrameCache', 'sharedTextureCache', 'sharedEngine', 'CCNode', 'CCLayer', 'CCSprite', 'CCObject', 'CCPoint', 'CCSize', 'CCRect', 'ccc3', 'ccc4', 'ccp', 'CCAffineTransform'}

binc = defaultdict(Counter)
cur = None
for l in open(sys.argv[1], encoding='utf-8', errors='replace'):
    m = re.match(r'^[0-9a-f]+ <(.*)>:$', l)
    if m:
        n = m.group(1)
        cur = n.split('(')[0] if '(' in n and '@' not in n and not n.startswith('cocos2d::') else None
        continue
    if not cur:
        continue
    m = re.search(r'\bcall\s+[0-9a-f]+ <([^>]*)>', l)
    if not m:
        continue
    t = m.group(1)
    if '@plt' in t or '+0x' in t or NOISE.match(t):
        continue
    t = t.split('(')[0].rsplit('::', 1)[-1]
    if t.startswith(('~', '__', 'operator')) or t in SKIP or '<' in t:
        continue
    binc[cur][t] += 1

body = defaultdict(str)
hdr = re.compile(r'^[^\s#/][^;{}()]*?\b(\w+)::(~?\w+)\s*\([^;{]*\)\s*(?:const)?\s*\{', re.M)
for root, _, fs in os.walk(os.path.join(REPO, 'Classes')):
    for fn in fs:
        if not fn.endswith('.cpp'):
            continue
        s = open(os.path.join(root, fn), encoding='utf-8', errors='ignore').read()
        s = re.sub(r'//[^\n]*', '', s)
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
    for c, n in sorted(calls.items()):
        have = len(re.findall(r'\b' + re.escape(c) + r'\s*\(', b))
        if have < n:
            miss.append((c, have, n))
    if miss:
        out.append((sum(n - h for _, h, n in miss), k, miss))
for score, k, m in sorted(out, reverse=True):
    print(f'{score:3} {k} | ' + ' '.join(f'{c} {h}/{n}' for c, h, n in m))
print(len(out), 'of', len([k for k in binc if k in body]), 'functions differ', file=sys.stderr)
