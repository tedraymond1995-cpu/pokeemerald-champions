// Pokémon Emerald Champions: Run & Bun's move-scoring AI (AI_FLAG_RUN_AND_BUN).
//
// Rebuilt from the community's Run & Bun AI document (v1.07, by Croven). Every move gets a score and
// the AI uses the highest one; ties are broken at random. Scores here are added on top of
// AI_SCORE_DEFAULT, so "+6" in the document is AI_SCORE_DEFAULT + 6 in the game. AI_FLAG_CHECK_BAD_MOVE
// runs first and takes useless moves out (Stealth Rock already up, paralysing a paralysed target ...).
// The player-facing write-up of these rules is docs/champions/ai.md: keep the two in step.
//
// Terms used below, as in the document:
//   faster      the AI's Speed is higher than or equal to the target's (it counts speed ties as faster)
//   kills       the move's rolled damage this turn is at least the target's HP
//   can KO AI   one of the target's moves does at least the AI's HP on its highest roll, and the AI
//               has no Sturdy or Focus Sash at full HP to survive it
//   incapacitated  asleep or frozen with no way out, recharging, or loafing with Truant

#include "global.h"
#include "battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_ai_run_and_bun.h"
#include "battle_util.h"
#include "random.h"
#include "constants/abilities.h"
#include "constants/battle_ai.h"
#include "constants/battle_move_effects.h"
#include "constants/hold_effects.h"
#include "constants/moves.h"

#define RB_NEVER (-20) // the document's "never used"

static bool32 RB_Chance(u32 percent)
{
    return RandomUniform(RNG_AI_RUN_AND_BUN, 0, 99) < percent;
}

static bool32 RB_IsFaster(enum BattlerId battlerAtk, enum BattlerId battlerDef)
{
    return AI_IsFaster(battlerAtk, battlerDef, MOVE_NONE, MOVE_NONE, DONT_CONSIDER_PRIORITY);
}

static u32 RB_HpPercent(enum BattlerId battler)
{
    if (gBattleMons[battler].maxHP == 0)
        return 0;
    return gBattleMons[battler].hp * 100 / gBattleMons[battler].maxHP;
}

// Damaging moves the document leaves out of the "highest damage" comparison.
static bool32 RB_IsSpecialDamagingMove(enum Move move)
{
    switch (GetMoveEffect(move))
    {
    case EFFECT_FINAL_GAMBIT:
    case EFFECT_ROLLOUT:
    case EFFECT_FUTURE_SIGHT:
        return TRUE;
    default:
        break;
    }
    if (IsExplosionMove(move) || move == MOVE_MISTY_EXPLOSION || move == MOVE_RELIC_SONG || move == MOVE_METEOR_BEAM)
        return TRUE;
    if (MoveHasAdditionalEffect(move, MOVE_EFFECT_WRAP))
        return TRUE;
    return FALSE;
}

static bool32 RB_IsDamagingMove(enum Move move)
{
    return move != MOVE_NONE && !IsBattleMoveStatus(move);
}

static u32 RB_RolledDamage(enum BattlerId battlerAtk, enum BattlerId battlerDef, u32 moveIndex)
{
    return gAiLogicData->simulatedDmg[battlerAtk][battlerDef][moveIndex].random;
}

static bool32 RB_MoveKills(enum BattlerId battlerAtk, enum BattlerId battlerDef, u32 moveIndex)
{
    enum Move move = gBattleMons[battlerAtk].moves[moveIndex];

    if (!RB_IsDamagingMove(move) || IsExplosionMove(move) || GetMoveEffect(move) == EFFECT_FINAL_GAMBIT || GetMoveEffect(move) == EFFECT_ROLLOUT)
        return FALSE;
    if (RB_RolledDamage(battlerAtk, battlerDef, moveIndex) < gBattleMons[battlerDef].hp)
        return FALSE;
    return !CanEndureHit(battlerAtk, battlerDef, move);
}

// Pokémon Emerald Champions "smarter" rule 2: a drawback is recoil, lowering its own stats, or recharging.
static bool32 RB_MoveHasDrawback(enum Move move)
{
    u32 i;
    enum BattleMoveEffects effect = GetMoveEffect(move);

    if (effect == EFFECT_RECOIL || effect == EFFECT_MAX_HP_50_RECOIL || effect == EFFECT_CHLOROBLAST)
        return TRUE;
    for (i = 0; i < GetMoveAdditionalEffectCount(move); i++)
    {
        const struct AdditionalEffect *additional = GetMoveAdditionalEffectById(move, i);
        if (additional->self && (additional->moveEffect == MOVE_EFFECT_STAT_MINUS || additional->moveEffect == MOVE_EFFECT_RECHARGE))
            return TRUE;
    }
    return FALSE;
}

// Pokémon Emerald Champions "smarter" rule 2: another move without a drawback also kills.
static bool32 RB_HasCleanKill(enum BattlerId battlerAtk, enum BattlerId battlerDef, u32 skipIndex)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move other = gBattleMons[battlerAtk].moves[i];
        if (i == skipIndex || gBattleMons[battlerAtk].pp[i] == 0 || RB_MoveHasDrawback(other))
            continue;
        if (RB_MoveKills(battlerAtk, battlerDef, i))
            return TRUE;
    }
    return FALSE;
}

// Pokémon Emerald Champions "smarter" rule 3: the hit would KO, but a full-HP Focus Sash or Sturdy stops it.
static bool32 RB_KillStoppedByEndure(enum BattlerId battlerAtk, enum BattlerId battlerDef, u32 moveIndex)
{
    enum Move move = gBattleMons[battlerAtk].moves[moveIndex];

    if (!RB_IsDamagingMove(move) || IsExplosionMove(move) || GetMoveEffect(move) == EFFECT_FINAL_GAMBIT || GetMoveEffect(move) == EFFECT_ROLLOUT)
        return FALSE;
    return RB_RolledDamage(battlerAtk, battlerDef, moveIndex) >= gBattleMons[battlerDef].hp && CanEndureHit(battlerAtk, battlerDef, move);
}

