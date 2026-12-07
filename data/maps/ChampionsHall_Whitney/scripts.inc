ChampionsHall_Whitney_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Whitney_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Whitney_OnFrame
	.byte 0

ChampionsHall_Whitney_OnLoad:
	call_if_defeated TRAINER_JONAH, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Whitney_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Whitney_EventScript_WalkIn
	.2byte 0

ChampionsHall_Whitney_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_JONAH, ChampionsHall_Whitney_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Whitney_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Whitney_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_JONAH, ChampionsHall_Whitney_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Whitney_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JONAH, ChampionsHall_Whitney_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Whitney_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Whitney_Text_Intro:
	.string "Hiii! Everyone says I'm the scariest\nGYM LEADER ever. Isn't that mean?\pWell, my MILTANK says hi!$"
ChampionsHall_Whitney_Text_Defeat:
	.string "Waaah! You meanie!\nOkay, fine... you win.$"
