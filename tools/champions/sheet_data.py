"""Build every tab's data for the Run & Bun style tracker sheet from the game files."""
import json,re,glob,os,sys,collections
R='/home/claude/pokeemerald-champions/'
os.chdir(R)
sys.path.insert(0,R+'tools/champions')
# ---------- species names (Showdown style) ----------
FORMS={'ALOLA':'Alola','GALAR':'Galar','HISUI':'Hisui','PALDEA':'Paldea'}
SPECIAL={'MR_MIME':'Mr. Mime','MIME_JR':'Mime Jr.','MR_RIME':'Mr. Rime','FARFETCHD':"Farfetch'd",'SIRFETCHD':"Sirfetch'd",'NIDORAN_F':'Nidoran-F','NIDORAN_M':'Nidoran-M',
 'HO_OH':'Ho-Oh','PORYGON_Z':'Porygon-Z','PORYGON2':'Porygon2','JANGMO_O':'Jangmo-o','HAKAMO_O':'Hakamo-o','KOMMO_O':'Kommo-o','FLABEBE':'Flabébé','TYPE_NULL':'Type: Null',
 'TAPU_KOKO':'Tapu Koko','TAPU_LELE':'Tapu Lele','TAPU_BULU':'Tapu Bulu','TAPU_FINI':'Tapu Fini','WO_CHIEN':'Wo-Chien','CHIEN_PAO':'Chien-Pao','TING_LU':'Ting-Lu','CHI_YU':'Chi-Yu',
 'GIRATINA_ALTERED':'Giratina','GIRATINA_ORIGIN':'Giratina-Origin','CASTFORM_NORMAL':'Castform','TORNADUS_INCARNATE':'Tornadus','THUNDURUS_INCARNATE':'Thundurus','LANDORUS_INCARNATE':'Landorus',
 'DEOXYS_NORMAL':'Deoxys','INDEEDEE_M':'Indeedee','INDEEDEE_F':'Indeedee-F','BASCULIN_RED_STRIPED':'Basculin','BASCULIN_BLUE_STRIPED':'Basculin-Blue-Striped','BASCULIN_WHITE_STRIPED':'Basculin-White-Striped',
 'TAUROS_PALDEA_COMBAT':'Tauros-Paldea-Combat','ROTOM_HEAT':'Rotom-Heat','ROTOM_WASH':'Rotom-Wash','UNOWN':'Unown','BURMY_PLANT':'Burmy','WORMADAM_PLANT':'Wormadam','SHELLOS_WEST':'Shellos','GASTRODON_WEST':'Gastrodon',
 'DEERLING_SPRING':'Deerling','SAWSBUCK_SPRING':'Sawsbuck','VIVILLON_MEADOW':'Vivillon','PUMPKABOO_AVERAGE':'Pumpkaboo','GOURGEIST_AVERAGE':'Gourgeist','SINISTEA_PHONY':'Sinistea','POLTEAGEIST_PHONY':'Polteageist',
 'TATSUGIRI_CURLY':'Tatsugiri','SQUAWKABILLY_GREEN':'Squawkabilly','ORICORIO_BAILE':'Oricorio','LYCANROC_MIDDAY':'Lycanroc','LYCANROC_MIDNIGHT':'Lycanroc-Midnight','LYCANROC_DUSK':'Lycanroc-Dusk',
 'MINIOR_METEOR':'Minior','MINIOR_CORE_RED':'Minior','MIMIKYU_DISGUISED':'Mimikyu','TOXTRICITY_AMPED':'Toxtricity','URSHIFU_SINGLE_STRIKE':'Urshifu','AEGISLASH_SHIELD':'Aegislash','WISHIWASHI_SOLO':'Wishiwashi',
 'EISCUE_ICE':'Eiscue','MORPEKO_FULL_BELLY':'Morpeko','MEOWSTIC_M':'Meowstic','MEOWSTIC_F':'Meowstic-F','FLOETTE_RED':'Floette','FLORGES_RED':'Florges','FLABEBE_RED':'Flabébé','FURFROU_NATURAL':'Furfrou',
 'DUDUNSPARCE_TWO_SEGMENT':'Dudunsparce','MAUSHOLD_FAMILY_OF_FOUR':'Maushold','PALAFIN_ZERO':'Palafin','GIMMIGHOUL_CHEST':'Gimmighoul','DARMANITAN_STANDARD':'Darmanitan','DARMANITAN_GALAR_STANDARD':'Darmanitan-Galar',
 'KYUREM':'Kyurem','ZYGARDE_50':'Zygarde','SHAYMIN_LAND':'Shaymin','KELDEO_ORDINARY':'Keldeo','MELOETTA_ARIA':'Meloetta','ENAMORUS_INCARNATE':'Enamorus','OINKOLOGNE_M':'Oinkologne','OINKOLOGNE_F':'Oinkologne-F',
 'BASCULEGION_M':'Basculegion','BASCULEGION_F':'Basculegion-F','PYROAR_M':'Pyroar','PYROAR_F':'Pyroar-F','UNFEZANT_M':'Unfezant','FRILLISH_M':'Frillish','JELLICENT_M':'Jellicent','HIPPOPOTAS_M':'Hippopotas','HIPPOWDON_M':'Hippowdon',
 'CRAMORANT':'Cramorant','ROCKRUFF_OWN_TEMPO':'Rockruff','ALCREMIE_STRAWBERRY_VANILLA_CREAM':'Alcremie','POLTCHAGEIST_COUNTERFEIT':'Poltchageist','SINISTCHA_UNREMARKABLE':'Sinistcha'}
