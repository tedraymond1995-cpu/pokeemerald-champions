ChampionsHall_Iono_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Iono_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Iono_OnFrame
	.byte 0

ChampionsHall_Iono_OnLoad:
	call_if_defeated TRAINER_DARCY, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Iono_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Iono_EventScript_WalkIn
	.2byte 0

ChampionsHall_Iono_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_DARCY, ChampionsHall_Iono_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Iono_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Iono_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_DARCY, ChampionsHall_Iono_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Iono_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DARCY, ChampionsHall_Iono_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	call ChampionsHall_Iono_Reward
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Iono_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Iono_Reward::
	msgbox ChampionsHall_Text_HallReward, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, ChampionsHall_IonoReward_Text_Choice0, ChampionsHall_IonoReward_Text_Choice1, ChampionsHall_IonoReward_Text_Choice2, ChampionsHall_IonoReward_Text_Choice3
	switch VAR_RESULT
	case 0, ChampionsHall_IonoReward_EventScript_Give0
	case 1, ChampionsHall_IonoReward_EventScript_Give1
	case 2, ChampionsHall_IonoReward_EventScript_Give2
	case 3, ChampionsHall_IonoReward_EventScript_Give3
	goto ChampionsHall_IonoReward_EventScript_Give0
ChampionsHall_IonoReward_EventScript_Give0::
	givemon SPECIES_CHI_YU, 90
	goto ChampionsHall_IonoReward_EventScript_Given
ChampionsHall_IonoReward_EventScript_Give1::
	givemon SPECIES_CHIEN_PAO, 90
	goto ChampionsHall_IonoReward_EventScript_Given
ChampionsHall_IonoReward_EventScript_Give2::
	givemon SPECIES_TING_LU, 90
	goto ChampionsHall_IonoReward_EventScript_Given
ChampionsHall_IonoReward_EventScript_Give3::
	givemon SPECIES_WO_CHIEN, 90
	goto ChampionsHall_IonoReward_EventScript_Given
ChampionsHall_IonoReward_EventScript_Given::
	special SetGiftMonPerfectIVs
	playfanfare MUS_OBTAIN_ITEM
	msgbox ChampionsHall_Text_RewardGiven, MSGBOX_DEFAULT
	waitfanfare
	return
ChampionsHall_IonoReward_Text_Choice0:
	.string "CHI-YU$"
ChampionsHall_IonoReward_Text_Choice1:
	.string "CHIEN-PAO$"
ChampionsHall_IonoReward_Text_Choice2:
	.string "TING-LU$"
ChampionsHall_IonoReward_Text_Choice3:
	.string "WO-CHIEN$"
ChampionsHall_Iono_Text_Intro:
	.string "Ello, ello, hola! It's ya girl IONO!\nWe're live! Chat, are you ready?\pLet's make this stream go viral!$"
ChampionsHall_Iono_Text_Defeat:
	.string "Ugh, you got me! Chat's going wild!\nGG, Champion!$"
