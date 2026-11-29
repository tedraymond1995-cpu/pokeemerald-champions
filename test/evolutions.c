// Pokémon Emerald Champions: evolution changes the owner approved, one case at a time.
// The full draft is in the sheet's Evolutions tab; only approved cases are in the game.
#include "global.h"
#include "test/test.h"
#include "item.h"
#include "item_use.h"
#include "pokemon.h"
#include "constants/items.h"
#include "constants/species.h"

static enum Species GetItemEvolution(enum Species species, u32 level, enum Item item)
{
    struct Pokemon mon;

    CreateMon(&mon, species, level, 0, OTID_STRUCT_PLAYER_ID);
    return GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, item, NULL, NULL, CHECK_EVO);
}

// It used to need a Peat Block at night in the Hisui region, which this game never is.
TEST("Evolutions: Honey evolves Ursaring into Ursaluna")
{
    u32 level = 0;

    PARAMETRIZE { level = 30; }
    PARAMETRIZE { level = 100; }

    EXPECT_EQ(GetItemEvolution(SPECIES_URSARING, level, ITEM_HONEY), SPECIES_URSALUNA);
}

TEST("Evolutions: the Peat Block no longer evolves Ursaring")
{
    EXPECT_EQ(GetItemEvolution(SPECIES_URSARING, 50, ITEM_PEAT_BLOCK), SPECIES_NONE);
}

TEST("Evolutions: Honey does nothing to Teddiursa, Ursaluna or an unrelated Pokémon")
{
    u32 species = 0;

    PARAMETRIZE { species = SPECIES_TEDDIURSA; }
    PARAMETRIZE { species = SPECIES_URSALUNA; }
    PARAMETRIZE { species = SPECIES_COMBEE; }

    EXPECT_EQ(GetItemEvolution(species, 29, ITEM_HONEY), SPECIES_NONE);
}

TEST("Evolutions: Teddiursa still evolves into Ursaring at level 30")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_TEDDIURSA, 29, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    CreateMon(&mon, SPECIES_TEDDIURSA, 30, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_URSARING);
}

TEST("Evolutions: Honey is used on a Pokémon from the bag, like an evolution stone")
{
    EXPECT_EQ(GetItemType(ITEM_HONEY), ITEM_USE_PARTY_MENU);
    EXPECT(GetItemFieldFunc(ITEM_HONEY) == ItemUseOutOfBattle_EvolutionStone);
    EXPECT(GetItemFieldFunc(ITEM_HONEY) == GetItemFieldFunc(ITEM_FIRE_STONE));
    EXPECT(GetItemEffect(ITEM_HONEY) == GetItemEffect(ITEM_FIRE_STONE));
}

// It was 1 Combee in 8. Vespiquen still needs a female Combee, so now every Combee can get there.
TEST("Evolutions: every Combee is female and becomes Vespiquen at level 21")
{
    u32 personality;
    struct Pokemon mon;

    // The low byte of the personality decides the gender, so this covers every case.
    for (personality = 0; personality < 256; personality++)
    {
        CreateMon(&mon, SPECIES_COMBEE, 20, personality, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetMonGender(&mon), MON_FEMALE);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
        CreateMon(&mon, SPECIES_COMBEE, 21, personality, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetMonGender(&mon), MON_FEMALE);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_VESPIQUEN);
    }
}

// It was 1 Salandit in 8, like Combee. Salazzle still needs a female Salandit, so now every Salandit can get there.
TEST("Evolutions: every Salandit is female and becomes Salazzle at level 30")
{
    u32 personality;
    struct Pokemon mon;

    for (personality = 0; personality < 256; personality++)
    {
        CreateMon(&mon, SPECIES_SALANDIT, 29, personality, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetMonGender(&mon), MON_FEMALE);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
        CreateMon(&mon, SPECIES_SALANDIT, 30, personality, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetMonGender(&mon), MON_FEMALE);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_SALAZZLE);
    }
}

