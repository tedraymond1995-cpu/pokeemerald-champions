// Pokémon Emerald Champions: the honey tree pool (src/honey_trees.c).
// Trees never give a family the player has caught, and the prizes only come once Brawly is beaten.
#include "global.h"
#include "event_data.h"
#include "honey_trees.h"
#include "pokedex.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/honey_trees.h"

static const u16 sStinkers[] = { SPECIES_BURMY, SPECIES_CHERUBI, SPECIES_SUNKERN, SPECIES_LEDYBA, SPECIES_SPINARAK, SPECIES_SKWOVET };
static const u16 sMiddles[] = { SPECIES_AIPOM, SPECIES_MUNCHLAX, SPECIES_PACHIRISU };
static const u16 sPrizes[] = { SPECIES_HERACROSS, SPECIES_PINSIR, SPECIES_ZANGOOSE, SPECIES_SCYTHER };

static void ResetHoneyTreeState(bool32 beatBrawly)
{
    memset(gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    if (beatBrawly)
        FlagSet(HONEY_TREE_PRIZE_FLAG);
    else
        FlagClear(HONEY_TREE_PRIZE_FLAG);
}

static void SetCaught(u32 species)
{
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
}

static bool32 IsIn(u32 species, const u16 *list, u32 count)
{
    u32 i;
    for (i = 0; i < count; i++)
    {
        if (list[i] == species)
            return TRUE;
    }
    return FALSE;
}

// Counts how often each listed Pokémon comes in 2,000 shakes; fails on anything else.
static void Shake(u32 *seen, const u16 *list, u32 count)
{
    u32 i, j;
    for (i = 0; i < 2000; i++)
    {
        u32 species = ChooseHoneyTreeSpecies(HONEY_TREE_TABLE_SHARED);
        for (j = 0; j < count; j++)
        {
            if (list[j] == species)
            {
                seen[j]++;
                break;
            }
        }
        EXPECT_LT(j, count);
    }
}

TEST("Honey trees: before Brawly a tree gives stinkers and middle ones, never a prize")
{
    u16 pool[ARRAY_COUNT(sStinkers) + ARRAY_COUNT(sMiddles)];
    u32 seen[ARRAY_COUNT(pool)] = {0};
    u32 i;

    ResetHoneyTreeState(FALSE);
    memcpy(pool, sStinkers, sizeof(sStinkers));
    memcpy(pool + ARRAY_COUNT(sStinkers), sMiddles, sizeof(sMiddles));
    Shake(seen, pool, ARRAY_COUNT(pool));
    for (i = 0; i < ARRAY_COUNT(pool); i++)
        EXPECT_GT(seen[i], 0);
}

TEST("Honey trees: once Brawly is beaten the prizes join the pool")
{
    u32 seen[ARRAY_COUNT(sPrizes)] = {0};
    u32 i;

    ResetHoneyTreeState(TRUE);
    // With every other family caught, only the prizes are left.
    for (i = 0; i < ARRAY_COUNT(sStinkers); i++)
        SetCaught(sStinkers[i]);
    for (i = 0; i < ARRAY_COUNT(sMiddles); i++)
        SetCaught(sMiddles[i]);
    Shake(seen, sPrizes, ARRAY_COUNT(sPrizes));
    for (i = 0; i < ARRAY_COUNT(sPrizes); i++)
        EXPECT_GT(seen[i], 0);
}

TEST("Honey trees: a family caught in any form never comes from a tree again")
{
    u32 i, species = 0, blocked = 0;

    PARAMETRIZE { species = SPECIES_SNORLAX;  blocked = SPECIES_MUNCHLAX; } // an evolved form counts
    PARAMETRIZE { species = SPECIES_MOTHIM;   blocked = SPECIES_BURMY; }
    PARAMETRIZE { species = SPECIES_KLEAVOR;  blocked = SPECIES_SCYTHER; }
    PARAMETRIZE { species = SPECIES_SUNKERN;  blocked = SPECIES_SUNKERN; }

    ResetHoneyTreeState(TRUE);
    SetCaught(species);
    for (i = 0; i < 2000; i++)
        EXPECT_NE(ChooseHoneyTreeSpecies(HONEY_TREE_TABLE_SHARED), blocked);
}

TEST("Honey trees: catching the stinkers raises the odds of a prize")
{
    u32 i, prizesFirst = 0, prizesLater = 0;

    ResetHoneyTreeState(TRUE);
    for (i = 0; i < 4000; i++)
        prizesFirst += IsIn(ChooseHoneyTreeSpecies(HONEY_TREE_TABLE_SHARED), sPrizes, ARRAY_COUNT(sPrizes));
    for (i = 0; i < ARRAY_COUNT(sStinkers); i++)
        SetCaught(sStinkers[i]);
    for (i = 0; i < 4000; i++)
        prizesLater += IsIn(ChooseHoneyTreeSpecies(HONEY_TREE_TABLE_SHARED), sPrizes, ARRAY_COUNT(sPrizes));
    // About 10% (400) at first, about 36% (1,430) with the six stinkers caught.
    EXPECT_GT(prizesFirst, 300);
    EXPECT_LT(prizesFirst, 500);
    EXPECT_GT(prizesLater, 1250);
    EXPECT_LT(prizesLater, 1600);
}

TEST("Honey trees: with every open family caught a tree has nothing to give")
{
    u32 i;

    ResetHoneyTreeState(FALSE);
    for (i = 0; i < ARRAY_COUNT(sStinkers); i++)
        SetCaught(sStinkers[i]);
    for (i = 0; i < ARRAY_COUNT(sMiddles); i++)
        SetCaught(sMiddles[i]);
    EXPECT_EQ(ChooseHoneyTreeSpecies(HONEY_TREE_TABLE_SHARED), SPECIES_NONE);
    // After Brawly the prizes are still there.
    FlagSet(HONEY_TREE_PRIZE_FLAG);
    EXPECT(IsIn(ChooseHoneyTreeSpecies(HONEY_TREE_TABLE_SHARED), sPrizes, ARRAY_COUNT(sPrizes)));
}
