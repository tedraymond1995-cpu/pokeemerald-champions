ChampionsHall_Roxie_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Roxie_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Roxie_OnFrame
	.byte 0

ChampionsHall_Roxie_OnLoad:
	call_if_defeated TRAINER_TISHA, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Roxie_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Roxie_EventScript_WalkIn
	.2byte 0

ChampionsHall_Roxie_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_TISHA, ChampionsHall_Roxie_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Roxie_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Roxie_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_TISHA, ChampionsHall_Roxie_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Roxie_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_TISHA, ChampionsHall_Roxie_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Roxie_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Roxie_Text_Intro:
	.string "Yo! Ready to rock?\nMy band's on tour, you're the stage!\pLet's make some NOISE!$"
ChampionsHall_Roxie_Text_Defeat:
	.string "Whoa... you totally drowned us out!$"
