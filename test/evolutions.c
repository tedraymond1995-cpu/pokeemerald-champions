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
TEST("Evolutions: every Salandit is female and becomes Salazzle at level 33")
{
    u32 personality;
    struct Pokemon mon;

    for (personality = 0; personality < 256; personality++)
    {
        CreateMon(&mon, SPECIES_SALANDIT, 32, personality, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetMonGender(&mon), MON_FEMALE);
        EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
        CreateMon(&mon, SPECIES_SALANDIT, 33, personality, OTID_STRUCT_PLAYER_ID);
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
