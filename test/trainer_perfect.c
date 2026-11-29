#include "global.h"
#include "test/test.h"
#include "data.h"
#include "malloc.h"
#include "pokemon.h"
#include "trainer_util.h"
#include "constants/moves.h"

// Pokémon Emerald Champions: trainer Pokémon get 31 IVs and a fitting nature (docs/champions/trainers.md).

static void MakeTrainerMon(struct Pokemon *mon, enum Species species, enum Move move1, enum Move move2, u32 iv, u32 nature)
{
    struct TrainerMon trainerMon = {0};
    struct TrainerGenerator gen = {0};
    trainerMon.species = species;
    trainerMon.lvl = 50;
    trainerMon.moves[0] = move1;
    trainerMon.moves[1] = move2;
    trainerMon.iv = iv;
    trainerMon.nature = nature;
    trainerMon.ball = POKEBALL_COUNT;
    trainerMon.gender = TRAINER_MON_RANDOM_GENDER;
    gen.otID = OTID_STRUCT_RANDOM_NO_SHINY;
    GenerateMonFromTrainerMon(mon, &trainerMon, &gen);
}

TEST("Trainer Pokémon get 31 IVs whatever their IVs line says")
{
    struct Pokemon *mon = Alloc(sizeof(struct Pokemon));
    MakeTrainerMon(mon, SPECIES_ZIGZAGOON, MOVE_TACKLE, MOVE_NONE, TRAINER_PARTY_IVS(6, 0, 12, 3, 31, 9), NATURE_HARDY);
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        EXPECT_EQ(GetMonData(mon, MON_DATA_HP_IV + stat), 31);
    Free(mon);
}

TEST("A Trick Room trainer Pokémon keeps 0 Speed IVs")
{
    struct Pokemon *mon = Alloc(sizeof(struct Pokemon));
    MakeTrainerMon(mon, SPECIES_SLOWPOKE, MOVE_WATER_GUN, MOVE_NONE, TRAINER_PARTY_IVS(31, 31, 31, 0, 31, 31), NATURE_QUIET);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPEED_IV), 0);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP_IV), 31);
    EXPECT_EQ(GetNatureFromPersonality(GetMonData(mon, MON_DATA_PERSONALITY)), NATURE_QUIET);
    Free(mon);
}

TEST("Trainer Pokémon without a nature get one that fits their moves")
{
    enum Species species;
    enum Move move1, move2;
    u32 nature;
    PARAMETRIZE { species = SPECIES_ZIGZAGOON; move1 = MOVE_TACKLE;       move2 = MOVE_NONE;        nature = NATURE_ADAMANT; }
    PARAMETRIZE { species = SPECIES_ZIGZAGOON; move1 = MOVE_WATER_GUN;    move2 = MOVE_NONE;        nature = NATURE_MODEST; }
    PARAMETRIZE { species = SPECIES_ALAKAZAM;  move1 = MOVE_PSYCHIC;      move2 = MOVE_FIRE_PUNCH;  nature = NATURE_MILD; }    // SpA higher, Def lower
    PARAMETRIZE { species = SPECIES_MAGNEZONE; move1 = MOVE_THUNDERBOLT;  move2 = MOVE_GYRO_BALL;   nature = NATURE_RASH; }    // SpA higher, SpD lower
    PARAMETRIZE { species = SPECIES_RHYPERIOR; move1 = MOVE_EARTHQUAKE;   move2 = MOVE_FLAMETHROWER; nature = NATURE_NAUGHTY; } // Atk higher, SpD lower
    PARAMETRIZE { species = SPECIES_MACHAMP;   move1 = MOVE_CROSS_CHOP;   move2 = MOVE_FLAMETHROWER; nature = NATURE_LONELY; } // Atk higher, Def lower
    PARAMETRIZE { species = SPECIES_BLISSEY;   move1 = MOVE_SOFT_BOILED;  move2 = MOVE_TOXIC;       nature = NATURE_BOLD; }   // Def 10 lower than SpD 135
    PARAMETRIZE { species = SPECIES_SKARMORY;  move1 = MOVE_SPIKES;       move2 = MOVE_ROOST;       nature = NATURE_CALM; }   // SpD 70 lower than Def 140
    struct Pokemon *mon = Alloc(sizeof(struct Pokemon));
    MakeTrainerMon(mon, species, move1, move2, 0, NATURE_HARDY);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HIDDEN_NATURE), nature);
    Free(mon);
}
