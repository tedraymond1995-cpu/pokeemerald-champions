@ Pokémon Emerald Champions: reusable tutors for the moves that left the TM list
TMTutor_EventScript_Defense::
	lock
	faceplayer
	msgbox TMTutor_Text_DefenseIntro, MSGBOX_DEFAULT
TMTutor_EventScript_DefenseMenu::
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, TMTutor_Text_Name_PROTECT, TMTutor_Text_Name_TOXIC, TMTutor_Text_Name_TAUNT, TMTutor_Text_Name_ROAR, TMTutor_Text_Name_REST, TMTutor_Text_Name_REFLECT, TMTutor_Text_Name_LIGHT_SCREEN, gText_Exit
	switch VAR_RESULT
	case 0, TMTutor_EventScript_Defense_PROTECT
	case 1, TMTutor_EventScript_Defense_TOXIC
	case 2, TMTutor_EventScript_Defense_TAUNT
	case 3, TMTutor_EventScript_Defense_ROAR
	case 4, TMTutor_EventScript_Defense_REST
	case 5, TMTutor_EventScript_Defense_REFLECT
	case 6, TMTutor_EventScript_Defense_LIGHT_SCREEN
	goto TMTutor_EventScript_Declined
TMTutor_EventScript_Defense_PROTECT::
	buffermovename STR_VAR_1, MOVE_PROTECT
	move_tutor MOVE_PROTECT, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Defense_TOXIC::
	buffermovename STR_VAR_1, MOVE_TOXIC
	move_tutor MOVE_TOXIC, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Defense_TAUNT::
	buffermovename STR_VAR_1, MOVE_TAUNT
	move_tutor MOVE_TAUNT, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Defense_ROAR::
	buffermovename STR_VAR_1, MOVE_ROAR
	move_tutor MOVE_ROAR, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Defense_REST::
	buffermovename STR_VAR_1, MOVE_REST
	move_tutor MOVE_REST, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Defense_REFLECT::
	buffermovename STR_VAR_1, MOVE_REFLECT
	move_tutor MOVE_REFLECT, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Defense_LIGHT_SCREEN::
	buffermovename STR_VAR_1, MOVE_LIGHT_SCREEN
	move_tutor MOVE_LIGHT_SCREEN, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_Text_DefenseIntro:
	.string "I teach the moves that keep a\nPOKéMON safe. Free, as often as\lyou like. Which move?$"

TMTutor_EventScript_Power::
	lock
	faceplayer
	msgbox TMTutor_Text_PowerIntro, MSGBOX_DEFAULT
TMTutor_EventScript_PowerMenu::
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, TMTutor_Text_Name_FIRE_BLAST, TMTutor_Text_Name_THUNDER, TMTutor_Text_Name_BLIZZARD, TMTutor_Text_Name_HYPER_BEAM, TMTutor_Text_Name_OVERHEAT, TMTutor_Text_Name_FOCUS_PUNCH, TMTutor_Text_Name_BRICK_BREAK, TMTutor_Text_Name_DRAGON_CLAW, TMTutor_Text_Name_IRON_TAIL, TMTutor_Text_Name_STEEL_WING, TMTutor_Text_Name_GIGA_DRAIN, TMTutor_Text_Name_BULLET_SEED, TMTutor_Text_Name_WATER_PULSE, TMTutor_Text_Name_DIG, TMTutor_Text_Name_RETURN, TMTutor_Text_Name_HIDDEN_POWER, gText_Exit
	switch VAR_RESULT
	case 0, TMTutor_EventScript_Power_FIRE_BLAST
	case 1, TMTutor_EventScript_Power_THUNDER
	case 2, TMTutor_EventScript_Power_BLIZZARD
	case 3, TMTutor_EventScript_Power_HYPER_BEAM
	case 4, TMTutor_EventScript_Power_OVERHEAT
	case 5, TMTutor_EventScript_Power_FOCUS_PUNCH
	case 6, TMTutor_EventScript_Power_BRICK_BREAK
	case 7, TMTutor_EventScript_Power_DRAGON_CLAW
	case 8, TMTutor_EventScript_Power_IRON_TAIL
	case 9, TMTutor_EventScript_Power_STEEL_WING
	case 10, TMTutor_EventScript_Power_GIGA_DRAIN
	case 11, TMTutor_EventScript_Power_BULLET_SEED
	case 12, TMTutor_EventScript_Power_WATER_PULSE
	case 13, TMTutor_EventScript_Power_DIG
	case 14, TMTutor_EventScript_Power_RETURN
	case 15, TMTutor_EventScript_Power_HIDDEN_POWER
	goto TMTutor_EventScript_Declined
