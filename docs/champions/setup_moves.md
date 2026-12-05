# Setup moves

Every move that raises your own stats has very little PP, so a boost is something you plan for. Tailwind and Trick Room count as setup too. There are no PP Ups or PP Maxes in the game.

- **1 PP:** moves that raise a stat by 2 stages or more (or Belly Drum), plus Tailwind and Trick Room. That's one +2 boost per visit to a Pokémon Center.
- **2 PP:** moves that raise stats by 1 stage. Two uses also add up to +2.

| PP | Moves |
| --- | --- |
| 1 | Acid Armor, Acupressure, Agility, Amnesia, Autotomize, Barrier, Belly Drum, Cotton Guard, Extreme Evoboost, Fillet Away, Geomancy, Iron Defense, Minimize, Nasty Plot, Rock Polish, Shell Smash, Shelter, Shift Gear, Stuff Cheeks, Swords Dance, Tail Glow, Tailwind, Trick Room |
| 2 | Bulk Up, Calm Mind, Charge, Clangorous Soul, Coil, Cosmic Power, Curse, Defend Order, Defense Curl, Double Team, Dragon Dance, Gear Up, Growth, Harden, Hone Claws, Howl, Magnetic Flux, Meditate, No Retreat, Quiver Dance, Sharpen, Stockpile, Take Heart, Tidy Up, Victory Dance, Withdraw, Work Up |

## Getting PP back

- **Leppa Berry:** when one of its moves runs out of PP, the holder eats it and gets the PP back. On a setup move that means one more use. Trainers can hold one too.
- **Ether, Elixir and Max Ether:** they refill setup moves like any other move, between battles. The bag can't be used in trainer battles.
- Pressure makes a move cost 2 PP, and Spite and Eerie Spell take PP away, so a trainer can take your one setup away from you.

## Trainers

Trainer Pokémon follow the same rule. A few are built with more PP for their setup moves; the guide says how much ("Setup PP").

## For the team

The PP live in `src/data/moves_info.h` (each one is marked). `IsChampionsSetupMove` in `include/move.h` says which moves count. A trainer Pokémon gets more with a `Setup PP: N` line in `src/data/trainers.party` (applied in `GenerateMonFromTrainerMon`, `src/trainer_util.c`). Tests: `test/setup_pp.c`.