MEGA=re.compile(r'_(MEGA|GMAX|PRIMAL|TOTEM)')
def nm(const):
    s=const.replace('SPECIES_','')
    if s in SPECIAL: return SPECIAL[s]
    parts=s.split('_')
    for i,p in enumerate(parts):
        if p in FORMS and i>0:
            base=nm('SPECIES_'+'_'.join(parts[:i])); rest=parts[i+1:]
            return base+'-'+FORMS[p]+(''.join('-'+x.title() for x in rest))
    if s.endswith('_MEGA_X') or s.endswith('_MEGA_Y'): return nm('SPECIES_'+s[:-7])+'-Mega-'+s[-1]
    if s.endswith('_MEGA'): return nm('SPECIES_'+s[:-5])+'-Mega'
    return '-'.join(p.title() for p in parts) if len(parts)>1 and parts[-1] in ('F','M') else ' '.join(p.title() for p in parts)
def sprite_id(name):
    base,_,form=name.partition('-')
    a=re.sub(r'[^a-z0-9]','',base.lower().replace('é','e'))
    if name.startswith('Nidoran'): return 'nidoran'+form.lower()
    if name in ('Jangmo-o','Hakamo-o','Kommo-o','Ho-Oh','Porygon-Z','Wo-Chien','Chien-Pao','Ting-Lu','Chi-Yu'): return re.sub(r'[^a-z0-9]','',name.lower())
    if not form: return a
    return a+'-'+re.sub(r'[^a-z0-9]','',form.lower())
# ---------- families ----------
import importlib.util
spec=importlib.util.spec_from_file_location('de',R+'tools/champions/dead_ends.py')
src=open(R+'tools/champions/dead_ends.py').read().split('def main():')[0]
g={'__file__':R+'tools/champions/dead_ends.py','__name__':'x'}
sys.argv=['x']; exec(compile(src,'de','exec'),g)
EVOS=g['EVOS']
par={}
def f(x):
    par.setdefault(x,x)
    while par[x]!=x: par[x]=par[par[x]]; x=par[x]
    return x
def u(a,b): par[f(a)]=f(b)
for s,es in EVOS.items():
    for e in es:
        if not MEGA.search(e['target']): u(s,e['target'])