// Pokémon Emerald Champions "smarter" rule 1: in doubles, this hit doesn't KO the target alone, but it does
// together with the partner's best hit on the same target.
static bool32 RB_PartnerFinishes(enum BattlerId battlerAtk, enum BattlerId battlerDef, u32 moveIndex)
{
    enum BattlerId partner;
    u32 i, best = 0, mine;

    if (!IsDoubleBattle() || IsBattlerAlly(battlerAtk, battlerDef))
        return FALSE;
    partner = GetPartnerBattler(battlerAtk);
    if (!IsBattlerAlive(partner) || RB_MoveKills(battlerAtk, battlerDef, moveIndex))
        return FALSE;
    mine = RB_RolledDamage(battlerAtk, battlerDef, moveIndex);
    if (mine == 0)
        return FALSE;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = gBattleMons[partner].moves[i];
        if (!RB_IsDamagingMove(move) || RB_IsSpecialDamagingMove(move) || gBattleMons[partner].pp[i] == 0)
            continue;
        if (RB_RolledDamage(partner, battlerDef, i) > best)
            best = RB_RolledDamage(partner, battlerDef, i);
    }
    return best != 0 && mine + best >= gBattleMons[battlerDef].hp && !CanEndureHit(battlerAtk, battlerDef, gBattleMons[battlerAtk].moves[moveIndex]);
}

// The highest rolled damage among the AI's normal damaging moves. A move that kills always counts as highest.
static bool32 RB_IsHighestDamageMove(enum BattlerId battlerAtk, enum BattlerId battlerDef, u32 moveIndex)
{
    u32 i, best = 0, dmg;
    enum Move move = gBattleMons[battlerAtk].moves[moveIndex];

    if (!RB_IsDamagingMove(move) || RB_IsSpecialDamagingMove(move))
        return FALSE;
    if (RB_MoveKills(battlerAtk, battlerDef, moveIndex))
        return TRUE;
    dmg = RB_RolledDamage(battlerAtk, battlerDef, moveIndex);
    if (dmg == 0)
        return FALSE;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move other = gBattleMons[battlerAtk].moves[i];
        if (!RB_IsDamagingMove(other) || RB_IsSpecialDamagingMove(other) || gBattleMons[battlerAtk].pp[i] == 0)
            continue;
        if (RB_RolledDamage(battlerAtk, battlerDef, i) > best)
            best = RB_RolledDamage(battlerAtk, battlerDef, i);
    }
    return dmg >= best;
}

// Can any of the target's moves KO the AI mon on its highest roll?
static bool32 RB_TargetCanKO(enum BattlerId battlerDef, enum BattlerId battlerAtk, u32 hitsNeeded)
{
    u32 i;
    enum Move *moves = gBattleMons[battlerDef].moves;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (!RB_IsDamagingMove(moves[i]) || gBattleMons[battlerDef].pp[i] == 0)
            continue;
        if (gAiLogicData->simulatedDmg[battlerDef][battlerAtk][i].maximum * hitsNeeded >= gBattleMons[battlerAtk].hp)
        {
            if (hitsNeeded == 1 && CanEndureHit(battlerDef, battlerAtk, moves[i]))
                continue;
            return TRUE;
        }
    }
    return FALSE;
}

// Like RB_TargetCanKO(..., 1), but a full-HP Focus Sash or Sturdy does not stop the KO.
static bool32 RB_TargetCanKOIgnoringEndure(enum BattlerId battlerDef, enum BattlerId battlerAtk)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (RB_IsDamagingMove(gBattleMons[battlerDef].moves[i]) && gBattleMons[battlerDef].pp[i] != 0
         && gAiLogicData->simulatedDmg[battlerDef][battlerAtk][i].maximum >= gBattleMons[battlerAtk].hp)
            return TRUE;
    }
    return FALSE;
}

static bool32 RB_HasStatusOrSeed(enum BattlerId battler)
{
    return (gBattleMons[battler].status1 & (STATUS1_PSN_ANY | STATUS1_BURN))
        || gBattleMons[battler].volatiles.cursed
        || gBattleMons[battler].volatiles.infatuation
        || gBattleMons[battler].volatiles.perishSong
        || gBattleMons[battler].volatiles.leechSeed
        || gBattleMons[battler].volatiles.yawn;
}

static bool32 RB_IsFirstTurnOut(enum BattlerId battler)
{
    return gBattleStruct->battlerState[battler].isFirstTurn != 0;
}

static bool32 RB_HasMoveOfSplit(enum BattlerId battler, enum DamageCategory category)
{
    u32 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = gBattleMons[battler].moves[i];
        if (RB_IsDamagingMove(move) && GetMoveCategory(move) == category)
            return TRUE;
    }
    return FALSE;
}

static bool32 RB_HasHex(enum BattlerId battler)
{
    return HasMove(battler, MOVE_HEX) || (IsDoubleBattle() && IsBattlerAlive(GetPartnerBattler(battler)) && HasMove(GetPartnerBattler(battler), MOVE_HEX));
}

