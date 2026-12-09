# Playtest notes (deep play-through, from test 72)

Ted's thoughts while playing, collected as they come. Nothing here is built yet: we go through the
list together after the play-through and decide what to change.

| # | Where | Note | Type |
|---|---|---|---|
| 1 | Bag / field | Run & Bun's key item list: Select registers a key item in the bag, and more than one can be registered; in the field a button (L) opens a short list of the registered items to pick from, so bike, rod, Infinite Repel and the rest are all one press away. | Feature |

## From the whole-game sweep (8 Dec 2026)

Things the automated checks found that are design calls, not clear bugs.

| # | Where | Note | Type |
|---|---|---|---|
| S1 (OK, Ted: fine if documented and thematic) | Trainer moves | 13 trainer moves that the species can't learn by any means (the rule says it must be able to): Daisy and Madeline's Lilligant Hurricane, Parker and Tori & Tia's Spinda Superpower, Alexia's Lickilicky Wish, the Mt. Chimney grunt's Magmar Thunderbolt, David's Wailord Hypnosis, Ethan and Reed's Zebstrika Flare Blitz, Autumn's Leavanny and Yasu's Accelgor Sticky Web, Edward's Duosion Focus Blast, Roxanne's Lileep Leech Seed, Isabel's Minun and Amy & Liv's Illumise Follow Me, Benjamin's Linoone Knock Off, Nicolas's Fraxure Rock Slide, the rival's Grovyle Dual Chop (Route 110), the Space Center grunt's Sandaconda Shed Tail, Darcy's Hisuian Electrode Rising Voltage. They work in battle; swap each or allow it as an exception. Smeargle (Sketch) and Rotom forms were checked and are fine. | Balance |
| S2 (DONE, test 74: both rebuilt at 97-100) | Post-game | Wally at the Victory Road exit after the Hall of Fame is level 44-48 and Steven in Meteor Falls is 75-78, while the post-game cap is 100. Redesign or leave as easy extras. | Balance |
| S3 (KEEP, Ted: the trapped swimmers are funny) | Route 103 | Swimmers Isabelle and Pete stand in tiny water pockets closed in by rocks, so they can't be talked to (they only battle when talked to). Move them or drop them. | Map |
| S4 (DONE, test 74: every Mega guard asks first and warns twice when over the cap) | Route 115 | The Beedrillite guard can be reached on foot from Rustboro (Roxanne split, cap 24) but is a cap-46 fight. It only battles when talked to, so it's optional; maybe add a warning line or move it behind Surf. | Balance |
| S5 | Guide | The Route 115 trainers (42-44) are listed in the Fallarbor split, but they need Surf, so players meet them in the Winona split. | Docs |
