@ Pokémon Emerald Champions: the held item exchange (the owner, 1 Dec 2026).
@ Capt. Stern lets the player pick one of five strong held items after the museum
@ (ItemExchange_EventScript_PickFirst). The exchange clerk at Slateport's market swaps
@ any of the five the player carries in the bag for another of the five, as often as
@ they like. More of these items come later as rewards.
@ Menu ids: 0 Leftovers, 1 Assault Vest, 2 Choice Band, 3 Choice Specs, 4 Choice Scarf, 5 cancel.

ItemExchange_EventScript_PickFirst::
	msgbox ItemExchange_Text_PickFirst, MSGBOX_DEFAULT
	call ItemExchange_EventScript_PushAll
	dynmultistack 0, 0, TRUE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	copyvar VAR_0x8009, VAR_RESULT
	call ItemExchange_EventScript_GiveChosen
	msgbox ItemExchange_Text_SwapAtMarket, MSGBOX_DEFAULT
	return

ItemExchange_EventScript_Clerk::
	lock
	faceplayer
	msgbox ItemExchange_Text_ClerkIntro, MSGBOX_DEFAULT
	setvar VAR_0x8009, 0
	checkitem ITEM_LEFTOVERS
	call_if_eq VAR_RESULT, TRUE, ItemExchange_EventScript_PushLeftovers
	checkitem ITEM_ASSAULT_VEST
	call_if_eq VAR_RESULT, TRUE, ItemExchange_EventScript_PushAssaultVest
	checkitem ITEM_CHOICE_BAND
	call_if_eq VAR_RESULT, TRUE, ItemExchange_EventScript_PushChoiceBand
	checkitem ITEM_CHOICE_SPECS
	call_if_eq VAR_RESULT, TRUE, ItemExchange_EventScript_PushChoiceSpecs
	checkitem ITEM_CHOICE_SCARF
	call_if_eq VAR_RESULT, TRUE, ItemExchange_EventScript_PushChoiceScarf
	goto_if_eq VAR_0x8009, 0, ItemExchange_EventScript_NothingToSwap
	dynmultipush ItemExchange_Text_Cancel, 5
	message ItemExchange_Text_WhichToGive
	waitmessage
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, 5, ItemExchange_EventScript_Cancel
	copyvar VAR_0x8008, VAR_RESULT
	call_if_ne VAR_0x8008, 0, ItemExchange_EventScript_PushLeftovers
	call_if_ne VAR_0x8008, 1, ItemExchange_EventScript_PushAssaultVest
	call_if_ne VAR_0x8008, 2, ItemExchange_EventScript_PushChoiceBand
	call_if_ne VAR_0x8008, 3, ItemExchange_EventScript_PushChoiceSpecs
	call_if_ne VAR_0x8008, 4, ItemExchange_EventScript_PushChoiceScarf
	dynmultipush ItemExchange_Text_Cancel, 5
	message ItemExchange_Text_WhichToGet
	waitmessage
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, 5, ItemExchange_EventScript_Cancel
	copyvar VAR_0x8009, VAR_RESULT
	call ItemExchange_EventScript_TakeGiven
	call ItemExchange_EventScript_GiveChosen
	msgbox ItemExchange_Text_Done, MSGBOX_DEFAULT
	release
	end

ItemExchange_EventScript_NothingToSwap::
	msgbox ItemExchange_Text_NothingToSwap, MSGBOX_DEFAULT
	release
	end

ItemExchange_EventScript_Cancel::
	msgbox ItemExchange_Text_ComeBack, MSGBOX_DEFAULT
	release
	end

ItemExchange_EventScript_PushAll::
	call ItemExchange_EventScript_PushLeftovers
	call ItemExchange_EventScript_PushAssaultVest
	call ItemExchange_EventScript_PushChoiceBand
	call ItemExchange_EventScript_PushChoiceSpecs
	call ItemExchange_EventScript_PushChoiceScarf
	return

ItemExchange_EventScript_PushLeftovers::
	dynmultipush ItemExchange_Text_Leftovers, 0
	addvar VAR_0x8009, 1
	return
ItemExchange_EventScript_PushAssaultVest::
	dynmultipush ItemExchange_Text_AssaultVest, 1
	addvar VAR_0x8009, 1
	return
ItemExchange_EventScript_PushChoiceBand::
	dynmultipush ItemExchange_Text_ChoiceBand, 2
	addvar VAR_0x8009, 1
	return
