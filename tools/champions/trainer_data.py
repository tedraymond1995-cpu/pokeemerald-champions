import json,re,glob,os,sys
R='/home/claude/pokeemerald-champions/'; os.chdir(R)
sys.path.insert(0,'/home/claude/work/docs2')
# move categories
mi=open('src/data/moves_info.h').read()
CAT={}
for m in re.finditer(r'\[(MOVE_\w+)\]\s*=\s*\{(.*?)\n    \},',mi,re.S):
    nm_=re.search(r'\.name\s*=\s*COMPOUND_STRING\("([^"]+)"\)',m.group(2)); c=re.search(r'\.category\s*=\s*DAMAGE_CATEGORY_(\w+)',m.group(2))
    if nm_ and c: CAT[nm_.group(1).lower()]=c.group(1); CAT[m.group(1)[5:].replace('_','').lower()]=c.group(1)
# base stats by constant
BS={}
for f in glob.glob('src/data/pokemon/species_info/gen_*_families.h'):
    t=open(f).read()
    heads=[(m.start(),m.group(1)) for m in re.finditer(r'^\s*\[(SPECIES_[A-Z0-9_]+)\]\s*=',t,re.M)]
    for i,(p,n) in enumerate(heads):
        b=t[p:heads[i+1][0] if i+1<len(heads) else len(t)]
        g=lambda k:int(re.search(rf'\.{k}\s*=\s*(\d+)',b).group(1)) if re.search(rf'\.{k}\s*=\s*(\d+)',b) else 0
        BS[n]=(g('baseAttack'),g('baseDefense'),g('baseSpAttack'),g('baseSpDefense'))
def const(name):
    s=name.upper().replace('♀','_F').replace('♂','_M').replace('É','E').replace("'",'').replace('.','').replace(': ','_').replace(' ','_').replace('-','_')
    s=re.sub(r'_+','_',s)
    return 'SPECIES_'+s
def stats(name):
    c=const(name)
    for k in (c,c+'_NORMAL',c+'_MALE',c+'_M'):
        if k in BS: return BS[k]
    pre=[k for k in BS if k.startswith(c+'_')]
    if pre: return BS[sorted(pre)[0]]
    base=c
    while '_' in base[8:]:
        base=base.rsplit('_',1)[0]
        if base in BS: return BS[base]
    return None
NATURE_PRESET={}
def nature(d):
    if d['nature'] and d['nature']!='(fits its moves)' and d['nature']!='Hardy': return d['nature']
    phys=spec=0
    for mv in d['moves']:
        c=CAT.get(mv.lower()) or CAT.get(re.sub(r'[^a-z]','',mv.lower()))
        if c=='PHYSICAL': phys+=1
        elif c=='SPECIAL': spec+=1
    st=stats(d['species'])
    if not st: return ''
    atk,de,spa,spd=st
    if phys and not spec: return 'Adamant'
    if spec and not phys: return 'Modest'
    dl=de<=spd
    if phys and spec: return ('Lonely' if dl else 'Naughty') if atk>=spa else ('Mild' if dl else 'Rash')
    return 'Bold' if dl else 'Calm'
party=open('src/data/trainers.party').read()
TEAMS={}
for m in re.finditer(r"^=== (TRAINER_\w+) ===\n(.*?)(?=^=== |\Z)",party,re.S|re.M):
    blocks=m.group(2).strip().split('\n\n')
    head=dict(l.split(': ',1) for l in blocks[0].split('\n') if ': ' in l)
    mons=[]
    for b in blocks[1:]:
        lines=[l for l in b.split('\n') if l.strip()]
        if not lines: continue
        sp,item=(lines[0].split(' @ ',1)+[''])[:2]
        sp=re.sub(r'\s*\((M|F)\)\s*$','',sp.strip())
        d=dict(species=sp.strip(),item=item.strip(),level='',ability='',nature='',moves=[])
        for l in lines[1:]:
            if l.startswith('Level: '): d['level']=l[7:]
            elif l.startswith('Ability: '): d['ability']=l[9:]
            elif l.startswith('Nature: '): d['nature']=l[8:]
            elif l.endswith(' Nature'): d['nature']=l[:-7]
            elif l.startswith('- '): d['moves'].append(l[2:])
        mons.append(d)
    TEAMS[m.group(1)]=(head,mons)
notes=json.load(open('docs/champions/guide_notes.json'))
live=json.load(open('/home/claude/work/docs2/live.json'))
rows=[];missing=[]
for n in notes:
    tid=n['ids'][0]
    if tid not in TEAMS: missing.append(tid); continue
    head,mons=TEAMS[tid]
    pic='TRAINER_PIC_'+re.sub(r'[^A-Z0-9]+','_',head.get('Pic','').upper()).strip('_')
    tags=''
    if n['battle']!='Single': tags+=f" [{n['battle']}]"
    if n['role'] in ('Boss','Mini-boss'): tags+=' [Boss]'
    if n['role']=='Optional': tags+=' [Optional]'
    if 'SPOOK' in n.get('notes','').upper(): tags+=' [Spook]'
    mm=[]
    for d in mons[:6]:
        mv=(d['moves']+['','','',''])[:4]
        mm.append(','.join([d['species'],d['level']+' ',d['item'],d['ability'],nature(d)]+mv))
    sp=n['split']; rows.append([sp, sp.split(' - ',1)[1], n['location'], n['trainer']+tags, pic]+mm+['']*(6-len(mm))+[n.get('notes',''), n['role']])
print('rows',len(rows),'missing',missing)
json.dump(rows,open('/home/claude/work/docs2/trainers.json','w'),ensure_ascii=False)
bad=[(r[3],x.split(',')[0]) for r in rows for x in r[5:11] if x and not x.split(',')[4]]
print('no nature',bad[:20],len(bad))