allsp=set(EVOS)|{e['target'] for es in EVOS.values() for e in es}|set(re.findall(r'^\s*(SPECIES_[A-Z0-9_]+)\s*=',open(R+'include/constants/species.h').read(),re.M))
allsp={x for x in allsp if not x.startswith('SPECIES_EGG') and x not in ('SPECIES_NONE',)}
for s in list(allsp):
    for fm in FORMS:
        if '_'+fm in s:
            b=s.split('_'+fm)[0]
            if b in allsp or b in EVOS: u(s,b)
# ---------- splits ----------
SPLITS=['1 - Aqua Grunt','2 - Museum','3 - Brawly','4 - Roxanne','5 - Wattson','6 - Norman','7 - Fallarbor','8 - Flannery','9 - Winona','10 - Mt. Pyre','11 - Hideouts','12 - Tate & Liza','13 - Space Center & Seafloor','14 - Juan','15 - Southern Sea','16 - Victory Road & League','17 - Elite Four',"18 - Champions' Hall"]
# ---------- encounters ----------
W=json.load(open('src/data/wild_encounters.json'))
E=collections.defaultdict(list)
for e in W['wild_encounter_groups'][0]['encounters']: E[e['map']].append(e)
STD={'land_mons':[20,20,10,10,10,10,5,5,4,4,1,1],'fishing_mons':[20,20,10,10,10,10,5,5,4,4,1,1],'water_mons':[60,30,5,4,1],'rock_smash_mons':[60,30,5,4,1]}
def table(maps,field):
    for m in maps:
        for e in E.get(m,[]):
            if field in e:
                mons=e[field]['mons']; od=collections.OrderedDict()
                for x,sd in zip(mons,STD[field]):
                    n=nm(x['species']); od.setdefault(n,[0,x['min_level']]); od[n][0]+=x.get('chance',sd)
                return [(n,w,lv) for n,(w,lv) in od.items()]
    return []