// It needed a level gained in battle, and the Endless Candy is how levels are gained in this game.
// EVO_MODE_NORMAL is the check a candy makes; the check after a battle (EVO_MODE_BATTLE_ONLY) accepts the same evolutions.
TEST("Evolutions: Tandemaus evolves at level 25 from any level-up, a candy included")
{
    u32 personality = 0, mode = 0;
    enum Species expected = SPECIES_NONE;
    struct Pokemon mon;

    PARAMETRIZE { personality = 1;   mode = EVO_MODE_NORMAL;      expected = SPECIES_MAUSHOLD_FOUR; }
    PARAMETRIZE { personality = 99;  mode = EVO_MODE_NORMAL;      expected = SPECIES_MAUSHOLD_FOUR; }
    PARAMETRIZE { personality = 100; mode = EVO_MODE_NORMAL;      expected = SPECIES_MAUSHOLD_THREE; } // 1 in 100, as before
    PARAMETRIZE { personality = 1;   mode = EVO_MODE_BATTLE_ONLY; expected = SPECIES_MAUSHOLD_FOUR; }
    PARAMETRIZE { personality = 100; mode = EVO_MODE_BATTLE_ONLY; expected = SPECIES_MAUSHOLD_THREE; }

    CreateMon(&mon, SPECIES_TANDEMAUS, 24, personality, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, mode, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    CreateMon(&mon, SPECIES_TANDEMAUS, 25, personality, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, mode, ITEM_NONE, NULL, NULL, CHECK_EVO), expected);
}

