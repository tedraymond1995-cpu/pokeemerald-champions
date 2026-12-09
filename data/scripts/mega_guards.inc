@ Pokémon Emerald Champions: Mega Stone guardians (they ask before battling and warn when their team is over your level cap) (see /home/claude/work/megas/spec.py). Beat one and it hands over its stone.
MegaGuard_EventScript_Venusaurite::
	goto_if_defeated TRAINER_DONALD, MegaGuard_EventScript_Venusaurite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 46
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Venusaurite_Battle::
	trainerbattle_single TRAINER_DONALD, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Venusaurite_Give
	goto_if_unset FLAG_ITEM_ROUTE_112_NUGGET, MegaGuard_EventScript_Venusaurite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Venusaurite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_VENUSAURITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_112_NUGGET
	release
	end

MegaGuard_EventScript_CharizarditeX::
	goto_if_defeated TRAINER_DOUG, MegaGuard_EventScript_CharizarditeX_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 47
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_CharizarditeX_Battle::
	trainerbattle_single TRAINER_DOUG, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_CharizarditeX_Give
	goto_if_unset FLAG_ITEM_ROUTE_111_STARDUST, MegaGuard_EventScript_CharizarditeX_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_CharizarditeX_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_CHARIZARDITE_X
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_111_STARDUST
	release
	end

MegaGuard_EventScript_Excadrite::
	goto_if_defeated TRAINER_BRENT, MegaGuard_EventScript_Excadrite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 47
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Excadrite_Battle::
	trainerbattle_single TRAINER_BRENT, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Excadrite_Give
	goto_if_unset FLAG_ITEM_ROUTE_111_ELIXIR, MegaGuard_EventScript_Excadrite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Excadrite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_EXCADRITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_111_ELIXIR
	release
	end

MegaGuard_EventScript_Blastoisinite::
	goto_if_defeated TRAINER_LAWRENCE, MegaGuard_EventScript_Blastoisinite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 46
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Blastoisinite_Battle::
	trainerbattle_single TRAINER_LAWRENCE, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Blastoisinite_Give
	goto_if_unset FLAG_ITEM_ROUTE_113_HYPER_POTION, MegaGuard_EventScript_Blastoisinite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Blastoisinite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_BLASTOISINITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_113_HYPER_POTION
	release
	end

MegaGuard_EventScript_Mawilite::
	goto_if_defeated TRAINER_WYATT, MegaGuard_EventScript_Mawilite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 47
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Mawilite_Battle::
	trainerbattle_single TRAINER_WYATT, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Mawilite_Give
	goto_if_unset FLAG_ITEM_ROUTE_113_SUPER_REPEL, MegaGuard_EventScript_Mawilite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Mawilite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_MAWILITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_113_SUPER_REPEL
	release
	end

MegaGuard_EventScript_Cameruptite::
	goto_if_defeated TRAINER_LAO_1, MegaGuard_EventScript_Cameruptite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 44
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Cameruptite_Battle::
	trainerbattle_single TRAINER_LAO_1, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Cameruptite_Give
	goto_if_unset FLAG_ITEM_FIERY_PATH_FIRE_STONE, MegaGuard_EventScript_Cameruptite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Cameruptite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_CAMERUPTITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_FIERY_PATH_FIRE_STONE
	release
	end

MegaGuard_EventScript_Dragoninite::
	goto_if_defeated TRAINER_LUNG, MegaGuard_EventScript_Dragoninite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 47
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Dragoninite_Battle::
	trainerbattle_single TRAINER_LUNG, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Dragoninite_Give
	goto_if_unset FLAG_ITEM_METEOR_FALLS_1F_1R_MOON_STONE, MegaGuard_EventScript_Dragoninite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Dragoninite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_DRAGONINITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_METEOR_FALLS_1F_1R_MOON_STONE
	release
	end

MegaGuard_EventScript_Beedrillite::
	goto_if_defeated TRAINER_KAI, MegaGuard_EventScript_Beedrillite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 46
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Beedrillite_Battle::
	trainerbattle_single TRAINER_KAI, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Beedrillite_Give
	goto_if_unset FLAG_ITEM_ROUTE_115_SUPER_POTION, MegaGuard_EventScript_Beedrillite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Beedrillite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_BEEDRILLITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_115_SUPER_POTION
	release
	end