A=lambda name,maps,other=None,split='':dict(name=name,maps=['MAP_'+m for m in maps],other=other or [],split=split)
T=lambda n,lv,note='':(n,lv,note)
HONEY=[('Burmy',12),('Cherubi',12),('Sunkern',12),('Ledyba',12),('Spinarak',12),('Skwovet',12),('Aipom',6),('Munchlax',6),('Pachirisu',6),('Heracross',2.5),('Pinsir',2.5),('Zangoose',2.5),('Scyther',2.5)]
honey=[T(n,'60% cap',f'Honey tree {w}%') for n,w in HONEY]
AREAS=[
 A('Starter',[],[T('Bulbasaur',5),T('Charmander',5),T('Squirtle',5)],SPLITS[0]),
 A('Littleroot Town',['LITTLEROOT_TOWN'],split=SPLITS[0]),
 A('Little Grotto',['LITTLEROOT_TOWN_GROTTO'],split=SPLITS[0]),
 A('Route 101',['ROUTE101'],split=SPLITS[0]),
 A('Oldale Town',[],[T('Totodile',5,'Gift (third type)'),T('Chikorita',5,'Gift (third type)'),T('Cyndaquil',5,'Gift (third type)')],SPLITS[0]),
 A('Ember Grotto',['OLDALE_TOWN_EMBER_GROTTO'],split=SPLITS[0]),
 A('Route 103',['ROUTE103'],split=SPLITS[0]),
 A('Route 102',['ROUTE102'],honey,SPLITS[0]),
 A('Petalburg City',['PETALBURG_CITY'],split=SPLITS[0]),
 A('Route 104',['ROUTE104'],split=SPLITS[0]),
 A('Petalburg Woods',['PETALBURG_WOODS'],honey,SPLITS[0]),
 A('Route 110',['ROUTE110'],honey,SPLITS[1]),
 A('Route 109',['ROUTE109'],split=SPLITS[1]),
 A('Slateport City',['SLATEPORT_CITY'],[T('Eevee',10,'Battle Tent gift, random stone')],SPLITS[1]),
 A('Dewford Town',['DEWFORD_TOWN'],split=SPLITS[2]),
 A('Route 106',['ROUTE106'],honey,SPLITS[2]),
 A('Route 107',['ROUTE107'],split=SPLITS[2]),
 A('Granite Cave',['GRANITE_CAVE_1F','GRANITE_CAVE_B1F','GRANITE_CAVE_B2F','GRANITE_CAVE_STEVENS_ROOM'],split=SPLITS[2]),
 A('Petal Grotto',['ROUTE104_PETAL_GROTTO'],split=SPLITS[3]),
 A('Rustboro City',[],[T('Gible','= given','Trade for any Pokémon')],SPLITS[3]),
 A('Route 116',['ROUTE116'],split=SPLITS[4]),
 A('Rusturf Tunnel',['RUSTURF_TUNNEL'],split=SPLITS[4]),
 A('Route 117',['ROUTE117'],split=SPLITS[4]),
 A('Route 118',['ROUTE118'],split=SPLITS[5]),
 A('Route 111',['ROUTE111'],split=SPLITS[6]),
 A('Fiery Path',['FIERY_PATH'],split=SPLITS[6]),
 A('Route 112',['ROUTE112'],split=SPLITS[6]),
 A('Route 113',['ROUTE113'],split=SPLITS[6]),
 A('Route 114',['ROUTE114'],split=SPLITS[6]),
 A('Meteor Falls',['METEOR_FALLS_1F_1R','METEOR_FALLS_1F_2R','METEOR_FALLS_B1F_1R','METEOR_FALLS_B1F_2R'],split=SPLITS[6]),
 A('Mirage Tower',['MIRAGE_TOWER_1F'],split=SPLITS[7]),
 A('Jagged Pass',['JAGGED_PASS'],split=SPLITS[7]),
 A('Lavaridge Town',[],[T('Lapras','= given','Trade for any Pokémon')],SPLITS[7]),
 A('Route 119',['ROUTE119'],split=SPLITS[8]),
 A('Weather Institute',[],[T('Castform',25,'Gift')],SPLITS[8]),
 A('Fortree City',[],[T('Spiritomb','= given','Trade for any Pokémon'),T('Kecleon',30,'Static (Devon Scope)')],SPLITS[8]),
 A('New Mauville',['NEW_MAUVILLE_INSIDE','NEW_MAUVILLE_ENTRANCE'],[T('Voltorb',25,'Static (item-ball fakes)')],SPLITS[8]),
 A('Route 105',['ROUTE105'],split=SPLITS[8]),A('Route 108',['ROUTE108'],split=SPLITS[8]),
 A('Abandoned Ship',['ABANDONED_SHIP_ROOMS_B1F'],split=SPLITS[8]),
 A('Route 115',['ROUTE115'],split=SPLITS[8]),A('Route 123',['ROUTE123'],split=SPLITS[8]),
 A('Altering Cave',['ALTERING_CAVE'],split=SPLITS[8]),
 A('Route 120',['ROUTE120'],[T('Kecleon',30,'Static (Devon Scope)')],SPLITS[9]),
 A('Route 121',['ROUTE121'],split=SPLITS[9]),A('Safari Zone',['SAFARI_ZONE_SOUTH','SAFARI_ZONE_SOUTHWEST','SAFARI_ZONE_NORTH'],split=SPLITS[9]),
 A('Lilycove City',['LILYCOVE_CITY'],split=SPLITS[9]),A('Route 122',['ROUTE122'],split=SPLITS[9]),
 A('Mt. Pyre',['MT_PYRE_1F'],split=SPLITS[9]),
 A('Magma Hideout',['MAGMA_HIDEOUT_1F'],split=SPLITS[10]),
 A('Aqua Hideout',[],[T('Electrode',30,'Static (item-ball fakes)')],SPLITS[10]),
 A('Route 124',['ROUTE124'],split=SPLITS[11]),A('Underwater (Route 124)',['UNDERWATER_ROUTE124'],split=SPLITS[11]),
 A('Mossdeep City',['MOSSDEEP_CITY'],[T('Beldum',39,"Gift in Steven's house")],SPLITS[11]),
 A('Route 125',['ROUTE125'],split=SPLITS[11]),A('Shoal Cave',['SHOAL_CAVE_LOW_TIDE_ENTRANCE_ROOM'],split=SPLITS[11]),
 A('Route 127',['ROUTE127'],split=SPLITS[12]),A('Route 128',['ROUTE128'],split=SPLITS[12]),
 A('Seafloor Cavern',['SEAFLOOR_CAVERN_ROOM6'],split=SPLITS[12]),
 A('Route 126',['ROUTE126'],split=SPLITS[13]),A('Underwater (Route 126)',['UNDERWATER_ROUTE126'],split=SPLITS[13]),
 A('Sootopolis City',['SOOTOPOLIS_CITY'],split=SPLITS[13]),A('Cave of Origin',['CAVE_OF_ORIGIN_ENTRANCE'],split=SPLITS[13]),
 A('Sky Pillar',['SKY_PILLAR_1F'],split=SPLITS[13]),
 A('Route 129',['ROUTE129'],split=SPLITS[14]),A('Route 130',['ROUTE130'],split=SPLITS[14]),A('Route 131',['ROUTE131'],split=SPLITS[14]),
 A('Pacifidlog Town',['PACIFIDLOG_TOWN'],[T('Foongus','= given','Trade for any Pokémon')],SPLITS[14]),
 A('Route 132',['ROUTE132'],split=SPLITS[14]),A('Route 133',['ROUTE133'],split=SPLITS[14]),A('Route 134',['ROUTE134'],split=SPLITS[14]),
 A('Victory Road',['VICTORY_ROAD_1F','VICTORY_ROAD_B1F','VICTORY_ROAD_B2F'],split=SPLITS[15]),
 A('Ever Grande City',['EVER_GRANDE_CITY'],split=SPLITS[15]),
 A("Meteor Falls (Steven's Cave)",['METEOR_FALLS_STEVENS_CAVE'],split=SPLITS[17]),
 A('Desert Underpass',['DESERT_UNDERPASS'],split=SPLITS[17]),A('Artisan Cave',['ARTISAN_CAVE_1F'],split=SPLITS[17]),
]
# B1F rocks, Granite B2F rocks: tables taken across all maps of the area for each field
def area_table(maps,field):
    for m in maps:
        t=table([m],field)
        if t: return t
    return []