// "Should recover" (the document's EXTRA DETAILS).
static bool32 RB_ShouldRecover(enum BattlerId battlerAtk, enum BattlerId battlerDef, u32 healPercent)
{
    u32 hp = RB_HpPercent(battlerAtk);
    u32 heal = gBattleMons[battlerAtk].maxHP * healPercent / 100;
    u32 i, bestDmg = 0;

    if (gBattleMons[battlerAtk].status1 & STATUS1_TOXIC_POISON)
        return FALSE;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (RB_IsDamagingMove(gBattleMons[battlerDef].moves[i]) && gAiLogicData->simulatedDmg[battlerDef][battlerAtk][i].maximum > bestDmg)
            bestDmg = gAiLogicData->simulatedDmg[battlerDef][battlerAtk][i].maximum;
    }
    if (bestDmg >= heal)
        return FALSE;
    if (RB_IsFaster(battlerAtk, battlerDef))
    {
        if (bestDmg >= gBattleMons[battlerAtk].hp)
            return bestDmg < gBattleMons[battlerAtk].hp + heal;
        if (hp < 40)
            return TRUE;
        if (hp < 66)
            return RB_Chance(50);
        return FALSE;
    }
    if (hp < 50)
        return TRUE;
    if (hp < 70)
        return RB_Chance(75);
    return FALSE;
}

enum RBSetupKind
{
    RB_SETUP_NONE,
    RB_SETUP_OFFENSIVE,
    RB_SETUP_DEFENSIVE,
};

static enum RBSetupKind RB_GetSetupKind(enum BattlerId battlerDef, enum Move move)
{
    switch (move)
    {
    case MOVE_DRAGON_DANCE: case MOVE_SHIFT_GEAR: case MOVE_SWORDS_DANCE: case MOVE_HOWL:
    case MOVE_SHARPEN: case MOVE_MEDITATE: case MOVE_HONE_CLAWS:
        return RB_SETUP_OFFENSIVE;
    case MOVE_ACID_ARMOR: case MOVE_BARRIER: case MOVE_COTTON_GUARD: case MOVE_HARDEN:
    case MOVE_IRON_DEFENSE: case MOVE_STOCKPILE: case MOVE_COSMIC_POWER:
        return RB_SETUP_DEFENSIVE;
    case MOVE_COIL: case MOVE_BULK_UP: case MOVE_NO_RETREAT:
        // Defensive when the target has only physical attacks.
        return (RB_HasMoveOfSplit(battlerDef, DAMAGE_CATEGORY_PHYSICAL) && !RB_HasMoveOfSplit(battlerDef, DAMAGE_CATEGORY_SPECIAL)) ? RB_SETUP_DEFENSIVE : RB_SETUP_OFFENSIVE;
    case MOVE_CALM_MIND: case MOVE_QUIVER_DANCE:
        return (RB_HasMoveOfSplit(battlerDef, DAMAGE_CATEGORY_SPECIAL) && !RB_HasMoveOfSplit(battlerDef, DAMAGE_CATEGORY_PHYSICAL)) ? RB_SETUP_DEFENSIVE : RB_SETUP_OFFENSIVE;
    default:
        return RB_SETUP_NONE;
    }
}

// The document's "General setup" list: never set up into a KO, or into Unaware (with three exceptions).
static bool32 RB_IsGeneralSetupMove(enum Move move)
{
    switch (move)
    {
    case MOVE_POWER_UP_PUNCH: case MOVE_SWORDS_DANCE: case MOVE_HOWL: case MOVE_STUFF_CHEEKS: case MOVE_BARRIER:
    case MOVE_ACID_ARMOR: case MOVE_IRON_DEFENSE: case MOVE_COTTON_GUARD: case MOVE_CHARGE_BEAM: case MOVE_TAIL_GLOW:
    case MOVE_NASTY_PLOT: case MOVE_COSMIC_POWER: case MOVE_BULK_UP: case MOVE_CALM_MIND: case MOVE_DRAGON_DANCE:
    case MOVE_COIL: case MOVE_HONE_CLAWS: case MOVE_QUIVER_DANCE: case MOVE_SHIFT_GEAR: case MOVE_SHELL_SMASH:
    case MOVE_GROWTH: case MOVE_WORK_UP: case MOVE_CURSE: case MOVE_NO_RETREAT:
        return TRUE;
    default:
        return FALSE;
    }
}