MegaGuard_EventScript_Alakazite::
	goto_if_defeated TRAINER_NOLAN, MegaGuard_EventScript_Alakazite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 47
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Alakazite_Battle::
	trainerbattle_single TRAINER_NOLAN, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Alakazite_Give
	goto_if_unset FLAG_ITEM_ROUTE_115_IRON, MegaGuard_EventScript_Alakazite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Alakazite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_ALAKAZITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_115_IRON
	release
	end

MegaGuard_EventScript_Slowbronite::
	goto_if_defeated TRAINER_STEVE_1, MegaGuard_EventScript_Slowbronite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 46
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Slowbronite_Battle::
	trainerbattle_single TRAINER_STEVE_1, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Slowbronite_Give
	goto_if_unset FLAG_ITEM_ROUTE_115_GREAT_BALL, MegaGuard_EventScript_Slowbronite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Slowbronite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_SLOWBRONITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_115_GREAT_BALL
	release
	end

MegaGuard_EventScript_Pinsirite::
	goto_if_defeated TRAINER_SHANE, MegaGuard_EventScript_Pinsirite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 46
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Pinsirite_Battle::
	trainerbattle_single TRAINER_SHANE, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Pinsirite_Give
	goto_if_unset FLAG_ITEM_ROUTE_116_HP_UP, MegaGuard_EventScript_Pinsirite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Pinsirite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_PINSIRITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_116_HP_UP
	release
	end

MegaGuard_EventScript_Pidgeotite::
	goto_if_defeated TRAINER_TAMMY, MegaGuard_EventScript_Pidgeotite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 46
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Pidgeotite_Battle::
	trainerbattle_single TRAINER_TAMMY, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Pidgeotite_Give
	goto_if_unset FLAG_ITEM_ROUTE_117_GREAT_BALL, MegaGuard_EventScript_Pidgeotite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Pidgeotite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_PIDGEOTITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_117_GREAT_BALL
	release
	end

MegaGuard_EventScript_Scizorite::
	goto_if_defeated TRAINER_PERRY, MegaGuard_EventScript_Scizorite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 56
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Scizorite_Battle::
	trainerbattle_single TRAINER_PERRY, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Scizorite_Give
	goto_if_unset FLAG_ITEM_ROUTE_118_HYPER_POTION, MegaGuard_EventScript_Scizorite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Scizorite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_SCIZORITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_118_HYPER_POTION
	release
	end

MegaGuard_EventScript_Altarianite::
	goto_if_defeated TRAINER_PHIL, MegaGuard_EventScript_Altarianite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 55
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Altarianite_Battle::
	trainerbattle_single TRAINER_PHIL, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Altarianite_Give
	goto_if_unset FLAG_ITEM_ROUTE_119_NUGGET, MegaGuard_EventScript_Altarianite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Altarianite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_ALTARIANITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_119_NUGGET
	release
	end

MegaGuard_EventScript_Heracronite::
	goto_if_defeated TRAINER_RACHEL, MegaGuard_EventScript_Heracronite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 56
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Heracronite_Battle::
	trainerbattle_single TRAINER_RACHEL, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Heracronite_Give
	goto_if_unset FLAG_ITEM_ROUTE_119_HYPER_POTION_1, MegaGuard_EventScript_Heracronite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Heracronite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_HERACRONITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_119_HYPER_POTION_1
	release
	end

MegaGuard_EventScript_Ampharosite::
	goto_if_defeated TRAINER_ROBERT_1, MegaGuard_EventScript_Ampharosite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 50
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Ampharosite_Battle::
	trainerbattle_single TRAINER_ROBERT_1, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Ampharosite_Give
	goto_if_unset FLAG_ITEM_NEW_MAUVILLE_ULTRA_BALL, MegaGuard_EventScript_Ampharosite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Ampharosite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_AMPHAROSITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_NEW_MAUVILLE_ULTRA_BALL
	release
	end

MegaGuard_EventScript_Manectite::
	goto_if_defeated TRAINER_RILEY, MegaGuard_EventScript_Manectite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 50
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Manectite_Battle::
	trainerbattle_single TRAINER_RILEY, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Manectite_Give
	goto_if_unset FLAG_ITEM_NEW_MAUVILLE_FULL_HEAL, MegaGuard_EventScript_Manectite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Manectite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_MANECTITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_NEW_MAUVILLE_FULL_HEAL
	release
	end

