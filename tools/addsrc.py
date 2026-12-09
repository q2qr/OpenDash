"""Add every GD/Classes .cpp/.h (incl. RT_COCOS/) missing from the build files to them, and drop entries
for Classes files that no longer exist.

Usage: python tools/addsrc.py GD
"""
import os, re, sys

gd = sys.argv[1]
skip = set(sys.argv[2:])  # basenames to leave out (e.g. files that do not compile yet)
cls = os.path.join(gd, 'Classes')
files = sorted(os.path.relpath(os.path.join(r, f), cls).replace('\\', '/')
               for r, _, fs in os.walk(cls) for f in fs if f.endswith((".cpp", ".h")) and os.path.splitext(f)[0] not in skip)
cpps = [f for f in files if f.endswith('.cpp')]

def rw(path, fn):
    p = os.path.join(gd, path)
    s = open(p, encoding='utf-8-sig' if path.endswith(('vcxproj', 'filters')) else 'utf-8', newline='').read()
    out = fn(s)
    if out != s:
        open(p, 'w', encoding='utf-8-sig' if path.endswith(('vcxproj', 'filters')) else 'utf-8', newline='').write(out)

def msvc(s, filters):
    for f in files:
        tag = 'ClCompile' if f.endswith('.cpp') else 'ClInclude'
        inc = '..\\Classes\\' + f.replace('/', '\\')
        if f'Include="{inc}"' in s:
            continue
        item = (f'    <{tag} Include="{inc}">\r\n      <Filter>Classes</Filter>\r\n    </{tag}>\r\n'
                if filters else f'    <{tag} Include="{inc}" />\r\n')
        anchor = re.search(rf'    <{tag} Include="[^"]*"', s)  # first item of that kind: insert before it
        s = s[:anchor.start()] + item + s[anchor.start():]
    return s

def mk(prefix, indent):
    def f(s):
        for c in cpps:
            line = f'{prefix}{c}'
            if line in s:
                continue
            anchor = s.index(f'{prefix}AppDelegate.cpp')  # every list starts near AppDelegate.cpp
            ls = s.rindex('\n', 0, anchor) + 1
            s = s[:ls] + f'{indent}{line} \\\r\n' + s[ls:]
        return s
    return f

def prune(s):
    # drop items whose Classes file is gone: one line (vcxproj, makefiles) or a 3-line element (filters)
    out, skip = [], 0
    for line in s.split('\n'):
        if skip:
            skip -= 1
            continue
        m = re.search(r'Include="\.\.\\Classes\\([^"]+)"(\s*/)?>', line) or re.search(r'Classes/(\S+\.(?:cpp|h)) \\', line)
        if m and not os.path.exists(os.path.join(cls, m.group(1).replace('\\', '/'))):
            skip = 2 if m.re.groups == 2 and not m.group(2) else 0
            continue
        out.append(line)
    return '\n'.join(out)

for p in ('proj.win32/GeometryDash.vcxproj', 'proj.win32/GeometryDash.vcxproj.filters', 'proj.linux/Makefile', 'proj.android/jni/Android.mk'):
    rw(p, prune)
rw('proj.win32/GeometryDash.vcxproj', lambda s: msvc(s, False))
rw('proj.win32/GeometryDash.vcxproj.filters', lambda s: msvc(s, True))
rw('proj.linux/Makefile', mk('../Classes/', '        '))
rw('proj.android/jni/Android.mk', mk('../../Classes/', '                   '))
