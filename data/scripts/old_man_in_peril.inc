@ Registones: "Old Man in Peril". The same old man is in trouble in eight cities. Made by scripts/missions/oldman/install.py

OldManInPeril_EventScript_Bronxton::
	lock
	msgbox OldManInPeril_Text_Bronxton, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

OldManInPeril_EventScript_Zigzagoon::
	lock @ lets it finish its step first. The old man may be in the middle of one, so he must not get a movement
	faceplayer
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox OldManInPeril_Text_ScratchEars, MSGBOX_YESNO
	waitmoncry
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	closemessage
	applymovement LOCALID_OLD_MAN_ZIGZAGOON, OldManInPeril_Movement_Hops
	waitmovement 0
	msgbox OldManInPeril_Text_BronxtonThanks, MSGBOX_DEFAULT
	giveitem ITEM_LUCKY_EGG
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_BRONXTON
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_BRONXTON
	removeobject LOCALID_OLD_MAN_ZIGZAGOON
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_Octavia::
	lock
	msgbox OldManInPeril_Text_Octavia, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	closemessage
	playse SE_M_ROCK_THROW
	applymovement LOCALID_OLD_MAN_OCTAVIA, OldManInPeril_Movement_Shakes
	waitmovement 0
	playse SE_FALL
	delay 30
	playse SE_M_STRENGTH
	msgbox OldManInPeril_Text_OctaviaThanks, MSGBOX_DEFAULT
	giveitem ITEM_SHELL_BELL
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_OCTAVIA
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_OCTAVIA
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_ExpoCity::
	lock
	msgbox OldManInPeril_Text_ExpoCity, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	msgbox OldManInPeril_Text_ItBlinked, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	msgbox OldManInPeril_Text_ItSaidOw, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	closemessage
	applymovement LOCALID_OLD_MAN_EXPO_CITY, OldManInPeril_Movement_Hops
	waitmovement 0
	msgbox OldManInPeril_Text_ExpoCityThanks, MSGBOX_DEFAULT
	giveitem ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_EXPO_CITY
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_EXPO_CITY
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_Harbourton::
	lock
	msgbox OldManInPeril_Text_Harbourton, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	closemessage
	playse SE_M_ROCK_THROW
	applymovement LOCALID_OLD_MAN_HARBOURTON, OldManInPeril_Movement_Shakes
	waitmovement 0
	playse SE_BALL_OPEN
	delay 20
	msgbox OldManInPeril_Text_HarbourtonThanks, MSGBOX_DEFAULT
	giveitem ITEM_PP_MAX
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_HARBOURTON
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_HARBOURTON
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_QueenCity::
	lock
	faceplayer
	msgbox OldManInPeril_Text_QueenCity, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	closemessage
	playse SE_M_MEGA_KICK
	applymovement LOCALID_OLD_MAN_QUEEN_CITY, OldManInPeril_Movement_Shakes
	waitmovement 0
	msgbox OldManInPeril_Text_LostAShoe, MSGBOX_DEFAULT
	closemessage
	msgbox OldManInPeril_Text_QueenCityThanks, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_QUEEN_CITY
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_QUEEN_CITY
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_Frisco::
	lock
	msgbox OldManInPeril_Text_Frisco, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	closemessage
	playse SE_M_DIG
	applymovement LOCALID_OLD_MAN_FRISCO, OldManInPeril_Movement_Shakes
	waitmovement 0
	playse SE_M_DIG
	delay 40
	msgbox OldManInPeril_Text_FriscoThanks, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_CAPSULE
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_FRISCO
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_FRISCO
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_Salem::
	lock
	msgbox OldManInPeril_Text_Salem, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	closemessage
	playse SE_VEND
	applymovement LOCALID_OLD_MAN_SALEM, OldManInPeril_Movement_Shakes
	waitmovement 0
	delay 30
	msgbox OldManInPeril_Text_SalemThanks, MSGBOX_DEFAULT
	giveitem ITEM_WEAKNESS_POLICY
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_SALEM
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_SALEM
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_Westville::
	lock
	msgbox OldManInPeril_Text_Westville, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldManInPeril_EventScript_NotNow
	msgbox OldManInPeril_Text_Stop, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OLD_MAN_WESTVILLE, Common_Movement_FacePlayer
	waitmovement 0
	delay 30
	msgbox OldManInPeril_Text_WestvilleThanks, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, OldManInPeril_EventScript_BagIsFull
	setflag FLAG_SAVED_OLD_MAN_WESTVILLE
	call OldManInPeril_EventScript_CountRescues
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_OLD_MAN_WESTVILLE
	goto OldManInPeril_EventScript_Vanished