MegaGuard_EventScript_Banettite::
	goto_if_defeated TRAINER_TAKASHI, MegaGuard_EventScript_Banettite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 48
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Banettite_Battle::
	trainerbattle_single TRAINER_TAKASHI, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Banettite_Give
	goto_if_unset FLAG_ITEM_ROUTE_123_ULTRA_BALL, MegaGuard_EventScript_Banettite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Banettite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_BANETTITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_123_ULTRA_BALL
	release
	end

MegaGuard_EventScript_Garchompite::
	goto_if_defeated TRAINER_HIDEO, MegaGuard_EventScript_Garchompite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 56
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Garchompite_Battle::
	trainerbattle_single TRAINER_HIDEO, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Garchompite_Give
	goto_if_unset FLAG_ITEM_ROUTE_123_CALCIUM, MegaGuard_EventScript_Garchompite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Garchompite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_GARCHOMPITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_123_CALCIUM
	release
	end

MegaGuard_EventScript_Lopunnite::
	goto_if_defeated TRAINER_KEIGO, MegaGuard_EventScript_Lopunnite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 56
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Lopunnite_Battle::
	trainerbattle_single TRAINER_KEIGO, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Lopunnite_Give
	goto_if_unset FLAG_ITEM_ROUTE_123_ELIXIR, MegaGuard_EventScript_Lopunnite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Lopunnite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_LOPUNNITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_123_ELIXIR
	release
	end

MegaGuard_EventScript_Lucarionite::
	goto_if_defeated TRAINER_LEONEL, MegaGuard_EventScript_Lucarionite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 56
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Lucarionite_Battle::
	trainerbattle_single TRAINER_LEONEL, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Lucarionite_Give
	goto_if_unset FLAG_ITEM_ROUTE_123_REVIVAL_HERB, MegaGuard_EventScript_Lucarionite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Lucarionite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_LUCARIONITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_123_REVIVAL_HERB
	release
	end

MegaGuard_EventScript_Aggronite::
	goto_if_defeated TRAINER_AURON, MegaGuard_EventScript_Aggronite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 50
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Aggronite_Battle::
	trainerbattle_single TRAINER_AURON, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Aggronite_Give
	goto_if_unset FLAG_ITEM_ROUTE_105_IRON, MegaGuard_EventScript_Aggronite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Aggronite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_AGGRONITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_105_IRON
	release
	end

MegaGuard_EventScript_Medichamite::
	goto_if_defeated TRAINER_PRESLEY, MegaGuard_EventScript_Medichamite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 50
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Medichamite_Battle::
	trainerbattle_single TRAINER_PRESLEY, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Medichamite_Give
	goto_if_unset FLAG_ITEM_ROUTE_108_STAR_PIECE, MegaGuard_EventScript_Medichamite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Medichamite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_MEDICHAMITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_108_STAR_PIECE
	release
	end

MegaGuard_EventScript_Gardevoirite::
	goto_if_defeated TRAINER_JENNIFER, MegaGuard_EventScript_Gardevoirite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 59
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Gardevoirite_Battle::
	trainerbattle_single TRAINER_JENNIFER, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Gardevoirite_Give
	goto_if_unset FLAG_ITEM_ROUTE_120_NUGGET, MegaGuard_EventScript_Gardevoirite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Gardevoirite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_GARDEVOIRITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_120_NUGGET
	release
	end

MegaGuard_EventScript_Galladite::
	goto_if_defeated TRAINER_JENNA, MegaGuard_EventScript_Galladite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 58
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Galladite_Battle::
	trainerbattle_single TRAINER_JENNA, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Galladite_Give
	goto_if_unset FLAG_ITEM_ROUTE_120_HYPER_POTION, MegaGuard_EventScript_Galladite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Galladite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_GALLADITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_120_HYPER_POTION
	release
	end

MegaGuard_EventScript_Absolite::
	goto_if_defeated TRAINER_VANESSA, MegaGuard_EventScript_Absolite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 58
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Absolite_Battle::
	trainerbattle_single TRAINER_VANESSA, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Absolite_Give
	goto_if_unset FLAG_ITEM_ROUTE_121_ZINC, MegaGuard_EventScript_Absolite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Absolite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_ABSOLITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_121_ZINC
	release
	end

MegaGuard_EventScript_Salamencite::
	goto_if_defeated TRAINER_WALTER_1, MegaGuard_EventScript_Salamencite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 59
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Salamencite_Battle::
	trainerbattle_single TRAINER_WALTER_1, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Salamencite_Give
	goto_if_unset FLAG_ITEM_ROUTE_121_CARBOS, MegaGuard_EventScript_Salamencite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Salamencite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_SALAMENCITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_121_CARBOS
	release
	end

