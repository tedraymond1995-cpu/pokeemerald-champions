ChampionsHall_Gardenia_MapScripts::
	.byte 0

ChampionsHall_Gardenia_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_CLARENCE, ChampionsHall_Gardenia_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Gardenia_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CLARENCE, ChampionsHall_Gardenia_Text_Defeat
	call ChampionsHall_EventScript_Check_SINNOH_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Gardenia_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Gardenia_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Gardenia_EventScript_Stay
	closemessage
	warp MAP_PETALBURG_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Gardenia_EventScript_Stay::
	release
	end

ChampionsHall_Gardenia_Text_Intro:
	.string "Hi! I'm GARDENIA! I've been looking\nforward to this all day!\pMy grass POKéMON grow strong here!$"
ChampionsHall_Gardenia_Text_Defeat:
	.string "Amazing! You really are strong!$"
