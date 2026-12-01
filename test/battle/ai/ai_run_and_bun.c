#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

// Pokémon Emerald Champions: tests for the Run & Bun trainer AI (AI_FLAG_RUN_AND_BUN, src/battle_ai_run_and_bun.c).
// The rules are written out for players in docs/champions/ai.md.
// In tests an unforced roll takes its highest value, so RB_Chance() is FALSE unless the test rolls it.

AI_SINGLE_BATTLE_TEST("Run & Bun AI: the highest-damage move gets +8 (the 20% roll)")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_BULBASAUR) { Level(50); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_CHARMANDER) { Level(5); Moves(MOVE_TACKLE, MOVE_EMBER); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE);
               SCORE_EQ_VAL(opponent, MOVE_EMBER, AI_SCORE_DEFAULT + 8);
               SCORE_EQ_VAL(opponent, MOVE_TACKLE, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: the highest-damage move gets +6 80% of the time")
{
    PASSES_RANDOMLY(80, 100, RNG_AI_RUN_AND_BUN);
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_BULBASAUR) { Level(50); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_CHARMANDER) { Level(5); Moves(MOVE_TACKLE, MOVE_EMBER); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_EQ_VAL(opponent, MOVE_EMBER, AI_SCORE_DEFAULT + 6); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: a kill gets +6 when faster and +3 when slower")
{
    u32 speed, bonus;
    PARAMETRIZE { speed = 100; bonus = 6; }
    PARAMETRIZE { speed = 1;   bonus = 3; }
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(50); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ZIGZAGOON) { Speed(speed); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_EQ_VAL(opponent, MOVE_TACKLE, AI_SCORE_DEFAULT + 8 + bonus); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: setup moves get +6, but never when the foe can KO first")
{
    u32 hp;
    PARAMETRIZE { hp = 400; }
    PARAMETRIZE { hp = 1; }
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_SCYTHER) { HP(hp); MaxHP(400); Speed(100); Moves(MOVE_SWORDS_DANCE, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE);
               if (hp == 400) SCORE_EQ_VAL(opponent, MOVE_SWORDS_DANCE, AI_SCORE_DEFAULT + 6);
               else           SCORE_LT_VAL(opponent, MOVE_SWORDS_DANCE, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: Protect gets -1 on the turn the mon comes out in singles")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_PROTECT, MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_EQ_VAL(opponent, MOVE_PROTECT, AI_SCORE_DEFAULT + 5); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: Fake Out gets +9 on the first turn out only")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Level(50); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MEOWTH) { Level(5); Moves(MOVE_FAKE_OUT, MOVE_BODY_SLAM); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_GT(opponent, MOVE_FAKE_OUT, MOVE_BODY_SLAM); }
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_LT(opponent, MOVE_FAKE_OUT, MOVE_BODY_SLAM); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: after a KO it sends the mon that is faster and OHKOs, not the first in the party")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { HP(20); Speed(50); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_ZIGZAGOON) { HP(1); Speed(1); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_SLOWPOKE) { Speed(1); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_JOLTEON) { Speed(100); Moves(MOVE_THUNDERBOLT); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); EXPECT_SEND_OUT(opponent, 2); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: it never switches while it has a usable move")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_GOLEM) { Level(50); Speed(1); Moves(MOVE_ROCK_SLIDE); }
        OPPONENT(SPECIES_SCYTHER) { Level(20); Speed(100); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_SKARMORY) { Level(50); Speed(100); Moves(MOVE_STEEL_WING); }
    } WHEN {
        TURN { MOVE(player, MOVE_ROCK_SLIDE); EXPECT_MOVE(opponent, MOVE_SCRATCH); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: hard switch half the time when every move is useless")
{
    PASSES_RANDOMLY(50, 100, RNG_AI_SWITCH_ALL_SCORES_BAD);
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_GOLEM) { Level(50); Speed(1); Moves(MOVE_ROCK_SLIDE); }
        OPPONENT(SPECIES_SCYTHER) { Level(20); Speed(100); Moves(MOVE_SWORDS_DANCE); }
        OPPONENT(SPECIES_SKARMORY) { Level(50); Speed(100); Moves(MOVE_STEEL_WING); }
    } WHEN {
        TURN { MOVE(player, MOVE_ROCK_SLIDE); EXPECT_SWITCH(opponent, 1); }
    }
}

AI_DOUBLE_BATTLE_TEST("Run & Bun AI: no hard switch in doubles")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_GOLEM) { Level(50); Speed(1); Moves(MOVE_ROCK_SLIDE); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SCYTHER) { Level(20); Speed(100); Moves(MOVE_SWORDS_DANCE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(3); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SKARMORY) { Level(50); Speed(100); Moves(MOVE_STEEL_WING); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_ROCK_SLIDE); MOVE(playerRight, MOVE_CELEBRATE); EXPECT_MOVE(opponentLeft, MOVE_SWORDS_DANCE); }
    }
}

// Pokémon Emerald Champions: the four rules that make this AI smarter than Run & Bun's.

