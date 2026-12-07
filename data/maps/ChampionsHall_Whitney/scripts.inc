ChampionsHall_Whitney_MapScripts::
	.byte 0

ChampionsHall_Whitney_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_JONAH, ChampionsHall_Whitney_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Whitney_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JONAH, ChampionsHall_Whitney_Text_Defeat
	call ChampionsHall_EventScript_Check_JOHTO_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Whitney_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Whitney_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Whitney_EventScript_Stay
	closemessage
	warp MAP_OLDALE_TOWN_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Whitney_EventScript_Stay::
	release
	end

ChampionsHall_Whitney_Text_Intro:
	.string "Hiii! Everyone says I'm the scariest\nGYM LEADER ever. Isn't that mean?\pWell, my MILTANK says hi!$"
ChampionsHall_Whitney_Text_Defeat:
	.string "Waaah! You meanie!\nOkay, fine... you win.$"
