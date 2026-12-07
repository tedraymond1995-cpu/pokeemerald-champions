#!/usr/bin/env python3
"""Pokémon Emerald Champions: write the player guide ("open book") from the game's own data.

Reads src/data/trainers.party (teams), docs/champions/guide_notes.json (split, place and the
idea/TRAP note of every designed trainer), src/data/wild_encounters.json (wild tables),
src/caps.c (level caps) and data/maps/*/map.json (item balls), and writes docs/champions/guide.md.

Run from the repo root:  python3 -I tools/champions/make_guide.py
"""
import glob, json, math, os, re
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
P = lambda *a: os.path.join(ROOT, *a)

FIX = {'Jangmo O': 'Jangmo-o', 'Hakamo O': 'Hakamo-o', 'Kommo O': 'Kommo-o', 'Mime Jr': 'Mime Jr.', 'Ho Oh': 'Ho-Oh', 'Porygon Z': 'Porygon-Z', 'Farfetchd': "Farfetch'd", 'Sirfetchd': "Sirfetch'd", 'Nidoran F': 'Nidoran F', 'U Turn': 'U-turn', 'Will O Wisp': 'Will-O-Wisp'}
def nice(const, prefix):
    s = const[len(prefix):] if const.startswith(prefix) else const
    s = s.replace('_', ' ').title()
    for a, b in FIX.items():
        s = s.replace(a, b)
    return s

# ---- teams
party = open(P('src/data/trainers.party'), encoding='utf-8').read()
TEAMS = {}
for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)", party, re.S | re.M):
    blocks = m.group(2).strip().split('\n\n')
    head = dict(l.split(': ', 1) for l in blocks[0].split('\n') if ': ' in l)
    mons = []
    for b in blocks[1:]:
        lines = [l for l in b.split('\n') if l.strip()]
        if not lines:
            continue
        first = lines[0]
        sp, item = (first.split(' @ ', 1) + [''])[:2]
        d = dict(species=sp.strip(), item=item.strip(), level='', ability='', nature='(fits its moves)', moves=[])
        for l in lines[1:]:
            if l.startswith('Level: '): d['level'] = l[7:]
            elif l.startswith('Ability: '): d['ability'] = l[9:]
            elif l.startswith('Nature: '): d['nature'] = l[8:]
            elif l.endswith(' Nature'): d['nature'] = l[:-7]
            elif l.startswith('- '): d['moves'].append(l[2:])
        mons.append(d)
    TEAMS[m.group(1)] = (head, mons)

# ---- caps
caps = []
for l in open(P('src/caps.c'), encoding='utf-8'):
    m = re.match(r"\s*\{(.*?),\s*(\d+)\},\s*//\s*(.*)", l)
    if m and 'MAX_TOTAL_EVS' not in l:
        caps.append((int(m.group(2)), m.group(3).replace('(Pokémon Emerald Champions)', '').strip()))

# ---- maps: id -> name, item balls
MAPNAME, ITEMS = {}, defaultdict(list)
for f in glob.glob(P('data/maps/*/map.json')):
    d = json.load(open(f, encoding='utf-8'))
    name = d['name']
    if name.endswith('_Frlg'):
        continue
    MAPNAME[d['id']] = name
    for o in d.get('object_events', []):
        if o.get('graphics_id') == 'OBJ_EVENT_GFX_ITEM_BALL' and o.get('trainer_sight_or_berry_tree_id', '').startswith('ITEM_'):
            ITEMS[name].append((o['x'], o['y'], nice(o['trainer_sight_or_berry_tree_id'], 'ITEM_')))

def mapnice(name):
    s = re.sub(r'(?<=[a-z])(?=[A-Z0-9])', ' ', name.replace('_', ' '))
    return re.sub(r'\s+', ' ', s)

# ---- splits (by cap) for wild tables: a table belongs to the first split whose 60% level reaches it
SPLITS = [('1 - Aqua Grunt', 12), ('2 - Museum', 16), ('3 - Brawly', 20), ('4 - Roxanne', 24), ('5 - Wattson', 30),
          ('6 - Norman', 38), ('7 - Fallarbor', 42), ('8 - Flannery', 46), ('9 - Winona', 55), ('10 - Mt. Pyre', 58),
          ('11 - Hideouts', 62), ('12 - Tate & Liza', 65), ('13 - Space Center & Seafloor', 72), ('14 - Juan', 75),
          ('15 - Southern Sea', 85), ('16 - Victory Road & League', 90), ('17 - Elite Four', 98), ("18 - Champions' Hall", 100)]
