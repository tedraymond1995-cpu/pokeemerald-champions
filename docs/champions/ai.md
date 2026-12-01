# How trainers think

Every trainer in Pokémon Emerald Champions uses the same AI. It follows Run & Bun's rules, so it can be read and planned around. This page lists every rule.

## The basics

- The AI knows everything about your Pokémon: moves, ability, item, stats and EVs (there are none) and IVs.
- Each turn, every move it knows gets a score. It starts at 0 and the rules below add or take away points. The move with the highest score is used. If two moves tie, it picks one at random.
- "Never" means the move gets -20, so it is only used when every other move is just as bad.
- Damage is worked out with a random damage roll, the same way the game does it, so the AI can be wrong about which move does the most.
- "Can KO" means your Pokémon can knock it out with its strongest hit at the best damage roll. A Focus Sash or Sturdy at full HP stops a one-hit KO.
- "Faster" uses real speed after boosts, paralysis, Tailwind and Trick Room. In a speed tie the AI thinks it is faster.
- "First turn out" means the turn the AI's Pokémon came in.
- A few rules roll a chance. Those are marked with a %.
- Moves that can't work at all (Thunder Wave on a Ground type, a move into an immunity, a stat boost that is already maxed and so on) lose points first, as in Emerald, so they are almost never picked.

## Attacking moves

| Rule | Points |
| --- | --- |
| The move that does the most damage (all moves that kill count as the most) | +6 (80%) or +8 (20%) |
| Not the strongest, but lowers your Speed for sure (Icy Wind, Electroweb, Rock Tomb, Bulldoze ...) | +6 if the AI is slower and your ability doesn't block it, else +5; Icy Wind and Electroweb +1 more in doubles |
| Not the strongest, but lowers your Attack or Sp. Atk for sure (Lunge, Snarl ...) | +6 if you have a move of that kind and your ability doesn't block it, else +5; spread moves +1 more in doubles |
| Not the strongest, but traps (Whirlpool, Fire Spin ...) | +6 (80%) or +8 (20%) |
| Acid Spray | +6 more |
| The move kills | +6 more if the AI is faster or the move has priority, else +3; +1 more with Moxie and similar abilities |
| High crit move that is super effective | +1 (50%) |
| A priority move when the AI is slower and you can KO it | +11 |

Moves with their own rules (on top of the table):

- **Future Sight**: +8 if the AI is faster and you can KO it, else +6.
- **Sucker Punch**: right after using it, never (50%).
- **Pursuit**: +10 if it kills or you are under 20% HP; +8 (50%) under 40%; +3 more if the AI is faster.
- **Fell Stinger**: if it kills and Attack isn't maxed, +21 when faster or +15 when slower (+2 more 20% of the time), instead of everything else.
- **Rollout**: +7.
- **Final Gambit**: +8 if faster and the AI has more HP than you; +7 if faster and you can KO it; else +6.
- **Fake Out**: +9 on its first turn out, unless you have Shield Dust or Inner Focus.
- **Earthquake in doubles**: +2 if the partner is immune (flying or levitating), -10 if the partner is Fire, Poison, Electric or Rock, else -3.
- **Relic Song**: +10, never in Pirouette form.
- **Meteor Beam**: +9 with a Power Herb, else never.
- **Explosion, Self-Destruct, Misty Explosion**: +10 under 10% HP; +8 (70%) under 33%; +7 (50%) under 66%; +7 (5%) above. Never as the last Pokémon unless it's your last one too (then -1).
- **Power-Up Punch and Charge Beam**: never when you can KO it.
- **Doubles**: Shadow Sneak, Aqua Jet and Ice Shard into its own partner's Weakness Policy, when super effective, score 12.

## Status moves

Every status move gets +6 unless a rule says otherwise.

**Setup moves never go into a KO.** Swords Dance, Nasty Plot, Calm Mind, Dragon Dance, Bulk Up, Shell Smash, Iron Defense, Coil, Quiver Dance and the rest are never used when you can KO the AI's Pokémon this turn. Against Unaware they are never used either, except Swords Dance, Howl and Power-Up Punch.

