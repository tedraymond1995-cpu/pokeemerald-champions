"""Pokémon Emerald Champions: dead-end check.

Can every Pokémon the player can get finish its evolution line in the game as it is today?
The owner's rule is that no Pokémon may be a random dead end (stuck because of luck or a hidden rule).

Usage: python3 -I tools/champions/dead_ends.py [--all] [--names A,B,C] [--verbose] [--repo DIR]
  default:   species in the designed areas (tables with their own odds, Littleroot's pond, Petalburg City),
             the gifts and the honey trees
  --all:     every species in src/data/wild_encounters.json
  --names:   check these species (SPECIES_ names without the prefix, comma separated) instead
  --verbose: print every evolution, not only the ones that can't happen

For each evolution it says OK, or why it can't happen today:
  TRADE      needs a trade
  REGION     needs another region (the game is always Hoenn)
  ITEM-USE   the item can't be used from the bag (held evolution items, I_USE_EVO_HELD_ITEMS_FROM_BAG)
  NO-ITEM    the item is not placed anywhere in the game yet (maps, scripts, marts, wild held items)
  NO-MOVE    the Pokémon can't learn the move it needs
  BATTLE     only from a level gained in battle (not the Endless Candy)
  GENDER<x%  needs a gender that few of them have
  SPECIAL    an unusual method that should be looked at (spin, script, location, counters ...)
"""
import collections
import glob
import json
import os
import pathlib
import re
import sys

REPO = str(pathlib.Path(__file__).resolve().parents[2])
if '--repo' in sys.argv:
    REPO = sys.argv[sys.argv.index('--repo') + 1]


def parse_blocks(path):
    """Yield (SPECIES_X, block text) for every species entry in a families header."""
    text = open(path, encoding='utf-8').read()
    heads = [(m.start(), m.group(1)) for m in re.finditer(r'^\s*\[(SPECIES_[A-Z0-9_]+)\]\s*=', text, re.M)]
    for i, (pos, name) in enumerate(heads):
        end = heads[i + 1][0] if i + 1 < len(heads) else len(text)
        yield name, text[pos:end]


