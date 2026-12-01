// Pokémon Emerald Champions: an encounter table can carry its own odds per slot (the "chance"
// values in src/data/wild_encounters.json), so a table is not tied to the fixed
// 20/20/10/10/10/10/5/5/4/4/1/1 slots. The owner's tables use simple schemes: two common
// Pokémon and the same odds for everything else.
#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "pokemon.h"
#include "wild_encounter.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/rtc.h"
#include "constants/species.h"
#include "constants/wild_encounter.h"

struct ExpectedOdds
{
    u16 species;
    u8 odds;
};

// 15% for the two commons, 10% for the rest, and the three Meowths share one 10%.
static const struct ExpectedOdds sLittleGrotto[] =
{
    {SPECIES_SKITTY, 15},
    {SPECIES_GLAMEOW, 15},
    {SPECIES_SHINX, 10},
    {SPECIES_ESPURR, 10},
    {SPECIES_LITLEO, 10},
    {SPECIES_SNEASEL, 10},
    {SPECIES_SNEASEL_HISUI, 10},
    {SPECIES_PURRLOIN, 10},
    {SPECIES_MEOWTH, 4},
    {SPECIES_MEOWTH_ALOLA, 3},
    {SPECIES_MEOWTH_GALAR, 3},
};

// 10% for the two commons, 8% for the rest.
static const struct ExpectedOdds sRoute101[] =
{
    {SPECIES_AZURILL, 10},
    {SPECIES_CLEFFA, 10},
    {SPECIES_FLABEBE, 8},
    {SPECIES_IGGLYBUFF, 8},
    {SPECIES_SNUBBULL, 8},
    {SPECIES_FIDOUGH, 8},
    {SPECIES_RALTS, 8},
    {SPECIES_MIME_JR, 8},
    {SPECIES_TOGEPI, 8},
    {SPECIES_TINKATINK, 8},
    {SPECIES_IMPIDIMP, 8},
    {SPECIES_DEDENNE, 8},
};

// Zigzagoon is about a third of the route, so players who are not doing a Nuzlocke can farm its
// Rare Candy; the other eleven share the rest evenly.
static const struct ExpectedOdds sRoute103[] =
{
    {SPECIES_ZIGZAGOON, 34},
    {SPECIES_WHISMUR, 6},
    {SPECIES_LILLIPUP, 6},
    {SPECIES_LECHONK, 6},
    {SPECIES_BUNEARY, 6},
    {SPECIES_MINCCINO, 6},
    {SPECIES_STUFFUL, 6},
    {SPECIES_HELIOPTILE, 6},
    {SPECIES_TANDEMAUS, 6},
    {SPECIES_DUNSPARCE, 6},
    {SPECIES_TEDDIURSA, 6},
    {SPECIES_WOOLOO, 6},
};

// The Fire list of the EMBER GROTTO, east of Oldale Town: 10% for the two commons, 8% for the rest.
static const struct ExpectedOdds sEmberGrottoGrass[] =
{
    {SPECIES_NUMEL, 10},
    {SPECIES_SLUGMA, 10},
    {SPECIES_VULPIX, 8},
    {SPECIES_GROWLITHE, 8},
    {SPECIES_PONYTA, 8},
    {SPECIES_HOUNDOUR, 8},
    {SPECIES_MAGBY, 8},
    {SPECIES_DARUMAKA, 8},
    {SPECIES_LITWICK, 8},
    {SPECIES_SALANDIT, 8},
    {SPECIES_CHARCADET, 8},
    {SPECIES_SIZZLIPEDE, 8},
};

// The three lists the owner picked for the last grass areas before the first boss: 10% for the
// two commons, 8% for the rest.
static const struct ExpectedOdds sRoute102[] =
{
    {SPECIES_LOTAD, 10},
    {SPECIES_SEEDOT, 10},
    {SPECIES_SHROOMISH, 8},
    {SPECIES_BUDEW, 8},
    {SPECIES_COTTONEE, 8},
    {SPECIES_PETILIL, 8},
    {SPECIES_BOUNSWEET, 8},
    {SPECIES_CAPSAKID, 8},
    {SPECIES_FERROSEED, 8},
    {SPECIES_PHANTUMP, 8},
    {SPECIES_APPLIN, 8},
    {SPECIES_EXEGGCUTE, 8},
};

