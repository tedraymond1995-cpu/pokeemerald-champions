@ Pokémon Emerald Champions: honey trees.
@ Each honey tree is a one-time wild encounter that takes its area's encounter: the
@ player shakes the tree instead of catching in that area's grass or water. A tree is a
@ sign bg_event on the tree's tiles that runs the tree's own script (in its map's
@ scripts.inc). That script checks the tree's flag, puts the tree's encounter table
@ (constants/honey_trees.h) in VAR_0x8008, calls EventScript_PickHoneyTreeMon, then sets
@ the flag and goes to EventScript_ShakeHoneyTree. PickHoneyTreeMon (src/honey_trees.c)
@ picks the Pokémon by weight among the families the player hasn't caught (prizes only
@ after Brawly); if none is left, the tree stays unshaken. Its level is the cap minus 2.
@ A HONEY TREE sign stands next to each tree and uses EventScript_HoneyTreeSign.
@ To add a tree: give it a flag, copy a tree script, and add the bg_events and the sign.

EventScript_HoneyTreeSign::
	msgbox Text_HoneyTreeSign, MSGBOX_SIGN
	end

EventScript_AskShakeHoneyTree::
	msgbox Text_HoneyTreeAskShake, MSGBOX_YESNO
	return

EventScript_PickHoneyTreeMon::
	special PickHoneyTreeMon
	goto_if_eq VAR_RESULT, SPECIES_NONE, EventScript_HoneyTreeNothingLeft
	return

EventScript_HoneyTreeNothingLeft::
	msgbox Text_HoneyTreeNothingLeft, MSGBOX_DEFAULT
	releaseall
	end

EventScript_HoneyTreeLeaveAlone::
	releaseall
	end

EventScript_HoneyTreeUsed::
	msgbox Text_HoneyTreeUsed, MSGBOX_DEFAULT
	releaseall
	end

EventScript_ShakeHoneyTree::
	closemessage
	setvar VAR_0x8004, 0  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	msgbox Text_HoneyTreePokemonFell, MSGBOX_DEFAULT
	closemessage
	special StartHoneyTreeBattle
	releaseall
	end

Text_HoneyTreeSign:
	.string "HONEY TREE\p"
	.string "POKéMON come to this tree for its\n"
	.string "sweet honey. Shake it to meet one.\p"
	.string "A tree can only be shaken once, and\n"
	.string "it never brings a POKéMON whose\l"
	.string "family you have already caught.\p"
	.string "The further your journey, the\n"
	.string "stronger the POKéMON that come.$"

Text_HoneyTreeAskShake:
	.string "A sweet smell drifts from this tree.\n"
	.string "Something is rustling in the leaves…\p"
	.string "Shake the tree?$"

Text_HoneyTreeUsed:
	.string "The sweet smell is gone.\n"
	.string "No more POKéMON will come here.$"

Text_HoneyTreeNothingLeft:
	.string "The leaves rustle, but no new\n"
	.string "POKéMON come down right now.\p"
	.string "Maybe later in your journey…$"

Text_HoneyTreePokemonFell:
	.string "A POKéMON tumbled out of the tree!$"
