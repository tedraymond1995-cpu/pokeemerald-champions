ChampionsHall_Valerie_MapScripts::
	.byte 0

ChampionsHall_Valerie_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_SANTIAGO, ChampionsHall_Valerie_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Valerie_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SANTIAGO, ChampionsHall_Valerie_Text_Defeat
	call ChampionsHall_EventScript_Check_UNOVA_KALOS_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Valerie_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Valerie_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Valerie_EventScript_Stay
	closemessage
	warp MAP_FORTREE_CITY_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Valerie_EventScript_Stay::
	release
	end

ChampionsHall_Valerie_Text_Intro:
	.string "Oh... you have come. I was dreaming\nof a butterfly in the rain.\pPlease, dance with my FAIRY POKéMON.$"
ChampionsHall_Valerie_Text_Defeat:
	.string "How lovely... I will remember this.$"
