# Trainer Pokémon

Every trainer's team is in this guide, so you can plan each fight before you walk into it. These rules are true for every trainer in the game.

## Stats

- **IVs:** every trainer Pokémon has 31 IVs in every stat. The only exception is a Pokémon built for Trick Room, which has 0 Speed IVs. The guide marks those.
- **EVs:** none, for trainers and for you.
- **Natures:** the guide lists every trainer Pokémon's nature. When a team's design doesn't pick one, the Pokémon gets the nature that fits its moves:

| Its attacking moves | Nature |
| --- | --- |
| Physical only | Adamant (+Attack, -Sp. Atk) |
| Special only | Modest (+Sp. Atk, -Attack) |
| Both kinds | Raises its higher base attacking stat and lowers its lower base defense: Lonely (+Atk, -Def), Naughty (+Atk, -Sp. Def), Mild (+Sp. Atk, -Def) or Rash (+Sp. Atk, -Sp. Def) |
| None (support only) | Raises its lower base defense and lowers Attack: Bold (+Def, -Atk) or Calm (+Sp. Def, -Atk) |

Ties go to Attack and to Defense.

## How they battle

Every trainer uses the same AI, and every rule it follows is in `ai.md` ("How trainers think").

## For the team

The rules live in `GenerateMonFromTrainerMon` in `src/trainer_util.c` (`B_CHAMPIONS_PERFECT_TRAINERS` in `include/config/battle.h`), with tests in `test/trainer_perfect.c`. A `Nature:` line in `src/data/trainers.party` overrides the automatic nature, except Hardy, which means "none given". For a Trick Room Pokémon write `IVs: 31 HP / 31 Atk / 31 Def / 0 Spe / 31 SpA / 31 SpD`; any other IVs line is ignored.