enc=[]
for a in AREAS:
    sec={'Land':area_table(a['maps'],'land_mons'),'Fishing':area_table(a['maps'],'fishing_mons'),
         'Surf':area_table(a['maps'],'water_mons'),'Rocks':area_table(a['maps'],'rock_smash_mons'),'Other':a['other']}
    # Victory Road / Granite Cave rocks live on a lower floor
    if not sec['Rocks'] and a['name'] in ('Granite Cave','Victory Road'):
        sec['Rocks']=area_table(['MAP_GRANITE_CAVE_B2F','MAP_VICTORY_ROAD_B1F'],'rock_smash_mons')
    enc.append(dict(name=a['name'],split=a['split'],**sec))
# families of every species on the sheet
used=set()
for a in enc:
    for k in ('Land','Fishing','Surf','Rocks'):
        for n,w,lv in a[k]: used.add(n)
    for n,lv,note in a['Other']: used.add(n)
const={nm(s):s for s in allsp}
groups=collections.defaultdict(set)
for s in allsp:
    if MEGA.search(s): continue
    groups[f(s)].add(s)
fams=[];seen=set()
for n in sorted(used,key=lambda x:x):
    c=const.get(n)
    if not c: print('NO CONST',n); fams.append([n]); continue
    if MEGA.search(c): continue
    r=f(c)
    if r in seen: continue
    seen.add(r)
    members=sorted({nm(x) for x in groups[r]})
    # put the encountered name first
    members=[n]+[m for m in members if m!=n]
    fams.append(members[:20])
json.dump(dict(encounters=enc,families=fams),open('/home/claude/work/docs2/enc.json','w'),indent=0,ensure_ascii=False)
print(len(enc),'areas',len(fams),'families',max(len(x) for x in fams))