- **Attack and mixed setup** (Swords Dance, Dragon Dance, Howl, Shift Gear, Hone Claws, Coil, Bulk Up, No Retreat ...): +6; +3 more if you can't move (asleep, frozen, recharging, must load); -5 if the AI is slower and you can 2HKO it.
- **Defense setup** (Iron Defense, Acid Armor, Barrier, Cotton Guard, Cosmic Power, Stockpile ...): +6; -5 if slower and you can 2HKO it; 95% of the time +2 if you can't move, and +2 for Cosmic Power or Stockpile while Defense or Sp. Def is under +2.
- **Special setup** (Calm Mind, Quiver Dance): as attack setup.
- **Nasty Plot, Tail Glow, Work Up**: +6; +3 if you can't move, otherwise +2 if faster and you can't 3HKO it (+1 if slower); -5 if slower and you can 2HKO it; -1 at +2 Sp. Atk or more.
- **Shell Smash**: never once it has boosted; +6, +3 if you can't move, -2 if you can KO it, else +2.
- **Belly Drum**: +9 if you can't move; +8 above half HP when you can't KO it; else +4.
- **Agility, Rock Polish, Autotomize**: +7 when slower, never when faster.
- **Focus Energy, Laser Focus**: never into Shell Armor or Battle Armor; +7 with Super Luck, Sniper, a Scope Lens or a high-crit move; else +6.
- **Stealth Rock, Spikes, Toxic Spikes**: +9 on the first turn out, else +7 (25% of the time 1 less); Spikes and Toxic Spikes -1 if a layer is already down.
- **Sticky Web**: +12 on the first turn out, else +9 (25% of the time 3 less).
- **Protect and its variants**: +6; never after two uses in a row, and never (50%) after one; -2 if the AI is poisoned, burned or seeded; +1 if you are; -1 on its first turn out in singles.
- **Reflect, Light Screen**: +6; if you have a move of that kind, +1 with Light Clay and +1 (50%).
- **Substitute**: never at half HP or less or into Infiltrator; +6, +2 if you're asleep, +2 if you're seeded and the AI is faster, -1 (50%), -8 if you have a sound move.
- **Will-O-Wisp**: +6; 37% of the time +1 if you have a physical move and +1 if the AI (or its partner) has Hex.
- **Thunder Wave, Stun Spore, Glare**: +8 if paralysis makes the AI faster, or it has Hex or a flinch move, or you're infatuated or confused; else +7; -1 (50%).
- **Sleep moves** (Spore, Hypnosis, Yawn, Sing, Dark Void ...): +6; 25% of the time +1 if you can be put to sleep, and then +1 with Dream Eater or Nightmare (if you lack Snore and Sleep Talk) and +1 with Hex.
- **Poison moves** (Toxic, Poison Powder ...): +6; 38% of the time +2 if you're above 20% HP, can be poisoned and have no attacking move, and the AI has Hex, Venoshock, Venom Drench or Merciless.
- **Recovery** (Recover, Roost, Slack Off, Synthesis ...): never at full HP; -6 at 85% or more; +7 if it should recover (below), else +5. In sun, Synthesis, Morning Sun and Moonlight heal two thirds.
- **Rest**: as recovery; +8 when it should recover and it has a way to wake (Chesto or Lum Berry, Sleep Talk, Snore, Shed Skin, Early Bird, Hydration in rain), +7 without.
- **Taunt**: +9 if you have Trick Room and it isn't up, or Defog while the AI has Aurora Veil and is faster; else +5.
- **Encore**: never on your first turn out, before you've moved, or when you're already encored; if faster +7 when your last move was a status move, else +6; if slower +6 (50%) or +5.
- **Trick, Switcheroo**: +6 or +7 (50/50) with a Toxic Orb, Flame Orb or Black Sludge; +7 with an Iron Ball, Lagging Tail or Sticky Barb; else +5.
- **Destiny Bond**: if faster, +7 (81%) when you can KO it, else +6; if slower +5 (50%) or +6.
- **Memento**: never as the last Pokémon; +16 under 10% HP; +14 (70%) under 33%; +13 (50%) under 66%; +13 (5%) above; otherwise +6.
- **Baton Pass**: never as the last Pokémon; +14 with a boosted stat or a Substitute; else 0.
- **Tailwind**: +9 if the AI (or its partner) is slower, else +5.
- **Trick Room**: never while it's up; +10 if the AI (or its partner) is slower, else +5.
- **Imprison**: +9 if you share a move, else never.
- **Terrains**: +9 with a Terrain Extender, else +8.
- **Helping Hand, Follow Me, Rage Powder**: never if the partner uses the same move or a status move; else +6.
- **Role Play**: only on its partner, +9 to copy Huge Power, Pure Power, Protean or Tough Claws when it doesn't have one; else never.
- **Coaching**: doubles only; +6, then +1 for every stage under +2 of the partner's Attack and Defense, +1 (80%); never on a Contrary partner.
- **Counter, Mirror Coat**: +6; never when you can KO it (a full-HP Focus Sash or Sturdy stops your KO, so then it is allowed); +2 when all your attacks are of the kind it reflects and your hit would KO it through that Sash or Sturdy, otherwise +2 (80%) when all your attacks are of that kind and none can KO it; -1 (25%) when faster; -1 (25%) when you have a status move.
- **Fling at its own partner** (doubles): only with a Salac Berry, which raises the partner's Speed: 9, or 12 when Fling is super effective on a partner holding a Weakness Policy.
- **Contrary**: an attack that lowers its own Attack or Sp. Atk (Overheat, Leaf Storm, Superpower and so on) is setup for a Contrary Pokémon. When it is not the highest-damage move (a kill always is), it scores like Bulk Up (Attack) or Nasty Plot (Sp. Atk): +6, +3 when you can't act; for Sp. Atk +2 (faster) or +1 (slower) when you can't 3HKO it, and -1 at +2 Sp. Atk or more. Unlike real setup it is still used into Unaware and into a KO.

