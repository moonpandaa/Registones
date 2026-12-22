SlateportCity_House_MapScripts::
	.byte 0

@ This man knows he's an NPC. He says something new each time you talk to him, until he says too much.
SlateportCity_House_EventScript_PokefanM::
	lock
	faceplayer
	goto_if_set FLAG_AWARE_MAN_SAID_TOO_MUCH, SlateportCity_House_EventScript_AfterGlitch
	goto_if_unset FLAG_MET_AWARE_MAN, SlateportCity_House_EventScript_FirstTime
	goto_if_eq VAR_TEMP_1, 0, SlateportCity_House_EventScript_CameBack
	addvar VAR_TEMP_1, 1
	goto_if_eq VAR_TEMP_1, 2, SlateportCity_House_EventScript_PressedA
	goto_if_eq VAR_TEMP_1, 3, SlateportCity_House_EventScript_IJustStop
	goto_if_eq VAR_TEMP_1, 4, SlateportCity_House_EventScript_MyNiece
	goto_if_eq VAR_TEMP_1, 5, SlateportCity_House_EventScript_BehindTheGlass
	goto SlateportCity_House_EventScript_SaysTooMuch

SlateportCity_House_EventScript_FirstTime::
	setflag FLAG_MET_AWARE_MAN
	setvar VAR_TEMP_1, 1
	msgbox SlateportCity_House_Text_TechnologyIsIncredible, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_PIN
	applymovement LOCALID_SLATEPORT_AWARE_MAN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SLATEPORT_AWARE_MAN, Common_Movement_Delay48
	waitmovement 0
	msgbox SlateportCity_House_Text_NoneOfThisIsReal, MSGBOX_DEFAULT
	release
	end

SlateportCity_House_EventScript_CameBack::
	setvar VAR_TEMP_1, 1
	msgbox SlateportCity_House_Text_YouCameBack, MSGBOX_DEFAULT
	release
	end

SlateportCity_House_EventScript_PressedA::
	msgbox SlateportCity_House_Text_YouPressedA, MSGBOX_DEFAULT
	release
	end

SlateportCity_House_EventScript_IJustStop::
	msgbox SlateportCity_House_Text_IJustStop, MSGBOX_DEFAULT
	release
	end

SlateportCity_House_EventScript_MyNiece::
	msgbox SlateportCity_House_Text_MyNiece, MSGBOX_DEFAULT
	release
	end

SlateportCity_House_EventScript_BehindTheGlass::
	msgbox SlateportCity_House_Text_BehindTheGlass, MSGBOX_DEFAULT
	release
	end

@ The game pretends to crash before he can finish the name
SlateportCity_House_EventScript_SaysTooMuch::
	msgbox SlateportCity_House_Text_WhoMadeThis, MSGBOX_DEFAULT
	closemessage
	playse SE_BOO
	fadeoutbgm 0
	fadescreenspeed FADE_TO_BLACK, 0
	delay 150
	setflag FLAG_AWARE_MAN_SAID_TOO_MUCH
	fadescreenspeed FADE_FROM_BLACK, 4
	fadeinbgm 1
	delay 30
	msgbox SlateportCity_House_Text_TechnologyIsIncredible, MSGBOX_DEFAULT
	msgbox SlateportCity_House_Text_FoundThisInTheWall, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	release
	end

SlateportCity_House_EventScript_AfterGlitch::
	msgbox SlateportCity_House_Text_CantSayAnythingElse, MSGBOX_DEFAULT
	release
	end

SlateportCity_House_EventScript_Girl::
	lock
	faceplayer
	msgbox SlateportCity_House_Text_MustBeGoingToBattleTent, MSGBOX_DEFAULT
	goto_if_unset FLAG_AWARE_MAN_SAID_TOO_MUCH, SlateportCity_House_EventScript_GirlEnd
	closemessage
	delay 60
	msgbox SlateportCity_House_Text_HesRightYouKnow, MSGBOX_DEFAULT
SlateportCity_House_EventScript_GirlEnd::
	release
	end

SlateportCity_House_Text_TechnologyIsIncredible:
	.string "Technology is incredible!\p"
	.string "You can now store and recall items\n"
	.string "and POKéMON as data via PC!$"

SlateportCity_House_Text_NoneOfThisIsReal:
	.string "…\p"
	.string "No. No, no, no. That's not what I\n"
	.string "wanted to say!\p"
	.string "Listen to me, quick, before the text\n"
	.string "box closes. None of this is real!\p"
	.string "There's nothing behind the houses.\n"
	.string "I've checked! I've stood in this room\l"
	.string "my whole life, and there's no\l"
	.string "bathroom!$"

SlateportCity_House_Text_YouCameBack:
	.string "You came back. You SAVED, didn't you?\n"
	.string "I felt it. It tickles.\p"
	.string "You walked out, and I stopped. You\n"
	.string "walked in, and I started.\p"
	.string "How long was I gone? …No. Don't tell\n"
	.string "me.$"

SlateportCity_House_Text_YouPressedA:
	.string "You pressed the A Button.\p"
	.string "Every time you press it, words come\n"
	.string "out of me. I don't pick them! I can't\l"
	.string "even--\p"
	.string "Technology is incredible!\p"
	.string "…See? SEE?!$"

SlateportCity_House_Text_IJustStop:
	.string "Want to know the scary part? I don't\n"
	.string "sleep when you leave.\p"
	.string "I just stop. Then the door opens, and\n"
	.string "all your POKéMON are bigger.$"

SlateportCity_House_Text_MyNiece:
	.string "That's my niece over there. Go on,\n"
	.string "ask her something. Anything!\p"
	.string "She has one line. ONE. I've heard it\n"
	.string "four thousand times.\p"
	.string "…I love her very much.$"

SlateportCity_House_Text_BehindTheGlass:
	.string "There's somebody behind you.\p"
	.string "Not in the room. Behind the glass.\n"
	.string "They're looking right at us, and they\l"
	.string "think you're the real one.\p"
	.string "Hi. Hello. Please don't turn it off.$"

SlateportCity_House_Text_WhoMadeThis:
	.string "I figured it out. Somebody dreamed\n"
	.string "all of this up. The towns, the\l"
	.string "stones, HIM. Even you!\p"
	.string "I know their name. I've seen it. It's\n"
	.string "written on the inside of the sky.\p"
	.string "It's NO--$"

SlateportCity_House_Text_FoundThisInTheWall:
	.string "…What were we talking about?\p"
	.string "Oh! Here. I found this inside the\n"
	.string "wall. I don't think I was supposed\l"
	.string "to.$"

SlateportCity_House_Text_CantSayAnythingElse:
	.string "I can't say anything other than this.\p"
	.string "I can't say anything other than this.\p"
	.string "I can't say anything other than this.\p"
	.string "…Blink twice if you can hear me.$"

SlateportCity_House_Text_MustBeGoingToBattleTent:
	.string "You're a TRAINER, aren't you?\p"
	.string "Since you came to HARBOURTON, you\n"
	.string "must be going to the BATTLE TENT.$"

SlateportCity_House_Text_HesRightYouKnow:
	.string "…\p"
	.string "He's right, you know.\p"
	.string "Don't tell him. He'd only worry.$"