static const struct ExpectedOdds sRoute104[] =
{
    {SPECIES_TAILLOW, 10},
    {SPECIES_WINGULL, 10},
    {SPECIES_STARLY, 8},
    {SPECIES_ROOKIDEE, 8},
    {SPECIES_FLETCHLING, 8},
    {SPECIES_SWABLU, 8},
    {SPECIES_NOIBAT, 8},
    {SPECIES_ZUBAT, 8},
    {SPECIES_DODUO, 8},
    {SPECIES_MURKROW, 8},
    {SPECIES_RUFFLET, 8},
    {SPECIES_DRIFLOON, 8},
};

static const struct ExpectedOdds sPetalburgWoods[] =
{
    {SPECIES_WURMPLE, 10},
    {SPECIES_SURSKIT, 10},
    {SPECIES_CATERPIE, 8},
    {SPECIES_TAROUNTULA, 8},
    {SPECIES_NYMBLE, 8},
    {SPECIES_KRICKETOT, 8},
    {SPECIES_DWEBBLE, 8},
    {SPECIES_COMBEE, 8},
    {SPECIES_WEEDLE, 8},
    {SPECIES_JOLTIK, 8},
    {SPECIES_VENIPEDE, 8},
    {SPECIES_SEWADDLE, 8},
};

// The fishing lists the owner picked for the five spots before the first boss: 26% for the two
// commons, 16% for the other three. Water that leads to the ocean has fish only (his rule), so
// Route 103 and Route 104 hold fish; the Ember Grotto, Route 102 and Petalburg City are ponds.
static const struct ExpectedOdds sEmberGrottoPond[] =
{
    {SPECIES_TADBULB, 26},
    {SPECIES_MARILL, 26},
    {SPECIES_CROAGUNK, 16},
    {SPECIES_DEWPIDER, 16},
    {SPECIES_SLOWPOKE, 16},
};

static const struct ExpectedOdds sRoute103Fish[] =
{
    {SPECIES_CARVANHA, 26},
    {SPECIES_SKRELP, 26},
    {SPECIES_TYNAMO, 16},
    {SPECIES_BARBOACH, 16},
    {SPECIES_MANTYKE, 16},
};

static const struct ExpectedOdds sRoute102Pond[] =
{
    {SPECIES_CORPHISH, 26},
    {SPECIES_MARILL, 26},
    {SPECIES_DEWPIDER, 16},
    {SPECIES_CHEWTLE, 16},
    {SPECIES_BUIZEL, 16},
};

static const struct ExpectedOdds sPetalburgPonds[] =
{
    {SPECIES_PSYDUCK, 26},
    {SPECIES_SLOWPOKE, 26},
    {SPECIES_DUCKLETT, 16},
    {SPECIES_GOLDEEN, 16},
    {SPECIES_DRATINI, 16},
};

static const struct ExpectedOdds sRoute104Fish[] =
{
    {SPECIES_CHINCHOU, 26},
    {SPECIES_HORSEA, 26},
    {SPECIES_SKRELP, 16},
    {SPECIES_MANTYKE, 16},
    {SPECIES_WIGLETT, 16},
};

static const struct WildEncounterTypes *GetTables(u32 mapGroup, u32 mapNum)
{
    u32 i;

    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (gWildMonHeaders[i].mapGroup == mapGroup && gWildMonHeaders[i].mapNum == mapNum)
            return &gWildMonHeaders[i].encounterTypes[TIME_OF_DAY_DEFAULT];
    }
    return NULL;
}

static const struct WildPokemonInfo *GetFishingTable(u32 mapGroup, u32 mapNum)
{
    const struct WildEncounterTypes *types = GetTables(mapGroup, mapNum);

    return types != NULL ? types->fishingMonsInfo : NULL;
}

static const struct WildPokemonInfo *GetLandTable(u32 mapGroup, u32 mapNum)
{
    u32 i;

    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (gWildMonHeaders[i].mapGroup == mapGroup && gWildMonHeaders[i].mapNum == mapNum)
            return gWildMonHeaders[i].encounterTypes[TIME_OF_DAY_DEFAULT].landMonsInfo;
    }
    return NULL;
}

