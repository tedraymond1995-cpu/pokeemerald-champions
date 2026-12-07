ChampionsHall_Cynthia_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, ChampionsHall_Cynthia_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChampionsHall_Cynthia_OnFrame
	.byte 0

ChampionsHall_Cynthia_OnLoad:
	call_if_defeated TRAINER_JONATHAN, PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	end

ChampionsHall_Cynthia_OnFrame:
	map_script_2 VAR_TEMP_1, 0, ChampionsHall_Cynthia_EventScript_WalkIn
	.2byte 0

ChampionsHall_Cynthia_EventScript_WalkIn::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_JONATHAN, ChampionsHall_Cynthia_EventScript_WalkInDone
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
ChampionsHall_Cynthia_EventScript_WalkInDone::
	releaseall
	end

ChampionsHall_Cynthia_EventScript_Leader::
	lock
	faceplayer
	goto_if_defeated TRAINER_JONATHAN, ChampionsHall_Cynthia_EventScript_After
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox ChampionsHall_Cynthia_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JONATHAN, ChampionsHall_Cynthia_Text_Defeat
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	call ChampionsHall_Cynthia_Reward
	msgbox ChampionsHall_Text_Finished, MSGBOX_DEFAULT
	closemessage
	warp MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F, 17, 6
	waitstate
	release
	end
ChampionsHall_Cynthia_EventScript_After::
	msgbox ChampionsHall_Text_NextRoom, MSGBOX_DEFAULT
	release
	end

ChampionsHall_Cynthia_Reward::
	msgbox ChampionsHall_Text_HallReward, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, ChampionsHall_CynthiaReward_Text_Choice0, ChampionsHall_CynthiaReward_Text_Choice1, ChampionsHall_CynthiaReward_Text_Choice2
	switch VAR_RESULT
	case 0, ChampionsHall_CynthiaReward_EventScript_Give0
	case 1, ChampionsHall_CynthiaReward_EventScript_Give1
	case 2, ChampionsHall_CynthiaReward_EventScript_Give2
	goto ChampionsHall_CynthiaReward_EventScript_Give0
ChampionsHall_CynthiaReward_EventScript_Give0::
	givemon SPECIES_DIALGA, 90
	goto ChampionsHall_CynthiaReward_EventScript_Given
ChampionsHall_CynthiaReward_EventScript_Give1::
	givemon SPECIES_PALKIA, 90
	goto ChampionsHall_CynthiaReward_EventScript_Given
ChampionsHall_CynthiaReward_EventScript_Give2::
	givemon SPECIES_GIRATINA_ALTERED, 90
	goto ChampionsHall_CynthiaReward_EventScript_Given
ChampionsHall_CynthiaReward_EventScript_Given::
	special SetGiftMonPerfectIVs
	playfanfare MUS_OBTAIN_ITEM
	msgbox ChampionsHall_Text_RewardGiven, MSGBOX_DEFAULT
	waitfanfare
	return
ChampionsHall_CynthiaReward_Text_Choice0:
	.string "DIALGA$"
ChampionsHall_CynthiaReward_Text_Choice1:
	.string "PALKIA$"
ChampionsHall_CynthiaReward_Text_Choice2:
	.string "GIRATINA$"
ChampionsHall_Cynthia_Text_Intro:
	.string "You came all this way. Every leader,\nevery region... and now me.\pI am CYNTHIA. Here, every one of my\nPOKéMON may MEGA EVOLVE.\pShow me everything you have!$"
ChampionsHall_Cynthia_Text_Defeat:
	.string "That was a wonderful battle.\nYou are a true CHAMPION.$"
