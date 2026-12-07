// Pokémon Emerald Champions: specials for the playtest setup (data/scripts/playtest.inc),
// which the debug menu and the playtest save (test/playtest_save.c) use.
#include "global.h"
#include "battle_setup.h"
#include "money.h"
#include "playtest.h"
#include "constants/opponents.h"

// Marks every trainer as beaten, so none of them battle when they see the player.
void Playtest_DefeatAllTrainers(void)
{
    u32 trainerId;

    // Pokémon Emerald Champions: the Champions' Hall leaders stay unbeaten so the post-game can be tested.
    static const u16 sChampionsHall[] = {
        TRAINER_AIDAN, TRAINER_DONNY, TRAINER_HENRY, TRAINER_JONAH, TRAINER_ROGER, TRAINER_ALEXA,
        TRAINER_CARLEE, TRAINER_HARRISON, TRAINER_CLARENCE, TRAINER_REED, TRAINER_TISHA, TRAINER_SANTIAGO,
        TRAINER_RICHARD, TRAINER_SUSIE, TRAINER_DARCY, TRAINER_JONATHAN,
    };

    for (trainerId = TRAINER_NONE + 1; trainerId < TRAINERS_COUNT; trainerId++)
        SetTrainerFlag(trainerId);
    for (trainerId = 0; trainerId < ARRAY_COUNT(sChampionsHall); trainerId++)
        ClearTrainerFlag(sChampionsHall[trainerId]);
}

void Playtest_SetMaxMoney(void)
{
    SetMoney(&gSaveBlock1Ptr->money, MAX_MONEY);
}
