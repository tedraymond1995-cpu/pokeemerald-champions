MauvilleCity_House2_MapScripts::
	.byte 0

MauvilleCity_House2_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_COIN_CASE, MauvilleCity_House2_EventScript_ReceivedCoinCase
	msgbox MauvilleCity_House2_Text_BuyHarborMailAtSlateport, MSGBOX_DEFAULT
	checkitem ITEM_HARBOR_MAIL
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_House2_EventScript_AskToTradeForHarborMail
	release
	end

MauvilleCity_House2_EventScript_AskToTradeForHarborMail::
	playse SE_PIN
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_LAST_TALKED, Common_Movement_Delay48
	waitmovement 0
	msgbox MauvilleCity_House2_Text_TradeHarborMailForCoinCase, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_House2_EventScript_AcceptTrade
	goto_if_eq VAR_RESULT, NO, MauvilleCity_House2_EventScript_DeclineTrade
	end

MauvilleCity_House2_EventScript_AcceptTrade::
	msgbox MauvilleCity_House2_Text_IllTradeYouCoinCase, MSGBOX_DEFAULT
	giveitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	removeitem ITEM_HARBOR_MAIL
	setflag FLAG_RECEIVED_COIN_CASE
	goto MauvilleCity_House2_EventScript_ReceivedCoinCase
	end

MauvilleCity_House2_EventScript_ReceivedCoinCase::
	msgbox MauvilleCity_House2_Text_UseCoinCaseAtGameCorner, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House2_EventScript_DeclineTrade::
	msgbox MauvilleCity_House2_Text_ThatsDisappointing, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House2_Text_BuyHarborMailAtSlateport:
	.string "If I had a BIKE, it'd be easy to cycle to\n"
	.string "SLATEPORT for some shopping.\p"
	.string "I'd be able to buy HARBOR MAIL at the\n"
	.string "POKéMON MART in SLATEPORT…$"

MauvilleCity_House2_Text_TradeHarborMailForCoinCase:
	.string "Oh! You have HARBOR MAIL?\n"
	.string "Will you trade it for a COIN CASE?$"

MauvilleCity_House2_Text_IllTradeYouCoinCase:
	.string "Oh, I'm so happy!\n"
	.string "Okay, I'll trade you a COIN CASE!$"

MauvilleCity_House2_Text_UseCoinCaseAtGameCorner:
	.string "That COIN CASE can be used\n"
	.string "at the GAME CORNER.$"

MauvilleCity_House2_Text_ThatsDisappointing:
	.string "Oh, that's disappointing.\p"
	.string "A COIN CASE is needed for the\n"
	.string "GAME CORNER.$"


@ Pokémon Emerald Champions: the Mauville collector (src/mauville_gift.c). One gift, once;
@ more badges when claiming it open a better pool, and he offers three from it.
MauvilleCity_House2_EventScript_Collector::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MAUVILLE_GIFT, MauvilleCity_House2_EventScript_CollectorDone
	special MauvilleGift_Roll
	goto_if_lt VAR_0x8008, 3, MauvilleCity_House2_EventScript_CollectorTooFew
	buffernumberstring STR_VAR_1, VAR_0x8008
	msgbox MauvilleCity_House2_Text_CollectorOffer, MSGBOX_DEFAULT
	msgbox MauvilleCity_House2_Text_CollectorSeeNow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_House2_EventScript_CollectorWait
	copyvar VAR_0x8009, VAR_0x8004
	call MauvilleCity_House2_EventScript_CollectorShow
	goto_if_eq VAR_RESULT, YES, MauvilleCity_House2_EventScript_CollectorGive
	copyvar VAR_0x8009, VAR_0x8005
	call MauvilleCity_House2_EventScript_CollectorShow
	goto_if_eq VAR_RESULT, YES, MauvilleCity_House2_EventScript_CollectorGive
	copyvar VAR_0x8009, VAR_0x8006
	call MauvilleCity_House2_EventScript_CollectorShow
	goto_if_eq VAR_RESULT, YES, MauvilleCity_House2_EventScript_CollectorGive
	goto MauvilleCity_House2_EventScript_CollectorWait
	end

MauvilleCity_House2_EventScript_CollectorShow::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	showmonpic VAR_0x8009, 10, 3
	msgbox MauvilleCity_House2_Text_CollectorHowAbout, MSGBOX_YESNO
	hidemonpic
	return

MauvilleCity_House2_EventScript_CollectorGive::
	givemon VAR_0x8009, VAR_0x8007
	special SetGiftMonPerfectIVs
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, MauvilleCity_House2_EventScript_CollectorGiven
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, MauvilleCity_House2_EventScript_CollectorGiven
	goto Common_EventScript_NoMoreRoomForPokemon
	end

MauvilleCity_House2_EventScript_CollectorGiven::
	setflag FLAG_RECEIVED_MAUVILLE_GIFT
	bufferspeciesname STR_VAR_1, VAR_0x8009
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_House2_Text_CollectorReceived
	waitmessage
	waitfanfare
	msgbox MauvilleCity_House2_Text_CollectorTakeCare, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House2_EventScript_CollectorWait::
	msgbox MauvilleCity_House2_Text_CollectorWait, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House2_EventScript_CollectorTooFew::
	msgbox MauvilleCity_House2_Text_CollectorTooFew, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House2_EventScript_CollectorDone::
	msgbox MauvilleCity_House2_Text_CollectorDone, MSGBOX_DEFAULT
	release
	end

MauvilleCity_House2_Text_CollectorTooFew:
	.string "I collect rare POKéMON, and I give\none away to a TRAINER I trust.\pCome back with at least three GYM\nBADGES. The more you have when you\lclaim it, the rarer my offer!$"

MauvilleCity_House2_Text_CollectorOffer:
	.string "Oh! You hold {STR_VAR_1} BADGES.\pI'll show you three POKéMON. Take one,\nand that's my only gift to you.\pBut every BADGE you add opens a rarer\npart of my collection…$"

MauvilleCity_House2_Text_CollectorSeeNow:
	.string "Do you want to see them now?$"

MauvilleCity_House2_Text_CollectorHowAbout:
	.string "How about this {STR_VAR_1}?$"

MauvilleCity_House2_Text_CollectorReceived:
	.string "{PLAYER} received {STR_VAR_1}!$"

MauvilleCity_House2_Text_CollectorTakeCare:
	.string "Raise it well. It's one of a kind\nin my collection.$"

MauvilleCity_House2_Text_CollectorWait:
	.string "Waiting for something rarer? Smart.\nMy offer will still be here.$"

MauvilleCity_House2_Text_CollectorDone:
	.string "How's my old friend doing?\nI knew you were the right TRAINER.$"
