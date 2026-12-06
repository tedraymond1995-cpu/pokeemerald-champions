LavaridgeTown_House_MapScripts::
	.byte 0

LavaridgeTown_House_EventScript_OldMan::
	msgbox LavaridgeTown_House_Text_WifeWarmingEggInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_House_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox LavaridgeTown_House_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

LavaridgeTown_House_Text_WifeWarmingEggInHotSprings:
	.string "My wife's warming an EGG in the hot\n"
	.string "springs. This is what she told me.\p"
	.string "She left two POKéMON with the DAY CARE.\n"
	.string "And they discovered that EGG!$"

LavaridgeTown_House_Text_Zigzagoon:
	.string "ZIGZAGOON: Pshoo!$"


@ Pokémon Emerald Champions: an in-game trade that takes any Pokémon.
LavaridgeTown_House_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_LAVARIDGE_NPC_TRADE_COMPLETED, LavaridgeTown_House_EventScript_TradeCompleted
	ingame_trade_any INGAME_TRADE_WEEZING_GALAR, LavaridgeTown_House_Text_WillTrade, LavaridgeTown_House_EventScript_DeclineTrade, LavaridgeTown_House_EventScript_Egg, LavaridgeTown_House_Text_TakeCare
	setflag FLAG_LAVARIDGE_NPC_TRADE_COMPLETED
	release
	end

LavaridgeTown_House_EventScript_DeclineTrade::
	msgbox LavaridgeTown_House_Text_Decline, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_EventScript_Egg::
	msgbox LavaridgeTown_House_Text_Egg, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_EventScript_TradeCompleted::
	msgbox LavaridgeTown_House_Text_Completed, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_Text_WillTrade:
	.string "My {STR_VAR_2} swam all the way here\n"
	.string "from the sea to soak in the springs!\p"
	.string "The hot water suits it, but I'd\n"
	.string "love a POKéMON from around here.\p"
	.string "I'll trade it for any POKéMON.\n"
	.string "It'll be as strong as the one you\l"
	.string "give me. Want to trade?$"

LavaridgeTown_House_Text_TakeCare:
	.string "A {STR_VAR_1}! Thank you!\n"
	.string "Please take good care of {STR_VAR_2}.$"

LavaridgeTown_House_Text_Egg:
	.string "Oh, that's an EGG. I'd like a\n"
	.string "POKéMON that's already hatched.$"

LavaridgeTown_House_Text_Decline:
	.string "That's all right. The offer stands\n"
	.string "if you change your mind.$"

LavaridgeTown_House_Text_Completed:
	.string "The POKéMON you gave me loves the\n"
	.string "hot springs!$"
