ChampionsHall_Valerie_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Valerie_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Valerie_OnFrame
	.byte 0

ChampionsHall_Valerie_OnLoad:
	call_if_defeated TRAINER_SANTIAGO, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Valerie_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Valerie_EventScript_WalkIn
	.2byte 0

ChampionsHall_Valerie_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_SANTIAGO, ChampionsHall_Valerie_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Valerie_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Valerie_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_SANTIAGO, ChampionsHall_Valerie_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Valerie_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SANTIAGO, ChampionsHall_Valerie_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	call ChampionsHall_Valerie_Reward
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Valerie_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Valerie_Reward::
	msgbox ChampionsHall_Text_HallReward, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, ChampionsHall_ValerieReward_Text_Choice0, ChampionsHall_ValerieReward_Text_Choice1, ChampionsHall_ValerieReward_Text_Choice2
	switch VAR_RESULT
	case 0, ChampionsHall_ValerieReward_EventScript_Give0
	case 1, ChampionsHall_ValerieReward_EventScript_Give1
	case 2, ChampionsHall_ValerieReward_EventScript_Give2
	goto ChampionsHall_ValerieReward_EventScript_Give0
ChampionsHall_ValerieReward_EventScript_Give0::
	givemon SPECIES_TORNADUS_INCARNATE, 90
	goto ChampionsHall_ValerieReward_EventScript_Given
ChampionsHall_ValerieReward_EventScript_Give1::
	givemon SPECIES_THUNDURUS_INCARNATE, 90
	goto ChampionsHall_ValerieReward_EventScript_Given
ChampionsHall_ValerieReward_EventScript_Give2::
	givemon SPECIES_LANDORUS_INCARNATE, 90
	goto ChampionsHall_ValerieReward_EventScript_Given
ChampionsHall_ValerieReward_EventScript_Given::
	special SetGiftMonPerfectIVs
	playfanfare MUS_OBTAIN_ITEM
	msgbox ChampionsHall_Text_RewardGiven, MSGBOX_DEFAULT
	waitfanfare
	return
ChampionsHall_ValerieReward_Text_Choice0:
	.string "TORNADUS$"
ChampionsHall_ValerieReward_Text_Choice1:
	.string "THUNDURUS$"
ChampionsHall_ValerieReward_Text_Choice2:
	.string "LANDORUS$"
ChampionsHall_Valerie_Text_Intro:
	.string "Oh... you have come. I was dreaming\nof a butterfly in the rain.\pPlease, dance with my FAIRY POKéMON.$"
ChampionsHall_Valerie_Text_Defeat:
	.string "How lovely... I will remember this.$"
