ChampionsHall_Giovanni_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Giovanni_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Giovanni_OnFrame
	.byte 0

ChampionsHall_Giovanni_OnLoad:
	call_if_defeated TRAINER_HENRY, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Giovanni_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Giovanni_EventScript_WalkIn
	.2byte 0

ChampionsHall_Giovanni_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_HENRY, ChampionsHall_Giovanni_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Giovanni_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Giovanni_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_HENRY, ChampionsHall_Giovanni_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Giovanni_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_HENRY, ChampionsHall_Giovanni_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	call ChampionsHall_Giovanni_Reward
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Giovanni_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Giovanni_Reward::
	msgbox ChampionsHall_Text_HallReward, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, ChampionsHall_GiovanniReward_Text_Choice0, ChampionsHall_GiovanniReward_Text_Choice1, ChampionsHall_GiovanniReward_Text_Choice2
	switch VAR_RESULT
	case 0, ChampionsHall_GiovanniReward_EventScript_Give0
	case 1, ChampionsHall_GiovanniReward_EventScript_Give1
	case 2, ChampionsHall_GiovanniReward_EventScript_Give2
	goto ChampionsHall_GiovanniReward_EventScript_Give0
ChampionsHall_GiovanniReward_EventScript_Give0::
	givemon SPECIES_ARTICUNO, 90
	goto ChampionsHall_GiovanniReward_EventScript_Given
ChampionsHall_GiovanniReward_EventScript_Give1::
	givemon SPECIES_ZAPDOS, 90
	goto ChampionsHall_GiovanniReward_EventScript_Given
ChampionsHall_GiovanniReward_EventScript_Give2::
	givemon SPECIES_MOLTRES, 90
	goto ChampionsHall_GiovanniReward_EventScript_Given
ChampionsHall_GiovanniReward_EventScript_Given::
	special SetGiftMonPerfectIVs
	playfanfare MUS_OBTAIN_ITEM
	msgbox ChampionsHall_Text_RewardGiven, MSGBOX_DEFAULT
	waitfanfare
	return
ChampionsHall_GiovanniReward_Text_Choice0:
	.string "ARTICUNO$"
ChampionsHall_GiovanniReward_Text_Choice1:
	.string "ZAPDOS$"
ChampionsHall_GiovanniReward_Text_Choice2:
	.string "MOLTRES$"
ChampionsHall_Giovanni_Text_Intro:
	.string "So you are the one they call Hoenn's\nCHAMPION. I run a gym, and more.\pAllow me to show you what real power\nlooks like.$"
ChampionsHall_Giovanni_Text_Defeat:
	.string "I see... I underestimated you.\nA rare mistake.$"
