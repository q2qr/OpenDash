"""README status image for one version: badges, then one treemap per area of the game, one square per function.
Green = implemented, amber = implemented with a TODO in its body, grey = missing.

Usage: python -I tools/statusimg.py VERSION SIGS REF [OUT]
  python -I tools/statusimg.py 1.71 apk/gd_sigs.txt 1.7
  python -I tools/statusimg.py 1.8  apk18/gd_sigs.txt 1.8
  python -I tools/statusimg.py 1.93 apk193/gd_sigs.txt disk      (disk = the working tree, uncommitted work included)
REF is a git ref of this repo. OUT defaults to docs/status/VERSION.svg.
Counting matches tools/progress.py: one square per Class::name (overloads collapse), cocos2d-x fork classes left out.
"""
import io, math, os, re, subprocess, sys, tarfile
from collections import defaultdict
from xml.sax.saxutils import escape
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # for paths.py under python -I
from paths import REPO, ENGINE

GROUPS = {
    'Gameplay': '''PlayLayer PlayerObject GameObject CheckpointObject PlayerCheckpoint GJGroundLayer GJFlyGroundLayer
        SpeedObject ColorAction RingObject EndPortalObject UILayer GameEffectsManager GhostTrailEffect CCLightFlash
        CCLightStrip CCCircleWave CCCircleWaveDelegate AudioEffectsLayer ColoredSection ObjectToolbox ObjectDecoder
        GJObjectDecoder ObjectDecoderDelegate ObjectManager SimplePlayer CCSpritePlus GameSoundManager
        SpriteAnimationManager CCAnimatedSprite CCPartAnimSprite CCSpritePart CCAnimateFrameCache SpriteDescription
        AnimatedSpriteDelegate OBB2D GravityEffectSprite StartPosObject
        HardStreak SettingsColorObject FMODAudioEngine FMODSound MusicDelegateHandler GameplayDelegate''',
    'Editor': '''EditorUI EditButtonBar ButtonPage CreateMenuItem LevelEditorLayer DrawGridLayer EditorPauseLayer
        EditLevelLayer LevelSettingsLayer LevelSettingsDelegate ColorSelectPopup ColorSelectDelegate ColorPickerPopup
        ColorPickerDelegate SelectArtLayer SelectArtDelegate SetIDLayer NumberInputLayer NumberInputDelegate
        ShareLevelSettingsLayer UndoObject GJRotationControl GJRotationControlDelegate GameObjectCopy NodePoint
        CustomizeObjectLayer SetGroupIDLayer CreateGuidelinesLayer PointNode''',
    'Data & online': '''GameManager GManager GameLevelManager GJGameLevel GameStatsManager StatsObject GJSearchObject
        GJMapPack LevelSettingsObject GameStoreManager StoreToolbox PriceLabel BonusDropdown LocalLevelManager
        AchievementManager AchievementNotifier GJUserScore GJComment LevelTools GameToolbox PlatformToolbox AdToolbox
        MoreGamesManager GooglePlayManager PromoInterstitial JniToCpp FileOperation FileSaveManager SongObject
        GJHttpResult DS_Dictionary
        GJAccountManager MusicDownloadManager SongInfoObject KeybindingsManager EveryplayToolbox CCContentManager''',
}
GROUP_OF = {c: g for g, cs in GROUPS.items() for c in cs.split()}
def group(cls):
    if cls in GROUP_OF:
        return GROUP_OF[cls]
    if cls.endswith('Delegate') and cls not in ('TableViewDelegate', 'CCTableViewDelegate'):
        return 'Data & online'
    return 'Menus & UI'


def git(*args):
    return subprocess.run(['git', '-C', REPO, *args], capture_output=True).stdout


def load_sources(ref):
    """Classes/ at a git ref, plus the engine's robtop/ folder from disk (RobTop classes that live there)."""
    src = {}
    if ref == 'disk':   # the working tree, uncommitted work included
        for root, _, files in os.walk(os.path.join(REPO, 'Classes')):
            for f in files:
                if f.endswith(('.cpp', '.h', '.m', '.mm')):
                    src[f] = open(os.path.join(root, f), encoding='utf-8', errors='ignore').read()
    else:
      with tarfile.open(fileobj=io.BytesIO(git('archive', ref, 'Classes'))) as t:
          for m in t.getmembers():
              if m.isfile() and m.name.endswith(('.cpp', '.h', '.m', '.mm')):
                  src[os.path.basename(m.name)] = t.extractfile(m).read().decode('utf-8', 'ignore')
    for root, _, files in os.walk(os.path.join(ENGINE, 'cocos2dx', 'robtop')):
        for f in files:
            if f.endswith(('.cpp', '.h')) and f not in src:
                src[f] = open(os.path.join(root, f), encoding='utf-8', errors='ignore').read()
    return src