MegaGuard_EventScript_Gengarite::
	goto_if_defeated TRAINER_KAYLA, MegaGuard_EventScript_Gengarite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 59
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Gengarite_Battle::
	trainerbattle_single TRAINER_KAYLA, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Gengarite_Give
	goto_if_unset FLAG_ITEM_MT_PYRE_3F_SUPER_REPEL, MegaGuard_EventScript_Gengarite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Gengarite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_GENGARITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_MT_PYRE_3F_SUPER_REPEL
	release
	end

MegaGuard_EventScript_Steelixite::
	goto_if_defeated TRAINER_TASHA, MegaGuard_EventScript_Steelixite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 58
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Steelixite_Battle::
	trainerbattle_single TRAINER_TASHA, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Steelixite_Give
	goto_if_unset FLAG_ITEM_MAGMA_HIDEOUT_2F_2R_MAX_ELIXIR, MegaGuard_EventScript_Steelixite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Steelixite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_STEELIXITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_MAGMA_HIDEOUT_2F_2R_MAX_ELIXIR
	release
	end

MegaGuard_EventScript_Houndoominite::
	goto_if_defeated TRAINER_GABRIELLE_1, MegaGuard_EventScript_Houndoominite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 60
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Houndoominite_Battle::
	trainerbattle_single TRAINER_GABRIELLE_1, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Houndoominite_Give
	goto_if_unset FLAG_ITEM_MAGMA_HIDEOUT_3F_3R_ECAPE_ROPE, MegaGuard_EventScript_Houndoominite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Houndoominite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_HOUNDOOMINITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_MAGMA_HIDEOUT_3F_3R_ECAPE_ROPE
	release
	end

MegaGuard_EventScript_Gyaradosite::
	goto_if_defeated TRAINER_ZANDER, MegaGuard_EventScript_Gyaradosite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 63
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Gyaradosite_Battle::
	trainerbattle_single TRAINER_ZANDER, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Gyaradosite_Give
	goto_if_unset FLAG_ITEM_AQUA_HIDEOUT_B1F_NUGGET, MegaGuard_EventScript_Gyaradosite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Gyaradosite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_GYARADOSITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_AQUA_HIDEOUT_B1F_NUGGET
	release
	end

MegaGuard_EventScript_Glalitite::
	goto_if_defeated TRAINER_SHIRLEY, MegaGuard_EventScript_Glalitite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 63
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Glalitite_Battle::
	trainerbattle_single TRAINER_SHIRLEY, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Glalitite_Give
	goto_if_unset FLAG_ITEM_SHOAL_CAVE_ICE_ROOM_NEVER_MELT_ICE, MegaGuard_EventScript_Glalitite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Glalitite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_GLALITITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_SHOAL_CAVE_ICE_ROOM_NEVER_MELT_ICE
	release
	end

MegaGuard_EventScript_Barbaracite::
	goto_if_defeated TRAINER_SHEILA, MegaGuard_EventScript_Barbaracite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 65
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Barbaracite_Battle::
	trainerbattle_single TRAINER_SHEILA, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Barbaracite_Give
	goto_if_unset FLAG_ITEM_SHOAL_CAVE_STAIRS_ROOM_ICE_HEAL, MegaGuard_EventScript_Barbaracite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Barbaracite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_BARBARACITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_SHOAL_CAVE_STAIRS_ROOM_ICE_HEAL
	release
	end

MegaGuard_EventScript_Sharpedonite::
	goto_if_defeated TRAINER_SPENCER, MegaGuard_EventScript_Sharpedonite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 65
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Sharpedonite_Battle::
	trainerbattle_single TRAINER_SPENCER, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Sharpedonite_Give
	goto_if_unset FLAG_ITEM_ROUTE_124_BLUE_SHARD, MegaGuard_EventScript_Sharpedonite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Sharpedonite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_SHARPEDONITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_124_BLUE_SHARD
	release
	end

MegaGuard_EventScript_Metagrossite::
	goto_if_defeated TRAINER_ISABELLA, MegaGuard_EventScript_Metagrossite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 66
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Metagrossite_Battle::
	trainerbattle_single TRAINER_ISABELLA, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Metagrossite_Give
	goto_if_unset FLAG_ITEM_ROUTE_124_YELLOW_SHARD, MegaGuard_EventScript_Metagrossite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Metagrossite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_METAGROSSITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_124_YELLOW_SHARD
	release
	end