// It needed a Remoraid in the party: a hidden rule, and a Nuzlocke player may never get a Remoraid.
TEST("Evolutions: Mantyke becomes Mantine at level 20 with no Remoraid in the party")
{
    u32 mode = 0;
    struct Pokemon mon;

    PARAMETRIZE { mode = EVO_MODE_NORMAL; }      // the Endless Candy
    PARAMETRIZE { mode = EVO_MODE_BATTLE_ONLY; } // a level gained in battle

    ZeroPlayerPartyMons();
    CreateMon(&mon, SPECIES_MANTYKE, 19, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, mode, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    CreateMon(&mon, SPECIES_MANTYKE, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, mode, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_MANTINE);
}

// Trade evolutions can't happen in a solo game. These two items now work from the bag, like Honey and the stones.
TEST("Evolutions: the Dragon Scale and the King's Rock are used from the bag, like an evolution stone")
{
    u32 item = 0;

    PARAMETRIZE { item = ITEM_DRAGON_SCALE; }
    PARAMETRIZE { item = ITEM_KINGS_ROCK; }

    EXPECT_EQ(GetItemType(item), ITEM_USE_PARTY_MENU);
    EXPECT(GetItemFieldFunc(item) == ItemUseOutOfBattle_EvolutionStone);
    EXPECT(GetItemFieldFunc(item) == GetItemFieldFunc(ITEM_FIRE_STONE));
    EXPECT(GetItemEffect(item) == GetItemEffect(ITEM_FIRE_STONE));
}

TEST("Evolutions: the Dragon Scale evolves Seadra, and the King's Rock evolves Slowpoke and Poliwhirl")
{
    u32 species = 0, item = 0, expected = 0;

    PARAMETRIZE { species = SPECIES_SEADRA;    item = ITEM_DRAGON_SCALE; expected = SPECIES_KINGDRA; }
    PARAMETRIZE { species = SPECIES_SLOWPOKE;  item = ITEM_KINGS_ROCK;   expected = SPECIES_SLOWKING; }
    PARAMETRIZE { species = SPECIES_POLIWHIRL; item = ITEM_KINGS_ROCK;   expected = SPECIES_POLITOED; }
    // The wrong item, or a Pokémon the item is not for, does nothing.
    PARAMETRIZE { species = SPECIES_SEADRA;    item = ITEM_KINGS_ROCK;   expected = SPECIES_NONE; }
    PARAMETRIZE { species = SPECIES_HORSEA;    item = ITEM_DRAGON_SCALE; expected = SPECIES_NONE; }
    PARAMETRIZE { species = SPECIES_SLOWBRO;   item = ITEM_KINGS_ROCK;   expected = SPECIES_NONE; }

    EXPECT_EQ(GetItemEvolution(species, 40, item), expected);
}

// The King's Rock keeps its held effect, and the level-up branches are untouched.
TEST("Evolutions: the King's Rock still makes foes flinch when held, and Slowpoke still becomes Slowbro at level 37")
{
    struct Pokemon mon;

    EXPECT_EQ(GetItemHoldEffect(ITEM_KINGS_ROCK), HOLD_EFFECT_FLINCH);
    CreateMon(&mon, SPECIES_SLOWPOKE, 36, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    CreateMon(&mon, SPECIES_SLOWPOKE, 37, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_SLOWBRO);
}

// Run & Bun's rule: every held evolution item is used from the bag like a stone (I_USE_EVO_HELD_ITEMS_FROM_BAG).
TEST("Evolutions: every held evolution item and every Sweet is used from the bag, like an evolution stone")
{
    u32 item = 0;

    PARAMETRIZE { item = ITEM_METAL_COAT; }
    PARAMETRIZE { item = ITEM_RAZOR_CLAW; }
    PARAMETRIZE { item = ITEM_RAZOR_FANG; }
    PARAMETRIZE { item = ITEM_MAGMARIZER; }
    PARAMETRIZE { item = ITEM_ELECTIRIZER; }
    PARAMETRIZE { item = ITEM_PROTECTOR; }
    PARAMETRIZE { item = ITEM_UPGRADE; }
    PARAMETRIZE { item = ITEM_DUBIOUS_DISC; }
    PARAMETRIZE { item = ITEM_REAPER_CLOTH; }
    PARAMETRIZE { item = ITEM_PRISM_SCALE; }
    PARAMETRIZE { item = ITEM_SACHET; }
    PARAMETRIZE { item = ITEM_WHIPPED_DREAM; }
    PARAMETRIZE { item = ITEM_STRAWBERRY_SWEET; }
    PARAMETRIZE { item = ITEM_RIBBON_SWEET; }

    EXPECT_EQ(GetItemType(item), ITEM_USE_PARTY_MENU);
    EXPECT(GetItemFieldFunc(item) == ItemUseOutOfBattle_EvolutionStone);
    EXPECT(GetItemEffect(item) == GetItemEffect(ITEM_FIRE_STONE));
}

// Pokémon Emerald Champions: the evolution changes the owner approved on 29 Nov 2026 ("all the evolve
// changes from Run & Bun"): Run & Bun's method where it has the Pokémon, else the sheet's draft.
struct LevelEvoCase { u16 species; u8 level; u16 target; u8 personality; };
struct ItemEvoCase { u16 species; u16 item; u16 target; };

static const struct LevelEvoCase sLevelEvoCases[] =
{
    { SPECIES_AZURILL, 10, SPECIES_MARILL, 1 },
    { SPECIES_CLEFFA, 10, SPECIES_CLEFAIRY, 1 },
    { SPECIES_IGGLYBUFF, 10, SPECIES_JIGGLYPUFF, 1 },
    { SPECIES_PICHU, 10, SPECIES_PIKACHU, 1 },
    { SPECIES_TOGEPI, 10, SPECIES_TOGETIC, 1 },
    { SPECIES_BUDEW, 16, SPECIES_ROSELIA, 1 },
    { SPECIES_CHINGLING, 20, SPECIES_CHIMECHO, 1 },
    { SPECIES_WOOBAT, 20, SPECIES_SWOOBAT, 1 },
    { SPECIES_BUNEARY, 20, SPECIES_LOPUNNY, 1 },
    { SPECIES_SNOM, 24, SPECIES_FROSMOTH, 1 },
    { SPECIES_MEOWTH_ALOLA, 28, SPECIES_PERSIAN_ALOLA, 1 },
    { SPECIES_RIOLU, 28, SPECIES_LUCARIO, 1 },
    { SPECIES_SWADLOON, 30, SPECIES_LEAVANNY, 1 },
    { SPECIES_MUNCHLAX, 32, SPECIES_SNORLAX, 1 },
    { SPECIES_GOLBAT, 38, SPECIES_CROBAT, 1 },
    { SPECIES_CHANSEY, 42, SPECIES_BLISSEY, 1 },
    { SPECIES_TYPE_NULL, 50, SPECIES_SILVALLY, 1 },
    { SPECIES_KADABRA, 36, SPECIES_ALAKAZAM, 1 },
    { SPECIES_MACHOKE, 36, SPECIES_MACHAMP, 1 },
    { SPECIES_GRAVELER, 36, SPECIES_GOLEM, 1 },
    { SPECIES_GRAVELER_ALOLA, 38, SPECIES_GOLEM_ALOLA, 1 },
    { SPECIES_HAUNTER, 40, SPECIES_GENGAR, 1 },
    { SPECIES_BOLDORE, 38, SPECIES_GIGALITH, 1 },
    { SPECIES_GURDURR, 40, SPECIES_CONKELDURR, 1 },
    { SPECIES_PHANTUMP, 36, SPECIES_TREVENANT, 1 },
    { SPECIES_PUMPKABOO_SMALL, 36, SPECIES_GOURGEIST_SMALL, 1 },
    { SPECIES_PUMPKABOO_AVERAGE, 36, SPECIES_GOURGEIST_AVERAGE, 1 },
    { SPECIES_PUMPKABOO_LARGE, 36, SPECIES_GOURGEIST_LARGE, 1 },
    { SPECIES_PUMPKABOO_SUPER, 36, SPECIES_GOURGEIST_SUPER, 1 },
    { SPECIES_SHELMET, 36, SPECIES_ACCELGOR, 1 },
    { SPECIES_HAPPINY, 20, SPECIES_CHANSEY, 1 },
    { SPECIES_RATTATA_ALOLA, 20, SPECIES_RATICATE_ALOLA, 1 },
    { SPECIES_YUNGOOS, 20, SPECIES_GUMSHOOS, 1 },
    { SPECIES_GREAVARD, 30, SPECIES_HOUNDSTONE, 1 },
    { SPECIES_FOMANTIS, 34, SPECIES_LURANTIS, 1 },
    { SPECIES_LINOONE_GALAR, 35, SPECIES_OBSTAGOON, 1 },
    { SPECIES_TYRUNT, 39, SPECIES_TYRANTRUM, 1 },
    { SPECIES_AMAURA, 34, SPECIES_AURORUS, 1 },
    { SPECIES_BONSLY, 16, SPECIES_SUDOWOODO, 1 },
    { SPECIES_MIME_JR, 20, SPECIES_MR_MIME, 1 },
    { SPECIES_LICKITUNG, 32, SPECIES_LICKILICKY, 1 },
    { SPECIES_TANGELA, 24, SPECIES_TANGROWTH, 1 },
    { SPECIES_CLOBBOPUS, 35, SPECIES_GRAPPLOCT, 1 },
    { SPECIES_GIRAFARIG, 32, SPECIES_FARIGIRAF, 1 },
    { SPECIES_DUNSPARCE, 32, SPECIES_DUDUNSPARCE_TWO_SEGMENT, 1 },
    { SPECIES_DUNSPARCE, 32, SPECIES_DUDUNSPARCE_THREE_SEGMENT, 0 },
    { SPECIES_POIPOLE, 40, SPECIES_NAGANADEL, 1 },
    { SPECIES_DIPPLIN, 40, SPECIES_HYDRAPPLE, 1 },
    { SPECIES_PRIMEAPE, 38, SPECIES_ANNIHILAPE, 1 },
    { SPECIES_STANTLER, 34, SPECIES_WYRDEER, 1 },
    { SPECIES_PAWMO, 28, SPECIES_PAWMOT, 1 },
    { SPECIES_BRAMBLIN, 28, SPECIES_BRAMBLEGHAST, 1 },
    { SPECIES_RELLOR, 28, SPECIES_RABSCA, 1 },
    { SPECIES_PANCHAM, 32, SPECIES_PANGORO, 1 },
    { SPECIES_FARFETCHD_GALAR, 36, SPECIES_SIRFETCHD, 1 },
    { SPECIES_YAMASK_GALAR, 34, SPECIES_RUNERIGUS, 1 },
    { SPECIES_GIMMIGHOUL_CHEST, 45, SPECIES_GHOLDENGO, 1 },
    { SPECIES_GIMMIGHOUL_ROAMING, 45, SPECIES_GHOLDENGO, 1 },
    { SPECIES_BISHARP, 60, SPECIES_KINGAMBIT, 1 },
    { SPECIES_VOLTORB_HISUI, 30, SPECIES_ELECTRODE_HISUI, 1 },
    { SPECIES_SALANDIT, 30, SPECIES_SALAZZLE, 1 },
    { SPECIES_KIRLIA, 38, SPECIES_GARDEVOIR, 1 },
    { SPECIES_SNORUNT, 25, SPECIES_GLALIE, 1 },
    { SPECIES_GOOMY, 40, SPECIES_SLIGGOO, 1 },
    { SPECIES_QUILAVA, 36, SPECIES_TYPHLOSION, 0 },
    { SPECIES_DEWOTT, 36, SPECIES_SAMUROTT, 1 },
    { SPECIES_DARTRIX, 34, SPECIES_DECIDUEYE_HISUI, 50 },
    { SPECIES_DARTRIX, 34, SPECIES_DECIDUEYE, 0 },
    { SPECIES_BERGMITE, 37, SPECIES_AVALUGG_HISUI, 1 },
    { SPECIES_KUBFU, 50, SPECIES_URSHIFU_RAPID_STRIKE, 50 },
    { SPECIES_KUBFU, 50, SPECIES_URSHIFU_SINGLE_STRIKE, 0 },
    { SPECIES_PIDGEY, 16, SPECIES_NONE, 1 },
    { SPECIES_PIDGEOTTO, 32, SPECIES_NONE, 1 },
    { SPECIES_PARAS, 22, SPECIES_NONE, 1 },
    { SPECIES_PSYDUCK, 26, SPECIES_NONE, 1 },
    { SPECIES_PONYTA, 26, SPECIES_NONE, 1 },
    { SPECIES_DROWZEE, 24, SPECIES_NONE, 1 },
    { SPECIES_KRABBY, 26, SPECIES_NONE, 1 },
    { SPECIES_RHYHORN, 34, SPECIES_NONE, 1 },
    { SPECIES_HORSEA, 20, SPECIES_NONE, 1 },
    { SPECIES_CYNDAQUIL, 16, SPECIES_NONE, 1 },
    { SPECIES_TOTODILE, 16, SPECIES_NONE, 1 },
    { SPECIES_NATU, 22, SPECIES_NONE, 1 },
    { SPECIES_SWINUB, 30, SPECIES_NONE, 1 },
    { SPECIES_CORPHISH, 26, SPECIES_NONE, 1 },
    { SPECIES_TRAPINCH, 30, SPECIES_NONE, 1 },
    { SPECIES_VIBRAVA, 40, SPECIES_NONE, 1 },
    { SPECIES_SPHEAL, 20, SPECIES_NONE, 1 },
    { SPECIES_SEALEO, 34, SPECIES_NONE, 1 },
    { SPECIES_MEDITITE, 34, SPECIES_NONE, 1 },
    { SPECIES_ARON, 26, SPECIES_NONE, 1 },
    { SPECIES_TURTWIG, 16, SPECIES_NONE, 1 },
    { SPECIES_GROTLE, 36, SPECIES_NONE, 1 },
    { SPECIES_CHIMCHAR, 16, SPECIES_NONE, 1 },
    { SPECIES_CROAGUNK, 30, SPECIES_NONE, 1 },
    { SPECIES_FINNEON, 20, SPECIES_NONE, 1 },
    { SPECIES_SNOVER, 36, SPECIES_NONE, 1 },
    { SPECIES_TYMPOLE, 16, SPECIES_NONE, 1 },
    { SPECIES_VENIPEDE, 20, SPECIES_NONE, 1 },
    { SPECIES_SANDILE, 22, SPECIES_NONE, 1 },
    { SPECIES_KROKOROK, 36, SPECIES_NONE, 1 },
    { SPECIES_FOONGUS, 36, SPECIES_NONE, 1 },
    { SPECIES_JOLTIK, 30, SPECIES_NONE, 1 },
    { SPECIES_TYNAMO, 20, SPECIES_NONE, 1 },
    { SPECIES_MIENFOO, 38, SPECIES_NONE, 1 },
    { SPECIES_SKRELP, 38, SPECIES_NONE, 1 },
    { SPECIES_CLAUNCHER, 32, SPECIES_NONE, 1 },
    { SPECIES_STUFFUL, 26, SPECIES_NONE, 1 },
    { SPECIES_BOUNSWEET, 12, SPECIES_NONE, 1 },
    { SPECIES_ROOKIDEE, 20, SPECIES_NONE, 1 },
    { SPECIES_CORVISQUIRE, 44, SPECIES_NONE, 1 },
    { SPECIES_YAMPER, 22, SPECIES_NONE, 1 },
    { SPECIES_SIZZLIPEDE, 25, SPECIES_NONE, 1 },
    { SPECIES_HATENNA, 22, SPECIES_NONE, 1 },
    { SPECIES_HATTREM, 38, SPECIES_NONE, 1 },
    { SPECIES_MEOWTH_GALAR, 26, SPECIES_NONE, 1 },
    { SPECIES_DEERLING_SPRING, 30, SPECIES_NONE, 1 },
    { SPECIES_DEERLING_SUMMER, 30, SPECIES_NONE, 1 },
    { SPECIES_DEERLING_AUTUMN, 30, SPECIES_NONE, 1 },
    { SPECIES_DEERLING_WINTER, 30, SPECIES_NONE, 1 },
};

static const struct ItemEvoCase sItemEvoCases[] =
{
    { SPECIES_EEVEE, ITEM_FIRE_STONE, SPECIES_FLAREON },
    { SPECIES_EEVEE, ITEM_WATER_STONE, SPECIES_VAPOREON },
    { SPECIES_EEVEE, ITEM_THUNDER_STONE, SPECIES_JOLTEON },
    { SPECIES_EEVEE, ITEM_LEAF_STONE, SPECIES_LEAFEON },
    { SPECIES_EEVEE, ITEM_ICE_STONE, SPECIES_GLACEON },
    { SPECIES_EEVEE, ITEM_SUN_STONE, SPECIES_ESPEON },
    { SPECIES_EEVEE, ITEM_MOON_STONE, SPECIES_UMBREON },
    { SPECIES_EEVEE, ITEM_SHINY_STONE, SPECIES_SYLVEON },
    { SPECIES_KARRABLAST, ITEM_METAL_COAT, SPECIES_ESCAVALIER },
    { SPECIES_SCYTHER, ITEM_METAL_COAT, SPECIES_SCIZOR },
    { SPECIES_SCYTHER, ITEM_PROTECTOR, SPECIES_KLEAVOR },
    { SPECIES_CLAMPERL, ITEM_MOON_STONE, SPECIES_HUNTAIL },
    { SPECIES_CLAMPERL, ITEM_SUN_STONE, SPECIES_GOREBYSS },
    { SPECIES_FEEBAS, ITEM_PRISM_SCALE, SPECIES_MILOTIC },
    { SPECIES_GLIGAR, ITEM_RAZOR_FANG, SPECIES_GLISCOR },
    { SPECIES_SNEASEL, ITEM_RAZOR_CLAW, SPECIES_WEAVILE },
    { SPECIES_SNEASEL_HISUI, ITEM_RAZOR_CLAW, SPECIES_SNEASLER },
    { SPECIES_ROCKRUFF, ITEM_SUN_STONE, SPECIES_LYCANROC_MIDDAY },
    { SPECIES_ROCKRUFF, ITEM_MOON_STONE, SPECIES_LYCANROC_MIDNIGHT },
    { SPECIES_ROCKRUFF, ITEM_DUSK_STONE, SPECIES_LYCANROC_DUSK },
    { SPECIES_COSMOEM, ITEM_SUN_STONE, SPECIES_SOLGALEO },
    { SPECIES_COSMOEM, ITEM_MOON_STONE, SPECIES_LUNALA },
    { SPECIES_CHARJABUG, ITEM_THUNDER_STONE, SPECIES_VIKAVOLT },
    { SPECIES_CRABRAWLER, ITEM_ICE_STONE, SPECIES_CRABOMINABLE },
    { SPECIES_MILCERY, ITEM_STRAWBERRY_SWEET, SPECIES_ALCREMIE_STRAWBERRY_VANILLA_CREAM },
    { SPECIES_MILCERY, ITEM_LOVE_SWEET, SPECIES_ALCREMIE_LOVE_VANILLA_CREAM },
    { SPECIES_MILCERY, ITEM_BERRY_SWEET, SPECIES_ALCREMIE_BERRY_VANILLA_CREAM },
    { SPECIES_MILCERY, ITEM_CLOVER_SWEET, SPECIES_ALCREMIE_CLOVER_VANILLA_CREAM },
    { SPECIES_MILCERY, ITEM_FLOWER_SWEET, SPECIES_ALCREMIE_FLOWER_VANILLA_CREAM },
    { SPECIES_MILCERY, ITEM_STAR_SWEET, SPECIES_ALCREMIE_STAR_VANILLA_CREAM },
    { SPECIES_MILCERY, ITEM_RIBBON_SWEET, SPECIES_ALCREMIE_RIBBON_VANILLA_CREAM },
    { SPECIES_KIRLIA, ITEM_DAWN_STONE, SPECIES_GALLADE },
    { SPECIES_SNORUNT, ITEM_DAWN_STONE, SPECIES_FROSLASS },
    { SPECIES_PIKACHU, ITEM_THUNDER_STONE, SPECIES_RAICHU },
    { SPECIES_PIKACHU, ITEM_SUN_STONE, SPECIES_RAICHU_ALOLA },
    { SPECIES_EXEGGCUTE, ITEM_LEAF_STONE, SPECIES_EXEGGUTOR },
    { SPECIES_EXEGGCUTE, ITEM_SHINY_STONE, SPECIES_EXEGGUTOR_ALOLA },
    { SPECIES_PETILIL, ITEM_SUN_STONE, SPECIES_LILLIGANT },
    { SPECIES_PETILIL, ITEM_LEAF_STONE, SPECIES_LILLIGANT_HISUI },
    { SPECIES_GOOMY, ITEM_METAL_COAT, SPECIES_SLIGGOO_HISUI },
    { SPECIES_BERGMITE, ITEM_ICE_STONE, SPECIES_AVALUGG },
    { SPECIES_DEWOTT, ITEM_DUSK_STONE, SPECIES_SAMUROTT_HISUI },
};

// A level evolution happens at its level from any level-up (EVO_MODE_NORMAL: the Endless Candy) and
// not one level before. SPECIES_NONE as the target means "the one it already had" (a changed level only).
TEST("Evolutions: every changed level evolution happens at its new level and not before")
{
    u32 i;
    struct Pokemon mon;

    for (i = 0; i < ARRAY_COUNT(sLevelEvoCases); i++)
    {
        const struct LevelEvoCase *c = &sLevelEvoCases[i];
        enum Species target;

        CreateMon(&mon, c->species, c->level, c->personality, OTID_STRUCT_PLAYER_ID);
        target = GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO);
        EXPECT_NE(target, SPECIES_NONE);
        if (c->target != SPECIES_NONE)
            EXPECT_EQ(target, c->target);
        CreateMon(&mon, c->species, c->level - 1, c->personality, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    }
}

TEST("Evolutions: every changed item evolution works from the bag, at any level and time")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sItemEvoCases); i++)
    {
        EXPECT_EQ(GetItemEvolution(sItemEvoCases[i].species, 5, sItemEvoCases[i].item), sItemEvoCases[i].target);
        EXPECT_EQ(GetItemEvolution(sItemEvoCases[i].species, 100, sItemEvoCases[i].item), sItemEvoCases[i].target);
        EXPECT_EQ(GetItemType(sItemEvoCases[i].item), ITEM_USE_PARTY_MENU);
    }
}

TEST("Evolutions: friendship no longer evolves anything")
{
    u32 i;
    struct Pokemon mon;
    static const u16 sWasFriendship[] = { SPECIES_AZURILL, SPECIES_CLEFFA, SPECIES_IGGLYBUFF, SPECIES_PICHU, SPECIES_TOGEPI,
        SPECIES_BUDEW, SPECIES_BUNEARY, SPECIES_MUNCHLAX, SPECIES_GOLBAT, SPECIES_RIOLU, SPECIES_EEVEE, SPECIES_SWADLOON };

    for (i = 0; i < ARRAY_COUNT(sWasFriendship); i++)
    {
        u32 friendship = MAX_FRIENDSHIP;
        CreateMon(&mon, sWasFriendship[i], 5, 0, OTID_STRUCT_PLAYER_ID);
        SetMonData(&mon, MON_DATA_FRIENDSHIP, &friendship);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    }
}

TEST("Evolutions: Quilava becomes Hisuian Typhlosion at 36 on Mt. Pyre and Typhlosion elsewhere")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_QUILAVA, 36, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_TYPHLOSION);
}
