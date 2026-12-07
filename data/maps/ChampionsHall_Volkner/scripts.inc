ChampionsHall_Volkner_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Volkner_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Volkner_OnFrame
	.byte 0

ChampionsHall_Volkner_OnLoad:
	call_if_defeated TRAINER_CARLEE, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Volkner_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Volkner_EventScript_WalkIn
	.2byte 0

ChampionsHall_Volkner_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_CARLEE, ChampionsHall_Volkner_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Volkner_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Volkner_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_CARLEE, ChampionsHall_Volkner_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Volkner_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CARLEE, ChampionsHall_Volkner_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Volkner_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Volkner_Text_Intro:
	.string "I was bored of battles that ended\nin a flash. Then I heard of you.\pDon't let me down. Give me a spark!$"
ChampionsHall_Volkner_Text_Defeat:
	.string "Hah... that's what I wanted.\nThanks.$"
