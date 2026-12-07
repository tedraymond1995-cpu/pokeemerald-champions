ChampionsHall_Roxie_MapScripts::
	.byte 0

ChampionsHall_Roxie_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_TISHA, ChampionsHall_Roxie_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Roxie_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_TISHA, ChampionsHall_Roxie_Text_Defeat
	call ChampionsHall_EventScript_Check_UNOVA_KALOS_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Roxie_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Roxie_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Roxie_EventScript_Stay
	closemessage
	warp MAP_DEWFORD_TOWN_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Roxie_EventScript_Stay::
	release
	end

ChampionsHall_Roxie_Text_Intro:
	.string "Yo! Ready to rock?\nMy band's on tour, you're the stage!\pLet's make some NOISE!$"
ChampionsHall_Roxie_Text_Defeat:
	.string "Whoa... you totally drowned us out!$"