AI_DOUBLE_BATTLE_TEST("Run & Bun AI (smarter): in doubles a hit gets +4 when the partner's hit finishes the same target")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { HP(70); Speed(1); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_DRATINI) { Speed(3); Moves(MOVE_DRAGON_RAGE); }
        OPPONENT(SPECIES_DRATINI) { Speed(4); Moves(MOVE_DRAGON_RAGE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_CELEBRATE);
               SCORE_EQ_VAL(opponentLeft, MOVE_DRAGON_RAGE, AI_SCORE_DEFAULT + 8 + 4, target:playerLeft);
               SCORE_EQ_VAL(opponentLeft, MOVE_DRAGON_RAGE, AI_SCORE_DEFAULT + 8, target:playerRight); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI (smarter): a kill with a drawback gets -3 when a clean move also kills")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(1); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MACHAMP) { Speed(100); Moves(MOVE_CLOSE_COMBAT, MOVE_BODY_SLAM); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE);
               SCORE_EQ_VAL(opponent, MOVE_BODY_SLAM, AI_SCORE_DEFAULT + 8 + 6);
               SCORE_EQ_VAL(opponent, MOVE_CLOSE_COMBAT, AI_SCORE_DEFAULT + 8 + 6 - 3); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI (smarter): a hit stopped by Focus Sash gets +2, and a multi-hit move that breaks it counts as a kill")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Level(5); Speed(1); Item(ITEM_FOCUS_SASH); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MACHAMP) { Speed(100); Moves(MOVE_BODY_SLAM, MOVE_DOUBLE_KICK); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE);
               SCORE_EQ_VAL(opponent, MOVE_BODY_SLAM, AI_SCORE_DEFAULT + 8 + 2);
               SCORE_EQ_VAL(opponent, MOVE_DOUBLE_KICK, AI_SCORE_DEFAULT + 8 + 6); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI (smarter): a switch-in your priority move OHKOs counts as slower")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_DRAGONITE) { HP(20); Speed(50); Moves(MOVE_EXTREME_SPEED); }
        OPPONENT(SPECIES_ZIGZAGOON) { HP(1); Speed(1); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_JOLTEON) { HP(10); Speed(100); Moves(MOVE_THUNDERBOLT); }
        OPPONENT(SPECIES_SNORLAX) { Speed(1); Moves(MOVE_BODY_SLAM); }
    } WHEN {
        TURN { MOVE(player, MOVE_EXTREME_SPEED); EXPECT_SEND_OUT(opponent, 2); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: with Contrary, Leaf Storm that is not the highest damage move is scored like Nasty Plot")
{
    enum Ability ability; u32 bonus;
    PARAMETRIZE { ability = ABILITY_CONTRARY; bonus = 8; }
    PARAMETRIZE { ability = ABILITY_OVERGROW; bonus = 0; }
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_CHARIZARD) { Speed(1); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SERPERIOR) { Ability(ability); Speed(100); Moves(MOVE_LEAF_STORM, MOVE_BODY_SLAM); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_EQ_VAL(opponent, MOVE_LEAF_STORM, AI_SCORE_DEFAULT + bonus); }
    }
}

AI_SINGLE_BATTLE_TEST("Run & Bun AI: Counter gets +2 when Sturdy at full HP stops a physical KO")
{
    u32 hp; s32 expected;
    PARAMETRIZE { hp = 100; expected = AI_SCORE_DEFAULT + 8; }
    PARAMETRIZE { hp = 99;  expected = AI_SCORE_DEFAULT + 6 - 20; }
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_MACHAMP) { Level(100); Speed(100); Moves(MOVE_CLOSE_COMBAT); }
        OPPONENT(SPECIES_GEODUDE) { Level(20); Ability(ABILITY_STURDY); HP(hp); MaxHP(100); Speed(1); Moves(MOVE_COUNTER, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CLOSE_COMBAT); SCORE_EQ_VAL(opponent, MOVE_COUNTER, expected); }
    }
}

AI_DOUBLE_BATTLE_TEST("Run & Bun AI: Fling with a Salac Berry at its partner gets 12 into a Weakness Policy, else 9")
{
    enum Item partnerItem; u32 bonus;
    PARAMETRIZE { partnerItem = ITEM_WEAKNESS_POLICY; bonus = 12; }
    PARAMETRIZE { partnerItem = ITEM_NONE; bonus = 9; }
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_SALAC_BERRY); Moves(MOVE_FLING, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ESPEON) { Item(partnerItem); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_CELEBRATE);
               SCORE_EQ_VAL(opponentLeft, MOVE_FLING, AI_SCORE_DEFAULT + bonus, target:opponentRight); }
    }
}

AI_DOUBLE_BATTLE_TEST("Run & Bun AI: Shadow Sneak into its partner's Weakness Policy scores 12 when super effective")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_RUN_AND_BUN | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(5); Moves(MOVE_SHADOW_SNEAK, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ESPEON) { Item(ITEM_WEAKNESS_POLICY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_CELEBRATE);
               SCORE_EQ_VAL(opponentLeft, MOVE_SHADOW_SNEAK, AI_SCORE_DEFAULT + 12, target:opponentRight); }
    }
}
