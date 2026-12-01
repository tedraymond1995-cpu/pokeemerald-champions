#ifndef GUARD_BATTLE_AI_RUN_AND_BUN_H
#define GUARD_BATTLE_AI_RUN_AND_BUN_H

// Pokémon Emerald Champions: Run & Bun's move-scoring AI (src/battle_ai_run_and_bun.c).
bool32 AI_RunAndBunTargetsPartner(enum Move move);
s32 AI_RunAndBun(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, s32 score);

#endif // GUARD_BATTLE_AI_RUN_AND_BUN_H