ItemExchange_EventScript_PushChoiceSpecs::
	dynmultipush ItemExchange_Text_ChoiceSpecs, 3
	addvar VAR_0x8009, 1
	return
ItemExchange_EventScript_PushChoiceScarf::
	dynmultipush ItemExchange_Text_ChoiceScarf, 4
	addvar VAR_0x8009, 1
	return

@ Takes the item picked in VAR_0x8008.
ItemExchange_EventScript_TakeGiven::
	call_if_eq VAR_0x8008, 0, ItemExchange_EventScript_TakeLeftovers
	call_if_eq VAR_0x8008, 1, ItemExchange_EventScript_TakeAssaultVest
	call_if_eq VAR_0x8008, 2, ItemExchange_EventScript_TakeChoiceBand
	call_if_eq VAR_0x8008, 3, ItemExchange_EventScript_TakeChoiceSpecs
	call_if_eq VAR_0x8008, 4, ItemExchange_EventScript_TakeChoiceScarf
	return
ItemExchange_EventScript_TakeLeftovers::
	removeitem ITEM_LEFTOVERS
	return
ItemExchange_EventScript_TakeAssaultVest::
	removeitem ITEM_ASSAULT_VEST
	return
ItemExchange_EventScript_TakeChoiceBand::
	removeitem ITEM_CHOICE_BAND
	return
ItemExchange_EventScript_TakeChoiceSpecs::
	removeitem ITEM_CHOICE_SPECS
	return
ItemExchange_EventScript_TakeChoiceScarf::
	removeitem ITEM_CHOICE_SCARF
	return

@ Gives the item picked in VAR_0x8009.
ItemExchange_EventScript_GiveChosen::
	call_if_eq VAR_0x8009, 0, ItemExchange_EventScript_GiveLeftovers
	call_if_eq VAR_0x8009, 1, ItemExchange_EventScript_GiveAssaultVest
	call_if_eq VAR_0x8009, 2, ItemExchange_EventScript_GiveChoiceBand
	call_if_eq VAR_0x8009, 3, ItemExchange_EventScript_GiveChoiceSpecs
	call_if_eq VAR_0x8009, 4, ItemExchange_EventScript_GiveChoiceScarf
	return
ItemExchange_EventScript_GiveLeftovers::
	giveitem ITEM_LEFTOVERS
	return
ItemExchange_EventScript_GiveAssaultVest::
	giveitem ITEM_ASSAULT_VEST
	return
ItemExchange_EventScript_GiveChoiceBand::
	giveitem ITEM_CHOICE_BAND
	return
ItemExchange_EventScript_GiveChoiceSpecs::
	giveitem ITEM_CHOICE_SPECS
	return
ItemExchange_EventScript_GiveChoiceScarf::
	giveitem ITEM_CHOICE_SCARF
	return

ItemExchange_Text_Leftovers:
	.string "LEFTOVERS$"
ItemExchange_Text_AssaultVest:
	.string "ASSAULT VEST$"
ItemExchange_Text_ChoiceBand:
	.string "CHOICE BAND$"
ItemExchange_Text_ChoiceSpecs:
	.string "CHOICE SPECS$"
ItemExchange_Text_ChoiceScarf:
	.string "CHOICE SCARF$"
ItemExchange_Text_Cancel:
	.string "CANCEL$"

ItemExchange_Text_PickFirst:
	.string "I want to thank you properly.\n"
	.string "Our sponsors gave me these.\p"
	.string "Choose whichever one suits you best.$"

ItemExchange_Text_SwapAtMarket:
	.string "If it doesn't suit you later, the\n"
	.string "trader at SLATEPORT's market will\l"
	.string "swap it for one of the others.$"

ItemExchange_Text_ClerkIntro:
	.string "Welcome to the ITEM EXCHANGE!\p"
	.string "Bring me LEFTOVERS, an ASSAULT VEST,\n"
	.string "or a CHOICE BAND, SPECS or SCARF,\l"
	.string "and I'll swap it for another one.\l"
	.string "No charge, as often as you like!$"

ItemExchange_Text_NothingToSwap:
	.string "You don't have any in your BAG.\p"
	.string "If a POKéMON is holding one, take it\n"
	.string "back first, then come see me.$"

ItemExchange_Text_WhichToGive:
	.string "Which one will you trade in?$"

ItemExchange_Text_WhichToGet:
	.string "And which one do you want?$"

ItemExchange_Text_Done:
	.string "There you go! Come back anytime.$"

ItemExchange_Text_ComeBack:
	.string "No problem. Come back anytime!$"