static s32 RB_ScoreDamagingMove(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, u32 moveIndex)
{
    s32 score = 0;
    bool32 faster = RB_IsFaster(battlerAtk, battlerDef);
    bool32 highest = RB_IsHighestDamageMove(battlerAtk, battlerDef, moveIndex);
    const struct AdditionalEffect *guaranteedDrop = NULL;
    u32 i;

    for (i = 0; i < GetMoveAdditionalEffectCount(move); i++)
    {
        const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(move, i);
        if (!effect->self && effect->chance == 100 && effect->moveEffect == MOVE_EFFECT_STAT_MINUS)
            guaranteedDrop = effect;
    }

    // Contrary: an attack that lowers the user's Attack or Sp. Atk is setup for it, scored like Bulk Up or
    // Nasty Plot, when it is not the highest damage move (a kill always is). Unlike real setup it is used
    // into Unaware and into a KO.
    if (!highest && gAiLogicData->abilities[battlerAtk] == ABILITY_CONTRARY)
    {
        for (i = 0; i < GetMoveAdditionalEffectCount(move); i++)
        {
            const struct AdditionalEffect *effect = GetMoveAdditionalEffectById(move, i);
            if (!effect->self || effect->moveEffect != MOVE_EFFECT_STAT_MINUS || !(effect->attack || effect->spAtk))
                continue;
            score = 6;
            if (IsBattlerIncapacitated(battlerDef, gAiLogicData->abilities[battlerDef]))
                score += 3;
            else if (effect->spAtk && !RB_TargetCanKO(battlerDef, battlerAtk, 3))
                score += faster ? 2 : 1;
            if (effect->spAtk && gBattleMons[battlerAtk].statStages[STAT_SPATK] >= DEFAULT_STAT_STAGE + 2)
                score -= 1;
            return score;
        }
    }

    // Fling at its own partner: a Salac Berry raises the partner's Speed, and a super effective Fling also
    // sets off the partner's Weakness Policy.
    if (move == MOVE_FLING && IsBattlerAlly(battlerAtk, battlerDef))
    {
        if (gAiLogicData->holdEffects[battlerAtk] != HOLD_EFFECT_SPEED_UP)
            return RB_NEVER;
        if (gAiLogicData->holdEffects[battlerDef] == HOLD_EFFECT_WEAKNESS_POLICY
         && gAiLogicData->effectiveness[battlerAtk][battlerDef][moveIndex] > UQ_4_12(1.0))
            return 12;
        return 9;
    }

    if (highest)
    {
        score += RB_Chance(80) ? 6 : 8;
    }
    else if (guaranteedDrop != NULL && guaranteedDrop->speed)
    {
        enum Ability ability = gAiLogicData->abilities[battlerDef];
        score += (ability != ABILITY_CONTRARY && ability != ABILITY_CLEAR_BODY && ability != ABILITY_WHITE_SMOKE && !faster) ? 6 : 5;
        if (IsDoubleBattle() && (move == MOVE_ICY_WIND || move == MOVE_ELECTROWEB))
            score += 1;
    }
    else if (guaranteedDrop != NULL && (guaranteedDrop->attack || guaranteedDrop->spAtk))
    {
        enum Ability ability = gAiLogicData->abilities[battlerDef];
        enum DamageCategory split = guaranteedDrop->attack ? DAMAGE_CATEGORY_PHYSICAL : DAMAGE_CATEGORY_SPECIAL;
        score += (ability != ABILITY_CONTRARY && ability != ABILITY_CLEAR_BODY && ability != ABILITY_WHITE_SMOKE && RB_HasMoveOfSplit(battlerDef, split)) ? 6 : 5;
        if (IsDoubleBattle() && IsSpreadMove(AI_GetBattlerMoveTargetType(battlerAtk, move)))
            score += 1;
    }
    else if (MoveHasAdditionalEffect(move, MOVE_EFFECT_WRAP))
    {
        score += RB_Chance(80) ? 6 : 8;
    }

    if (guaranteedDrop != NULL && guaranteedDrop->spDef >= 2)
        score += 6; // Acid Spray, on top of everything else

    if (RB_MoveKills(battlerAtk, battlerDef, moveIndex))
    {
        if (faster || GetMovePriority(move) > 0)
            score += 6;
        else
            score += 3;
        if (IsMoxieTypeAbility(gAiLogicData->abilities[battlerAtk]))
            score += 1;
    }

    // Pokémon Emerald Champions "smarter" rules (docs/champions/ai.md, "Smarter than Run & Bun").
    if (RB_MoveKills(battlerAtk, battlerDef, moveIndex) && RB_MoveHasDrawback(move) && RB_HasCleanKill(battlerAtk, battlerDef, moveIndex))
        score -= 3; // 2: no wasted kills
    if (RB_KillStoppedByEndure(battlerAtk, battlerDef, moveIndex))
        score += 2; // 3: the next hit wins through the Sash or Sturdy
    if (RB_PartnerFinishes(battlerAtk, battlerDef, moveIndex))
        score += 4; // 1: doubles focus

    if (GetMoveCriticalHitStage(move) > 0 && gAiLogicData->effectiveness[battlerAtk][battlerDef][moveIndex] > UQ_4_12(1.0) && RB_Chance(50))
        score += 1;

    if (GetMovePriority(move) > 0 && !faster && RB_TargetCanKO(battlerDef, battlerAtk, 1))
        score += 11;

    // Moves with their own rules, on top of the above.
    switch (GetMoveEffect(move))
    {
    case EFFECT_FUTURE_SIGHT:
        score += (faster && RB_TargetCanKO(battlerDef, battlerAtk, 1)) ? 8 : 6;
        break;
    case EFFECT_SUCKER_PUNCH:
        if (gLastMoves[battlerAtk] == move && RB_Chance(50))
            score += RB_NEVER;
        break;
    case EFFECT_PURSUIT:
        if (RB_MoveKills(battlerAtk, battlerDef, moveIndex))
            score += 10;
        else if (RB_HpPercent(battlerDef) < 20)
            score += 10;
        else if (RB_HpPercent(battlerDef) < 40 && RB_Chance(50))
            score += 8;
        if (faster)
            score += 3;
        break;
    case EFFECT_FELL_STINGER:
        if (gBattleMons[battlerAtk].statStages[STAT_ATK] < MAX_STAT_STAGE && RB_MoveKills(battlerAtk, battlerDef, moveIndex))
            score = (faster ? 21 : 15) + (RB_Chance(80) ? 0 : 2);
        break;
    case EFFECT_ROLLOUT:
        score += 7;
        break;
    case EFFECT_FINAL_GAMBIT:
        if (faster && gBattleMons[battlerAtk].hp > gBattleMons[battlerDef].hp)
            score += 8;
        else if (faster && RB_TargetCanKO(battlerDef, battlerAtk, 1))
            score += 7;
        else
            score += 6;
        break;
    case EFFECT_FIRST_TURN_ONLY: // Fake Out
        if (RB_IsFirstTurnOut(battlerAtk) && gAiLogicData->abilities[battlerDef] != ABILITY_SHIELD_DUST && gAiLogicData->abilities[battlerDef] != ABILITY_INNER_FOCUS)
            score += 9;
        break;
    case EFFECT_EARTHQUAKE:
        if (IsDoubleBattle() && IsBattlerAlive(GetPartnerBattler(battlerAtk)))
        {
            enum BattlerId partner = GetPartnerBattler(battlerAtk);
            if (!AI_IsBattlerGrounded(partner))
                score += 2;
            else if (IS_BATTLER_ANY_TYPE(partner, TYPE_FIRE, TYPE_POISON, TYPE_ELECTRIC) || IS_BATTLER_OF_TYPE(partner, TYPE_ROCK))
                score -= 10;
            else
                score -= 3;
        }
        break;
    default:
        break;
    }

    if (move == MOVE_RELIC_SONG)
        score += (gBattleMons[battlerAtk].species == SPECIES_MELOETTA_PIROUETTE) ? RB_NEVER : 10;
    if (move == MOVE_METEOR_BEAM)
        score += (gAiLogicData->holdEffects[battlerAtk] == HOLD_EFFECT_POWER_HERB) ? 9 : RB_NEVER;
    if (IsExplosionMove(move) || move == MOVE_MISTY_EXPLOSION)
    {
        u32 hp = RB_HpPercent(battlerAtk);
        if (hp < 10)
            score += 10;
        else if (hp < 33)
            score += RB_Chance(70) ? 8 : 0;
        else if (hp < 66)
            score += RB_Chance(50) ? 7 : 0;
        else
            score += RB_Chance(5) ? 7 : 0;
        if (CountUsablePartyMons(battlerAtk) == 0)
        {
            if (CountUsablePartyMons(battlerDef) > 0)
                score += RB_NEVER;
            else
                score -= 1;
        }
    }
    if (IsDoubleBattle() && (move == MOVE_SHADOW_SNEAK || move == MOVE_AQUA_JET || move == MOVE_ICE_SHARD)
        && battlerDef == GetPartnerBattler(battlerAtk) && gAiLogicData->holdEffects[battlerDef] == HOLD_EFFECT_WEAKNESS_POLICY
        && gAiLogicData->effectiveness[battlerAtk][battlerDef][moveIndex] > UQ_4_12(1.0))
        score = 12;
    if (move == MOVE_POWER_UP_PUNCH || move == MOVE_CHARGE_BEAM)
    {
        if (RB_TargetCanKO(battlerDef, battlerAtk, 1))
            score += RB_NEVER;
    }

    return score;
}

