ChampionsHall_Elesa_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Elesa_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Elesa_OnFrame
	.byte 0

ChampionsHall_Elesa_OnLoad:
	call_if_defeated TRAINER_REED, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Elesa_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Elesa_EventScript_WalkIn
	.2byte 0

ChampionsHall_Elesa_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_REED, ChampionsHall_Elesa_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Elesa_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Elesa_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_REED, ChampionsHall_Elesa_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Elesa_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_REED, ChampionsHall_Elesa_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Elesa_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Elesa_Text_Intro:
	.string "Welcome to the runway! I'm ELESA.\nMy POKéMON shine brightest on stage.\pCan you keep up with them?$"
ChampionsHall_Elesa_Text_Defeat:
	.string "Dazzling... you outshone me.$"