### When the AI should recover

- Badly poisoned: never.
- Your best hit does at least as much as the heal: never.
- If the AI is faster: yes if your best hit would KO it now but not after the heal; yes under 40% HP; 50% under 66%; else no.
- If the AI is slower: yes under 50% HP; 75% under 70%; else no.

## Switching

### After one of its Pokémon faints

Each Pokémon left in the back gets a score against the Pokémon you have out. The highest one comes in; on a tie, the first in the party.

| Score | When |
| --- | --- |
| 5 | Faster and OHKOs you |
| 4 | Slower, OHKOs you and isn't OHKO'd |
| 3 | Faster and does a bigger share of your HP than you do of its HP |
| 2 | Slower and does a bigger share than it takes |
| 1 | Faster |
| 0 | Anything else |
| -1 | Slower and you OHKO it |

Ditto gets +2; Wynaut and Wobbuffet get +2 unless they are slower and OHKO'd. The same scores pick the Pokémon in doubles.

### Switching in the middle of a battle

The AI almost never switches. It only does so in singles, when all of these are true:

- every move it has scores -5 or worse (for example, Encored into Protect, or only setup moves into a KO);
- its Pokémon has at least half its HP;
- a Pokémon in the back is faster and not OHKO'd by you, or slower and not 2HKO'd.

Then it switches 50% of the time, to the best of those Pokémon by the scores above. In doubles it never switches.

## Smarter than Run & Bun

These rules are new in Emerald Champions. They sit on top of everything above.

1. **Doubles focus.** In doubles, a hit that doesn't knock out a target alone gets +4 when it does together with its partner's strongest hit on the same target. Both enemies see this, so they team up on one of your Pokémon.
2. **No wasted kills.** When two or more of its moves knock you out, the ones with a drawback get -3: recoil (Double-Edge, Brave Bird, Flare Blitz, Head Smash ...), lowering its own stats (Close Combat, Overheat, Draco Meteor, Superpower ...) or recharging (Hyper Beam, Giga Impact ...). It takes the clean kill.
3. **It sees Focus Sash and Sturdy.** A hit that would knock you out but is stopped by a Focus Sash or Sturdy at full HP doesn't count as a kill, but gets +2, because the next hit wins. A multi-hit move (Double Kick, Bullet Seed, Rock Blast ...) goes through the Sash or Sturdy, so it counts as a kill. Mold Breaker goes through Sturdy too. The same is true the other way: when it checks whether you can knock it out, its own Sash or Sturdy counts, and your multi-hit moves go through them.
4. **Smarter switch-ins.** When it picks who to send in, a priority move that knocks out in one hit goes first. If your Pokémon can knock one of its Pokémon out with a priority move (Quick Attack, Extreme Speed, Aqua Jet, Sucker Punch ...), that Pokémon counts as slower than yours. If its Pokémon can knock yours out with priority and yours can't do the same, it counts as faster. This is used for the switch-in scores and for the mid-battle switch check.

It also fixes a Run & Bun bug: in the mid-battle switch, Run & Bun treats every Pokémon after the first faster one as faster too. Here each Pokémon is checked on its own.

## For the team

The rules live in `src/battle_ai_run_and_bun.c` (moves) and `src/battle_ai_switch.c` (switching, under `AI_FLAG_RUN_AND_BUN`), with tests in `test/battle/ai/ai_run_and_bun.c`. `AI_CHAMPIONS_ALL_TRAINERS` in `include/config/ai.h` gives every trainer `AI_FLAG_CHAMPIONS_TRAINER`, whatever its `AI:` line in `src/data/trainers.party` says. Change this page whenever a rule changes.
