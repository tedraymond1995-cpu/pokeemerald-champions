ChampionsHall_Erika_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Erika_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Erika_OnFrame
	.byte 0

ChampionsHall_Erika_OnLoad:
	call_if_defeated TRAINER_AIDAN, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Erika_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Erika_EventScript_WalkIn
	.2byte 0

ChampionsHall_Erika_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_AIDAN, ChampionsHall_Erika_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Erika_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Erika_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_AIDAN, ChampionsHall_Erika_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Erika_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_AIDAN, ChampionsHall_Erika_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Erika_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Erika_Text_Intro:
	.string "Oh... a challenger. Forgive me,\nI was dozing among the flowers.\pMy garden has grown sharper since\nCELADON. Shall we begin?$"
ChampionsHall_Erika_Text_Defeat:
	.string "Oh! I concede defeat.\nYou are remarkably strong.$"
