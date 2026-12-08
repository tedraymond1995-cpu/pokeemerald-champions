#ifndef GUARD_CONSTANTS_TMS_HMS_H
#define GUARD_CONSTANTS_TMS_HMS_H

// Pokémon Emerald Champions: the four weather TMs (07 Hail, 11 Sunny Day,
// 18 Rain Dance, 37 Sandstorm) teach setup moves instead, and ten weak TMs
// teach useful moves (7 Dec 2026; see docs/design/decisions.md).
// Pokémon Emerald Champions: Run & Bun's TM list with our own swaps
#define FOREACH_TM(F) \
    F(STRUGGLE_BUG) \
    F(X_SCISSOR) \
    F(DARK_PULSE) \
    F(FEINT_ATTACK) \
    F(KNOCK_OFF) \
    F(BREAKING_SWIPE) \
    F(DRAGON_TAIL) \
    F(ELECTROWEB) \
    F(VOLT_SWITCH) \
    F(THUNDERBOLT) \
    F(DRAINING_KISS) \
    F(THUNDER_WAVE) \
    F(PLAY_ROUGH) \
    F(TRICK_ROOM) \
    F(BODY_PRESS) \
    F(SEISMIC_TOSS) \
    F(FLAMETHROWER) \
    F(WILL_O_WISP) \
    F(AERIAL_ACE) \
    F(DEFOG) \
    F(DUAL_WINGBEAT) \
    F(ROOST) \
    F(TAILWIND) \
    F(CURSE) \
    F(NIGHT_SHADE) \
    F(SHADOW_BALL) \
    F(U_TURN) \
    F(SOLAR_BLADE) \
    F(SOLAR_BEAM) \
    F(ROCK_SLIDE) \
    F(EARTHQUAKE) \
    F(ICE_BEAM) \
    F(ICY_WIND) \
    F(EXPLOSION) \
    F(FACADE) \
    F(HYPER_VOICE) \
    F(SCALD) \
    F(STEALTH_ROCK) \
    F(WEATHER_BALL) \
    F(SLUDGE_BOMB) \
    F(HEAL_PULSE) \
    F(PSYCHIC) \
    F(PSYCHIC_FANGS) \
    F(SKILL_SWAP) \
    F(ROCK_BLAST) \
    F(ROCK_TOMB) \
    F(FLASH_CANNON) \
    F(HEAVY_SLAM) \
    F(SMART_STRIKE) \
    F(LIFE_DEW)

#define FOREACH_HM(F) \
    F(CUT) \
    F(FLY) \
    F(SURF) \
    F(STRENGTH) \
    F(FLASH) \
    F(ROCK_SMASH) \
    F(WATERFALL) \
    F(DIVE)

#define FOREACH_TMHM(F) \
    FOREACH_TM(F) \
    FOREACH_HM(F)

#endif
