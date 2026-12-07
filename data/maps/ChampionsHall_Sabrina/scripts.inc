ChampionsHall_Sabrina_MapScripts::
	.byte 0

ChampionsHall_Sabrina_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_DONNY, ChampionsHall_Sabrina_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Sabrina_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DONNY, ChampionsHall_Sabrina_Text_Defeat
	call ChampionsHall_EventScript_Check_KANTO_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Sabrina_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Sabrina_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Sabrina_EventScript_Stay
	closemessage
	warp MAP_MOSSDEEP_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Sabrina_EventScript_Stay::
	release
	end

ChampionsHall_Sabrina_Text_Intro:
	.string "I saw your arrival in a vision.\nI also saw how this battle ends.\pShall we see if you can change it?$"
ChampionsHall_Sabrina_Text_Defeat:
	.string "This... was not what I foresaw.$"
