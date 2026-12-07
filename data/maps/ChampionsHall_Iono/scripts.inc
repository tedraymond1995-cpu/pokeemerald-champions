ChampionsHall_Iono_MapScripts::
	.byte 0

ChampionsHall_Iono_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_DARCY, ChampionsHall_Iono_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Iono_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DARCY, ChampionsHall_Iono_Text_Defeat
	call ChampionsHall_EventScript_Check_GALAR_PALDEA_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Iono_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Iono_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Iono_EventScript_Stay
	closemessage
	warp MAP_RUSTBORO_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Iono_EventScript_Stay::
	release
	end

ChampionsHall_Iono_Text_Intro:
	.string "Ello, ello, hola! It's ya girl IONO!\nWe're live! Chat, are you ready?\pLet's make this stream go viral!$"
ChampionsHall_Iono_Text_Defeat:
	.string "Ugh, you got me! Chat's going wild!\nGG, Champion!$"
