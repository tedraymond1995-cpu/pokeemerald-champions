ChampionsHall_Clair_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Clair_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Clair_OnFrame
	.byte 0

ChampionsHall_Clair_OnLoad:
	call_if_defeated TRAINER_ROGER, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Clair_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Clair_EventScript_WalkIn
	.2byte 0

ChampionsHall_Clair_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_ROGER, ChampionsHall_Clair_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Clair_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Clair_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_ROGER, ChampionsHall_Clair_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Clair_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ROGER, ChampionsHall_Clair_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Clair_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Clair_Text_Intro:
	.string "I am CLAIR, the world's best\nDRAGON master. I don't lose.\pDon't expect any mercy!$"
ChampionsHall_Clair_Text_Defeat:
	.string "...Fine. I lost.\nYou are worthy.$"
