"""List trainers that can actually be battled: trainerbattle lines inside script labels reachable
from a non-FRLG, non-Frontier map's objects, coord events, bg events or map scripts."""
import json,re,glob,os,sys
R='/home/claude/pokeemerald-champions/'
SKIP=('_Frlg','BattleFrontier','TrainerHill','BattlePyramid','TrainerTower')
src={}
for f in glob.glob(R+'data/maps/*/scripts.inc')+glob.glob(R+'data/scripts/*.inc'):
    if 'frlg' in f.lower(): continue
    txt=open(f).read()
    for m in re.finditer(r'^(\w+)::?\n((?:(?!^\w+::?\n).*\n)*)',txt,re.M):
        src[m.group(1)]=(m.group(2),f)
refs=lambda body: set(re.findall(r'\b([A-Z]\w*_EventScript_\w+|\w+_MapScripts\w*|\w+_EventScript\w*)\b',body))
roots=set(); where={}
for mp in glob.glob(R+'data/maps/*/map.json'):
    m=os.path.basename(os.path.dirname(mp))
    if any(s in m for s in SKIP): continue
    d=json.load(open(mp))
    for k in ('object_events','coord_events','bg_events'):
        for o in d.get(k) or []:
            s=o.get('script')
            if s and s!='0': roots.add(s); where.setdefault(s,m)
    roots.add(m+'_MapScripts'); where.setdefault(m+'_MapScripts',m)
# map scripts tables reference labels
seen=set(); stack=list(roots); live={}
while stack:
    l=stack.pop()
    if l in seen or l not in src: continue
    seen.add(l); body=src[l][0]
    loc=where.get(l)
    for t in re.findall(r'trainerbattle\w*\s+(?:\w+,\s*)?(TRAINER_\w+)',body)+re.findall(r'TRAINER_BATTLE_\w+,\s*(TRAINER_\w+)',body):
        live.setdefault(t,set()).add(loc or os.path.basename(os.path.dirname(src[l][1])))
    for r in refs(body):
        if r not in seen:
            where.setdefault(r,loc); stack.append(r)
    # labels named in map script tables: map_script ..., Label / map_script_2 ...
    for r in re.findall(r'map_script(?:_2)?\s+[^\n]*?(\w+)\s*$',body,re.M):
        if r not in seen: where.setdefault(r,loc); stack.append(r)
json.dump({k:sorted(v) for k,v in live.items()},open('/home/claude/work/docs2/live.json','w'),indent=0)
print(len(live))