TMTutor_EventScript_Power_FIRE_BLAST::
	buffermovename STR_VAR_1, MOVE_FIRE_BLAST
	move_tutor MOVE_FIRE_BLAST, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_THUNDER::
	buffermovename STR_VAR_1, MOVE_THUNDER
	move_tutor MOVE_THUNDER, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_BLIZZARD::
	buffermovename STR_VAR_1, MOVE_BLIZZARD
	move_tutor MOVE_BLIZZARD, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_HYPER_BEAM::
	buffermovename STR_VAR_1, MOVE_HYPER_BEAM
	move_tutor MOVE_HYPER_BEAM, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_OVERHEAT::
	buffermovename STR_VAR_1, MOVE_OVERHEAT
	move_tutor MOVE_OVERHEAT, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_FOCUS_PUNCH::
	buffermovename STR_VAR_1, MOVE_FOCUS_PUNCH
	move_tutor MOVE_FOCUS_PUNCH, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_BRICK_BREAK::
	buffermovename STR_VAR_1, MOVE_BRICK_BREAK
	move_tutor MOVE_BRICK_BREAK, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_DRAGON_CLAW::
	buffermovename STR_VAR_1, MOVE_DRAGON_CLAW
	move_tutor MOVE_DRAGON_CLAW, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_IRON_TAIL::
	buffermovename STR_VAR_1, MOVE_IRON_TAIL
	move_tutor MOVE_IRON_TAIL, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_STEEL_WING::
	buffermovename STR_VAR_1, MOVE_STEEL_WING
	move_tutor MOVE_STEEL_WING, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_GIGA_DRAIN::
	buffermovename STR_VAR_1, MOVE_GIGA_DRAIN
	move_tutor MOVE_GIGA_DRAIN, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_BULLET_SEED::
	buffermovename STR_VAR_1, MOVE_BULLET_SEED
	move_tutor MOVE_BULLET_SEED, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_WATER_PULSE::
	buffermovename STR_VAR_1, MOVE_WATER_PULSE
	move_tutor MOVE_WATER_PULSE, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_DIG::
	buffermovename STR_VAR_1, MOVE_DIG
	move_tutor MOVE_DIG, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_RETURN::
	buffermovename STR_VAR_1, MOVE_RETURN
	move_tutor MOVE_RETURN, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Power_HIDDEN_POWER::
	buffermovename STR_VAR_1, MOVE_HIDDEN_POWER
	move_tutor MOVE_HIDDEN_POWER, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_Text_PowerIntro:
	.string "I teach the big attacks of old.\nFree, as often as you like.\pWhich move?$"

TMTutor_EventScript_Setup::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE07_GET, TMTutor_EventScript_SetupNotYet
	msgbox TMTutor_Text_SetupIntro, MSGBOX_DEFAULT
TMTutor_EventScript_SetupMenu::
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, TMTutor_Text_Name_SWORDS_DANCE, TMTutor_Text_Name_CALM_MIND, TMTutor_Text_Name_DRAGON_DANCE, TMTutor_Text_Name_NASTY_PLOT, TMTutor_Text_Name_BULK_UP, TMTutor_Text_Name_AGILITY, gText_Exit
	switch VAR_RESULT
	case 0, TMTutor_EventScript_Setup_SWORDS_DANCE
	case 1, TMTutor_EventScript_Setup_CALM_MIND
	case 2, TMTutor_EventScript_Setup_DRAGON_DANCE
	case 3, TMTutor_EventScript_Setup_NASTY_PLOT
	case 4, TMTutor_EventScript_Setup_BULK_UP
	case 5, TMTutor_EventScript_Setup_AGILITY
	goto TMTutor_EventScript_Declined
