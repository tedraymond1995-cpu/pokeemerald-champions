// Pokémon Emerald Champions: honey trees.
// Each honey tree is a one-time wild encounter that counts as its own area. The tree's script
// (data/scripts/honey_trees.inc and the tree's map) asks, puts the tree's table in VAR_0x8008,
// calls PickHoneyTreeMon, and only then sets the tree's flag and calls StartHoneyTreeBattle.
// The Pokémon is picked from the table by weight among the families the player has not caught;
// the prizes only join once Brawly is beaten. Its level is HONEY_TREE_CAP_PERCENT (60%) of the current
// level cap, rounded down, so a tree shaken later in the game gives a stronger Pokémon.
#include "global.h"
#include "battle_setup.h"
#include "caps.h"
#include "event_data.h"
#include "pokedex.h"
#include "pokemon.h"
#include "honey_trees.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "constants/honey_trees.h"
#include "constants/items.h"
#include "constants/species.h"

// A slot is one family. Its members are every species whose Pokédex "caught" flag counts as
// having that family: once any of them is caught (from a tree, the grass, a gift or by evolving),
// no tree gives that family again (the owner's rule: trees never repeat what you have had).
#define HONEY_TREE_FAMILY_SIZE 3

enum HoneyTreeTier
{
    HONEY_TREE_STINKER, // always in the pool
    HONEY_TREE_MIDDLE,  // always in the pool
    HONEY_TREE_PRIZE,   // only once Brawly is beaten (HONEY_TREE_PRIZE_FLAG)
};

struct HoneyTreeSlot
{
    u16 family[HONEY_TREE_FAMILY_SIZE]; // the first one is the Pokémon the tree gives
    u16 weight;                         // in tenths of a percent when every slot is open
    u8 tier;
};

struct HoneyTreeTable
{
    const struct HoneyTreeSlot *slots;
    u8 count;
};

// The shared table every tree uses. Nothing in it is in a grass or water table before the
// first boss, so a tree is a pool of its own. Weights add up to 1000: 12% for each stinker,
// 6% for each middle one and 2.5% for each prize. Slots that are closed (a prize before
// Brawly, or a family already caught) drop out, and the others share their odds.
static const struct HoneyTreeSlot sHoneyTreeSlots_Shared[] =
{
    { { SPECIES_BURMY,     SPECIES_WORMADAM, SPECIES_MOTHIM }, 120, HONEY_TREE_STINKER },
    { { SPECIES_CHERUBI,   SPECIES_CHERRIM },                  120, HONEY_TREE_STINKER },
    { { SPECIES_SUNKERN,   SPECIES_SUNFLORA },                 120, HONEY_TREE_STINKER },
    { { SPECIES_LEDYBA,    SPECIES_LEDIAN },                   120, HONEY_TREE_STINKER },
    { { SPECIES_SPINARAK,  SPECIES_ARIADOS },                  120, HONEY_TREE_STINKER },
    { { SPECIES_SKWOVET,   SPECIES_GREEDENT },                 120, HONEY_TREE_STINKER },
    { { SPECIES_AIPOM,     SPECIES_AMBIPOM },                   60, HONEY_TREE_MIDDLE },
    { { SPECIES_MUNCHLAX,  SPECIES_SNORLAX },                   60, HONEY_TREE_MIDDLE },
    { { SPECIES_PACHIRISU },                                    60, HONEY_TREE_MIDDLE },
    { { SPECIES_HERACROSS },                                    25, HONEY_TREE_PRIZE },
    { { SPECIES_PINSIR },                                       25, HONEY_TREE_PRIZE },
    { { SPECIES_ZANGOOSE },                                     25, HONEY_TREE_PRIZE },
    { { SPECIES_SCYTHER,   SPECIES_SCIZOR,   SPECIES_KLEAVOR },  25, HONEY_TREE_PRIZE },
};

static const struct HoneyTreeTable sHoneyTreeTables[HONEY_TREE_TABLE_COUNT] =
{
    [HONEY_TREE_TABLE_SHARED] = { sHoneyTreeSlots_Shared, ARRAY_COUNT(sHoneyTreeSlots_Shared) },
};

static bool32 IsHoneyTreeFamilyCaught(const struct HoneyTreeSlot *slot)
{
    u32 i;

    for (i = 0; i < HONEY_TREE_FAMILY_SIZE && slot->family[i] != SPECIES_NONE; i++)
    {
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(slot->family[i]), FLAG_GET_CAUGHT))
            return TRUE;
    }
    return FALSE;
}

static bool32 IsHoneyTreeSlotOpen(const struct HoneyTreeSlot *slot)
{
    if (slot->tier == HONEY_TREE_PRIZE && !FlagGet(HONEY_TREE_PRIZE_FLAG))
        return FALSE;
    return !IsHoneyTreeFamilyCaught(slot);
}

// The Pokémon a tree of this table would give now, or SPECIES_NONE when every open family
// has been caught.
u16 ChooseHoneyTreeSpecies(u32 tableId)
{
    const struct HoneyTreeTable *table;
    u32 i, roll, total = 0;

    if (tableId >= HONEY_TREE_TABLE_COUNT)
        tableId = HONEY_TREE_TABLE_SHARED;
    table = &sHoneyTreeTables[tableId];

    for (i = 0; i < table->count; i++)
    {
        if (IsHoneyTreeSlotOpen(&table->slots[i]))
            total += table->slots[i].weight;
    }
    if (total == 0)
        return SPECIES_NONE;

    roll = Random() % total;
    for (i = 0; i < table->count; i++)
    {
        if (!IsHoneyTreeSlotOpen(&table->slots[i]))
            continue;
        if (roll < table->slots[i].weight)
            return table->slots[i].family[0];
        roll -= table->slots[i].weight;
    }
    return SPECIES_NONE;
}

// Special: picks the tree's Pokémon (table in VAR_0x8008) into VAR_0x8009 and VAR_RESULT.
// SPECIES_NONE means nothing is left for this tree, so its script leaves it unshaken.
void PickHoneyTreeMon(void)
{
    gSpecialVar_0x8009 = ChooseHoneyTreeSpecies(gSpecialVar_0x8008);
    gSpecialVar_Result = gSpecialVar_0x8009;
}

static u8 GetHoneyTreeLevel(void)
{
    u32 levelCap = GetCurrentLevelCap();

    u32 level = levelCap * HONEY_TREE_CAP_PERCENT / 100;

    if (level < 2)
        return 2;
    return level;
}

// Special: starts the battle with the Pokémon PickHoneyTreeMon put in VAR_0x8009.
void StartHoneyTreeBattle(void)
{
    CreateScriptedWildMon(gSpecialVar_0x8009, GetHoneyTreeLevel(), ITEM_NONE);
    BattleSetup_StartScriptedWildBattle();
}