// How many of the 100 possible rolls give the species.
static u32 GetOwnOdds(const struct WildPokemonInfo *info, u32 slotCount, enum Species species)
{
    u32 roll, odds = 0;

    for (roll = 0; roll < 100; roll++)
    {
        u32 slot = GetWildMonSlotFromOwnChances(info->slotChances, slotCount, roll);

        if (slot < slotCount && info->wildPokemon[slot].species == species)
            odds++;
    }
    return odds;
}

// Splits 2 and 3 (to Brawly), locked by the owner on 30 Nov 2026.
static const struct ExpectedOdds sRoute110[] =
{
    {SPECIES_ELECTRIKE, 10},
    {SPECIES_PLUSLE, 10},
    {SPECIES_MINUN, 8},
    {SPECIES_PICHU, 8},
    {SPECIES_MAREEP, 8},
    {SPECIES_BLITZLE, 8},
    {SPECIES_ELEKID, 8},
    {SPECIES_PAWMI, 8},
    {SPECIES_YAMPER, 8},
    {SPECIES_EMOLGA, 8},
    {SPECIES_VOLTORB, 8},
    {SPECIES_TOXEL, 8},
};

static const struct ExpectedOdds sDewfordGrass[] =
{
    {SPECIES_ABRA, 10},
    {SPECIES_SPOINK, 10},
    {SPECIES_NATU, 8},
    {SPECIES_DROWZEE, 8},
    {SPECIES_MEDITITE, 8},
    {SPECIES_CHINGLING, 8},
    {SPECIES_MUNNA, 8},
    {SPECIES_WOOBAT, 8},
    {SPECIES_HATENNA, 8},
    {SPECIES_FLITTLE, 8},
    {SPECIES_SMOOCHUM, 8},
    {SPECIES_INKAY, 8},
};

static const struct ExpectedOdds sGraniteCave[] =
{
    {SPECIES_ARON, 10},
    {SPECIES_GEODUDE, 10},
    {SPECIES_ROGGENROLA, 8},
    {SPECIES_TOGEDEMARU, 8},
    {SPECIES_NACLI, 8},
    {SPECIES_NOSEPASS, 8},
    {SPECIES_ONIX, 8},
    {SPECIES_BRONZOR, 8},
    {SPECIES_KLINK, 8},
    {SPECIES_PAWNIARD, 8},
    {SPECIES_TINKATINK, 8},
    {SPECIES_VAROOM, 8},
};

static const struct ExpectedOdds sRoute109Fish[] =
{
    {SPECIES_FINNEON, 26},
    {SPECIES_REMORAID, 26},
    {SPECIES_ARROKUDA, 16},
    {SPECIES_GOLDEEN, 16},
    {SPECIES_LUVDISC, 16},
};

static const struct ExpectedOdds sSlateportFish[] =
{
    {SPECIES_REMORAID, 26},
    {SPECIES_CARVANHA, 26},
    {SPECIES_CHINCHOU, 16},
    {SPECIES_SKRELP, 16},
    {SPECIES_TYNAMO, 16},
};

static const struct ExpectedOdds sDewfordFish[] =
{
    {SPECIES_ARROKUDA, 26},
    {SPECIES_FINNEON, 26},
    {SPECIES_QWILFISH, 16},
    {SPECIES_WISHIWASHI, 16},
    {SPECIES_BASCULIN, 16},
};

static const struct ExpectedOdds sRoute106Fish[] =
{
    {SPECIES_MANTYKE, 26},
    {SPECIES_FINNEON, 26},
    {SPECIES_BRUXISH, 16},
    {SPECIES_ARROKUDA, 16},
    {SPECIES_FEEBAS, 16},
};

static const struct ExpectedOdds sRoute107Fish[] =
{
    {SPECIES_CARVANHA, 26},
    {SPECIES_REMORAID, 26},
    {SPECIES_FEEBAS, 16},
    {SPECIES_QWILFISH, 16},
    {SPECIES_ALOMOMOLA, 16},
};

