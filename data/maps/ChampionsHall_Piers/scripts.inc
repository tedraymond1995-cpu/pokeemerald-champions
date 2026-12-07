ChampionsHall_Piers_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Piers_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Piers_OnFrame
	.byte 0

ChampionsHall_Piers_OnLoad:
	call_if_defeated TRAINER_SUSIE, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Piers_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Piers_EventScript_WalkIn
	.2byte 0

ChampionsHall_Piers_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_SUSIE, ChampionsHall_Piers_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Piers_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Piers_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_SUSIE, ChampionsHall_Piers_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Piers_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SUSIE, ChampionsHall_Piers_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Piers_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Piers_Text_Intro:
	.string "Here comes the gig nobody asked for.\nI'm PIERS. We play dirty.\pHit it, lads.$"
ChampionsHall_Piers_Text_Defeat:
	.string "That's the end of the set.\nYou were the better act.$"
