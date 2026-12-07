ChampionsHall_Volkner_MapScripts::
	.byte 0

ChampionsHall_Volkner_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_CARLEE, ChampionsHall_Volkner_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Volkner_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CARLEE, ChampionsHall_Volkner_Text_Defeat
	call ChampionsHall_EventScript_Check_SINNOH_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Volkner_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Volkner_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Volkner_EventScript_Stay
	closemessage
	warp MAP_MAUVILLE_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Volkner_EventScript_Stay::
	release
	end

ChampionsHall_Volkner_Text_Intro:
	.string "I was bored of battles that ended\nin a flash. Then I heard of you.\pDon't let me down. Give me a spark!$"
ChampionsHall_Volkner_Text_Defeat:
	.string "Hah... that's what I wanted.\nThanks.$"
