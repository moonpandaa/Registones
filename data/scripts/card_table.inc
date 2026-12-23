@ Registones: the new tables of the GAME CORNER, written by scripts/casino/install.py

CardTable_EventScript_Blackjack::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	message CardTable_Text_BlackjackHello
	waitmessage
CardTable_EventScript_BlackjackAsk::
	dynmultichoice 21, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, CardTable_Text_OptPlay, CardTable_Text_OptRules, CardTable_Text_OptLeave
	switch VAR_RESULT
	case 0, CardTable_EventScript_BlackjackPlay
	case 1, CardTable_EventScript_BlackjackRules
	closemessage
	releaseall
	end

CardTable_EventScript_BlackjackRules::
	msgbox CardTable_Text_BlackjackRules, MSGBOX_DEFAULT
	message CardTable_Text_So
	waitmessage
	goto CardTable_EventScript_BlackjackAsk
	end

CardTable_EventScript_BlackjackPlay::
	setvar VAR_0x8004, 0
	goto CardTable_EventScript_Play
	end

CardTable_EventScript_Craps::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	message CardTable_Text_CrapsHello
	waitmessage
CardTable_EventScript_CrapsAsk::
	dynmultichoice 21, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, CardTable_Text_OptPlay, CardTable_Text_OptRules, CardTable_Text_OptLeave
	switch VAR_RESULT
	case 0, CardTable_EventScript_CrapsPlay
	case 1, CardTable_EventScript_CrapsRules
	closemessage
	releaseall
	end

CardTable_EventScript_CrapsRules::
	msgbox CardTable_Text_CrapsRules, MSGBOX_DEFAULT
	message CardTable_Text_So
	waitmessage
	goto CardTable_EventScript_CrapsAsk
	end

CardTable_EventScript_CrapsPlay::
	setvar VAR_0x8004, 1
	goto CardTable_EventScript_Play
	end

CardTable_EventScript_HighLow::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	message CardTable_Text_HighLowHello
	waitmessage
CardTable_EventScript_HighLowAsk::
	dynmultichoice 21, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, CardTable_Text_OptPlay, CardTable_Text_OptRules, CardTable_Text_OptLeave
	switch VAR_RESULT
	case 0, CardTable_EventScript_HighLowPlay
	case 1, CardTable_EventScript_HighLowRules
	closemessage
	releaseall
	end

CardTable_EventScript_HighLowRules::
	msgbox CardTable_Text_HighLowRules, MSGBOX_DEFAULT
	message CardTable_Text_So
	waitmessage
	goto CardTable_EventScript_HighLowAsk
	end

CardTable_EventScript_HighLowPlay::
	setvar VAR_0x8004, 2
	goto CardTable_EventScript_Play
	end

CardTable_EventScript_Play::
	closemessage
	fadescreen FADE_TO_BLACK
	special PlayCardTable
	waitstate
	releaseall
	end

CardTable_EventScript_DiceMan::
	msgbox CardTable_Text_DiceMan, MSGBOX_NPC
	end

CardTable_EventScript_CardGirl::
	msgbox CardTable_Text_CardGirl, MSGBOX_NPC
	end

CardTable_Text_OptPlay:
	.string "PLAY$"

CardTable_Text_OptRules:
	.string "RULES$"

CardTable_Text_OptLeave:
	.string "LEAVE$"

CardTable_Text_So:
	.string "So? Would you like to play?$"

CardTable_Text_BlackjackHello:
	.string "Welcome to the BLACKJACK table.\p"
	.string "I've been dealing for thirty years.\n"
	.string "My face hasn't moved for twenty.$"

CardTable_Text_BlackjackRules:
	.string "BLACKJACK. Get closer to 21 than the\n"
	.string "dealer, but never over.\p"
	.string "J, Q and K count as 10. An ACE counts\n"
	.string "as 1 or 11, whichever you like better.\p"
	.string "HIT takes a card. STAND stops.\p"
	.string "DOUBLE doubles your bet for exactly\n"
	.string "one more card.\p"
	.string "The dealer has to stop at 17. An ACE\n"
	.string "and a 10 right away is a BLACKJACK,\l"
	.string "and it pays more.$"

CardTable_Text_CrapsHello:
	.string "Dice! Get your dice here!\p"
	.string "They're not loaded. I checked. I check\n"
	.string "every night. I don't sleep.$"

CardTable_Text_CrapsRules:
	.string "CRAPS. Roll two dice.\p"
	.string "7 or 11 on the first roll wins. 2, 3\n"
	.string "or 12 loses.\p"
	.string "Anything else becomes your number.\n"
	.string "Roll it again before a 7 shows up, and\l"
	.string "you win.$"

CardTable_Text_HighLowHello:
	.string "Higher or lower, sweetie?\p"
	.string "It's the easiest game in here. That's\n"
	.string "what makes it so expensive.$"

CardTable_Text_HighLowRules:
	.string "HIGHER OR LOWER. You see a card, and\n"
	.string "you guess what the next one is.\p"
	.string "Every right guess makes the POT\n"
	.string "bigger. Hard guesses make it a lot\l"
	.string "bigger.\p"
	.string "Take the POT whenever you like. One\n"
	.string "wrong guess, and it's gone.\p"
	.string "The ACE is the lowest card, and the K\n"
	.string "is the highest.$"

CardTable_Text_DiceMan:
	.string "The dice love me. They've just never\n"
	.string "shown it.$"

CardTable_Text_CardGirl:
	.string "The Q is a QUAGSIRE! I always keep the\n"
	.string "Q, even when it's a terrible idea.\p"
	.string "It's ALWAYS a terrible idea.$"
