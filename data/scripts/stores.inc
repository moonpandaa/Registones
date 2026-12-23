@ Registones: the clothing stores above the POKeMON CENTERS, and the man behind the store. Made by scripts/shops/install.py
@ TEMP_11 everything (ZANDAHR before there are people again), TEMP_12 and TEMP_13 the outfits that only this store sells
Store_EventScript_SetUpZandahr::
	call_if_eq VAR_UNUSED_0x40A8, 0, Store_EventScript_Closed
	goto_if_eq VAR_UNUSED_0x40A8, 0, Store_EventScript_SetUpEnd
Store_EventScript_SetUp::
	specialvar VAR_RESULT, CountOutfitsOnlyHere
	call_if_lt VAR_RESULT, 2, Store_EventScript_HideSecond
	call_if_lt VAR_RESULT, 1, Store_EventScript_HideFirst
Store_EventScript_SetUpEnd::
	end

Store_EventScript_Closed::
	setflag FLAG_TEMP_11
	call Store_EventScript_HideSecond
Store_EventScript_HideFirst::
	setflag FLAG_TEMP_12
	return

Store_EventScript_HideSecond::
	setflag FLAG_TEMP_13
	return

Store_EventScript_Mannequin1::
	setvar VAR_0x8005, 0
	goto Store_EventScript_Mannequin

Store_EventScript_Mannequin2::
	setvar VAR_0x8005, 1
	goto Store_EventScript_Mannequin

Store_EventScript_Mannequin3::
	setvar VAR_0x8005, 2
	goto Store_EventScript_Mannequin

Store_EventScript_Mannequin4::
	setvar VAR_0x8005, 3
	goto Store_EventScript_Mannequin

Store_EventScript_Mannequin5::
	setvar VAR_0x8005, 4
	goto Store_EventScript_Mannequin

Store_EventScript_Mannequin::
	lock
	specialvar VAR_RESULT, LookAtMannequin
	goto_if_eq VAR_OUTFIT, VAR_0x8004, Store_EventScript_Wearing
	goto_if_eq VAR_RESULT, TRUE, Store_EventScript_Owned
	msgbox Store_Text_Card, MSGBOX_DEFAULT
	showmoneybox 0, 0
	specialvar VAR_RESULT, LookAtMannequin
	msgbox Store_Text_Buy, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Store_EventScript_NotToday
	specialvar VAR_RESULT, BuyOutfit
	goto_if_eq VAR_RESULT, FALSE, Store_EventScript_Poor
	playse SE_SHOP
	updatemoneybox
	msgbox Store_Text_Sold, MSGBOX_YESNO
	hidemoneybox
	goto_if_eq VAR_RESULT, NO, Store_EventScript_Done
Store_EventScript_PutOn::
	closemessage
	copyvar VAR_OUTFIT, VAR_0x8004
	playse SE_M_METRONOME
	fadescreen FADE_TO_BLACK
	special ReloadFieldInNewOutfit
	waitstate
	special BufferWornOutfit
	msgbox Suitcase_Text_ChangedOutfit, MSGBOX_DEFAULT
Store_EventScript_Done::
	closemessage
	release
	end

Store_EventScript_Owned::
	msgbox Store_Text_Owned, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Store_EventScript_PutOn
	goto Store_EventScript_Done

Store_EventScript_Wearing::
	msgbox Store_Text_Wearing, MSGBOX_DEFAULT
	goto Store_EventScript_Done

Store_EventScript_Poor::
	playse SE_FAILURE
	msgbox Store_Text_Poor, MSGBOX_DEFAULT
Store_EventScript_NotToday::
	hidemoneybox
	goto Store_EventScript_Done

Store_EventScript_EmptyStand::
	goto_if_set FLAG_TEMP_11, Store_EventScript_ClosedStand
	msgbox Store_Text_Empty, MSGBOX_SIGN
	end

Store_EventScript_ClosedStand::
	msgbox Store_Text_Closed, MSGBOX_SIGN
	end

Store_EventScript_Rack::
	msgbox Store_Text_Rack, MSGBOX_SIGN
	end

Store_EventScript_Owner_OldaleTown::
	msgbox Store_Text_Owner_OldaleTown, MSGBOX_NPC
	end

Store_EventScript_Owner_PetalburgCity::
	msgbox Store_Text_Owner_PetalburgCity, MSGBOX_NPC
	end

Store_EventScript_Owner_RustboroCity::
	msgbox Store_Text_Owner_RustboroCity, MSGBOX_NPC
	end

Store_EventScript_Owner_DewfordTown::
	msgbox Store_Text_Owner_DewfordTown, MSGBOX_NPC
	end

Store_EventScript_Owner_SlateportCity::
	msgbox Store_Text_Owner_SlateportCity, MSGBOX_NPC
	end

Store_EventScript_Owner_MauvilleCity::
	msgbox Store_Text_Owner_MauvilleCity, MSGBOX_NPC
	end

