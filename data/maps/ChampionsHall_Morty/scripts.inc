ChampionsHall_Morty_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Morty_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Morty_OnFrame
	.byte 0

ChampionsHall_Morty_OnLoad:
	call_if_defeated TRAINER_ALEXA, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Morty_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Morty_EventScript_WalkIn
	.2byte 0

ChampionsHall_Morty_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_ALEXA, ChampionsHall_Morty_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Morty_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Morty_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_ALEXA, ChampionsHall_Morty_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Morty_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ALEXA, ChampionsHall_Morty_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	call ChampionsHall_Morty_Reward
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end
ChampionsHall_Morty_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Morty_Reward::
	msgbox ChampionsHall_Text_HallReward, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, ChampionsHall_MortyReward_Text_Choice0, ChampionsHall_MortyReward_Text_Choice1, ChampionsHall_MortyReward_Text_Choice2
	switch VAR_RESULT
	case 0, ChampionsHall_MortyReward_EventScript_Give0
	case 1, ChampionsHall_MortyReward_EventScript_Give1
	case 2, ChampionsHall_MortyReward_EventScript_Give2
	goto ChampionsHall_MortyReward_EventScript_Give0
ChampionsHall_MortyReward_EventScript_Give0::
	givemon SPECIES_RAIKOU, 90
	goto ChampionsHall_MortyReward_EventScript_Given
ChampionsHall_MortyReward_EventScript_Give1::
	givemon SPECIES_ENTEI, 90
	goto ChampionsHall_MortyReward_EventScript_Given
ChampionsHall_MortyReward_EventScript_Give2::
	givemon SPECIES_SUICUNE, 90
	goto ChampionsHall_MortyReward_EventScript_Given
ChampionsHall_MortyReward_EventScript_Given::
	special SetGiftMonPerfectIVs
	playfanfare MUS_OBTAIN_ITEM
	msgbox ChampionsHall_Text_RewardGiven, MSGBOX_DEFAULT
	waitfanfare
	return
ChampionsHall_MortyReward_Text_Choice0:
	.string "RAIKOU$"
ChampionsHall_MortyReward_Text_Choice1:
	.string "ENTEI$"
ChampionsHall_MortyReward_Text_Choice2:
	.string "SUICUNE$"
ChampionsHall_Morty_Text_Intro:
	.string "They say the legendary POKéMON\nappear to those who can see.\pLet me see what you can see.$"
ChampionsHall_Morty_Text_Defeat:
	.string "I'm not good enough yet.\nYou've seen farther than me.$"