// Fails unless the table gives exactly the expected Pokémon, with the expected odds, at one level.
static void ExpectTable(const struct WildPokemonInfo *info, u32 slotCount, const struct ExpectedOdds *expected, u32 count, u32 level)
{
    u32 i, total = 0;

    EXPECT(info != NULL);
    EXPECT(info->slotChances != NULL);
    for (i = 0; i < count; i++)
    {
        EXPECT_EQ(GetOwnOdds(info, slotCount, expected[i].species), expected[i].odds);
        total += expected[i].odds;
    }
    // The expected odds cover all 100 rolls, so nothing else can be in the table.
    EXPECT_EQ(total, 100);
    for (i = 0; i < slotCount; i++)
    {
        EXPECT_EQ(info->wildPokemon[i].minLevel, level);
        EXPECT_EQ(info->wildPokemon[i].maxLevel, level);
    }
}

static void ExpectLandTable(const struct WildPokemonInfo *info, const struct ExpectedOdds *expected, u32 count, u32 level)
{
    ExpectTable(info, NUM_LAND_MONS_ENCOUNTER_SLOTS, expected, count, level);
}

static void ExpectFishingTable(u32 mapGroup, u32 mapNum, const struct ExpectedOdds *expected, u32 count, u32 level)
{
    ExpectTable(GetFishingTable(mapGroup, mapNum), NUM_FISHING_MONS_ENCOUNTER_SLOTS, expected, count, level);
}

static void ExpectOwnChancesAreValid(const struct WildPokemonInfo *info, u32 slotCount)
{
    u32 i, total = 0;

    if (info == NULL || info->slotChances == NULL)
        return;
    for (i = 0; i < slotCount; i++)
    {
        EXPECT_GT(info->slotChances[i], 0);
        EXPECT_NE(info->wildPokemon[i].species, SPECIES_NONE);
        total += info->slotChances[i];
    }
    EXPECT_EQ(total, 100);
}

TEST("Encounter odds: a table's own chances decide the slot for every roll")
{
    static const u8 sLandChances[NUM_LAND_MONS_ENCOUNTER_SLOTS] = {8, 7, 15, 10, 10, 10, 10, 10, 10, 4, 3, 3};
    static const u8 sWaterChances[NUM_WATER_MONS_ENCOUNTER_SLOTS] = {50, 20, 20, 9, 1};
    u32 roll, i;
    u8 landCounts[NUM_LAND_MONS_ENCOUNTER_SLOTS] = {0};
    u8 waterCounts[NUM_WATER_MONS_ENCOUNTER_SLOTS] = {0};

    for (roll = 0; roll < 100; roll++)
    {
        u32 landSlot = GetWildMonSlotFromOwnChances(sLandChances, NUM_LAND_MONS_ENCOUNTER_SLOTS, roll);
        u32 waterSlot = GetWildMonSlotFromOwnChances(sWaterChances, NUM_WATER_MONS_ENCOUNTER_SLOTS, roll);

        EXPECT_LT(landSlot, NUM_LAND_MONS_ENCOUNTER_SLOTS);
        EXPECT_LT(waterSlot, NUM_WATER_MONS_ENCOUNTER_SLOTS);
        landCounts[landSlot]++;
        waterCounts[waterSlot]++;
    }
    for (i = 0; i < NUM_LAND_MONS_ENCOUNTER_SLOTS; i++)
        EXPECT_EQ(landCounts[i], sLandChances[i]);
    for (i = 0; i < NUM_WATER_MONS_ENCOUNTER_SLOTS; i++)
        EXPECT_EQ(waterCounts[i], sWaterChances[i]);
}

TEST("Encounter odds: the Little Grotto has its locked cat table (15% Skitty and Glameow, 10% the rest, the Meowths share 10%)")
{
    const struct WildPokemonInfo *info = GetLandTable(MAP_GROUP(MAP_LITTLEROOT_TOWN_GROTTO), MAP_NUM(MAP_LITTLEROOT_TOWN_GROTTO));

    ExpectLandTable(info, sLittleGrotto, ARRAY_COUNT(sLittleGrotto), 4);
}

TEST("Encounter odds: Route 101 has its locked Fairy table (10% Azurill and Cleffa, 8% the rest)")
{
    const struct WildPokemonInfo *info = GetLandTable(MAP_GROUP(MAP_ROUTE101), MAP_NUM(MAP_ROUTE101));

    ExpectLandTable(info, sRoute101, ARRAY_COUNT(sRoute101), 3);
}

