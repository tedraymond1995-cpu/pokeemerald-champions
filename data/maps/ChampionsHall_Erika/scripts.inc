ChampionsHall_Erika_MapScripts::
	.byte 0

ChampionsHall_Erika_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_AIDAN, ChampionsHall_Erika_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Erika_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_AIDAN, ChampionsHall_Erika_Text_Defeat
	call ChampionsHall_EventScript_Check_KANTO_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Erika_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Erika_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Erika_EventScript_Stay
	closemessage
	warp MAP_VERDANTURF_TOWN_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Erika_EventScript_Stay::
	release
	end

ChampionsHall_Erika_Text_Intro:
	.string "Oh... a challenger. Forgive me,\nI was dozing among the flowers.\pMy garden has grown sharper since\nCELADON. Shall we begin?$"
ChampionsHall_Erika_Text_Defeat:
	.string "Oh! I concede defeat.\nYou are remarkably strong.$"
