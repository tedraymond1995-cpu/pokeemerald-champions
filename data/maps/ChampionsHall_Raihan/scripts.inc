ChampionsHall_Raihan_MapScripts::
	.byte 0

ChampionsHall_Raihan_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_RICHARD, ChampionsHall_Raihan_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Raihan_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RICHARD, ChampionsHall_Raihan_Text_Defeat
	call ChampionsHall_EventScript_Check_GALAR_PALDEA_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Raihan_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Raihan_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Raihan_EventScript_Stay
	closemessage
	warp MAP_SOOTOPOLIS_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Raihan_EventScript_Stay::
	release
	end

ChampionsHall_Raihan_Text_Intro:
	.string "Raihan's the name! Hold on, gotta\ntake a selfie first. Perfect.\pNow let's see you handle a storm!$"
ChampionsHall_Raihan_Text_Defeat:
	.string "Not bad! Not bad at all!\nI'm posting this one.$"