TEST("Encounter odds: Route 103 has its locked Normal table (34% Zigzagoon, 6% the rest)")
{
    const struct WildPokemonInfo *info = GetLandTable(MAP_GROUP(MAP_ROUTE103), MAP_NUM(MAP_ROUTE103));

    ExpectLandTable(info, sRoute103, ARRAY_COUNT(sRoute103), 4);
}

TEST("Encounter odds: the Ember Grotto's grass has its locked Fire table (10% Numel and Slugma, 8% the rest)")
{
    const struct WildPokemonInfo *info = GetLandTable(MAP_GROUP(MAP_OLDALE_TOWN_EMBER_GROTTO), MAP_NUM(MAP_OLDALE_TOWN_EMBER_GROTTO));

    ExpectLandTable(info, sEmberGrottoGrass, ARRAY_COUNT(sEmberGrottoGrass), 4);
}

TEST("Encounter odds: Route 102, Route 104 and Petalburg Woods have their locked Grass, Flying and Bug tables")
{
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_ROUTE102), MAP_NUM(MAP_ROUTE102)), sRoute102, ARRAY_COUNT(sRoute102), 5);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104)), sRoute104, ARRAY_COUNT(sRoute104), 6);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_PETALBURG_WOODS), MAP_NUM(MAP_PETALBURG_WOODS)), sPetalburgWoods, ARRAY_COUNT(sPetalburgWoods), 7);
}

TEST("Encounter odds: every table with its own odds adds up to 100 and has no empty slot")
{
    u32 i;

    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        const struct WildEncounterTypes *types = &gWildMonHeaders[i].encounterTypes[TIME_OF_DAY_DEFAULT];

        ExpectOwnChancesAreValid(types->landMonsInfo, NUM_LAND_MONS_ENCOUNTER_SLOTS);
        ExpectOwnChancesAreValid(types->waterMonsInfo, NUM_WATER_MONS_ENCOUNTER_SLOTS);
        ExpectOwnChancesAreValid(types->rockSmashMonsInfo, NUM_ROCK_SMASH_MONS_ENCOUNTER_SLOTS);
        ExpectOwnChancesAreValid(types->fishingMonsInfo, NUM_FISHING_MONS_ENCOUNTER_SLOTS);
    }
}

// Littleroot's pond is a locked table that fits the usual slots, so it carries no odds of its own.
TEST("Encounter odds: a table without its own odds keeps the usual slots")
{
    u32 i;

    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (gWildMonHeaders[i].mapGroup == MAP_GROUP(MAP_LITTLEROOT_TOWN) && gWildMonHeaders[i].mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN))
            break;
    }
    EXPECT(gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED));
    EXPECT(gWildMonHeaders[i].encounterTypes[TIME_OF_DAY_DEFAULT].fishingMonsInfo != NULL);
    EXPECT(gWildMonHeaders[i].encounterTypes[TIME_OF_DAY_DEFAULT].fishingMonsInfo->slotChances == NULL);
}

TEST("Encounter odds: wild Pokémon in the Little Grotto and on Route 101 come from their tables")
{
    u32 i, j, level = 0, count = 0, mapGroup = 0, mapNum = 0;
    const struct ExpectedOdds *expected = NULL;
    const struct WildPokemonInfo *info;
    u16 seen[NUM_LAND_MONS_ENCOUNTER_SLOTS] = {0};

    PARAMETRIZE { mapGroup = MAP_GROUP(MAP_LITTLEROOT_TOWN_GROTTO); mapNum = MAP_NUM(MAP_LITTLEROOT_TOWN_GROTTO); expected = sLittleGrotto; count = ARRAY_COUNT(sLittleGrotto); level = 4; }
    PARAMETRIZE { mapGroup = MAP_GROUP(MAP_ROUTE101); mapNum = MAP_NUM(MAP_ROUTE101); expected = sRoute101; count = ARRAY_COUNT(sRoute101); level = 3; }

    info = GetLandTable(mapGroup, mapNum);
    EXPECT(info != NULL);
    for (i = 0; i < 1000; i++)
    {
        u32 species;

        EXPECT(TryGenerateWildMon(info, WILD_AREA_LAND, 0));
        species = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_LEVEL), level);
        for (j = 0; j < count; j++)
        {
            if (species == expected[j].species)
            {
                seen[j]++;
                break;
            }
        }
        EXPECT_LT(j, count);
    }
    // 1,000 encounters miss a 3% Pokémon about once in 10^13 tries.
    for (j = 0; j < count; j++)
        EXPECT_GT(seen[j], 0);
}

