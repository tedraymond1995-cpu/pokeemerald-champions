@ Pokémon Emerald Champions: Mega Stone guardians (see /home/claude/work/megas/spec.py). Beat one and it hands over its stone.
MegaGuard_EventScript_Venusaurite::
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
