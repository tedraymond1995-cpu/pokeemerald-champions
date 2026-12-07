ChampionsHall_Gardenia_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Gardenia_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Gardenia_OnFrame
	.byte 0

ChampionsHall_Gardenia_OnLoad:
	call_if_defeated TRAINER_CLARENCE, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Gardenia_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Gardenia_EventScript_WalkIn
	.2byte 0

ChampionsHall_Gardenia_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_CLARENCE, ChampionsHall_Gardenia_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Gardenia_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Gardenia_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_CLARENCE, ChampionsHall_Gardenia_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Gardenia_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CLARENCE, ChampionsHall_Gardenia_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	call ChampionsHall_Gardenia_Reward
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Gardenia_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Gardenia_Reward::
	msgbox ChampionsHall_Text_HallReward, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, ChampionsHall_GardeniaReward_Text_Choice0, ChampionsHall_GardeniaReward_Text_Choice1, ChampionsHall_GardeniaReward_Text_Choice2
	switch VAR_RESULT
	case 0, ChampionsHall_GardeniaReward_EventScript_Give0
	case 1, ChampionsHall_GardeniaReward_EventScript_Give1
	case 2, ChampionsHall_GardeniaReward_EventScript_Give2
	goto ChampionsHall_GardeniaReward_EventScript_Give0
ChampionsHall_GardeniaReward_EventScript_Give0::
	givemon SPECIES_HEATRAN, 90
	goto ChampionsHall_GardeniaReward_EventScript_Given
ChampionsHall_GardeniaReward_EventScript_Give1::
	givemon SPECIES_CRESSELIA, 90
	goto ChampionsHall_GardeniaReward_EventScript_Given
ChampionsHall_GardeniaReward_EventScript_Give2::
	givemon SPECIES_AZELF, 90
	goto ChampionsHall_GardeniaReward_EventScript_Given
ChampionsHall_GardeniaReward_EventScript_Given::
	special SetGiftMonPerfectIVs
	playfanfare MUS_OBTAIN_ITEM
	msgbox ChampionsHall_Text_RewardGiven, MSGBOX_DEFAULT
	waitfanfare
	return
ChampionsHall_GardeniaReward_Text_Choice0:
	.string "HEATRAN$"
ChampionsHall_GardeniaReward_Text_Choice1:
	.string "CRESSELIA$"
ChampionsHall_GardeniaReward_Text_Choice2:
	.string "AZELF$"
ChampionsHall_Gardenia_Text_Intro:
	.string "Hi! I'm GARDENIA! I've been looking\nforward to this all day!\pMy grass POKéMON grow strong here!$"
ChampionsHall_Gardenia_Text_Defeat:
	.string "Amazing! You really are strong!$"