static s32 RB_ScoreOffensiveSetup(enum BattlerId battlerAtk, enum BattlerId battlerDef)
{
    s32 score = 6;
    if (IsBattlerIncapacitated(battlerDef, gAiLogicData->abilities[battlerDef]))
        score += 3;
    if (!RB_IsFaster(battlerAtk, battlerDef) && RB_TargetCanKO(battlerDef, battlerAtk, 2))
        score -= 5;
    return score;
}

static s32 RB_ScoreDefensiveSetup(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move)
{
    s32 score = 6;
    if (!RB_IsFaster(battlerAtk, battlerDef) && RB_TargetCanKO(battlerDef, battlerAtk, 2))
        score -= 5;
    if (RB_Chance(95))
    {
        if (IsBattlerIncapacitated(battlerDef, gAiLogicData->abilities[battlerDef]))
            score += 2;
        if ((move == MOVE_COSMIC_POWER || move == MOVE_STOCKPILE)
         && (gBattleMons[battlerAtk].statStages[STAT_DEF] < DEFAULT_STAT_STAGE + 2 || gBattleMons[battlerAtk].statStages[STAT_SPDEF] < DEFAULT_STAT_STAGE + 2))
            score += 2;
    }
    return score;
}

static s32 RB_ScoreStatusMove(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move)
{
    bool32 faster = RB_IsFaster(battlerAtk, battlerDef);
    enum Ability defAbility = gAiLogicData->abilities[battlerDef];
    enum BattleMoveEffects effect = GetMoveEffect(move);
    s32 score;

    // General setup: never into a KO, never into Unaware (except three moves).
    if (RB_IsGeneralSetupMove(move))
    {
        if (RB_TargetCanKO(battlerDef, battlerAtk, 1))
            return RB_NEVER;
        if (defAbility == ABILITY_UNAWARE && move != MOVE_POWER_UP_PUNCH && move != MOVE_SWORDS_DANCE && move != MOVE_HOWL)
            return RB_NEVER;
    }

    switch (move)
    {
    case MOVE_STEALTH_ROCK:
        return RB_IsFirstTurnOut(battlerAtk) ? (RB_Chance(25) ? 8 : 9) : (RB_Chance(25) ? 6 : 7);
    case MOVE_SPIKES:
    case MOVE_TOXIC_SPIKES:
        score = RB_IsFirstTurnOut(battlerAtk) ? (RB_Chance(25) ? 8 : 9) : (RB_Chance(25) ? 6 : 7);
        if ((move == MOVE_SPIKES && gSideTimers[GetBattlerSide(battlerDef)].spikesAmount > 0)
         || (move == MOVE_TOXIC_SPIKES && gSideTimers[GetBattlerSide(battlerDef)].toxicSpikesAmount > 0))
            score -= 1;
        return score;
    case MOVE_STICKY_WEB:
        return RB_IsFirstTurnOut(battlerAtk) ? (RB_Chance(25) ? 9 : 12) : (RB_Chance(25) ? 6 : 9);
    case MOVE_IMPRISON:
    {
        u32 i;
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if (gBattleMons[battlerDef].moves[i] != MOVE_NONE && HasMove(battlerAtk, gBattleMons[battlerDef].moves[i]))
                return 9;
        }
        return RB_NEVER;
    }
    case MOVE_BATON_PASS:
    {
        u32 i;
        bool32 raised = gBattleMons[battlerAtk].volatiles.substitute;
        if (CountUsablePartyMons(battlerAtk) == 0)
            return RB_NEVER;
        for (i = STAT_ATK; i < NUM_BATTLE_STATS; i++)
        {
            if (gBattleMons[battlerAtk].statStages[i] > DEFAULT_STAT_STAGE)
                raised = TRUE;
        }
        return raised ? 14 : 0;
    }
    case MOVE_TAILWIND:
        return (!faster || (IsDoubleBattle() && IsBattlerAlive(GetPartnerBattler(battlerAtk)) && !RB_IsFaster(GetPartnerBattler(battlerAtk), battlerDef))) ? 9 : 5;
    case MOVE_TRICK_ROOM:
        if (gFieldStatuses & STATUS_FIELD_TRICK_ROOM)
            return RB_NEVER;
        return (!faster || (IsDoubleBattle() && IsBattlerAlive(GetPartnerBattler(battlerAtk)) && !RB_IsFaster(GetPartnerBattler(battlerAtk), battlerDef))) ? 10 : 5;
    case MOVE_HELPING_HAND:
    case MOVE_FOLLOW_ME:
    case MOVE_RAGE_POWDER:
        if (gAiLogicData->partnerMove != MOVE_NONE && (gAiLogicData->partnerMove == move || IsBattleMoveStatus(gAiLogicData->partnerMove)))
            return RB_NEVER;
        return 6;
    case MOVE_ROLE_PLAY:
    {
        enum Ability mine = gAiLogicData->abilities[battlerAtk];
        enum Ability theirs = gAiLogicData->abilities[battlerDef];
        bool32 good = (theirs == ABILITY_HUGE_POWER || theirs == ABILITY_PURE_POWER || theirs == ABILITY_PROTEAN || theirs == ABILITY_TOUGH_CLAWS);
        bool32 haveGood = (mine == ABILITY_HUGE_POWER || mine == ABILITY_PURE_POWER || mine == ABILITY_PROTEAN || mine == ABILITY_TOUGH_CLAWS);
        return (IsBattlerAlly(battlerAtk, battlerDef) && good && !haveGood) ? 9 : RB_NEVER;
    }
    case MOVE_AGILITY:
    case MOVE_ROCK_POLISH:
    case MOVE_AUTOTOMIZE:
        return faster ? RB_NEVER : 7;
    case MOVE_TAIL_GLOW:
    case MOVE_NASTY_PLOT:
    case MOVE_WORK_UP:
        score = 6;
        if (IsBattlerIncapacitated(battlerDef, defAbility))
            score += 3;
        else if (!RB_TargetCanKO(battlerDef, battlerAtk, 3))
            score += faster ? 2 : 1;
        if (!faster && RB_TargetCanKO(battlerDef, battlerAtk, 2))
            score -= 5;
        if (gBattleMons[battlerAtk].statStages[STAT_SPATK] >= DEFAULT_STAT_STAGE + 2)
            score -= 1;
        return score;
    case MOVE_SHELL_SMASH:
        if (gBattleMons[battlerAtk].statStages[STAT_ATK] > DEFAULT_STAT_STAGE
         || gBattleMons[battlerAtk].statStages[STAT_ATK] == MAX_STAT_STAGE || gBattleMons[battlerAtk].statStages[STAT_SPATK] == MAX_STAT_STAGE)
            return RB_NEVER;
        score = 6;
        if (IsBattlerIncapacitated(battlerDef, defAbility))
            score += 3;
        score += RB_TargetCanKO(battlerDef, battlerAtk, 1) ? -2 : 2; // Shell Smash halves its defences: the AI uses the plain check here
        return score;
    case MOVE_BELLY_DRUM:
        if (IsBattlerIncapacitated(battlerDef, defAbility))
            return 9;
        return (gBattleMons[battlerAtk].hp > gBattleMons[battlerAtk].maxHP / 2 && !RB_TargetCanKO(battlerDef, battlerAtk, 1)) ? 8 : 4;
    case MOVE_FOCUS_ENERGY:
    case MOVE_LASER_FOCUS:
        if (defAbility == ABILITY_SHELL_ARMOR || defAbility == ABILITY_BATTLE_ARMOR)
            return RB_NEVER;
        if (gAiLogicData->abilities[battlerAtk] == ABILITY_SUPER_LUCK || gAiLogicData->abilities[battlerAtk] == ABILITY_SNIPER
         || gAiLogicData->holdEffects[battlerAtk] == HOLD_EFFECT_SCOPE_LENS)
            return 7;
        {
            u32 i;
            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                if (RB_IsDamagingMove(gBattleMons[battlerAtk].moves[i]) && GetMoveCriticalHitStage(gBattleMons[battlerAtk].moves[i]) > 0)
                    return 7;
            }
        }
        return 6;
    case MOVE_COACHING:
        if (!IsDoubleBattle() || !IsBattlerAlive(GetPartnerBattler(battlerAtk)) || gAiLogicData->abilities[GetPartnerBattler(battlerAtk)] == ABILITY_CONTRARY)
            return RB_NEVER;
        {
            enum BattlerId partner = GetPartnerBattler(battlerAtk);
            s32 atk = gBattleMons[partner].statStages[STAT_ATK] - DEFAULT_STAT_STAGE;
            s32 def = gBattleMons[partner].statStages[STAT_DEF] - DEFAULT_STAT_STAGE;
            score = 6;
            if (atk < 2)
                score += 1 - atk;
            if (def < 2)
                score += 1 - def;
            if (RB_Chance(80))
                score += 1;
            return score;
        }
    case MOVE_MEMENTO:
    {
        u32 hp = RB_HpPercent(battlerAtk);
        if (CountUsablePartyMons(battlerAtk) == 0)
            return RB_NEVER;
        if (hp < 10)
            return 16;
        if (hp < 33)
            return RB_Chance(70) ? 14 : 6;
        if (hp < 66)
            return RB_Chance(50) ? 13 : 6;
        return RB_Chance(5) ? 13 : 6;
    }
    case MOVE_DESTINY_BOND:
        if (faster)
            return RB_TargetCanKO(battlerDef, battlerAtk, 1) ? (RB_Chance(81) ? 7 : 6) : 6;
        return RB_Chance(50) ? 5 : 6;
    case MOVE_TAUNT:
        if (HasMove(battlerDef, MOVE_TRICK_ROOM) && !(gFieldStatuses & STATUS_FIELD_TRICK_ROOM))
            return 9;
        if (HasMove(battlerDef, MOVE_DEFOG) && gSideTimers[GetBattlerSide(battlerAtk)].auroraVeilTimer && faster)
            return 9;
        return 5;
    case MOVE_ENCORE:
        if (gBattleMons[battlerDef].volatiles.encoredMove != MOVE_NONE || RB_IsFirstTurnOut(battlerDef) || gLastMoves[battlerDef] == MOVE_NONE)
            return RB_NEVER;
        if (faster)
            return IsBattleMoveStatus(gLastMoves[battlerDef]) ? 7 : 6;
        return RB_Chance(50) ? 6 : 5;
    case MOVE_TRICK:
    case MOVE_SWITCHEROO:
        switch (gAiLogicData->holdEffects[battlerAtk])
        {
        case HOLD_EFFECT_TOXIC_ORB: case HOLD_EFFECT_FLAME_ORB: case HOLD_EFFECT_BLACK_SLUDGE:
            return RB_Chance(50) ? 6 : 7;
        case HOLD_EFFECT_IRON_BALL: case HOLD_EFFECT_LAGGING_TAIL: case HOLD_EFFECT_STICKY_BARB:
            return 7;
        default:
            return 5;
        }
    case MOVE_WILL_O_WISP:
        score = 6;
        if (RB_Chance(37))
        {
            if (RB_HasMoveOfSplit(battlerDef, DAMAGE_CATEGORY_PHYSICAL))
                score += 1;
            if (RB_HasHex(battlerAtk))
                score += 1;
        }
        return score;
    case MOVE_THUNDER_WAVE:
    case MOVE_STUN_SPORE:
    case MOVE_GLARE:
    {
        u32 atkSpeed = gAiLogicData->speedStats[battlerAtk];
        u32 defSpeed = gAiLogicData->speedStats[battlerDef];
        bool32 flinch = FALSE;
        u32 i;
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            if (MoveHasAdditionalEffect(gBattleMons[battlerAtk].moves[i], MOVE_EFFECT_FLINCH))
                flinch = TRUE;
        }
        score = ((defSpeed > atkSpeed && defSpeed / 4 <= atkSpeed) || RB_HasHex(battlerAtk) || flinch
                 || gBattleMons[battlerDef].volatiles.infatuation || gBattleMons[battlerDef].volatiles.confusionTimer) ? 8 : 7;
        if (RB_Chance(50))
            score -= 1;
        return score;
    }
    case MOVE_PROTECT:
    case MOVE_DETECT:
    case MOVE_KINGS_SHIELD:
    case MOVE_SPIKY_SHIELD:
    case MOVE_BANEFUL_BUNKER:
    case MOVE_SILK_TRAP:
    case MOVE_BURNING_BULWARK:
    case MOVE_OBSTRUCT:
        if (gBattleMons[battlerAtk].volatiles.consecutiveMoveUses >= 2)
            return RB_NEVER;
        if (gBattleMons[battlerAtk].volatiles.consecutiveMoveUses == 1 && RB_Chance(50))
            return RB_NEVER;
        score = 6;
        if (RB_HasStatusOrSeed(battlerAtk))
            score -= 2;
        if (RB_HasStatusOrSeed(battlerDef))
            score += 1;
        if (RB_IsFirstTurnOut(battlerAtk) && !IsDoubleBattle())
            score -= 1;
        return score;
    case MOVE_LIGHT_SCREEN:
    case MOVE_REFLECT:
        score = 6;
        if (RB_HasMoveOfSplit(battlerDef, move == MOVE_REFLECT ? DAMAGE_CATEGORY_PHYSICAL : DAMAGE_CATEGORY_SPECIAL))
        {
            if (gAiLogicData->holdEffects[battlerAtk] == HOLD_EFFECT_LIGHT_CLAY)
                score += 1;
            if (RB_Chance(50))
                score += 1;
        }
        return score;
    case MOVE_SUBSTITUTE:
        if (RB_HpPercent(battlerAtk) <= 50 || defAbility == ABILITY_INFILTRATOR)
            return RB_NEVER;
        score = 6;
        if (gBattleMons[battlerDef].status1 & STATUS1_SLEEP)
            score += 2;
        if (gBattleMons[battlerDef].volatiles.leechSeed && faster)
            score += 2;
        if (RB_Chance(50))
            score -= 1;
        {
            u32 i;
            for (i = 0; i < MAX_MON_MOVES; i++)
            {
                if (IsSoundMove(gBattleMons[battlerDef].moves[i]))
                {
                    score -= 8;
                    break;
                }
            }
        }
        return score;
    default:
        break;
    }

    // Terrains
    if (effect == EFFECT_TERRAIN)
        return gAiLogicData->holdEffects[battlerAtk] == HOLD_EFFECT_TERRAIN_EXTENDER ? 9 : 8;

    // Sleep moves (Yawn, Spore, Sing, Dark Void ...)
    if (effect == EFFECT_YAWN || effect == EFFECT_DARK_VOID || (effect == EFFECT_NON_VOLATILE_STATUS && GetMoveNonVolatileStatus(move) == MOVE_EFFECT_SLEEP))
    {
        score = 6;
        if (RB_Chance(25) && AI_CanPutToSleep(battlerAtk, battlerDef, defAbility, move, gAiLogicData->partnerMove))
        {
            score += 1;
            if ((HasMove(battlerAtk, MOVE_DREAM_EATER) || HasMove(battlerAtk, MOVE_NIGHTMARE))
             && !HasMove(battlerDef, MOVE_SNORE) && !HasMove(battlerDef, MOVE_SLEEP_TALK))
                score += 1;
            if (RB_HasHex(battlerAtk))
                score += 1;
        }
        return score;
    }

    // Poisoning moves
    if (effect == EFFECT_NON_VOLATILE_STATUS && (GetMoveNonVolatileStatus(move) == MOVE_EFFECT_POISON || GetMoveNonVolatileStatus(move) == MOVE_EFFECT_TOXIC))
    {
        score = 6;
        if (RB_Chance(38) && RB_HpPercent(battlerDef) > 20
         && AI_CanPoison(battlerAtk, battlerDef, defAbility, move, gAiLogicData->partnerMove)
         && (RB_HasHex(battlerAtk) || HasMove(battlerAtk, MOVE_VENOM_DRENCH) || HasMove(battlerAtk, MOVE_VENOSHOCK) || gAiLogicData->abilities[battlerAtk] == ABILITY_MERCILESS)
         && !HasDamagingMove(battlerDef))
            score += 2;
        return score;
    }

    // Recovery
    switch (effect)
    {
    case EFFECT_RESTORE_HP:
    case EFFECT_SOFTBOILED:
    case EFFECT_ROOST:
    case EFFECT_STRENGTH_SAP:
        if (AI_BattlerAtMaxHp(battlerAtk))
            return RB_NEVER;
        if (RB_HpPercent(battlerAtk) >= 85)
            return -6;
        return RB_ShouldRecover(battlerAtk, battlerDef, 50) ? 7 : 5;
    case EFFECT_MORNING_SUN:
    case EFFECT_SYNTHESIS:
    case EFFECT_MOONLIGHT:
        if (AI_BattlerAtMaxHp(battlerAtk))
            return RB_NEVER;
        if (RB_HpPercent(battlerAtk) >= 85)
            return -6;
        if ((AI_GetWeather() & B_WEATHER_SUN) && RB_ShouldRecover(battlerAtk, battlerDef, 67))
            return 7;
        return RB_ShouldRecover(battlerAtk, battlerDef, 50) ? 7 : 5;
    case EFFECT_REST:
        if (AI_BattlerAtMaxHp(battlerAtk))
            return RB_NEVER;
        if (RB_HpPercent(battlerAtk) >= 85)
            return -6;
        if (!RB_ShouldRecover(battlerAtk, battlerDef, 100))
            return 5;
        if (gAiLogicData->holdEffects[battlerAtk] == HOLD_EFFECT_CURE_SLP || gAiLogicData->holdEffects[battlerAtk] == HOLD_EFFECT_CURE_STATUS
         || HasMove(battlerAtk, MOVE_SLEEP_TALK) || HasMove(battlerAtk, MOVE_SNORE)
         || gAiLogicData->abilities[battlerAtk] == ABILITY_SHED_SKIN || gAiLogicData->abilities[battlerAtk] == ABILITY_EARLY_BIRD
         || (gAiLogicData->abilities[battlerAtk] == ABILITY_HYDRATION && (AI_GetWeather() & B_WEATHER_RAIN)))
            return 8;
        return 7;
    case EFFECT_REFLECT_DAMAGE: // Counter and Mirror Coat (status-category check never reaches here; kept for clarity)
    default:
        break;
    }

    // Offensive and defensive setup
    switch (RB_GetSetupKind(battlerDef, move))
    {
    case RB_SETUP_OFFENSIVE:
        return RB_ScoreOffensiveSetup(battlerAtk, battlerDef);
    case RB_SETUP_DEFENSIVE:
        return RB_ScoreDefensiveSetup(battlerAtk, battlerDef, move);
    default:
        break;
    }

    // Every other non-attacking move.
    return 6;
}

