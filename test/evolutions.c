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

// Only the approved cases changed: the other held evolution items wait for the owner's go-ahead.
TEST("Evolutions: other held evolution items still can't be used from the bag")
{
    u32 item = 0;

    PARAMETRIZE { item = ITEM_METAL_COAT; }
    PARAMETRIZE { item = ITEM_RAZOR_CLAW; }
    PARAMETRIZE { item = ITEM_MAGMARIZER; }

    EXPECT(GetItemFieldFunc(item) != ItemUseOutOfBattle_EvolutionStone);
}