Store_EventScript_Owner_VerdanturfTown::
	msgbox Store_Text_Owner_VerdanturfTown, MSGBOX_NPC
	end

Store_EventScript_Owner_FallarborTown::
	msgbox Store_Text_Owner_FallarborTown, MSGBOX_NPC
	end

Store_EventScript_Owner_LavaridgeTown::
	msgbox Store_Text_Owner_LavaridgeTown, MSGBOX_NPC
	end

Store_EventScript_Owner_FortreeCity::
	msgbox Store_Text_Owner_FortreeCity, MSGBOX_NPC
	end

Store_EventScript_Owner_LilycoveCity::
	msgbox Store_Text_Owner_LilycoveCity, MSGBOX_NPC
	end

Store_EventScript_Owner_MossdeepCity::
	msgbox Store_Text_Owner_MossdeepCity, MSGBOX_NPC
	end

Store_EventScript_Owner_SootopolisCity::
	msgbox Store_Text_Owner_SootopolisCity, MSGBOX_NPC
	end

Store_EventScript_Owner_PacifidlogTown::
	msgbox Store_Text_Owner_PacifidlogTown, MSGBOX_NPC
	end

Store_EventScript_Owner_EverGrandeCity::
	msgbox Store_Text_Owner_EverGrandeCity, MSGBOX_NPC
	end

Store_EventScript_Owner_BattleFrontier::
	msgbox Store_Text_Owner_BattleFrontier, MSGBOX_NPC
	end

@ ---------------------------------------------------------------- one visit in three. Until you've met him he's always behind the store in EXPO CITY
SusGuy_EventScript_SetUpFirst::
	goto_if_unset FLAG_MET_SUS_GUY, SusGuy_EventScript_IsHere
SusGuy_EventScript_SetUp::
	setflag FLAG_SUS_GUY_AWAY
	random 3
	goto_if_ne VAR_RESULT, 0, Common_EventScript_NopReturn
SusGuy_EventScript_IsHere::
	clearflag FLAG_SUS_GUY_AWAY
	return

SusGuy_EventScript_Man::
	lock
	faceplayer
	call_if_set FLAG_MET_SUS_GUY, SusGuy_EventScript_HelloAgain
	call_if_unset FLAG_MET_SUS_GUY, SusGuy_EventScript_Hello
	specialvar VAR_RESULT, PushSusItems
	goto_if_eq VAR_RESULT, 0, SusGuy_EventScript_Clean
	message Store_Text_Got
	waitmessage
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, SusGuy_EventScript_NoDeal
	copyvar VAR_0x8004, VAR_RESULT
	showmoneybox 0, 0
	special BufferSusOffer
	msgbox Store_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SusGuy_EventScript_NoDealMoney
	special SellSusItems
	playse SE_SHOP
	updatemoneybox
	msgbox Store_Text_Deal, MSGBOX_DEFAULT
	hidemoneybox
	msgbox Store_Text_Bye, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject VAR_LAST_TALKED
	delay 30
	fadescreen FADE_FROM_BLACK
	release
	end

SusGuy_EventScript_Hello::
	setflag FLAG_MET_SUS_GUY
	msgbox Store_Text_Psst, MSGBOX_DEFAULT
	return

SusGuy_EventScript_HelloAgain::
	msgbox Store_Text_Again, MSGBOX_DEFAULT
	return

SusGuy_EventScript_Clean::
	msgbox Store_Text_Clean, MSGBOX_DEFAULT
	release
	end

SusGuy_EventScript_NoDealMoney::
	hidemoneybox
SusGuy_EventScript_NoDeal::
	msgbox Store_Text_NoDeal, MSGBOX_DEFAULT
	release
	end

Store_Text_Card:
	.string "The {STR_VAR_1} outfit. The card says:\p"
	.string "{STR_VAR_3}$"

Store_Text_Buy:
	.string "It costs ¥{STR_VAR_2}. Buy the\n"
	.string "{STR_VAR_1} outfit?$"

Store_Text_Owned:
	.string "The {STR_VAR_1} outfit. You own this\n"
	.string "one already. Put it on?$"

Store_Text_Poor:
	.string "You turn your pockets inside out.\n"
	.string "That's not enough.$"

Store_Text_Sold:
	.string "It goes into your SUITCASE. The\n"
	.string "mannequin gets a new one from the\l"
	.string "back.\p"
	.string "Put it on now?$"

Store_Text_Wearing:
	.string "You and the mannequin are dressed the\n"
	.string "same. It's a little awkward.$"

Store_Text_Empty:
	.string "An empty stand under a warm light. The\n"
	.string "card says: “COMING SOON.”\p"
	.string "The card is very old.$"

Store_Text_Rack:
	.string "Shirts in every color. All of them are\n"
	.string "size small.$"

Store_Text_Closed:
	.string "Dust, and bare stands. Somebody has\n"
	.string "folded one shirt, very neatly, and\l"
	.string "left it here.$"