class Source:
    """Is Class::name implemented? Same rules as tools/progress.py."""
    def __init__(self, src):
        self.src = src
        self.all = '\n'.join(src.values())
        self.headers = '\n'.join(v for k, v in src.items() if k.endswith('.h'))

    def body(self, cls):
        if cls + '.h' in self.src:
            return self.src[cls + '.h']
        m = re.search(rf'(?:class|struct)\s+{cls}\b[^;{{]*\{{(.*?)\n\}};', self.headers, re.S)
        return m.group(1) if m else ''

    def has(self, cls, name):
        if re.search(rf'\b{cls}::{re.escape(name)}\s*\(', self.all):
            return True
        if name in (cls, '~' + cls) and cls + '.cpp' in self.src:
            return True
        h = self.body(cls)
        if name == 'create' and re.search(rf'CREATE_FUNC\(\s*{cls}\s*\)', h):
            return True
        for kind, prop in re.findall(r'CC_SYNTHESIZE(\w*)\([^;]*?,\s*\w+\s*,\s*(\w+)\s*\)', h):
            if name == 'get' + prop or (name == 'set' + prop and 'READONLY' not in kind):
                return True
        return bool(re.search(rf'\b{re.escape(name)}\s*\([^;{{]*\)[^;{{]*\{{', h))



version, sigs, ref = sys.argv[1:4]
out = sys.argv[4] if len(sys.argv) > 4 else os.path.join(REPO, 'docs', 'status', f'{version}.svg')

