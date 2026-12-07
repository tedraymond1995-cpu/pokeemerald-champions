ChampionsHall_Giovanni_MapScripts::
	.byte 0

ChampionsHall_Giovanni_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_HENRY, ChampionsHall_Giovanni_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Giovanni_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HENRY, ChampionsHall_Giovanni_Text_Defeat
	call ChampionsHall_EventScript_Check_KANTO_HALL
	call ChampionsHall_EventScript_CheckAll
ChampionsHall_Giovanni_EventScript_After::
	msgbox ChampionsHall_Text_LeaderAfter, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Giovanni_EventScript_Return::
	lock
	faceplayer
	msgbox ChampionsHall_Text_ReturnOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ChampionsHall_Giovanni_EventScript_Stay
	closemessage
	warp MAP_BATTLE_FRONTIER_POKEMON_CENTER_1F, 13, 7
	waitstate
ChampionsHall_Giovanni_EventScript_Stay::
	release
	end

ChampionsHall_Giovanni_Text_Intro:
	.string "So you are the one they call Hoenn's\nCHAMPION. I run a gym, and more.\pAllow me to show you what real power\nlooks like.$"
ChampionsHall_Giovanni_Text_Defeat:
	.string "I see... I underestimated you.\nA rare mistake.$"