static s32 RB_ScoreCounter(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move)
{
    enum DamageCategory split = GetMoveEffect(move) == EFFECT_REFLECT_DAMAGE ? GetMoveCategory(move) : DAMAGE_CATEGORY_PHYSICAL;
    bool32 onlySplit = RB_HasMoveOfSplit(battlerDef, split) && !RB_HasMoveOfSplit(battlerDef, split == DAMAGE_CATEGORY_PHYSICAL ? DAMAGE_CATEGORY_SPECIAL : DAMAGE_CATEGORY_PHYSICAL);
    bool32 canKO = RB_TargetCanKO(battlerDef, battlerAtk, 1);
    bool32 canKOThroughEndure = RB_TargetCanKOIgnoringEndure(battlerDef, battlerAtk);
    s32 score = 6;

    if (canKO)
        score += RB_NEVER;
    // Sturdy or a Focus Sash at full HP survives a KO, so the AI is sure the reflected hit comes back.
    if (!canKO && canKOThroughEndure && onlySplit)
        score += 2;
    else if (!canKOThroughEndure && onlySplit && RB_Chance(80))
        score += 2;
    if (RB_IsFaster(battlerAtk, battlerDef) && RB_Chance(25))
        score -= 1;
    if (HasMoveWithCategory(battlerDef, DAMAGE_CATEGORY_STATUS) && RB_Chance(25))
        score -= 1;
    return score;
}

