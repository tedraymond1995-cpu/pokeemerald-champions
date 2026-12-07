ChampionsHall_Raihan_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Raihan_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Raihan_OnFrame
	.byte 0

ChampionsHall_Raihan_OnLoad:
	call_if_defeated TRAINER_RICHARD, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Raihan_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Raihan_EventScript_WalkIn
	.2byte 0

ChampionsHall_Raihan_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_RICHARD, ChampionsHall_Raihan_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Raihan_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Raihan_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_RICHARD, ChampionsHall_Raihan_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Raihan_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RICHARD, ChampionsHall_Raihan_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Raihan_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Raihan_Text_Intro:
	.string "Raihan's the name! Hold on, gotta\ntake a selfie first. Perfect.\pNow let's see you handle a storm!$"
ChampionsHall_Raihan_Text_Defeat:
	.string "Not bad! Not bad at all!\nI'm posting this one.$"