Store_Text_Psst:
	.string "Psst. Hey. Kid. Over here, behind the\n"
	.string "store.\p"
	.string "Don't look at me. Look at the wall.\n"
	.string "Nice wall, huh?\p"
	.string "I buy things. Powders. Mushrooms. Dust\n"
	.string "that sparkles. No questions.\p"
	.string "I pay a LOT better than they do in\n"
	.string "there.$"

Store_Text_Again:
	.string "Nice wall, huh?\p"
	.string "You got anything for me?$"

Store_Text_Got:
	.string "So? What have you got?$"

Store_Text_Clean:
	.string "Nothing? You're clean?\p"
	.string "Wow. Good for you, I guess. Boring, but\n"
	.string "good for you.$"

Store_Text_Offer:
	.string "{STR_VAR_3} {STR_VAR_1}…\p"
	.string "I can do ¥{STR_VAR_2}. Cash. And you\n"
	.string "never saw me.$"

Store_Text_Deal:
	.string "Pleasure. My grandma's soup is going\n"
	.string "to be INCREDIBLE.\p"
	.string "…What? What did you think it was for?$"

Store_Text_NoDeal:
	.string "Smart. Never trust a man behind a\n"
	.string "store.$"

Store_Text_Bye:
	.string "We never met. Go look at your wall.$"

Store_Text_Owner_OldaleTown:
	.string "Welcome, welcome! Everything's on a\n"
	.string "mannequin, so you know it suits\l"
	.string "somebody.\p"
	.string "BRONXTON has no style of its own yet.\n"
	.string "I'm waiting. I've waited 40 years.$"

Store_Text_Owner_PetalburgCity:
	.string "OCTAVIA people buy the same coat every\n"
	.string "autumn. The same coat!\p"
	.string "My brother runs the store in EXPO CITY.\n"
	.string "Lucky man. They have TASTE there.$"

Store_Text_Owner_RustboroCity:
	.string "You've met my brother in OCTAVIA? He\n"
	.string "complains about coats.\p"
	.string "Look at the two on the rug. Nobody\n"
	.string "sells those but me.$"

Store_Text_Owner_DewfordTown:
	.string "Shoes off, please! Sand!\p"
	.string "My brother is always getting himself\n"
	.string "into trouble. If you ever see a man\l"
	.string "with my face yelling for help…\p"
	.string "Help him. He owes me money.$"

Store_Text_Owner_SlateportCity:
	.string "Ahoy! We all say that here.\p"
	.string "A sailor paid me with a fish this\n"
	.string "morning. I said yes. I panicked.$"

Store_Text_Owner_MauvilleCity:
	.string "Keep your voice down, kid. In QUEEN\n"
	.string "CITY you never know who's listening.\p"
	.string "It's my brother. He's listening. He\n"
	.string "lives under the counter.$"

Store_Text_Owner_VerdanturfTown:
	.string "That one on the rug? A doctor returned\n"
	.string "it. He said it flew away with him.\p"
	.string "I gave him half his money back.$"

Store_Text_Owner_FallarborTown:
	.string "We opened again this morning! The\n"
	.string "whole planet came. Forty people.\p"
	.string "I was dust for a while. My brother in\n"
	.string "EISEN CITY says it suited me.$"

Store_Text_Owner_LavaridgeTown:
	.string "Try before you buy? Hop in the spring\n"
	.string "and see how it looks wet.\p"
	.string "I'm joking. Please don't. People have.$"

Store_Text_Owner_FortreeCity:
	.string "Mind the ladder. Mind the squirrels.\n"
	.string "Mind my brother's prices, over in\l"
	.string "EXPO CITY.\p"
	.string "Up here a good shirt is one that\n"
	.string "doesn't catch on branches.$"

Store_Text_Owner_LilycoveCity:
	.string "The students from the school up the\n"
	.string "road get a discount.\p"
	.string "One of them walks through the wall and\n"
	.string "pays me before I open.$"

Store_Text_Owner_MossdeepCity:
	.string "…Do you hear people laughing, whenever\n"
	.string "I say something?\p"
	.string "Hello?\p"
	.string "…There it is again.$"

Store_Text_Owner_SootopolisCity:
	.string "Nothing metal on the rug, please. It\n"
	.string "sticks.\p"
	.string "I lost a till that way. It's on the\n"
	.string "ceiling. Don't look at it.$"

Store_Text_Owner_PacifidlogTown:
	.string "Yes, the clothes are damp. The town\n"
	.string "is under the sea, kid.\p"
	.string "My brothers get customers. I get\n"
	.string "customers and a TENTACOOL.$"

Store_Text_Owner_EverGrandeCity:
	.string "You made it all the way up here? Then\n"
	.string "you deserve something with gold on it.\p"
	.string "I've sold two. The other one was to\n"
	.string "myself.$"

Store_Text_Owner_BattleFrontier:
	.string "Fighters come in, buy the first thing\n"
	.string "they see, and run out again.\p"
	.string "You're the first one who looked.$"

