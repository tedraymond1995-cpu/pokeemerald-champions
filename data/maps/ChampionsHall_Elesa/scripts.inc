ChampionsHall_Elesa_MapScripts::
	.byte 0

ChampionsHall_Elesa_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_REED, ChampionsHall_Elesa_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Elesa_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_REED, ChampionsHall_Elesa_Text_Defeat
	call ChampionsHall_EventScript_Check_UNOVA_KALOS_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Elesa_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Elesa_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Elesa_EventScript_Stay
	closemessage
	warp MAP_SLATEPORT_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Elesa_EventScript_Stay::
	release
	end

ChampionsHall_Elesa_Text_Intro:
	.string "Welcome to the runway! I'm ELESA.\nMy POKéMON shine brightest on stage.\pCan you keep up with them?$"
ChampionsHall_Elesa_Text_Defeat:
	.string "Dazzling... you outshone me.$"
