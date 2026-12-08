import json,re,glob,os,collections
R='/home/claude/pokeemerald-champions/'; os.chdir(R)
secs={s['id']:s.get('name','') for s in json.load(open('src/data/region_map/region_map_sections.json'))['map_sections']}
def title(s):
    s=s.title().replace("'S","'s")
    for a,b in (('Pokemon','Pokémon'),('Mt ','Mt. '),('Ss ','S.S. ')): s=s.replace(a,b)
    return s
MAP={}
for f in glob.glob('data/maps/*/map.json'):
    d=json.load(open(f)); n=d['name']
    if n.endswith('_Frlg') or any(x in n for x in ('BattleFrontier','TrainerHill','BattlePyramid','BattleTower','BattleDome','BattlePalace','BattleArena','BattleFactory','BattlePike')): continue
    sec=title(secs.get(d.get('region_map_section'),'')) if d.get('region_map_section') in secs else ''
    sub=re.sub(r'(?<=[a-z])(?=[A-Z0-9])',' ',n.split('_',1)[1]).replace('_',' ') if '_' in n else ''
    MAP[n]=(sec+(' '+sub if sub and sub.lower() not in sec.lower() else '')).strip() or n
    d['_name']=n
ITEMNAME={}
for m in re.finditer(r'\[(ITEM_\w+)\]\s*=\s*\{\s*\n\s*\.name\s*=\s*(?:ITEM_NAME|_)\("([^"]+)"\)',open('src/data/items.h').read()):
    ITEMNAME[m.group(1)]=m.group(2)
def iname(c):
    if c in ITEMNAME: return ITEMNAME[c]
    return title(c[5:].replace('_',' '))
balls=[];gifts=[];marts=collections.defaultdict(list);megas=[];berries=collections.defaultdict(list)
BT={}
for l in open('data/scripts/new_game.inc'):
    m=re.match(r'\s*setberrytree (BERRY_TREE_\w+),\s*(BERRY_ID_\w+)',l)
    if m: BT[m.group(1)]=m.group(2)
for f in glob.glob('data/maps/*/map.json'):
    d=json.load(open(f)); n=d['name']
    if n not in MAP: continue
    for o in d.get('object_events') or []:
        if o.get('graphics_id')=='OBJ_EVENT_GFX_ITEM_BALL' and str(o.get('trainer_sight_or_berry_tree_id','')).startswith('ITEM_'):
            balls.append((MAP[n],o['x'],o['y'],o['trainer_sight_or_berry_tree_id'],n))
        if o.get('graphics_id')=='OBJ_EVENT_GFX_BERRY_TREE':
            t=o.get('trainer_sight_or_berry_tree_id')
            if t in BT: berries[BT[t]].append(MAP[n])
        s=o.get('script','')
        if s.startswith('MegaGuard_EventScript_'): megas.append((s.split('_')[-1],MAP[n],o['x'],o['y']))
    sc=f.replace('map.json','scripts.inc')
    if os.path.exists(sc):
        t=open(sc).read()
        for m in re.finditer(r'giveitem (ITEM_\w+)',t): gifts.append((MAP[n],m.group(1)))
        for lab in set(re.findall(r'pokemart\s+(\w+)',t)):
            m=re.search(rf'^{lab}:+\s*\n(.*?)(?:pokemartlistend|\.2byte ITEM_NONE|\n\w+::)',t,re.S|re.M)
            if not m: continue
            for it in re.findall(r'^\s*\.2byte (ITEM_\w+)',m.group(1),re.M):
                if it!='ITEM_NONE': marts[it].append(MAP[n])
for f in glob.glob('data/scripts/*.inc'):
    t=open(f).read()
    if 'frlg' in f.lower(): continue
    for m in re.finditer(r'giveitem (ITEM_\w+)',t): gifts.append(('('+os.path.basename(f)[:-4].replace('_',' ')+')',m.group(1)))
json.dump(dict(balls=balls,gifts=gifts,marts=marts,megas=megas,berries=berries,names={k:iname(k) for k in set([b[3] for b in balls]+[g[1] for g in gifts]+list(marts))}),open('/home/claude/work/docs2/items.json','w'),ensure_ascii=False,indent=0)
print(len(balls),'balls',len(gifts),'gifts',len(marts),'mart items',len(megas),'megas',len(berries),'berries')
c=collections.Counter(b[3] for b in balls); print(c['ITEM_RARE_CANDY'],c['ITEM_HEART_SCALE'])