OldManInPeril_EventScript_Vanished::
	delay 20
	fadescreen FADE_FROM_BLACK
	msgbox OldManInPeril_Text_Vanished, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

OldManInPeril_EventScript_NotNow::
	msgbox OldManInPeril_Text_NotNow, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

OldManInPeril_EventScript_BagIsFull::
	msgbox OldManInPeril_Text_BagIsFull, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

OldManInPeril_EventScript_CountRescues::
	setvar VAR_0x8006, 0
	call_if_set FLAG_SAVED_OLD_MAN_BRONXTON, OldManInPeril_EventScript_AddOne
	call_if_set FLAG_SAVED_OLD_MAN_OCTAVIA, OldManInPeril_EventScript_AddOne
	call_if_set FLAG_SAVED_OLD_MAN_EXPO_CITY, OldManInPeril_EventScript_AddOne
	call_if_set FLAG_SAVED_OLD_MAN_HARBOURTON, OldManInPeril_EventScript_AddOne
	call_if_set FLAG_SAVED_OLD_MAN_QUEEN_CITY, OldManInPeril_EventScript_AddOne
	call_if_set FLAG_SAVED_OLD_MAN_FRISCO, OldManInPeril_EventScript_AddOne
	call_if_set FLAG_SAVED_OLD_MAN_SALEM, OldManInPeril_EventScript_AddOne
	call_if_set FLAG_SAVED_OLD_MAN_WESTVILLE, OldManInPeril_EventScript_AddOne
	goto_if_eq VAR_0x8006, 8, OldManInPeril_EventScript_AllEight
	goto_if_eq VAR_0x8006, 1, OldManInPeril_EventScript_FirstTime
	buffernumberstring STR_VAR_1, VAR_0x8006
	msgbox OldManInPeril_Text_WeMeetAgain, MSGBOX_DEFAULT
	return

OldManInPeril_EventScript_AddOne::
	addvar VAR_0x8006, 1
	return

OldManInPeril_EventScript_FirstTime::
	msgbox OldManInPeril_Text_FirstTime, MSGBOX_DEFAULT
	return

OldManInPeril_EventScript_AllEight::
	msgbox OldManInPeril_Text_AllEight, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldManInPeril_Text_GotLegendOutfit
	waitmessage
	waitfanfare
	setflag FLAG_GOT_LEGEND_OUTFIT
	msgbox OldManInPeril_Text_SeeYouAround, MSGBOX_DEFAULT
	return

OldManInPeril_Movement_Hops:
	jump_in_place_down
	jump_in_place_down
	step_end

OldManInPeril_Movement_Shakes:
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_down
	step_end

OldManInPeril_Text_Bronxton:
	.string "OLD MAN: Can't stop! Can't talk! That\n"
	.string "ZIGZAGOON wants my SANDWICH!\p"
	.string "Try talking to IT! It won't listen to\n"
	.string "me! I've been very reasonable!$"

OldManInPeril_Text_BronxtonThanks:
	.string "OLD MAN: It only wanted its EARS\n"
	.string "scratched? I gave it a whole speech!\p"
	.string "Here, I found this while I was\n"
	.string "running. Twice!$"

OldManInPeril_Text_Octavia:
	.string "Somebody in sunglasses is looking at\n"
	.string "you from inside a tree.\p"
	.string "OLD MAN: Lovely view! I climbed up to\n"
	.string "save a SKITTY.\p"
	.string "{NARRATOR}The SKITTY left on Monday.\p"
	.string "{NARRATOR}Shake the tree?$"

OldManInPeril_Text_OctaviaThanks:
	.string "OLD MAN: Ha! Landed on my feet! Well,\n"
	.string "I landed on somebody's feet.\p"
	.string "This was up there too. It's yours!$"

OldManInPeril_Text_ExpoCity:
	.string "It's a statue of an old man in\n"
	.string "sunglasses. A sign says “DO NOT TOUCH.”\p"
	.string "Poke it?$"

OldManInPeril_Text_ExpoCityThanks:
	.string "OLD MAN: OW! All right, all right!\p"
	.string "I leaned on the real statue, and now\n"
	.string "there ISN'T one. I've been covering\l"
	.string "for it since Friday.\p"
	.string "You won't tell? Take this!$"

OldManInPeril_Text_Harbourton:
	.string "There's an old man in this crate.\n"
	.string "He's wearing sunglasses.\p"
	.string "OLD MAN: Psst! Is this ATLANTIS?\n"
	.string "The ticket was four thousand!\p"
	.string "This was only TWO!\p"
	.string "{NARRATOR}Open the crate?$"

OldManInPeril_Text_HarbourtonThanks:
	.string "OLD MAN: Air! Sweet, fishy air!\p"
	.string "There was all sorts of stuff in there\n"
	.string "with me. Have some!$"

