@ Pokémon Emerald Champions: the Southern Sea, the new section between Juan and Victory Road.
@ Three Elite Four members from other regions wait in Pacifidlog (back to back, no healing),
@ then Drayden at the Sealed Chamber; beating him opens Victory Road.

SouthernSea_EventScript_Gauntlet::
	lock
	faceplayer
	goto_if_defeated TRAINER_KEVIN, SouthernSea_EventScript_GauntletDone
	msgbox SouthernSea_Text_GauntletOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SouthernSea_EventScript_GauntletLater
	cleartrainerflag TRAINER_HERMAN
	cleartrainerflag TRAINER_KARA
	msgbox SouthernSea_Text_LucianIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HERMAN, SouthernSea_Text_LucianDefeat
	msgbox SouthernSea_Text_GrimsleyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KARA, SouthernSea_Text_GrimsleyDefeat
	msgbox SouthernSea_Text_CaitlinIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KEVIN, SouthernSea_Text_CaitlinDefeat
	msgbox SouthernSea_Text_GauntletWon, MSGBOX_DEFAULT
	release
	end

SouthernSea_EventScript_GauntletLater::
	msgbox SouthernSea_Text_GauntletLater, MSGBOX_DEFAULT
	release
	end

SouthernSea_EventScript_GauntletDone::
	msgbox SouthernSea_Text_GauntletWon, MSGBOX_DEFAULT
	release
	end

SouthernSea_EventScript_Drayden::
	lock
	faceplayer
	goto_if_defeated TRAINER_PAXTON, SouthernSea_EventScript_DraydenAfter
	goto_if_not_defeated TRAINER_KEVIN, SouthernSea_EventScript_DraydenNotYet
	msgbox SouthernSea_Text_DraydenIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PAXTON, SouthernSea_Text_DraydenDefeat
	setflag FLAG_SOUTHERN_SEA_CLEARED
	msgbox SouthernSea_Text_DraydenAfter, MSGBOX_DEFAULT
	release
	end

SouthernSea_EventScript_DraydenNotYet::
	msgbox SouthernSea_Text_DraydenNotYet, MSGBOX_DEFAULT
	release
	end

SouthernSea_EventScript_DraydenAfter::
	setflag FLAG_SOUTHERN_SEA_CLEARED
	msgbox SouthernSea_Text_DraydenAfter, MSGBOX_DEFAULT
	release
	end

SouthernSea_EventScript_VictoryRoadGate::
	msgbox SouthernSea_Text_VictoryRoadGate, MSGBOX_NPC
	end

SouthernSea_Text_GauntletOffer:
	.string "LUCIAN: Three of us came from far-off\n"
	.string "regions to see Hoenn's challengers.\p"
	.string "We battle one after another, and you\n"
	.string "may not rest in between.\l"
	.string "Will you face us now?$"

SouthernSea_Text_GauntletLater:
	.string "LUCIAN: Come back when your team\n"
	.string "is ready for three battles in a row.$"

SouthernSea_Text_LucianIntro:
	.string "LUCIAN: I am LUCIAN of the SINNOH\n"
	.string "ELITE FOUR. Let us begin.$"

SouthernSea_Text_LucianDefeat:
	.string "A fine chapter. Now, GRIMSLEY.$"

SouthernSea_Text_GrimsleyIntro:
	.string "GRIMSLEY: Every battle is a wager.\n"
	.string "Let's see how lucky you are.$"

SouthernSea_Text_GrimsleyDefeat:
	.string "No luck about it. CAITLIN, wake up.$"

SouthernSea_Text_CaitlinIntro:
	.string "CAITLIN: You woke me...\n"
	.string "Then I expect a beautiful battle.$"

SouthernSea_Text_CaitlinDefeat:
	.string "How elegant. I am satisfied.$"

SouthernSea_Text_GauntletWon:
	.string "LUCIAN: You beat all three of us.\p"
	.string "DRAYDEN waits in the SEALED CHAMBER\n"
	.string "under ROUTE 134. Show him too.$"

SouthernSea_Text_DraydenNotYet:
	.string "DRAYDEN: I study this chamber.\p"
	.string "Beat the three in PACIFIDLOG first.\n"
	.string "Then I will test you myself.$"

SouthernSea_Text_DraydenIntro:
	.string "DRAYDEN: So you beat them.\p"
	.string "I am DRAYDEN, a GYM LEADER of UNOVA.\n"
	.string "Show me your strength!$"

SouthernSea_Text_DraydenDefeat:
	.string "Splendid! You have earned it.$"

SouthernSea_Text_DraydenAfter:
	.string "DRAYDEN: VICTORY ROAD is open to you.\n"
	.string "Go and take the LEAGUE!$"

SouthernSea_Text_VictoryRoadGate:
	.string "The LEAGUE asks challengers to prove\n"
	.string "themselves in the southern sea first.\p"
	.string "Champions from other regions wait in\n"
	.string "PACIFIDLOG, and DRAYDEN at the SEALED\l"
	.string "CHAMBER under ROUTE 134.$"
