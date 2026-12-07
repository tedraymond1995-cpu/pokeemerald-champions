ChampionsHall_Piers_MapScripts::
	.byte 0

ChampionsHall_Piers_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_SUSIE, ChampionsHall_Piers_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Piers_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SUSIE, ChampionsHall_Piers_Text_Defeat
	call ChampionsHall_EventScript_Check_GALAR_PALDEA_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Piers_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Piers_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Piers_EventScript_Stay
	closemessage
	warp MAP_PACIFIDLOG_TOWN_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Piers_EventScript_Stay::
	release
	end

ChampionsHall_Piers_Text_Intro:
	.string "Here comes the gig nobody asked for.\nI'm PIERS. We play dirty.\pHit it, lads.$"
ChampionsHall_Piers_Text_Defeat:
	.string "That's the end of the set.\nYou were the better act.$"
