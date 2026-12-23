@ Registones: QUILL and his father, the planet EGO. After the sixth badge. Written by scripts/missions/quill/story.py
@ FLAG_SHIP_AT_EGO: which of the two places the ramp of the ship leads to

QuillQuest_EventScript_PhoneWillRing::
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_QUILL_CALLED, Common_EventScript_NopReturn
	goto_if_set FLAG_MET_THE_CREW, Common_EventScript_NopReturn
	setvar VAR_TEMP_9, 1
	return

QuillQuest_EventScript_QuillCalls::
	lockall
	setvar VAR_TEMP_9, 0
	setflag FLAG_QUILL_CALLED
	pokenavcall QuillQuest_Text_Calls
	waitmessage
	releaseall
	end

QuillQuest_EventScript_PlaceShip::
	setflag FLAG_TEMP_17
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_17
	goto_if_set FLAG_SHIP_LANDED, Common_EventScript_NopReturn
	setvar VAR_TEMP_9, 1
	return

QuillQuest_EventScript_ShipIsSolid::
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	setmetatile 32, 33, 0x2BB, TRUE
	setmetatile 32, 34, 0x2BB, TRUE
	setmetatile 32, 35, 0x2BB, TRUE
	setmetatile 33, 33, 0x2BB, TRUE
	setmetatile 33, 34, 0x2BB, TRUE
	setmetatile 33, 35, 0x2BB, TRUE
	setmetatile 34, 33, 0x2BB, TRUE
	setmetatile 34, 34, 0x2BB, TRUE
	setmetatile 34, 35, 0x2BB, TRUE
	return

QuillQuest_EventScript_ItLands::
	lockall
	setvar VAR_TEMP_9, 0
	setflag FLAG_SHIP_LANDED
	delay 30
	playse SE_M_FLY
	delay 20
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox QuillQuest_Text_Shadow, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QuillQuest_EventScript_Ship::
	goto_if_unset FLAG_BADGE06_GET, QuillQuest_EventScript_NoShip
	lockall
	msgbox QuillQuest_Text_Ship, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QuillQuest_EventScript_StayOut
	closemessage
	clearflag FLAG_SHIP_AT_EGO
	playse SE_EXIT
	warpsilent MAP_QUILL_SHIP, 7, 9
	waitstate
	releaseall
	end

QuillQuest_EventScript_StayOut::
	closemessage
	releaseall
QuillQuest_EventScript_NoShip::
	end

@ ---------------------------------------------------------------- QUILL's house
QuillQuest_HouseOnTransition::
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_3
	call_if_set FLAG_BADGE06_GET, QuillQuest_EventScript_QuillIsOut
	call_if_set FLAG_EGO_GONE, QuillQuest_EventScript_YonderIsGone
	end

QuillQuest_EventScript_QuillIsOut::
	setflag FLAG_TEMP_2
	return

QuillQuest_EventScript_YonderIsGone::
	setflag FLAG_TEMP_3
	return

QuillQuest_EventScript_Yonder::
	goto_if_set FLAG_BADGE06_GET, QuillQuest_EventScript_YonderAfter
	msgbox QuillQuest_Text_YonderBefore, MSGBOX_NPC
	end

QuillQuest_EventScript_YonderAfter::
	msgbox QuillQuest_Text_YonderAfter, MSGBOX_NPC
	end

QuillQuest_EventScript_Doorframe::
	goto_if_unset FLAG_EGO_GONE, QuillQuest_EventScript_NoShip
	msgbox QuillQuest_Text_House, MSGBOX_SIGN
	end

QuillQuest_Text_Shadow:
	.string "Something enormous goes by overhead,\n"
	.string "very low. Every window in the street\l"
	.string "rattles.\p"
	.string "It came down in the east of town. It's\n"
	.string "playing music.$"

QuillQuest_Text_Ship:
	.string "It's a spaceship. It's orange, it's still\n"
	.string "warm, and somebody has written “DO NOT\l"
	.string "LICK” on the engine.\p"
	.string "There's music coming down the ramp. Go\n"
	.string "aboard?$"

QuillQuest_Text_YonderAfter:
	.string "YONDER: A letter comes, from a man the\n"
	.string "boy's never met, and off he runs.\p"
	.string "There's a doorframe back there with his\n"
	.string "height on it. Every birthday, twenty\l"
	.string "years. I did that with a knife. He cried\l"
	.string "once, 'cause I nicked his ear.\p"
	.string "…Fella says he's got a whole planet.\n"
	.string "I've got a doorframe.\p"
	.string "The ship's by the fountain. Go with him,\n"
	.string "will you? And don't tell him I asked.$"

QuillQuest_Text_House:
	.string "There are marks in the doorframe, one\n"
	.string "for every birthday.\p"
	.string "Somebody has cut a new one, very small,\n"
	.string "near the floor. It says TRUNK.$"

QuillQuest_Text_YonderBefore:
	.string "YONDER: The boy says he's been to\n"
	.string "space. Says his dad's a planet.\p"
	.string "I just nod.$"

QuillQuest_Text_Calls:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "QUILL: Yo! It's QUILL! From EXPO\n"
	.string "CITY! JAMES gave me your number,\l"
	.string "don't be mad at him.\p"
	.string "Listen. LISTEN. My dad wrote to me.\n"
	.string "My real dad!\p"
	.string "He wants to meet me, and I'm… I'm\n"
	.string "not scared. ROCKO says bring\l"
	.string "somebody who can fight, just in\l"
	.string "case.\p"
	.string "I'm landing in EXPO CITY. You can't\n"
	.string "miss me. I'll be the one with the\l"
	.string "SPACESHIP!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"