TMTutor_EventScript_Setup_SWORDS_DANCE::
	buffermovename STR_VAR_1, MOVE_SWORDS_DANCE
	move_tutor MOVE_SWORDS_DANCE, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Setup_CALM_MIND::
	buffermovename STR_VAR_1, MOVE_CALM_MIND
	move_tutor MOVE_CALM_MIND, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Setup_DRAGON_DANCE::
	buffermovename STR_VAR_1, MOVE_DRAGON_DANCE
	move_tutor MOVE_DRAGON_DANCE, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Setup_NASTY_PLOT::
	buffermovename STR_VAR_1, MOVE_NASTY_PLOT
	move_tutor MOVE_NASTY_PLOT, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Setup_BULK_UP::
	buffermovename STR_VAR_1, MOVE_BULK_UP
	move_tutor MOVE_BULK_UP, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_Setup_AGILITY::
	buffermovename STR_VAR_1, MOVE_AGILITY
	move_tutor MOVE_AGILITY, TMTutor_Text_Teach, TMTutor_Text_WhichMon, TMTutor_EventScript_Declined, TMTutor_EventScript_Taught
	end
TMTutor_EventScript_SetupNotYet::
	msgbox TMTutor_Text_SetupNotYet, MSGBOX_DEFAULT
	release
	end
TMTutor_Text_SetupIntro:
	.string "You beat TATE and LIZA! Then I'll\nteach you how to power up. Free,\las often as you like. Which move?$"

TMTutor_EventScript_Declined::
	msgbox TMTutor_Text_Declined, MSGBOX_DEFAULT
	release
	end

TMTutor_EventScript_Taught::
	msgbox TMTutor_Text_Taught, MSGBOX_DEFAULT
	release
	end

TMTutor_Text_Teach:
	.string "Teach {STR_VAR_1}?$"

TMTutor_Text_WhichMon:
	.string "Which POKéMON should learn it?$"

TMTutor_Text_Declined:
	.string "Come back any time.$"

TMTutor_Text_Taught:
	.string "There! Come back any time.$"

TMTutor_Text_SetupNotYet:
	.string "I teach moves that power a POKéMON\n"
	.string "up. Show me the MIND BADGE first.$"

TMTutor_Text_Name_AGILITY:
	.string "AGILITY$"
TMTutor_Text_Name_BLIZZARD:
	.string "BLIZZARD$"
TMTutor_Text_Name_BRICK_BREAK:
	.string "BRICK BREAK$"
TMTutor_Text_Name_BULK_UP:
	.string "BULK UP$"
TMTutor_Text_Name_BULLET_SEED:
	.string "BULLET SEED$"
TMTutor_Text_Name_CALM_MIND:
	.string "CALM MIND$"
TMTutor_Text_Name_DIG:
	.string "DIG$"
TMTutor_Text_Name_DRAGON_CLAW:
	.string "DRAGON CLAW$"
TMTutor_Text_Name_DRAGON_DANCE:
	.string "DRAGON DANCE$"
TMTutor_Text_Name_FIRE_BLAST:
	.string "FIRE BLAST$"
TMTutor_Text_Name_FOCUS_PUNCH:
	.string "FOCUS PUNCH$"
TMTutor_Text_Name_GIGA_DRAIN:
	.string "GIGA DRAIN$"
TMTutor_Text_Name_HIDDEN_POWER:
	.string "HIDDEN POWER$"
TMTutor_Text_Name_HYPER_BEAM:
	.string "HYPER BEAM$"
TMTutor_Text_Name_IRON_TAIL:
	.string "IRON TAIL$"
TMTutor_Text_Name_LIGHT_SCREEN:
	.string "LIGHT SCREEN$"
TMTutor_Text_Name_NASTY_PLOT:
	.string "NASTY PLOT$"
TMTutor_Text_Name_OVERHEAT:
	.string "OVERHEAT$"
TMTutor_Text_Name_PROTECT:
	.string "PROTECT$"
TMTutor_Text_Name_REFLECT:
	.string "REFLECT$"
TMTutor_Text_Name_REST:
	.string "REST$"
TMTutor_Text_Name_RETURN:
	.string "RETURN$"
TMTutor_Text_Name_ROAR:
	.string "ROAR$"
TMTutor_Text_Name_STEEL_WING:
	.string "STEEL WING$"
TMTutor_Text_Name_SWORDS_DANCE:
	.string "SWORDS DANCE$"
TMTutor_Text_Name_TAUNT:
	.string "TAUNT$"
TMTutor_Text_Name_THUNDER:
	.string "THUNDER$"
TMTutor_Text_Name_TOXIC:
	.string "TOXIC$"
TMTutor_Text_Name_WATER_PULSE:
	.string "WATER PULSE$"