// EMBER GROTTO, east of Oldale Town: Fire types in the grass and something else in the pond.
static const struct WildEncounterTypes *GetEmberGrottoTables(void)
{
    return GetTables(MAP_GROUP(MAP_OLDALE_TOWN_EMBER_GROTTO), MAP_NUM(MAP_OLDALE_TOWN_EMBER_GROTTO));
}

TEST("Encounter odds: the five fishing spots before the first boss have their locked tables (26% the two commons, 16% the rest)")
{
    ExpectFishingTable(MAP_GROUP(MAP_OLDALE_TOWN_EMBER_GROTTO), MAP_NUM(MAP_OLDALE_TOWN_EMBER_GROTTO), sEmberGrottoPond, ARRAY_COUNT(sEmberGrottoPond), 4);
    ExpectFishingTable(MAP_GROUP(MAP_ROUTE103), MAP_NUM(MAP_ROUTE103), sRoute103Fish, ARRAY_COUNT(sRoute103Fish), 4);
    ExpectFishingTable(MAP_GROUP(MAP_ROUTE102), MAP_NUM(MAP_ROUTE102), sRoute102Pond, ARRAY_COUNT(sRoute102Pond), 5);
    ExpectFishingTable(MAP_GROUP(MAP_PETALBURG_CITY), MAP_NUM(MAP_PETALBURG_CITY), sPetalburgPonds, ARRAY_COUNT(sPetalburgPonds), 6);
    ExpectFishingTable(MAP_GROUP(MAP_ROUTE104), MAP_NUM(MAP_ROUTE104), sRoute104Fish, ARRAY_COUNT(sRoute104Fish), 6);
}

TEST("Encounter odds: the Ember Grotto has a grass table and a fishing table with their own odds")
{
    const struct WildEncounterTypes *types = GetEmberGrottoTables();

    EXPECT(types != NULL);
    EXPECT(types->landMonsInfo != NULL);
    EXPECT(types->landMonsInfo->slotChances != NULL);
    EXPECT(types->fishingMonsInfo != NULL);
    EXPECT(types->fishingMonsInfo->slotChances != NULL);
}

TEST("Encounter odds: the Super Rod hooks only the Pokémon of a spot's list, at the list's level, and all of them turn up")
{
    u32 i, j, level = 0, count = 0, mapGroup = 0, mapNum = 0;
    const struct ExpectedOdds *expected = NULL;
    const struct WildPokemonInfo *info;
    u16 seen[NUM_FISHING_MONS_ENCOUNTER_SLOTS] = {0};

    PARAMETRIZE { mapGroup = MAP_GROUP(MAP_OLDALE_TOWN_EMBER_GROTTO); mapNum = MAP_NUM(MAP_OLDALE_TOWN_EMBER_GROTTO); expected = sEmberGrottoPond; count = ARRAY_COUNT(sEmberGrottoPond); level = 4; }
    PARAMETRIZE { mapGroup = MAP_GROUP(MAP_ROUTE103); mapNum = MAP_NUM(MAP_ROUTE103); expected = sRoute103Fish; count = ARRAY_COUNT(sRoute103Fish); level = 4; }
    PARAMETRIZE { mapGroup = MAP_GROUP(MAP_ROUTE102); mapNum = MAP_NUM(MAP_ROUTE102); expected = sRoute102Pond; count = ARRAY_COUNT(sRoute102Pond); level = 5; }
    PARAMETRIZE { mapGroup = MAP_GROUP(MAP_PETALBURG_CITY); mapNum = MAP_NUM(MAP_PETALBURG_CITY); expected = sPetalburgPonds; count = ARRAY_COUNT(sPetalburgPonds); level = 6; }
    PARAMETRIZE { mapGroup = MAP_GROUP(MAP_ROUTE104); mapNum = MAP_NUM(MAP_ROUTE104); expected = sRoute104Fish; count = ARRAY_COUNT(sRoute104Fish); level = 6; }

    info = GetFishingTable(mapGroup, mapNum);
    EXPECT(info != NULL);
    EXPECT(info->slotChances != NULL);
    for (i = 0; i < 1000; i++)
    {
        u32 species = GenerateFishingWildMon(info, SUPER_ROD);

        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES), species);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_LEVEL), level);
        for (j = 0; j < count; j++)
        {
            if (species == expected[j].species)
            {
                seen[j]++;
                break;
            }
        }
        EXPECT_LT(j, count);
    }
    // 1,000 casts miss a 16% Pokémon about once in 10^75 tries.
    for (j = 0; j < count; j++)
        EXPECT_GT(seen[j], 0);
}

