ChampionsHall_Morty_MapScripts::
	.byte 0

ChampionsHall_Morty_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_ALEXA, ChampionsHall_Morty_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Morty_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ALEXA, ChampionsHall_Morty_Text_Defeat
	call ChampionsHall_EventScript_Check_JOHTO_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Morty_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Morty_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Morty_EventScript_Stay
	closemessage
	warp MAP_LAVARIDGE_TOWN_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Morty_EventScript_Stay::
	release
	end

ChampionsHall_Morty_Text_Intro:
	.string "They say the legendary POKéMON\nappear to those who can see.\pLet me see what you can see.$"
ChampionsHall_Morty_Text_Defeat:
	.string "I'm not good enough yet.\nYou've seen farther than me.$"
