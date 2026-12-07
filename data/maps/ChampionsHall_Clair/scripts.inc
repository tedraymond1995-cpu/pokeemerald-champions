ChampionsHall_Clair_MapScripts::
	.byte 0

ChampionsHall_Clair_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_ROGER, ChampionsHall_Clair_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Clair_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ROGER, ChampionsHall_Clair_Text_Defeat
	call ChampionsHall_EventScript_Check_JOHTO_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Clair_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Clair_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Clair_EventScript_Stay
	closemessage
	warp MAP_FALLARBOR_TOWN_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Clair_EventScript_Stay::
	release
	end

ChampionsHall_Clair_Text_Intro:
	.string "I am CLAIR, the world's best\nDRAGON master. I don't lose.\pDon't expect any mercy!$"
ChampionsHall_Clair_Text_Defeat:
	.string "...Fine. I lost.\nYou are worthy.$"