fork = {os.path.splitext(os.path.basename(p))[0] for p in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fork_tree.txt')) if p.strip().endswith('.h')}
fork -= {'CCTableView', 'CCTableViewCell'}
s = Source(load_sources(ref))

# function bodies, to find the ones still carrying a TODO
todo = set()
hdr = re.compile(r'^[^\s#/][^;{}()]*?\b(\w+)::(~?\w+)\s*\([^;{]*\)\s*(?:const)?\s*\{', re.M)
for text in s.src.values():
    for m in hdr.finditer(text):
        i, d = m.end(), 1
        while d and i < len(text):
            d += {'{': 1, '}': -1}.get(text[i], 0)
            i += 1
        if 'TODO' in text[m.end():i]:
            todo.add((m.group(1), m.group(2)))

ORDER = {'ok': 0, 'todo': 1, 'miss': 2}
names = defaultdict(set)
for line in open(sigs):
    m = re.match(r'(\w+)::(~?\w+)\(', line.strip())
    if m and m.group(1) not in fork:
        names[m.group(1)].add(m.group(2))
areas = defaultdict(dict)    # area -> class -> sorted statuses
for cls, ns in names.items():
    st = ['miss' if not s.has(cls, n) else 'todo' if (cls, n) in todo else 'ok' for n in ns]
    areas[group(cls)][cls] = sorted(st, key=ORDER.get)

# --- layout ---------------------------------------------------------------------------------------------
W, PAD, C = 800, 16, 9           # image width, margin, cell pitch (8px square + 1px gap)
GAP = 3                          # between class blocks
INNER = W - 2 * PAD
COL = {'ok': '#2ea043', 'todo': '#d29922', 'miss': '#6e7681'}

def pack(blocks):
    """Shelf packing, largest first. A shelf's height comes from its first block; later blocks keep that height and
    grow sideways, and blocks too small to fill it stack in sub-columns. Returns [(cls, x, y, cols, rows)], height."""
    placed, x, y, R, stack = [], 0, 0, None, None
    for cls, n in blocks:
        if R is not None and n < R:                       # small: stack under the previous small block if it fits
            if stack and stack[1] + math.ceil(n / stack[2]) * C <= R * C:
                rows = math.ceil(n / stack[2])
                placed.append((cls, stack[0], y + stack[1], stack[2], rows)); stack[1] += rows * C + GAP
                continue
            w = max(2, math.ceil(math.sqrt(n * 2)))
            if x + w * C - 1 <= INNER:
                rows = math.ceil(n / w)
                stack = [x, rows * C + GAP, w]
                placed.append((cls, x, y, w, rows)); x += w * C + GAP
                continue
        cols = math.ceil(n / R) if R else 0
        if R is None or x + cols * C - 1 > INNER:          # start a new shelf sized for this block
            if R is not None:
                y += R * C + GAP
            x, stack, R = 0, None, max(2, round(math.sqrt(n / 1.8)))
            cols = math.ceil(n / R)
        placed.append((cls, x, y, cols, R)); x += cols * C + GAP
    return placed, y + (R or 0) * C

def pct(statuses):
    return 100.0 * sum(st == 'ok' for st in statuses) / max(1, len(statuses))

def badge_color(p):
    return '#2ea043' if p >= 99.95 else '#a3c92a' if p >= 90 else '#d29922' if p >= 50 else '#f0883e' if p > 0 else '#6e7681'

svg, y = [], PAD
def text(x, yy, t, size=12, weight='normal', fill='#e6edf3', anchor='start'):
    svg.append(f'<text x="{x}" y="{yy}" font-size="{size}" font-weight="{weight}" fill="{fill}" text-anchor="{anchor}">{escape(t)}</text>')

text(PAD, y + 20, f'Geometry Dash {version}', 22, '600'); y += 34
svg.append(f'<line x1="{PAD}" y1="{y}" x2="{W - PAD}" y2="{y}" stroke="#30363d"/>'); y += 14

all_st = [st for a in areas.values() for v in a.values() for st in v]
badges = [('game functions', pct(all_st), f'{pct(all_st):.2f}%')]
ORDER_AREAS = [a for a in ('Gameplay', 'Editor', 'Data & online', 'Menus & UI') if a in areas]
for a in ORDER_AREAS:
    st = [x for v in areas[a].values() for x in v]
    badges.append((a.lower(), pct(st), f'{sum(x == "ok" for x in st):,}/{len(st):,}'))
n_todo = sum(st == 'todo' for st in all_st)
badges.append(('with TODOs', 100.0 if not n_todo else 60.0, f'{n_todo}'))
bx = PAD
for label, p, value in badges:
    lw, vw = 7 * len(label) + 16, 7.4 * len(value) + 14
    if bx + lw + vw > W - PAD:
        bx = PAD; y += 28
    svg.append(f'<rect x="{bx}" y="{y}" width="{lw}" height="22" fill="#3d444d"/>')
    svg.append(f'<rect x="{bx + lw}" y="{y}" width="{vw}" height="22" fill="{badge_color(p) if label != "with TODOs" else ("#2ea043" if not n_todo else "#d29922")}"/>')
    text(bx + lw / 2, y + 15, label, 12, anchor='middle')
    text(bx + lw + vw / 2, y + 15, value, 12, '600', '#ffffff', 'middle')
    bx += lw + vw + 8
y += 40

for a in ORDER_AREAS:
    classes = areas[a]
    st = [x for v in classes.values() for x in v]
    text(PAD, y, f'{a}: {pct(st):.2f}% ({sum(x == "ok" for x in st):,}/{len(st):,})', 13, '600'); y += 8
    blocks = sorted(((c, len(v)) for c, v in classes.items()), key=lambda kv: (-kv[1], kv[0]))
    placed, h = pack(blocks)
    for cls, bx, by, cols, rows in placed:
        ox, oy = PAD + bx, y + by
        for i, stt in enumerate(classes[cls]):
            svg.append(f'<rect x="{ox + (i % cols) * C}" y="{oy + (i // cols) * C}" width="{C - 1}" height="{C - 1}" fill="{COL[stt]}"/>')
        bw = cols * C - 1
        svg.append(f'<rect x="{ox - 0.5}" y="{oy - 0.5}" width="{bw + 1}" height="{rows * C}" fill="none" stroke="#0d1117" stroke-width="1"><title>{escape(cls)}: {pct(classes[cls]):.0f}% of {len(classes[cls])}</title></rect>')
        if rows >= 2 and bw >= 30:   # name cropped to the block, like a treemap label
            cid = f'c{len(svg)}'
            svg.append(f'<clipPath id="{cid}"><rect x="{ox}" y="{oy}" width="{bw}" height="{rows * C}"/></clipPath>')
            svg.append(f'<text x="{ox + 2}" y="{oy + 8}" font-size="9" fill="#ffffff" stroke="#0d1117" stroke-width="2" '
                       f'paint-order="stroke" clip-path="url(#{cid})">{escape(cls)}</text>')
    y += h + 26

legend = [('ok', 'done'), ('todo', 'partial (has a TODO)'), ('miss', 'missing')]
lx = PAD
svg.append(f'<text x="{lx}" y="{y}" font-size="12" fill="#8b949e">One square per function:</text>'); lx += 150
for k, label in legend:
    svg.append(f'<rect x="{lx}" y="{y - 9}" width="10" height="10" fill="{COL[k]}"/>')
    text(lx + 15, y, label, 12, fill='#8b949e'); lx += 15 + 6.5 * len(label) + 18
y += 14

H = y + PAD
os.makedirs(os.path.dirname(out), exist_ok=True)
with open(out, 'w', encoding='utf-8', newline='\n') as f:
    f.write(f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" '
            f'font-family="Segoe UI, Helvetica, Arial, sans-serif">\n<rect width="{W}" height="{H}" rx="6" fill="#0d1117"/>\n')
    f.write('\n'.join(svg))
    f.write('\n</svg>\n')
print(f'{out}: {sum(x == "ok" for x in all_st)}/{len(all_st)} done, {n_todo} with TODOs')
