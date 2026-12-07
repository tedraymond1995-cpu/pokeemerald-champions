ChampionsHall_Sabrina_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Sabrina_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Sabrina_OnFrame
	.byte 0

ChampionsHall_Sabrina_OnLoad:
	call_if_defeated TRAINER_DONNY, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Sabrina_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Sabrina_EventScript_WalkIn
	.2byte 0

ChampionsHall_Sabrina_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_DONNY, ChampionsHall_Sabrina_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Sabrina_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Sabrina_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_DONNY, ChampionsHall_Sabrina_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Sabrina_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DONNY, ChampionsHall_Sabrina_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Sabrina_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Sabrina_Text_Intro:
	.string "I saw your arrival in a vision.\nI also saw how this battle ends.\pShall we see if you can change it?$"
ChampionsHall_Sabrina_Text_Defeat:
	.string "This... was not what I foresaw.$"