MegaGuard_EventScript_Swampertite::
	goto_if_defeated TRAINER_ROLAND, MegaGuard_EventScript_Swampertite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 71
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Swampertite_Battle::
	trainerbattle_single TRAINER_ROLAND, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Swampertite_Give
	goto_if_unset FLAG_ITEM_ROUTE_127_ZINC, MegaGuard_EventScript_Swampertite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Swampertite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_SWAMPERTITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_127_ZINC
	release
	end

MegaGuard_EventScript_Sceptilite::
	goto_if_defeated TRAINER_CHAD, MegaGuard_EventScript_Sceptilite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 70
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Sceptilite_Battle::
	trainerbattle_single TRAINER_CHAD, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Sceptilite_Give
	goto_if_unset FLAG_ITEM_ROUTE_127_CARBOS, MegaGuard_EventScript_Sceptilite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Sceptilite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_SCEPTILITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_127_CARBOS
	release
	end

MegaGuard_EventScript_Blazikenite::
	goto_if_defeated TRAINER_MYLES, MegaGuard_EventScript_Blazikenite_Battle
	lock
	faceplayer
	setvar VAR_0x8004, 71
	call MegaGuard_EventScript_Confirm
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_Declined
MegaGuard_EventScript_Blazikenite_Battle::
	trainerbattle_single TRAINER_MYLES, MegaGuard_Text_Intro, MegaGuard_Text_Defeat, MegaGuard_EventScript_Blazikenite_Give
	goto_if_unset FLAG_ITEM_ROUTE_126_GREEN_SHARD, MegaGuard_EventScript_Blazikenite_Give
	msgbox MegaGuard_Text_After, MSGBOX_AUTOCLOSE
	end

MegaGuard_EventScript_Blazikenite_Give::
	msgbox MegaGuard_Text_TakeIt, MSGBOX_DEFAULT
	giveitem ITEM_BLAZIKENITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ITEM_ROUTE_126_GREEN_SHARD
	release
	end

MegaGuard_Text_Intro:
	.string "I've guarded this MEGA STONE for\n"
	.string "years. Its POKéMON is my partner.\p"
	.string "If you want the stone, beat the\n"
	.string "two of us together!$"

MegaGuard_Text_Defeat:
	.string "That's the bond a MEGA STONE needs.\n"
	.string "You've earned it.$"

MegaGuard_Text_TakeIt:
	.string "Here, take the MEGA STONE.\n"
	.string "Give it to the POKéMON it belongs to.$"

MegaGuard_Text_After:
	.string "Train with that stone well.\n"
	.string "A MEGA EVOLUTION needs trust.$"

MegaGuard_EventScript_Confirm::
	buffernumberstring STR_VAR_1, VAR_0x8004
	special ScriptGetLevelCap
	buffernumberstring STR_VAR_2, VAR_RESULT
	goto_if_lt VAR_RESULT, VAR_0x8004, MegaGuard_EventScript_ConfirmOverCap
	msgbox MegaGuard_Text_Ready, MSGBOX_YESNO
	return

MegaGuard_EventScript_ConfirmOverCap::
	msgbox MegaGuard_Text_OverCap, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MegaGuard_EventScript_ConfirmReturn
	msgbox MegaGuard_Text_ReallySure, MSGBOX_YESNO
MegaGuard_EventScript_ConfirmReturn::
	return

MegaGuard_EventScript_Declined::
	msgbox MegaGuard_Text_ComeBack, MSGBOX_DEFAULT
	release
	end

MegaGuard_Text_Ready:
	.string "This MEGA STONE goes to whoever beats\n"
	.string "my team. My strongest is level {STR_VAR_1}.\p"
	.string "Will you battle me?$"

MegaGuard_Text_OverCap:
	.string "My strongest POKéMON is level {STR_VAR_1},\n"
	.string "but your level cap is only {STR_VAR_2}.\p"
	.string "You'd be badly outmatched.\n"
	.string "Battle me anyway?$"

MegaGuard_Text_ReallySure:
	.string "Are you sure? Once the battle starts,\n"
	.string "there's no running away. Battle?$"

MegaGuard_Text_ComeBack:
	.string "Come back when you're ready.\n"
	.string "The MEGA STONE will wait.$"