// Moves the Run & Bun AI may use on its own partner on purpose; it scores them itself.
bool32 AI_RunAndBunTargetsPartner(enum Move move)
{
    if (move == MOVE_ROLE_PLAY || move == MOVE_COACHING)
        return TRUE;
    return IsDoubleBattle() && (move == MOVE_SHADOW_SNEAK || move == MOVE_AQUA_JET || move == MOVE_ICE_SHARD || move == MOVE_FLING);
}

// AI_FLAG_RUN_AND_BUN: the score this move gets, on top of AI_SCORE_DEFAULT.
s32 AI_RunAndBun(enum BattlerId battlerAtk, enum BattlerId battlerDef, enum Move move, s32 score)
{
    u32 moveIndex = gAiThinkingStruct->movesetIndex;

    if (IsBattlerAlly(battlerAtk, battlerDef) && !AI_RunAndBunTargetsPartner(move))
        return score;

    if (GetMoveEffect(move) == EFFECT_REFLECT_DAMAGE)
        ADJUST_SCORE(RB_ScoreCounter(battlerAtk, battlerDef, move));
    else if (RB_IsDamagingMove(move))
        ADJUST_SCORE(RB_ScoreDamagingMove(battlerAtk, battlerDef, move, moveIndex));
    else
        ADJUST_SCORE(RB_ScoreStatusMove(battlerAtk, battlerDef, move));
    return score;
}
