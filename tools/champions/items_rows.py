import json,re,collections,os
R='/home/claude/pokeemerald-champions/'; os.chdir(R)
D=json.load(open('/home/claude/work/docs2/items.json'))
txt=open('src/data/items.h').read()
HE={};POCKET={}
for m in re.finditer(r'\[(ITEM_\w+)\]\s*=\s*\{(.*?)\n    \},',txt,re.S):
    h=re.search(r'\.holdEffect\s*=\s*(HOLD_EFFECT_\w+)',m.group(2)); p=re.search(r'\.pocket\s*=\s*(POCKET_\w+)',m.group(2))
    HE[m.group(1)]=h.group(1) if h else 'HOLD_EFFECT_NONE'; POCKET[m.group(1)]=p.group(1) if p else ''
names=D['names']
def nm(c): return names.get(c) or c[5:].replace('_',' ').title()
CONSUME={'HOLD_EFFECT_WHITE_HERB','HOLD_EFFECT_MENTAL_HERB','HOLD_EFFECT_POWER_HERB','HOLD_EFFECT_FOCUS_SASH','HOLD_EFFECT_AIR_BALLOON','HOLD_EFFECT_WEAKNESS_POLICY','HOLD_EFFECT_EJECT_BUTTON','HOLD_EFFECT_EJECT_PACK','HOLD_EFFECT_RED_CARD','HOLD_EFFECT_ROOM_SERVICE','HOLD_EFFECT_THROAT_SPRAY','HOLD_EFFECT_BLUNDER_POLICY','HOLD_EFFECT_ADRENALINE_ORB','HOLD_EFFECT_BOOSTER_ENERGY','HOLD_EFFECT_SEEDS','HOLD_EFFECT_ABSORB_BULB','HOLD_EFFECT_CELL_BATTERY','HOLD_EFFECT_LUMINOUS_MOSS','HOLD_EFFECT_SNOWBALL','HOLD_EFFECT_MIRROR_HERB','HOLD_EFFECT_GEMS','HOLD_EFFECT_RESTORE_HP','HOLD_EFFECT_CURE_STATUS'}
EVO_HE={'HOLD_EFFECT_NONE'}
EVO_ITEMS=set(re.findall(r'ITEM_\w+',' '.join(re.findall(r'ITEM_USE_[A-Z_]*EVOLUTION\w*|\.fieldUseFunc\s*=\s*ItemUseOutOfBattle_EvolutionStone',txt))))
evo=set()
for m in re.finditer(r'\[(ITEM_\w+)\]\s*=\s*\{(.*?)\n    \},',txt,re.S):
    if 'EvolutionStone' in m.group(2) or 'EVOLUTION' in m.group(2): evo.add(m.group(1))
src=collections.defaultdict(list)   # item -> descriptions
for loc,x,y,it,mp in D['balls']:
    if 'Trick House' in loc: continue
    src[it].append(f"{loc}, item ball ({x},{y})")
for loc,it in D['gifts']:
    if 'Trick House' in loc or 'debug' in loc or 'playtest' in loc: continue
    d=f"{loc}, given by an NPC" if not loc.startswith('(') else {'(players house)':"Player's house (Mom)",'(item exchange)':'Slateport market exchange clerk (after Norman)'}.get(loc,loc.strip('()').title())
    if d not in src[it]: src[it].append(d)
for it,locs in D['marts'].items():
    for l in sorted(set(locs)): src[it].append(f"Sold at {l}")
out=collections.defaultdict(list)
for it,ds in src.items():
    if it in ('ITEM_HEART_SCALE','ITEM_RARE_CANDY'):
        if 'Sold' in ' '.join(ds): pass
        for d in ds:
            if not d.startswith('Sold'): out['hs' if it=='ITEM_HEART_SCALE' else 'rc'].append(d)
        continue
    if it.startswith('ITEM_TM_'): out['tm'].append((it,'; '.join(ds))); continue
    if it in evo: out['evo'].append((nm(it),'; '.join(ds))); continue
    if POCKET.get(it)=='POCKET_BERRIES': continue
    he=HE.get(it,'HOLD_EFFECT_NONE')
    if he=='HOLD_EFFECT_NONE' or 'MEGA' in he or POCKET.get(it) in ('POCKET_KEY_ITEMS','POCKET_POKE_BALLS','POCKET_TM_HM'): continue
    out['cons' if he in CONSUME else 'pass'].append((nm(it),'; '.join(ds)))
# TMs in TM order
tmlist=re.findall(r'F\((\w+)\)',open('include/constants/tms_hms.h').read().split('FOREACH_HM')[0])
tmrows=[]
tmsrc=dict(out['tm'])
for i,mv in enumerate(tmlist):
    it='ITEM_TM_'+mv; d=tmsrc.get(it,'Not placed yet')
    tmrows.append((f"TM{i+1:02d} "+mv.replace('_',' ').title().replace('U Turn','U-turn'),d))
megas=[(s,f"{loc}: Expert guard at ({x},{y}) battles you for it") for s,loc,x,y in D['megas']]
megas=[(re.sub(r'([a-z])([A-Z])$',r'\1 \2',s).replace('ite X','ite X').replace('ite Y','ite Y'),d) for s,d in megas]
berries=[(b[9:].replace('_',' ').title()+' Berry',"Trees at "+', '.join(sorted(set(l)))) for b,l in sorted(D['berries'].items())]
tutors=[]
for m in re.finditer(r'^(\w+?)_EventScript_\w+Tutor::\n(?:.*\n){0,4}?\s*move_tutor (MOVE_\w+)',open('data/scripts/move_tutors.inc').read(),re.M):
    loc=re.sub(r'(?<=[a-z])(?=[A-Z0-9])',' ',m.group(1)).replace('_',' ').replace('Pokemon','Pokémon').replace('1 F','1F')
    tutors.append((m.group(2)[5:].replace('_',' ').title(),loc+' (one use)'))
tutors.append(('Any level-up move','Pokémon Center services (1 Heart Scale)'))
out['rc'].append('Wild Zigzagoon and Linoone (any form) always hold one; one counts per Nuzlocke dupe')
out['hs'].append('Wild Luvdisc always holds one (Littleroot pond and later)')
res=dict(hs=out['hs'],rc=out['rc'],tm=tmrows,pas=sorted(out['pass']),cons=sorted(out['cons']),mega=sorted(megas),evo=sorted(out['evo']),berry=berries,tutor=tutors)
for k,v in res.items(): print(k,len(v))
json.dump(res,open('/home/claude/work/docs2/item_rows.json','w'),ensure_ascii=False,indent=0)
print(res['rc']); print(res['pas'][:8]); print(res['tm'][:5]); print(res['mega'][:3]);print(res['tutor'])