OldManInPeril_Text_QueenCity:
	.string "OLD MAN: Careful! Don't step there!\n"
	.string "Somebody dropped some GUM.\p"
	.string "I've been standing here since the\n"
	.string "ARCADE opened. In 1981.\p"
	.string "{NARRATOR}Pull him loose?$"

OldManInPeril_Text_QueenCityThanks:
	.string "OLD MAN: Free! Free as a bird! With\n"
	.string "one shoe!\p"
	.string "I saved half my lunch for whoever got\n"
	.string "me out. That's you!$"

OldManInPeril_Text_Frisco:
	.string "There's a head in the sand. It's\n"
	.string "wearing sunglasses.\p"
	.string "OLD MAN: I paid for ten minutes in the\n"
	.string "hot sand! Very relaxing!\p"
	.string "That was TUESDAY. Nobody came back.\p"
	.string "{NARRATOR}Dig him out?$"

OldManInPeril_Text_FriscoThanks:
	.string "OLD MAN: My skin has never been so\n"
	.string "soft! Feel my elbow! No? Suit\l"
	.string "yourself!\p"
	.string "I dug this up with my toes.$"

OldManInPeril_Text_Salem:
	.string "The vending machine is wearing\n"
	.string "sunglasses.\p"
	.string "OLD MAN: I only wanted a LEMONADE! It\n"
	.string "didn't fall down, so I went in to\l"
	.string "get it!\p"
	.string "{NARRATOR}Press the button for LEMONADE?$"

OldManInPeril_Text_SalemThanks:
	.string "Clunk! One old man, ice cold.\p"
	.string "OLD MAN: Thank you! I had a look\n"
	.string "around while I was in there. This was\l"
	.string "behind the SODA POP!$"

OldManInPeril_Text_Westville:
	.string "OLD MAN: Hello! My legs won't stop! A\n"
	.string "young lady told me to have a good\l"
	.string "run, and her eyes went all red!\p"
	.string "It's been two DAYS! Tell them to stop,\n"
	.string "would you? They don't listen to me!\p"
	.string "{NARRATOR}Tell his legs to stop?$"

OldManInPeril_Text_WestvilleThanks:
	.string "OLD MAN: They stopped! You're a\n"
	.string "NATURAL! I've had these legs for\l"
	.string "ninety-five years!\p"
	.string "I must have run past this forty times.\n"
	.string "Take it!$"

OldManInPeril_Text_ScratchEars:
	.string "This ZIGZAGOON is having the best day\n"
	.string "of its life.\p"
	.string "Scratch its ears?$"

OldManInPeril_Text_ItBlinked:
	.string "The statue blinked.\p"
	.string "Poke it again?$"

OldManInPeril_Text_ItSaidOw:
	.string "The statue said “ow” very quietly.\p"
	.string "Poke it one more time?$"

OldManInPeril_Text_LostAShoe:
	.string "POP! The old man is free. His left shoe\n"
	.string "lives here now.$"

OldManInPeril_Text_Stop:
	.string "You tell his legs to stop.$"

OldManInPeril_Text_Vanished:
	.string "You looked away for one second, and\n"
	.string "the old man is gone.\p"
	.string "How does he DO that?$"

OldManInPeril_Text_NotNow:
	.string "OLD MAN: Take your time! I'm not going\n"
	.string "anywhere!$"

OldManInPeril_Text_BagIsFull:
	.string "OLD MAN: No room in your BAG? Then I'll\n"
	.string "wait right here! I'm good at that!$"

OldManInPeril_Text_FirstTime:
	.string "OLD MAN: You've got a good heart, kid.\n"
	.string "I bet we'll meet again!\p"
	.string "I get around. Mostly by accident.$"

OldManInPeril_Text_WeMeetAgain:
	.string "OLD MAN: That's {STR_VAR_1} times you've saved me!\n"
	.string "Onward and upward, my friend!$"

OldManInPeril_Text_AllEight:
	.string "OLD MAN: EIGHT times! Eight cities,\n"
	.string "eight rescues!\p"
	.string "You know, people always ask me what a\n"
	.string "hero is. Big muscles? A cape?\p"
	.string "I say it's somebody who sees an old man\n"
	.string "in a vending machine and STOPS.\p"
	.string "Here. This was my best jacket. It\n"
	.string "looks better on you already.$"

OldManInPeril_Text_GotLegendOutfit:
	.string "{PLAYER} received the LEGEND outfit!\n"
	.string "It went into the SUITCASE.$"

OldManInPeril_Text_SeeYouAround:
	.string "OLD MAN: See you around! I'm in\n"
	.string "everything, you know.$"
