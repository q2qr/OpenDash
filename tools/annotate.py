"""Annotate tools/dis.sh output: resolve [ebx+-off] (x86 PIC, ebx = GOT) to strings,
floats/doubles, GOT-entry symbols, and vtable slots for `call [reg+off]` stays manual.
Usage: sh tools/dis.sh 'Class::method' | python tools/annotate.py
"""
import os, re, struct, subprocess, sys
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

SO = os.environ.get('GD_SO', 'apk/extracted/lib/x86/libcocos2dcpp.so')  # GD_SO: another version's x86 lib
f = open(SO, 'rb'); elf = ELFFile(f)
GOT = elf.get_section_by_name('.got.plt')['sh_addr']

def read(addr, n):
    for seg in elf.iter_segments():
        if seg['p_type'] == 'PT_LOAD' and seg['p_vaddr'] <= addr < seg['p_vaddr'] + seg['p_filesz']:
            f.seek(seg['p_offset'] + addr - seg['p_vaddr']); return f.read(n)
    return None

# GOT entry -> symbol name
dynsym = elf.get_section_by_name('.dynsym')
gotsym = {}
for sec in elf.iter_sections():
    if isinstance(sec, RelocationSection):
        for r in sec.iter_relocations():
            if r['r_info_sym']:
                gotsym[r['r_offset']] = dynsym.get_symbol(r['r_info_sym']).name
names = list(gotsym.values())
dem = subprocess.run(['c++filt'], input='\n'.join(names), capture_output=True, text=True).stdout.split('\n')
dmap = dict(zip(names, dem))

funcat = {s['st_value']: s.name for s in dynsym.iter_symbols() if s['st_info']['type'] == 'STT_FUNC' and s['st_value']}

def describe(addr, insn):
    if addr in gotsym:
        return 'GOT->' + dmap.get(gotsym[addr], gotsym[addr])
    raw = read(addr, 64)
    if raw is None:
        return None
    ptr = struct.unpack('<I', raw[:4])[0]
    if insn.split()[1:2] == ['mov'] and ptr in funcat:  # R_386_RELATIVE GOT slot -> local function (e.g. selector)
        n = funcat[ptr]
        return 'GOT->&' + subprocess.run(['c++filt', n], capture_output=True, text=True).stdout.strip()
    s = raw.split(b'\0')[0]
    out = []
    if len(s) >= 2 and all(32 <= c < 127 for c in s):
        out.append(repr(s.decode()))
    if 'movss' in insn or 'mulss' in insn or 'addss' in insn or 'subss' in insn or 'divss' in insn or 'fld' in insn and 'DWORD' in insn or 'comiss' in insn or 'cvt' in insn:
        out.append('float=%g' % struct.unpack('<f', raw[:4])[0])
    if 'sd' in insn.split()[0] or 'QWORD' in insn:
        out.append('double=%g' % struct.unpack('<d', raw[:8])[0])
    if not out:
        out.append('dword=0x%x f=%g' % (struct.unpack('<I', raw[:4])[0], struct.unpack('<f', raw[:4])[0]))
    return ' '.join(out)

if len(sys.argv) > 1:  # --vtable MangledClassName, e.g. 8CCSprite or N7cocos2d8CCSpriteE
    cls = sys.argv[2]
    vt = next(s for s in dynsym.iter_symbols() if s.name == '_ZTV' + cls)
    byaddr = {s['st_value']: s.name for s in dynsym.iter_symbols() if s['st_info']['type'] == 'STT_FUNC' and s['st_value']}
    relsym = {}
    for sec in elf.iter_sections():
        if isinstance(sec, RelocationSection):
            for r in sec.iter_relocations():
                if vt['st_value'] <= r['r_offset'] < vt['st_value'] + vt['st_size']:
                    relsym[r['r_offset']] = dynsym.get_symbol(r['r_info_sym']).name if r['r_info_sym'] else None
    ents = []
    for off in range(8, vt['st_size'], 4):
        a = vt['st_value'] + off
        n = relsym.get(a) or byaddr.get(struct.unpack('<I', read(a, 4))[0], '?')
        ents.append((off - 8, n))
    dem = subprocess.run(['c++filt'], input='\n'.join(n for _, n in ents), capture_output=True, text=True).stdout.split('\n')
    for (o, _), d in zip(ents, dem):
        print('0x%03x  %s' % (o, d))
    sys.exit()

for line in sys.stdin:
    line = line.rstrip('\n')
    m = re.search(r'\[ebx([+-]0x[0-9a-f]+)\]', line)
    if m:
        d = describe(GOT + int(m.group(1), 16), line)
        if d:
            line += '    ; ' + d
    print(line)
