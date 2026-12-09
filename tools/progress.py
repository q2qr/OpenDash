"""Compare GD functions exported by libcocos2dcpp.so (1.71) against the decomp's Classes/.

Usage: python tools/progress.py apk/gd_sigs.txt
Writes missing.txt next to the signature list (every unimplemented function) and prints per-class coverage.
Matching is by Class::name only (overloads collapse), so it's approximate.
"""
import os, re, sys
from collections import defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # for paths.py under python -I
from paths import REPO, ENGINE

sigs_path = sys.argv[1]
fork_tree_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fork_tree.txt')  # the engine's file list
classes_dir = os.path.join(REPO, 'Classes')

# Classes that live in the cocos2d-x fork, not in this repo
fork = {os.path.splitext(os.path.basename(p))[0] for p in open(fork_tree_path) if p.strip().endswith('.h')}
# RobTop's global CCTableView/CCTableViewCell are GD code; the fork's same-named headers are cocos2d::extension ones
fork -= {'CCTableView', 'CCTableViewCell'}

src = {}
for root, _, files in os.walk(classes_dir):
    for f in files:
        if f.endswith(('.cpp', '.h', '.m', '.mm')):
            src[f] = open(os.path.join(root, f), errors='ignore').read()
# RobTop classes that live in the engine's robtop/ folder (e.g. CCContentManager) but aren't in fork_tree
robtop_dir = os.path.join(ENGINE, 'cocos2dx', 'robtop')
for root, _, files in os.walk(robtop_dir):
    for f in files:
        if f.endswith(('.cpp', '.h')) and f not in src:
            src[f] = open(os.path.join(root, f), errors='ignore').read()
allsrc = '\n'.join(src.values())
headers = '\n'.join(v for k, v in src.items() if k.endswith('.h'))

def class_body(cls):
    """The class's own header, or else its declaration inside another header (e.g. a delegate)."""
    if cls + '.h' in src:
        return src[cls + '.h']
    m = re.search(rf'(?:class|struct)\s+{cls}\b[^;{{]*\{{(.*?)\n\}};', headers, re.S)
    return m.group(1) if m else ''

def implemented(cls, name):
    if re.search(rf'\b{cls}::{re.escape(name)}\s*\(', allsrc):
        return True
    h = class_body(cls)
    if name == 'create' and re.search(rf'CREATE_FUNC\(\s*{cls}\s*\)', h):
        return True
    # CC_SYNTHESIZE*(type, member, Name) generates getName (and setName unless READONLY)
    for kind, prop in re.findall(r'CC_SYNTHESIZE(\w*)\([^;]*?,\s*\w+\s*,\s*(\w+)\s*\)', h):
        if name == 'get' + prop or (name == 'set' + prop and 'READONLY' not in kind):
            return True
    # inline definition in the class's own header
    return bool(re.search(rf'\b{re.escape(name)}\s*\([^;{{]*\)[^;{{]*\{{', h))

total = defaultdict(set); done = defaultdict(set); missing = []
for line in open(sigs_path):
    m = re.match(r'(\w+)::(~?\w+)\(', line.strip())
    if not m or m.group(1) in fork:
        continue
    cls, name = m.groups()
    total[cls].add(name)
    # ctor/dtor count as done once the class has a .cpp (they're often implicit)
    if implemented(cls, name) or (name in (cls, '~' + cls) and cls + '.cpp' in src):
        done[cls].add(name)
    else:
        missing.append(line.strip())

with open(os.path.join(os.path.dirname(sigs_path), 'missing.txt'), 'w') as f:
    f.write('\n'.join(missing) + '\n')

rows = sorted(total, key=lambda c: (-len(total[c]), c))
T = sum(len(v) for v in total.values()); D = sum(len(v) for v in done.values())
print(f'OVERALL {D}/{T} = {100*D/T:.1f}%  ({len(rows)} classes, {sum(1 for c in rows if not done[c])} untouched)\n')
for c in rows:
    t, d = len(total[c]), len(done[c])
    print(f'{c:32} {d:4}/{t:<4} {100*d/t:5.1f}%')
