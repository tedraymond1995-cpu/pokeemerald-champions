ChampionsHall_Fantina_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Fantina_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Fantina_OnFrame
	.byte 0

ChampionsHall_Fantina_OnLoad:
	call_if_defeated TRAINER_HARRISON, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Fantina_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Fantina_EventScript_WalkIn
	.2byte 0

ChampionsHall_Fantina_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_HARRISON, ChampionsHall_Fantina_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Fantina_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Fantina_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_HARRISON, ChampionsHall_Fantina_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Fantina_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HARRISON, ChampionsHall_Fantina_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Fantina_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Fantina_Text_Intro:
	.string "Bonjour! I am FANTINA!\nMy POKéMON, they dance like flames.\pLet us make this battle beautiful!$"
ChampionsHall_Fantina_Text_Defeat:
	.string "Magnifique! You are so strong!$"
