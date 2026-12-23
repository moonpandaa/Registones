@ Registones: the new tables of the GAME CORNER, written by scripts/casino/install.py
	.set GHOLDENGO_COINS, 9999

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

@ The big prize (Noah, Dec 23 5:40 PM: a pretty strong one, for the most COINS there are). Once per game
CardTable_EventScript_SetUpRoom::
	setflag FLAG_TEMP_16
	call_if_unset FLAG_WON_GHOLDENGO, CardTable_EventScript_ShowGholdengo
	call Wilson_EventScript_SetUpRoom
	end

CardTable_EventScript_ShowGholdengo::
	goto_if_eq VAR_POST_GAME_STATE, 17, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_16
	return

CardTable_EventScript_Gholdengo::
	lockall
	playmoncry SPECIES_GHOLDENGO, CRY_MODE_NORMAL
	msgbox CardTable_Text_Gholdengo, MSGBOX_DEFAULT
	waitmoncry
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	showcoinsbox 0, 0
	msgbox CardTable_Text_GholdengoAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CardTable_EventScript_GholdengoNo
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, GHOLDENGO_COINS, CardTable_EventScript_GholdengoPoor
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_GHOLDENGO
	specialvar VAR_TEMP_3, GetCurrentLevelCap
	givemon SPECIES_GHOLDENGO, VAR_TEMP_3, nature=NATURE_MODEST, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_FLASH_CANNON, move2=MOVE_HEX, move3=MOVE_CONFUSE_RAY, move4=MOVE_SUBSTITUTE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, CardTable_EventScript_GholdengoNoRoom
	copyvar VAR_TEMP_4, VAR_RESULT
	setflag FLAG_WON_GHOLDENGO
	removecoins GHOLDENGO_COINS
	updatecoinsbox
	playse SE_SHOP
	delay 30
	hidecoinsbox
	msgbox CardTable_Text_GholdengoSold, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_16
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_BLACK
	playmoncry SPECIES_GHOLDENGO, CRY_MODE_NORMAL
	playfanfare MUS_OBTAIN_ITEM
	message CardTable_Text_GotGholdengo
	waitmessage
	waitfanfare
	waitmoncry
	bufferspeciesname STR_VAR_1, SPECIES_GHOLDENGO
	call_if_eq VAR_TEMP_4, MON_GIVEN_TO_PARTY, LokiQuest_EventScript_NicknameParty
	call_if_ne VAR_TEMP_4, MON_GIVEN_TO_PARTY, LokiQuest_EventScript_NicknamePC
	releaseall
	end

CardTable_EventScript_GholdengoNo::
	hidecoinsbox
	msgbox CardTable_Text_GholdengoNo, MSGBOX_DEFAULT
	releaseall
	end

CardTable_EventScript_GholdengoPoor::
	hidecoinsbox
	msgbox CardTable_Text_GholdengoPoor, MSGBOX_DEFAULT
	releaseall
	end

CardTable_EventScript_GholdengoNoRoom::
	hidecoinsbox
	msgbox CardTable_Text_GholdengoNoRoom, MSGBOX_DEFAULT
	releaseall
	end

CardTable_Text_Gholdengo:
	.string "It's made of gold COINS, from its hair\n"
	.string "down to its shoes. It looks very proud\l"
	.string "of that.\p"
	.string "There's a sign around its neck.\n"
	.string "“GRAND PRIZE. GHOLDENGO.\l"
	.string "9,999 COINS.”$"

CardTable_Text_GholdengoAsk:
	.string "Would you like to trade 9,999 COINS\n"
	.string "for the GHOLDENGO?$"

CardTable_Text_GholdengoNo:
	.string "It goes back to counting itself.$"

CardTable_Text_GholdengoPoor:
	.string "It listens to your COIN CASE for a\n"
	.string "moment. It shakes its head.$"

CardTable_Text_GholdengoNoRoom:
	.string "There's no room for it, not even in\n"
	.string "your PC.$"

CardTable_Text_GholdengoSold:
	.string "NINE thousand nine hundred and\n"
	.string "ninety-nine! Somebody DID it!\p"
	.string "The girls behind the counter are\n"
	.string "clapping. They look a little scared.$"

CardTable_Text_GotGholdengo:
	.string "{PLAYER} won GHOLDENGO!$"