def split_for_level(lv):
    for name, cap in SPLITS:
        if math.floor(cap * 0.6) >= lv:
            return name
    return SPLITS[-1][0]

METHOD = {'land_mons': 'Grass / cave', 'water_mons': 'Surf', 'fishing_mons': 'Fishing (Super Rod)', 'rock_smash_mons': 'Rock Smash'}
SLOTS = {'land_mons': [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1], 'fishing_mons': [20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1],
         'water_mons': [60, 30, 5, 4, 1], 'rock_smash_mons': [60, 30, 5, 4, 1]}
W = json.load(open(P('src/data/wild_encounters.json'), encoding='utf-8'))
WILD, OLD = defaultdict(list), []
seen = set()
for e in W['wild_encounter_groups'][0]['encounters']:
    mid = e.get('map')
    if mid not in MAPNAME:
        continue
    for k in METHOD:
        if k not in e:
            continue
        mons = e[k]['mons']
        key = (mid, k)
        if key in seen:
            continue
        seen.add(key)
        if not any('chance' in x for x in mons):
            OLD.append((MAPNAME[mid], METHOD[k]))
            continue
        odds = defaultdict(int)
        for x, std in zip(mons, SLOTS[k]):
            odds[nice(x['species'], 'SPECIES_')] += x.get('chance', std)
        lv = mons[0]['min_level']
        WILD[split_for_level(lv)].append((MAPNAME[mid], METHOD[k], lv, sorted(odds.items(), key=lambda t: -t[1])))

notes = json.load(open(P('docs/champions/guide_notes.json'), encoding='utf-8'))
BY = defaultdict(list)
for n in notes:
    BY[n['split']].append(n)

out = ["# Pokémon Emerald Champions: player guide", "",
       "An open book: every designed trainer with its full team, every redesigned wild table with its odds, the level caps and every item ball.",
       "Generated from the game's data by `tools/champions/make_guide.py`; don't edit by hand.", "",
       "Rules that apply everywhere: trainer Pokémon have perfect IVs and no EVs, and a nature that fits their moves unless one is given here. "
       "The AI sees your whole team and plays to win (see `ai.md`). Hard level caps; the bag can't be used in trainer battles; battle style is Set.", "",
       "## Level caps", "", "| Cap | Reached at |", "|---|---|"]
for c, what in caps:
    out.append(f"| {c} | {what} |")
out.append("")

def team_lines(tid):
    if tid not in TEAMS:
        return ["  - (team not found)"]
    head, mons = TEAMS[tid]
    ls = []
    for d in mons:
        item = f" @ {d['item']}" if d['item'] else ''
        ls.append(f"  - **{d['species']}**{item}, Lv {d['level']}, {d['ability']}, {d['nature']}: {', '.join(d['moves'])}")
    return ls

for name, cap in SPLITS:
    out += [f"## Split {name} (cap {cap})", ""]
    if WILD.get(name):
        out += ["### Wild Pokémon", ""]
        for mp, meth, lv, odds in sorted(WILD[name]):
            out.append(f"- **{mapnice(mp)}**, {meth}, level {lv}: " + ', '.join(f"{s} {c}%" for s, c in odds))
        out.append("")
    if BY.get(name):
        out += ["### Trainers", ""]
        for n in BY[name]:
            tag = '' if n['role'] == 'Mandatory' else f" ({n['role']})"
            bat = '' if n['battle'] == 'Single' else f", {n['battle']} battle"
            out.append(f"**{n['trainer']}**, {n['location']}{tag}{bat}")
            out.append("")
            if n['notes']:
                out.append(f"> {n['notes']}")
                out.append("")
            out += team_lines(n['ids'][0])
            out.append("")
out += ["## Item balls", "", "Every item ball in Hoenn, by map (x, y). There are no hidden items.", ""]
for mp in sorted(ITEMS):
    out.append(f"- **{mapnice(mp)}**: " + '; '.join(f"{it} ({x},{y})" for x, y, it in sorted(ITEMS[mp])))
out += ["", "## Not redesigned yet", "", "These tables still use Emerald's own Pokémon and levels (side areas and the post-game):", ""]
out.append(', '.join(sorted({f"{mapnice(m)} ({meth})" for m, meth in OLD})))
out.append("")
open(P('docs/champions/guide.md'), 'w', encoding='utf-8').write('\n'.join(out))
print('wrote docs/champions/guide.md:', len(out), 'lines,', sum(len(v) for v in WILD.values()), 'wild tables,', len(notes), 'trainers')
