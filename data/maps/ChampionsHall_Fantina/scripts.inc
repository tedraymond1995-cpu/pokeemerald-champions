ChampionsHall_Fantina_MapScripts::
	.byte 0

ChampionsHall_Fantina_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_HARRISON, ChampionsHall_Fantina_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Fantina_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HARRISON, ChampionsHall_Fantina_Text_Defeat
	call ChampionsHall_EventScript_Check_SINNOH_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Fantina_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Fantina_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Fantina_EventScript_Stay
	closemessage
	warp MAP_LILYCOVE_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Fantina_EventScript_Stay::
	release
	end

ChampionsHall_Fantina_Text_Intro:
	.string "Bonjour! I am FANTINA!\nMy POKéMON, they dance like flames.\pLet us make this battle beautiful!$"
ChampionsHall_Fantina_Text_Defeat:
	.string "Magnifique! You are so strong!$"
