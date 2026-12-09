"""Compare GD's own functions between two versions' annotated full disassemblies, possibly of different
architectures (x86 vs ARM), by what each function *does* that survives a change of compiler/CPU:
the functions it calls, the strings it references and the float constants it loads.

Usage: python -I tools/verdiff.py apk/all71.dis apk13/all.dis apk/gd_sigs.txt > report.txt
  dump A: tools/annotate.py output over a full `objdump -d -C -M intel` (x86)
  dump B: tools/dis_arm.py --all output (ARM)
  gd_sigs: version A's GD function list; its classes decide what counts as game code (plus classes only in B
           that aren't engine/library namespaces).

A "changed" function is a lead, not proof: inlining differences between compilers also move calls around, and
virtual calls are invisible here. Read both disassemblies before changing anything.
"""
import re, sys
from collections import Counter, defaultdict

# calls that differ for compiler/runtime/engine-version reasons rather than game logic
NOISE = re.compile(r'^(__aeabi_|__gnu_|__cxa_|__stack_chk|__x86|dl_iterate_phdr|memset|memcpy|memmove|strlen|'
                   r'operator (new|delete)|std::|__dynamic_cast|_Unwind|__div|__mod|__udiv|__umod|__fix|__float|'
                   r'__extend|__trunc|__add|__sub|__mul|__neg|__cmp|__eq|__ne|__lt|__le|__gt|__ge|__un|'
                   r'cocos2d::CCPoint::|cocos2d::CCSize::|cocos2d::CCRect::|cocos2d::CCObject::~CCObject|'
                   r'cocos2d::ccp\(|cocos2d::_ccColor|cocos2d::ccc[34]|cocos2d::CCPointMake|cocos2d::CCSizeMake)')
ENGINE_NS = re.compile(r'^(cocos2d|CocosDenshion|std|pugi|__gnu_cxx|__cxxabiv1|tinyxml2?|CSJson|Json|cJSON|'
                       r'non-virtual thunk|virtual thunk|vtable|typeinfo|guard variable|construction vtable)\b')


def key(sig):
    return re.sub(r'\s+', '', sig)


def cls_of(sig):
    head = sig.split('(')[0]
    return head.rsplit('::', 1)[0] if '::' in head else None


def parse(path):
    funcs = {}
    cur = None
    hx86 = re.compile(r'^[0-9a-f]+ <(.+)>:\s*$')
    harm = re.compile(r'^=== (.+?)  @0x')
    for line in open(path, encoding='utf-8', errors='replace'):
        m = harm.match(line) or hx86.match(line)
        if m:
            name = m.group(1)
            cur = funcs.setdefault(key(name), {'name': name, 'calls': Counter(), 'strs': set(), 'floats': set()})
            continue
        if cur is None:
            continue
        c = re.search(r'\b(?:call|bl|blx)\s+(?:[0-9a-f]+\s+)?<?([^<>@;]+?)>?\s*(?:@|;|$)', line)
        if c and not re.search(r'call\s+DWORD PTR|blx\s+r\d', line):
            t = c.group(1).strip()
            if not NOISE.match(t) and not re.match(r'^(0x[0-9a-f]+|e[a-ds][xip]|r\d+|lr|ip)$', t) and '+0x' not in t:
                cur['calls'][t.split('(')[0]] += 1
        for s in re.findall(r";.*?'((?:[^'\\]|\\.)*)'", line):
            if s:
                cur['strs'].add(s)
        for f in re.findall(r'float=(-?(?:\d+\.?\d*|\.\d+)(?:e[+-]?\d+)?)', line):
            cur['floats'].add(float(f))
    return funcs


def main():
    a_path, b_path, sigs = sys.argv[1:4]
    A, B = parse(a_path), parse(b_path)
    gd_classes = {cls_of(l.strip()) for l in open(sigs) if '::' in l} - {None}
    def is_gd(sig, other_side):
        c = cls_of(sig)
        if c is None or ENGINE_NS.match(sig) or 'std::' in c or '<' in c or '*' in c:
            return False
        return c in gd_classes or (c not in other_side and not ENGINE_NS.match(c))
    b_classes = {cls_of(v['name']) for v in B.values()}
    a_gd = {k: v for k, v in A.items() if is_gd(v['name'], set()) and cls_of(v['name']) in gd_classes}
    b_gd = {k: v for k, v in B.items() if is_gd(v['name'], {cls_of(x['name']) for x in A.values()})}

    per = defaultdict(lambda: {'only_a': [], 'only_b': [], 'changed': [], 'same': 0})
    for k, v in a_gd.items():
        c = cls_of(v['name'])
        if k not in b_gd:
            per[c]['only_a'].append(v['name'])
            continue
        w = b_gd[k]
        ca, cb = set(v['calls']), set(w['calls'])
        diff = []
        if ca != cb:
            diff.append('calls ' + ' '.join(['-' + x for x in sorted(ca - cb)] + ['+' + x for x in sorted(cb - ca)]))
        if v['strs'] != w['strs']:
            diff.append('strs ' + ' '.join([f"-'{x}'" for x in sorted(v['strs'] - w['strs'])] + [f"+'{x}'" for x in sorted(w['strs'] - v['strs'])]))
        fa, fb = v['floats'], w['floats']
        if fa != fb:
            diff.append('floats ' + ' '.join([f'-{x:g}' for x in sorted(fa - fb)] + [f'+{x:g}' for x in sorted(fb - fa)]))
        if diff:
            per[c]['changed'].append((v['name'], diff))
        else:
            per[c]['same'] += 1
    for k, w in b_gd.items():
        if k not in a_gd:
            per[cls_of(w['name'])]['only_b'].append(w['name'])

    a_cls = {cls_of(v['name']) for v in a_gd.values()}
    b_cls = {cls_of(v['name']) for v in b_gd.values()}
    tot = Counter()
    for c, d in per.items():
        tot['only_a'] += len(d['only_a']); tot['only_b'] += len(d['only_b'])
        tot['changed'] += len(d['changed']); tot['same'] += d['same']
    print(f'# {a_path}  vs  {b_path}')
    print(f"# functions: same {tot['same']}, changed {tot['changed']}, only in A {tot['only_a']}, only in B {tot['only_b']}")
    print(f'# classes only in A ({len(a_cls - b_cls)}): ' + ' '.join(sorted(a_cls - b_cls)))
    print(f'# classes only in B ({len(b_cls - a_cls)}): ' + ' '.join(sorted(b_cls - a_cls)))
    print()
    order = sorted(per, key=lambda c: -(len(per[c]['changed']) + len(per[c]['only_a']) + len(per[c]['only_b'])))
    for c in order:
        d = per[c]
        print(f"## {c}: same {d['same']}, changed {len(d['changed'])}, only A {len(d['only_a'])}, only B {len(d['only_b'])}"
              + ('  [class only in A]' if c not in b_cls else '') + ('  [class only in B]' if c not in a_cls else ''))
        for n in sorted(d['only_a']):
            print(f'  - {n}')
        for n in sorted(d['only_b']):
            print(f'  + {n}')
        for n, diff in sorted(d['changed']):
            print(f'  ~ {n}')
            for x in diff:
                print(f'      {x}')
        print()


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main()
