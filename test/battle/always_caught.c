// Pokémon Emerald Champions: the wild Pokémon that always hold a Rare Candy (Zigzagoon, Linoone and
// their Galarian forms) are always caught, by any ball, so players who are not doing a Nuzlocke can
// farm the candies.
#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    // Without the rule, these throws fail: full HP, a high level and the worst shake roll.
    ASSUME(gSpeciesInfo[SPECIES_ZIGZAGOON].catchRate == 255);
    ASSUME(gSpeciesInfo[SPECIES_WURMPLE].catchRate == 255);
}

WILD_BATTLE_TEST("Always caught: a wild Zigzagoon or Linoone, Hoenn or Galarian, is caught by any ball at any level")
{
    u32 species = 0, item = 0, level = 0;

    PARAMETRIZE { species = SPECIES_ZIGZAGOON; item = ITEM_POKE_BALL; level = 100; }
    PARAMETRIZE { species = SPECIES_LINOONE; item = ITEM_POKE_BALL; level = 100; }
    PARAMETRIZE { species = SPECIES_ZIGZAGOON_GALAR; item = ITEM_POKE_BALL; level = 100; }
    PARAMETRIZE { species = SPECIES_LINOONE_GALAR; item = ITEM_POKE_BALL; level = 100; }
    PARAMETRIZE { species = SPECIES_LINOONE; item = ITEM_GREAT_BALL; level = 40; }
    PARAMETRIZE { species = SPECIES_ZIGZAGOON; item = ITEM_PREMIER_BALL; level = 13; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Level(level); }
    } WHEN {
        TURN { USE_ITEM(player, item, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
    } THEN {
        // The caught Pokémon joins the party, and it kept its Rare Candy.
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), species);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_RARE_CANDY);
    }
}

WILD_BATTLE_TEST("Always caught: the same throw fails on other wild Pokémon")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WURMPLE) { Level(100); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_POKE_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_NONE);
    }
}