TEST("Encounter odds: the grass and cave tables to Brawly are locked (10% the two commons, 8% the rest)")
{
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_ROUTE110), MAP_NUM(MAP_ROUTE110)), sRoute110, ARRAY_COUNT(sRoute110), 9);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_DEWFORD_TOWN), MAP_NUM(MAP_DEWFORD_TOWN)), sDewfordGrass, ARRAY_COUNT(sDewfordGrass), 12);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_GRANITE_CAVE_1F), MAP_NUM(MAP_GRANITE_CAVE_1F)), sGraniteCave, ARRAY_COUNT(sGraniteCave), 12);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_GRANITE_CAVE_B1F), MAP_NUM(MAP_GRANITE_CAVE_B1F)), sGraniteCave, ARRAY_COUNT(sGraniteCave), 12);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_GRANITE_CAVE_B2F), MAP_NUM(MAP_GRANITE_CAVE_B2F)), sGraniteCave, ARRAY_COUNT(sGraniteCave), 12);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_GRANITE_CAVE_STEVENS_ROOM), MAP_NUM(MAP_GRANITE_CAVE_STEVENS_ROOM)), sGraniteCave, ARRAY_COUNT(sGraniteCave), 12);
}

TEST("Encounter odds: the sea fishing tables to Brawly are locked (26% the two commons, 16% the rest)")
{
    ExpectFishingTable(MAP_GROUP(MAP_ROUTE109), MAP_NUM(MAP_ROUTE109), sRoute109Fish, ARRAY_COUNT(sRoute109Fish), 9);
    ExpectFishingTable(MAP_GROUP(MAP_SLATEPORT_CITY), MAP_NUM(MAP_SLATEPORT_CITY), sSlateportFish, ARRAY_COUNT(sSlateportFish), 9);
    ExpectFishingTable(MAP_GROUP(MAP_DEWFORD_TOWN), MAP_NUM(MAP_DEWFORD_TOWN), sDewfordFish, ARRAY_COUNT(sDewfordFish), 12);
    ExpectFishingTable(MAP_GROUP(MAP_ROUTE106), MAP_NUM(MAP_ROUTE106), sRoute106Fish, ARRAY_COUNT(sRoute106Fish), 12);
    ExpectFishingTable(MAP_GROUP(MAP_ROUTE107), MAP_NUM(MAP_ROUTE107), sRoute107Fish, ARRAY_COUNT(sRoute107Fish), 12);
}

// Pokémon Emerald Champions: the Petal Grotto (Roxanne split), list C the owner picked on 30 Nov 2026:
// meadow grazers at level 22, 10% the two commons and 8% the rest.
static const struct ExpectedOdds sPetalGrotto[] =
{
    {SPECIES_PHANPY, 10},
    {SPECIES_SKIDDO, 10},
    {SPECIES_DEERLING, 8},
    {SPECIES_BOUFFALANT, 8},
    {SPECIES_TAUROS, 8},
    {SPECIES_MILTANK, 8},
    {SPECIES_SMOLIV, 8},
    {SPECIES_MUDBRAY, 8},
    {SPECIES_BOUNSWEET, 8},
    {SPECIES_SUNKERN, 8},
    {SPECIES_GIRAFARIG, 8},
    {SPECIES_LECHONK, 8},
};

TEST("Encounter odds: the Petal Grotto has its locked meadow table")
{
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_ROUTE104_PETAL_GROTTO), MAP_NUM(MAP_ROUTE104_PETAL_GROTTO)), sPetalGrotto, ARRAY_COUNT(sPetalGrotto), 14);
}

