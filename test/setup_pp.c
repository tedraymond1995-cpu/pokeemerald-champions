#include "global.h"
#include "test/test.h"
#include "malloc.h"
#include "data.h"
#include "move.h"
#include "pokemon.h"
#include "trainer_util.h"

// Pokémon Emerald Champions: setup moves have 1 PP (+2 or more) or 2 PP (+1) (docs/champions/setup_moves.md).

TEST("Setup moves that raise a stat by 2 or more have 1 PP")
{
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_SWORDS_DANCE, TRUE), 1);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_NASTY_PLOT, TRUE), 1);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_SHELL_SMASH, TRUE), 1);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_BELLY_DRUM, TRUE), 1);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_TAIL_GLOW, TRUE), 1);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_IRON_DEFENSE, TRUE), 1);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_AGILITY, TRUE), 1);
}

TEST("Tailwind and Trick Room count as setup moves with 1 PP")
{
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_TAILWIND, TRUE), 1);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_TRICK_ROOM, TRUE), 1);
    EXPECT(IsChampionsSetupMove(MOVE_TAILWIND));
    EXPECT(IsChampionsSetupMove(MOVE_TRICK_ROOM));
}

TEST("Setup moves that raise stats by 1 have 2 PP")
{
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_DRAGON_DANCE, TRUE), 2);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_CALM_MIND, TRUE), 2);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_BULK_UP, TRUE), 2);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_QUIVER_DANCE, TRUE), 2);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_HOWL, TRUE), 2);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_GROWTH, TRUE), 2);
}

TEST("Moves that aren't setup moves keep their PP")
{
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_TACKLE, TRUE), 35);
    EXPECT_EQ(GetMovePPWithSetupRule(MOVE_PROTECT, TRUE), 10);
    EXPECT(!IsChampionsSetupMove(MOVE_FOCUS_ENERGY));
    EXPECT(!IsChampionsSetupMove(MOVE_SKETCH));
    EXPECT(IsChampionsSetupMove(MOVE_SWORDS_DANCE));
}

TEST("A trainer Pokémon's Setup PP line gives each setup move that much PP")
{
    struct Pokemon *mon = Alloc(sizeof(struct Pokemon));
    struct TrainerMon trainerMon = {0};
    struct TrainerGenerator gen = {0};
    trainerMon.species = SPECIES_SCYTHER;
    trainerMon.lvl = 50;
    trainerMon.moves[0] = MOVE_SWORDS_DANCE;
    trainerMon.moves[1] = MOVE_X_SCISSOR;
    trainerMon.setupPP = 3;
    trainerMon.ball = POKEBALL_COUNT;
    trainerMon.gender = TRAINER_MON_RANDOM_GENDER;
    gen.otID = OTID_STRUCT_RANDOM_NO_SHINY;
    GenerateMonFromTrainerMon(mon, &trainerMon, &gen);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PP1), 3);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PP2), GetMovePP(MOVE_X_SCISSOR));
    Free(mon);
}
