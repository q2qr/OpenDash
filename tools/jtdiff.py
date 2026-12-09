"""Compare switch jump tables (which case values share a target) of game functions between two versions.
Usage: python -I tools/jtdiff.py A/all.dis A/libcocos2dcpp.so B/all.dis B/libcocos2dcpp.so"""
import re, struct, sys
LIB = re.compile(r'^(b2|fmt|llvm|cocos2d|CocosDenshion|std|__|_|non-virtual|virtual|vtable|typeinfo|guard|operator|pugi|tinyxml|Json|cp[A-Z]|unz|zip|png|jpeg|xml|ft|FT_|km|VP8|WebP)')
def elf(path):
    d = open(path, 'rb').read()
    phoff = struct.unpack_from('<I', d, 0x1c)[0]; n = struct.unpack_from('<H', d, 0x2c)[0]
    segs = [struct.unpack_from('<IIIIIIII', d, phoff + i * 32) for i in range(n)]
    def rd(va):
        for t, o, v, p, fs, ms, fl, al in segs:
            if t == 1 and v <= va < v + fs: return struct.unpack_from('<i', d, o + va - v)[0]
    return rd
def tables(dis, so):
    rd = elf(so); out = {}; fn = None; ebx = None; lines = []
    for l in open(dis, encoding='utf-8', errors='replace'):
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', l)
        if m:
            fn = m.group(1) if '::' in m.group(1) and not LIB.match(m.group(1)) else None; ebx = None; lines = []; continue
        if not fn: continue
        mm = re.match(r'\s*([0-9a-f]+):\s+(.*)', l)
        if not mm: continue
        addr, ins = int(mm.group(1), 16), mm.group(2).split(';')[0].strip()
        m2 = re.search(r'add\s+ebx,0x([0-9a-f]+)$', ins)
        if m2 and lines: ebx = addr + int(m2.group(1), 16)   # PIC: call thunk returns next addr = this add's addr
        lines.append((addr, ins))
        m3 = re.search(r'mov\s+(e\w\w),DWORD PTR \[ebx\+(e\w\w)\*4-0x([0-9a-f]+)\]', ins)
        if m3 and ebx:
            # bound from the closest preceding cmp reg/mem,imm
            bound = None; base = 0
            for a, i2 in reversed(lines[-12:]):
                c = re.search(r'cmp\s+.*,0x([0-9a-f]+)$', i2)
                if c and bound is None: bound = int(c.group(1), 16)
                s = re.search(r'sub\s+e\w\w,0x([0-9a-f]+)$', i2)
                if s and not base: base = int(s.group(1), 16)
            if bound is None or bound > 2000: continue
            tab = ebx - int(m3.group(3), 16)
            tg = [(ebx + rd(tab + 4 * i)) & 0xffffffff for i in range(bound + 1)]
            groups = {}
            for i, t in enumerate(tg): groups.setdefault(t, []).append(base + i)
            out.setdefault(fn, []).append(sorted(tuple(g) for g in groups.values()))
    return out
a = tables(sys.argv[1], sys.argv[2])
b = tables(sys.argv[3], sys.argv[4])
for f in sorted(set(a) & set(b)):
    if a[f] != b[f]:
        print(f, [len(x) for x in a[f]], '->', [len(x) for x in b[f]])
print('tables A', sum(len(v) for v in a.values()), 'B', sum(len(v) for v in b.values()))