def split_top(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '{':
            depth += 1
            if depth == 1:
                cur = ''
                continue
        if ch == '}':
            depth -= 1
            if depth == 0:
                out.append(cur)
                continue
        if depth >= 1:
            cur += ch
    return out


def parse_evos(block):
    m = re.search(r'\.evolutions\s*=\s*EVOLUTION\(', block)
    if not m:
        return []
    i = m.end()
    depth = 1
    j = i
    while depth and j < len(block):
        if block[j] == '(':
            depth += 1
        elif block[j] == ')':
            depth -= 1
        j += 1
    body = block[i:j - 1]
    evos = []
    for ent in split_top(body):
        cm = re.search(r'CONDITIONS\((.*)\)\s*$', ent, re.S)
        conds = []
        if cm:
            conds = [[x.strip() for x in c.split(',')] for c in split_top(cm.group(1))]
            ent = ent[:cm.start()]
        parts = [x.strip() for x in ent.split(',') if x.strip()]
        if len(parts) >= 3:
            evos.append({'method': parts[0], 'param': parts[1], 'target': parts[2], 'conds': conds})
    return evos


EVOS = collections.defaultdict(list)
GENDER = {}
HELD = {}
LEARNSET_NAMES = {}  # species -> (level-up learnset, teachable learnset)
for path in sorted(glob.glob(REPO + '/src/data/pokemon/species_info/gen_*_families.h')):
    for name, block in parse_blocks(path):
        for e in parse_evos(block):
            EVOS[name].append(e)
        g = re.search(r'\.genderRatio\s*=\s*([A-Z_]+(?:\([0-9.]+\))?)', block)
        if g:
            GENDER[name] = g.group(1)
        HELD[name] = re.findall(r'\.item(?:Common|Rare)\s*=\s*(ITEM_[A-Z0-9_]+)', block)
        lv = re.search(r'\.levelUpLearnset\s*=\s*(\w+)', block)
        tm = re.search(r'\.teachableLearnset\s*=\s*(\w+)', block)
        LEARNSET_NAMES[name] = (lv.group(1) if lv else None, tm.group(1) if tm else None)


def read_learnsets():
    """Moves of every level-up and teachable learnset, by the array's name."""
    out = {}
    cfg = open(REPO + '/include/config/pokemon.h', encoding='utf-8').read()
    m = re.search(r'#define\s+P_LVL_UP_LEARNSETS\s+GEN_(\w+)', cfg)
    files = sorted(glob.glob(REPO + '/src/data/pokemon/level_up_learnsets/gen_*.h'))
    wanted = [f for f in files if m and f.endswith(f'gen_{m.group(1)}.h')]
    level_file = wanted[0] if wanted else files[-1]  # GEN_LATEST: the newest file
    for path in (level_file, REPO + '/src/data/pokemon/teachable_learnsets.h'):
        if not os.path.exists(path):  # the teachable list is made by the build
            print(f'note: {os.path.basename(path)} is missing (build the game first); only level-up moves are checked', file=sys.stderr)
            continue
        text = open(path, encoding='utf-8').read()
        for a in re.finditer(r'static const (?:struct LevelUpMove|u16) (\w+)\[\]\s*=\s*\{(.*?)\};', text, re.S):
            out[a.group(1)] = set(re.findall(r'MOVE_[A-Z0-9_]+', a.group(2)))
    return out


LEARNSETS = read_learnsets()


def female_share(name):
    g = GENDER.get(name)
    if g is None:
        return None
    if g == 'MON_FEMALE':
        return 100.0
    if g == 'MON_MALE':
        return 0.0
    if g == 'MON_GENDERLESS':
        return None
    m = re.match(r'PERCENT_FEMALE\(([0-9.]+)\)', g)
    return float(m.group(1)) if m else None


# --- items ---
items_h = open(REPO + '/src/data/items.h', encoding='utf-8').read()
cfg = open(REPO + '/include/config/item.h', encoding='utf-8').read()
HELD_FROM_BAG = bool(re.search(r'#define\s+I_USE_EVO_HELD_ITEMS_FROM_BAG\s+TRUE', cfg))
ITEM_FUNC = {}
heads = [(m.start(), m.group(1)) for m in re.finditer(r'^\s*\[(ITEM_[A-Z0-9_]+)\]\s*=', items_h, re.M)]
for i, (pos, name) in enumerate(heads):
    end = heads[i + 1][0] if i + 1 < len(heads) else len(items_h)
    f = re.search(r'\.fieldUseFunc\s*=\s*(\w+)', items_h[pos:end])
    ITEM_FUNC[name] = f.group(1) if f else None


def item_usable(item):
    f = ITEM_FUNC.get(item)
    if f == 'ItemUseOutOfBattle_EvolutionStone':
        return True
    if f == 'EVO_HELD_ITEM_FIELD_FUNC':
        return HELD_FROM_BAG
    return False


def hoenn_map_dirs():
    for d in sorted(glob.glob(REPO + '/data/maps/*/')):
        n = os.path.basename(d.rstrip('/'))
        if n.endswith('_Frlg') or n.startswith('BattleFrontier') or n.startswith('TrainerHill') or 'BattleTent' in n:
            continue
        yield d


WILD = json.load(open(REPO + '/src/data/wild_encounters.json'))
ENC = [e for g in WILD['wild_encounter_groups'] if g.get('for_maps') for e in g['encounters']]


def table_species(e):
    out = set()
    for k, v in e.items():
        if isinstance(v, dict) and 'mons' in v:
            out |= {m['species'] for m in v['mons']}
    return out


PLACED = collections.defaultdict(set)  # item -> where
for d in hoenn_map_dirs():
    n = os.path.basename(d.rstrip('/'))
    for f in ('map.json', 'scripts.inc'):
        p = d + f
        if os.path.exists(p):
            for it in set(re.findall(r'\bITEM_[A-Z0-9_]+', open(p, encoding='utf-8', errors='replace').read())):
                PLACED[it].add(n)
for p in glob.glob(REPO + '/data/scripts/*.inc'):
    if 'frlg' in p.lower():
        continue
    for it in set(re.findall(r'\bITEM_[A-Z0-9_]+', open(p, encoding='utf-8', errors='replace').read())):
        PLACED[it].add(os.path.basename(p))
for e in ENC:
    if 'Frlg' in e.get('base_label', '') or 'FRLG' in e.get('map', ''):
        continue
    for sp in table_species(e):
        for it in HELD.get(sp, []):
            if it != 'ITEM_NONE':
                PLACED[it].add('wild ' + sp[8:].title())


def learns(species, move):
    level, teach = LEARNSET_NAMES.get(species, (None, None))
    if move in LEARNSETS.get(level, ()):
        return 'level'
    if move in LEARNSETS.get(teach, ()):
        return 'TM/tutor'
    return None


def judge(src, e):
    """Return (status, text). status: OK, BLOCKED, or NOTE."""
    m, param, conds = e['method'], e['param'], e['conds']
    problems, notes = [], []
    how = ''
    if m == 'EVO_NONE':
        return None
    if m == 'EVO_TRADE':
        problems.append('TRADE')
        how = 'trade'
    elif m == 'EVO_ITEM':
        how = param[5:].replace('_', ' ').title()
        if not item_usable(param):
            problems.append('ITEM-USE')
        if param not in PLACED:
            problems.append('NO-ITEM')
    elif m == 'EVO_LEVEL':
        how = f'level {param}' if param != '0' else 'level-up'
    elif m == 'EVO_LEVEL_BATTLE_ONLY':
        how = f'level {param} in battle'
        problems.append('BATTLE')
    else:
        how = m[4:].lower()
        problems.append('SPECIAL')
    for c in conds:
        k = c[0]
        arg = c[1] if len(c) > 1 else ''
        if k == 'IF_REGION':
            how += f' in {arg[7:].title()}'
            if arg != 'REGION_HOENN':
                problems.append('REGION')
        elif k == 'IF_NOT_REGION':
            pass
        elif k == 'IF_GENDER':
            share = female_share(src)
            want_f = arg == 'MON_FEMALE'
            how += ' (female)' if want_f else ' (male)'
            if share is not None:
                pct = share if want_f else 100 - share
                if pct < 25:
                    problems.append(f'GENDER<{pct:g}%')
        elif k in ('IF_TIME', 'IF_NOT_TIME'):
            how += (' at ' if k == 'IF_TIME' else ' not at ') + arg[5:].lower()
        elif k == 'IF_HOLD_ITEM':
            how += f' holding {arg[5:].replace("_", " ").title()}'
            if arg not in PLACED:
                problems.append('NO-ITEM')
        elif k == 'IF_KNOWS_MOVE':
            how += f' knowing {arg[5:].replace("_", " ").title()}'
            got = learns(src, arg)
            if got is None:
                problems.append('NO-MOVE')
            elif got != 'level':
                notes.append('move by ' + got)
        elif k == 'IF_MIN_FRIENDSHIP':
            how += ' with high friendship'
        elif k in ('IF_PID_MODULO_100_GT', 'IF_PID_MODULO_100_EQ', 'IF_PID_MODULO_100_LT', 'IF_PID_UPPER_MODULO_10_GT',
                   'IF_PID_UPPER_MODULO_10_EQ', 'IF_PID_UPPER_MODULO_10_LT', 'IF_ATK_LT_DEF', 'IF_ATK_GT_DEF', 'IF_ATK_EQ_DEF',
                   'IF_AMPED_NATURE', 'IF_LOW_KEY_NATURE'):
            pass
        else:
            how += f' [{k[3:].lower()} {arg}]'
            problems.append('SPECIAL')
    if problems:
        return ('BLOCKED', how, sorted(set(problems)), notes)
    return ('OK', how, [], notes)


def walk(root):
    """Lines of text for a species and everything it evolves into; returns (lines, worst)."""
    lines, seen = [], set()
    dead, partial = [], []

    def rec(sp, depth):
        if sp in seen:
            return
        seen.add(sp)
        js = [(e, judge(sp, e)) for e in EVOS.get(sp, [])]
        js = [(e, j) for e, j in js if j]
        by_target = collections.defaultdict(list)
        for e, j in js:
            by_target[e['target']].append(j)
        if not by_target:
            return
        any_ok = False
        for tgt, lst in by_target.items():
            ok = [j for j in lst if j[0] == 'OK']
            if ok:
                any_ok = True
                lines.append('  ' * depth + f'{sp[8:]} -> {tgt[8:]}: OK ({ok[0][1]})')
            else:
                why = '; '.join(f'{j[1]}: {"+".join(j[2])}' for j in lst)
                lines.append('  ' * depth + f'{sp[8:]} -> {tgt[8:]}: BLOCKED ({why})')
                partial.append((sp, tgt, why))
        if not any_ok:
            dead.append(sp)
        for tgt in by_target:
            rec(tgt, depth + 1)

    rec(root, 0)
    return lines, dead, partial


def main():
    args = sys.argv[1:]
    if '--names' in args:
        pool = {'given': ['SPECIES_' + n.strip().upper() for n in args[args.index('--names') + 1].split(',')]}
    else:
        pool = collections.OrderedDict()
        designed = ('MAP_LITTLEROOT_TOWN', 'MAP_PETALBURG_CITY')
        for e in ENC:
            own = any(isinstance(v, dict) and 'mons' in v and all('chance' in m for m in v['mons']) for v in e.values())
            if '--all' in args or own or e['map'] in designed:
                if 'Frlg' in e.get('base_label', ''):
                    continue
                pool[e['map'][4:]] = sorted(table_species(e))
        pool['GIFTS'] = ['SPECIES_BULBASAUR', 'SPECIES_CHARMANDER', 'SPECIES_SQUIRTLE', 'SPECIES_CHIKORITA', 'SPECIES_CYNDAQUIL',
                         'SPECIES_TOTODILE', 'SPECIES_EEVEE']
        honey = open(REPO + '/src/honey_trees.c', encoding='utf-8').read()
        pool['HONEY_TREES'] = sorted(set(re.findall(r'SPECIES_[A-Z0-9_]+', honey)))
    done = {}
    dead_all, partial_all = collections.OrderedDict(), collections.OrderedDict()
    for area, sps in pool.items():
        for sp in sps:
            if sp not in done:
                done[sp] = walk(sp)
            lines, dead, partial = done[sp]
            for d in dead:
                dead_all.setdefault(d, set()).add(area)
            for s, t, why in partial:
                partial_all.setdefault((s, t, why), set()).add(area)
    verbose = '--verbose' in args
    if verbose:
        for sp, (lines, dead, partial) in done.items():
            print('\n'.join(lines) if lines else f'{sp[8:]}: no evolution')
    print(f'{len(done)} species checked.\n')
    print('DEAD ENDS (no evolution of this Pokémon can happen today):')
    for d, areas in dead_all.items():
        whys = [f'-> {t[8:]}: {w}' for (s, t, w) in partial_all if s == d]
        print(f'  {d[8:]:22s} {" | ".join(whys)}   [{", ".join(sorted(areas))}]')
    print('\nBLOCKED BRANCHES (another evolution of the same Pokémon works):')
    for (s, t, why), areas in partial_all.items():
        if s not in dead_all:
            print(f'  {s[8:]:22s} -> {t[8:]}: {why}   [{", ".join(sorted(areas))}]')


if __name__ == '__main__':
    main()