// Pokémon Emerald Champions: the Wattson split's tables (the owner's tier list, 30 Nov 2026: every
// Pokémon of B tier or higher is catchable before Wattson; C tier only as 4% unlucky picks).
static const struct ExpectedOdds sRoute116[] =
{
    {SPECIES_MACHOP, 10}, {SPECIES_TIMBURR, 10},
    {SPECIES_HAWLUCHA, 9}, {SPECIES_TYROGUE, 9}, {SPECIES_RIOLU, 9}, {SPECIES_MIENFOO, 9},
    {SPECIES_CRABRAWLER, 9}, {SPECIES_MANKEY, 9}, {SPECIES_SCRAGGY, 9}, {SPECIES_THROH, 9},
    {SPECIES_PANCHAM, 4}, {SPECIES_FARFETCHD_GALAR, 4},
};

static const struct ExpectedOdds sRusturfTunnel[] =
{
    {SPECIES_SANDSHREW, 10}, {SPECIES_SANDILE, 10},
    {SPECIES_GLIGAR, 9}, {SPECIES_TIRTOUGA, 9}, {SPECIES_AMAURA, 9}, {SPECIES_LARVITAR, 9},
    {SPECIES_SWINUB, 9}, {SPECIES_DRILBUR, 9}, {SPECIES_DIGLETT, 9}, {SPECIES_TRAPINCH, 9},
    {SPECIES_BALTOY, 4}, {SPECIES_EKANS, 4},
};

static const struct ExpectedOdds sRoute117[] =
{
    {SPECIES_YANMA, 10}, {SPECIES_POOCHYENA, 10},
    {SPECIES_MAGNEMITE, 9}, {SPECIES_GOSSIFLEUR, 9}, {SPECIES_VOLBEAT, 9}, {SPECIES_ILLUMISE, 9},
    {SPECIES_NICKIT, 9}, {SPECIES_SENTRET, 9}, {SPECIES_SEVIPER, 9}, {SPECIES_SKORUPI, 9},
    {SPECIES_PIDGEY, 4}, {SPECIES_HOOTHOOT, 4},
};

static const struct ExpectedOdds sRoute117Pond[] =
{
    {SPECIES_TYMPOLE, 26}, {SPECIES_KRABBY, 26},
    {SPECIES_POLIWAG, 16}, {SPECIES_GOLDEEN, 16}, {SPECIES_BARBOACH, 16},
};

// Route 109's Rock Smash rocks open with Brawly's badge, so these sea animals come before Surf.
static const struct ExpectedOdds sRoute109Rocks[] =
{
    {SPECIES_STARYU, 20}, {SPECIES_SHELLDER, 20}, {SPECIES_SPHEAL, 20}, {SPECIES_BINACLE, 20}, {SPECIES_CORSOLA, 20},
};

TEST("Encounter odds: the Wattson split's tables are locked (10% the commons, 9% the rest, 4% the unlucky ones)")
{
    const struct WildEncounterTypes *types = GetTables(MAP_GROUP(MAP_ROUTE109), MAP_NUM(MAP_ROUTE109));

    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_ROUTE116), MAP_NUM(MAP_ROUTE116)), sRoute116, ARRAY_COUNT(sRoute116), 16);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_RUSTURF_TUNNEL), MAP_NUM(MAP_RUSTURF_TUNNEL)), sRusturfTunnel, ARRAY_COUNT(sRusturfTunnel), 17);
    ExpectLandTable(GetLandTable(MAP_GROUP(MAP_ROUTE117), MAP_NUM(MAP_ROUTE117)), sRoute117, ARRAY_COUNT(sRoute117), 18);
    ExpectFishingTable(MAP_GROUP(MAP_ROUTE117), MAP_NUM(MAP_ROUTE117), sRoute117Pond, ARRAY_COUNT(sRoute117Pond), 18);
    EXPECT(types != NULL);
    ExpectTable(types->rockSmashMonsInfo, NUM_ROCK_SMASH_MONS_ENCOUNTER_SLOTS, sRoute109Rocks, ARRAY_COUNT(sRoute109Rocks), 14);
}

// Pokémon Emerald Champions: the owner's rule (30 Nov 2026) that wild Pokémon are at most 60% of the
// level cap of their split, rounded down: 7 before the first boss (cap 12), 9 in the museum split (16),
// 12 to Brawly (20), 14 to Roxanne (24), 18 to Wattson (30).
