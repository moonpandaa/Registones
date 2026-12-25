@ Registones: DR. ODD's sanctum behind a house in CAPE TOWN. Written by scripts/missions/cape/install.py
CapeTown_Sanctum_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CapeTown_Sanctum_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CapeTown_Sanctum_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CapeTown_Sanctum_OnWarp
	.byte 0

CapeTown_Sanctum_OnTransition:
	setflag FLAG_TEMP_2
	call_if_set FLAG_CAPE_CHOSE_YOU, CapeTown_Sanctum_EventScript_NoCape
	end

CapeTown_Sanctum_EventScript_NoCape::
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	return

CapeTown_Sanctum_OnWarp:
	map_script_2 VAR_TEMP_0, 0, CapeTown_Sanctum_EventScript_LookUp
	.2byte 0

CapeTown_Sanctum_EventScript_LookUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

CapeTown_Sanctum_OnFrame:
	map_script_2 VAR_TEMP_0, 0, CapeTown_Sanctum_EventScript_Welcome
	.2byte 0

CapeTown_Sanctum_EventScript_Welcome::
	lockall
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_CAPE_CHOSE_YOU, CapeTown_Sanctum_EventScript_Ready
	applymovement LOCALID_PLAYER, CapeTown_Sanctum_Movement_ComeIn
	waitmovement 0
	delay 20
	applymovement LOCALID_SANCTUM_ODD, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox CapeTown_Sanctum_Text_Hello, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SANCTUM_CAPE, CapeTown_Sanctum_Movement_Wave
	waitmovement 0
	msgbox CapeTown_Sanctum_Text_Cape, MSGBOX_DEFAULT
CapeTown_Sanctum_EventScript_Ready::
	releaseall
	end

CapeTown_Sanctum_EventScript_Odd::
	lock
	faceplayer
	goto_if_set FLAG_CAPE_CHOSE_YOU, CapeTown_Sanctum_EventScript_OddAfter
	switch VAR_TEMP_1
	case 0, CapeTown_Sanctum_EventScript_OddHint0
	case 1, CapeTown_Sanctum_EventScript_OddHint1
	case 2, CapeTown_Sanctum_EventScript_OddHint2
	msgbox CapeTown_Sanctum_Text_OddHint3, MSGBOX_DEFAULT
	release
	end

CapeTown_Sanctum_EventScript_OddHint0::
	msgbox CapeTown_Sanctum_Text_OddHint0, MSGBOX_DEFAULT
	release
	end

CapeTown_Sanctum_EventScript_OddHint1::
	msgbox CapeTown_Sanctum_Text_OddHint1, MSGBOX_DEFAULT
	release
	end

CapeTown_Sanctum_EventScript_OddHint2::
	msgbox CapeTown_Sanctum_Text_OddHint2, MSGBOX_DEFAULT
	release
	end

CapeTown_Sanctum_EventScript_OddAfter::
	goto_if_set FLAG_BADGE07_GET, CapeTown_Sanctum_EventScript_OddWestville
	msgbox CapeTown_Sanctum_Text_OddAfter, MSGBOX_DEFAULT
	release
	end

CapeTown_Sanctum_EventScript_OddWestville::
	msgbox CapeTown_Sanctum_Text_OddAfterWestville, MSGBOX_DEFAULT
	release
	end

CapeTown_Sanctum_EventScript_Cape::
	lockall
	switch VAR_TEMP_1
	case 0, CapeTown_Sanctum_EventScript_Catch1
	case 1, CapeTown_Sanctum_EventScript_Catch2
	case 2, CapeTown_Sanctum_EventScript_Catch3
	setvar VAR_TEMP_3, 1
	goto CapeTown_Sanctum_EventScript_Pick

CapeTown_Sanctum_EventScript_Catch1::
	setvar VAR_TEMP_1, 1
	msgbox CapeTown_Sanctum_Text_Catch1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_GUST
	applymovement LOCALID_SANCTUM_CAPE, CapeTown_Sanctum_Movement_FlyB
	waitmovement 0
	copyobjectxytoperm LOCALID_SANCTUM_CAPE
	releaseall
	end

CapeTown_Sanctum_EventScript_Catch2::
	setvar VAR_TEMP_1, 2
	msgbox CapeTown_Sanctum_Text_Catch2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_CONFUSE_RAY
	fadescreen FADE_TO_BLACK
	fadescreen FADE_FROM_BLACK
	setflag FLAG_HOLDING_IT_WRONG
	playse SE_M_GUST
	applymovement LOCALID_SANCTUM_CAPE, CapeTown_Sanctum_Movement_FlyC
	waitmovement 0
	copyobjectxytoperm LOCALID_SANCTUM_CAPE
	releaseall
	end

CapeTown_Sanctum_EventScript_Catch3::
	setvar VAR_TEMP_1, 3
	msgbox CapeTown_Sanctum_Text_Catch3, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HOLDING_IT_WRONG
	call CapeTown_Sanctum_EventScript_Mirrors
	releaseall
	end

@ the three capes land in a new order: VAR_TEMP_2 is where the real one hangs
CapeTown_Sanctum_EventScript_Mirrors::
	playse SE_M_REFLECT
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_SANCTUM_CAPE
	removeobject LOCALID_SANCTUM_CAPE_2
	removeobject LOCALID_SANCTUM_CAPE_3
	random 3
	copyvar VAR_TEMP_2, VAR_RESULT
	call_if_eq VAR_TEMP_2, 0, CapeTown_Sanctum_EventScript_Order0
	call_if_eq VAR_TEMP_2, 1, CapeTown_Sanctum_EventScript_Order1
	call_if_eq VAR_TEMP_2, 2, CapeTown_Sanctum_EventScript_Order2
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_3
	addobject LOCALID_SANCTUM_CAPE
	addobject LOCALID_SANCTUM_CAPE_2
	addobject LOCALID_SANCTUM_CAPE_3
	fadescreen FADE_FROM_WHITE
	return

CapeTown_Sanctum_EventScript_Order0::
	setobjectxyperm LOCALID_SANCTUM_CAPE, 5, 5
	setobjectxyperm LOCALID_SANCTUM_CAPE_2, 8, 8
	setobjectxyperm LOCALID_SANCTUM_CAPE_3, 11, 5
	return

CapeTown_Sanctum_EventScript_Order1::
	setobjectxyperm LOCALID_SANCTUM_CAPE, 8, 8
	setobjectxyperm LOCALID_SANCTUM_CAPE_2, 11, 5
	setobjectxyperm LOCALID_SANCTUM_CAPE_3, 5, 5
	return

CapeTown_Sanctum_EventScript_Order2::
	setobjectxyperm LOCALID_SANCTUM_CAPE, 11, 5
	setobjectxyperm LOCALID_SANCTUM_CAPE_2, 5, 5
	setobjectxyperm LOCALID_SANCTUM_CAPE_3, 8, 8
	return

CapeTown_Sanctum_EventScript_Picture::
	lockall
	setvar VAR_TEMP_3, 0
CapeTown_Sanctum_EventScript_Pick::
	goto_if_eq VAR_TEMP_3, 1, CapeTown_Sanctum_EventScript_Real
	msgbox CapeTown_Sanctum_Text_Wrong, MSGBOX_DEFAULT
	closemessage
	call CapeTown_Sanctum_EventScript_Mirrors
	releaseall
	end

CapeTown_Sanctum_EventScript_Real::
	setvar VAR_TEMP_3, 0
	msgbox CapeTown_Sanctum_Text_Right, MSGBOX_DEFAULT
	closemessage
	playse SE_M_REFLECT
	removeobject LOCALID_SANCTUM_CAPE_2
	removeobject LOCALID_SANCTUM_CAPE_3
	setflag FLAG_TEMP_2
	delay 30
	playse SE_M_GUST
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_SANCTUM_CAPE
	setflag FLAG_TEMP_3
	fadescreen FADE_FROM_WHITE
	applymovement LOCALID_PLAYER, CapeTown_Sanctum_Movement_Lift
	waitmovement 0
	msgbox CapeTown_Sanctum_Text_Settle, MSGBOX_DEFAULT
	giveitem ITEM_MYSTIC_CAPE
	goto_if_eq VAR_RESULT, FALSE, CapeTown_Sanctum_EventScript_BagFull
	setflag FLAG_CAPE_CHOSE_YOU
	applymovement LOCALID_SANCTUM_ODD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CapeTown_Sanctum_Text_OddGive, MSGBOX_DEFAULT
	msgbox CapeTown_Sanctum_Text_OddTime, MSGBOX_DEFAULT
	releaseall
	end

@ no room: it comes back and waits where it hung
CapeTown_Sanctum_EventScript_BagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	clearflag FLAG_TEMP_3
	setvar VAR_TEMP_1, 3
	addobject LOCALID_SANCTUM_CAPE
	releaseall
	end

CapeTown_Sanctum_Movement_Wave:
	jump_in_place_down
	jump_in_place_down
	step_end

CapeTown_Sanctum_Movement_Lift:
	jump_in_place_down
	delay_8
	jump_in_place_down
	step_end

CapeTown_Sanctum_Movement_ComeIn:
	walk_up
	walk_up
	step_end

CapeTown_Sanctum_Movement_StepIn:
	walk_up
	step_end

CapeTown_Sanctum_EventScript_Door::
	lockall
	msgbox CapeTown_Sanctum_Text_Leave, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CapeTown_Sanctum_EventScript_StepBack
	closemessage
	clearflag FLAG_HOLDING_IT_WRONG
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_CAPE_TOWN_SANCTUM_HALL, 14, 4
	waitstate
	releaseall
	end

CapeTown_Sanctum_EventScript_StepBack::
	closemessage
	applymovement LOCALID_PLAYER, CapeTown_Sanctum_Movement_StepIn
	waitmovement 0
	releaseall
	end

CapeTown_Sanctum_Movement_FlyB:
	walk_in_place_faster_up
	slide_up
	slide_left
	slide_left
	slide_down
	slide_left
	slide_left
	slide_down
	slide_left
	slide_left
	slide_down
	slide_left
	slide_down
	slide_down
	step_end

CapeTown_Sanctum_Movement_FlyC:
	walk_in_place_faster_up
	slide_up
	slide_right
	slide_right
	slide_down
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	step_end

CapeTown_Sanctum_EventScript_Mask::
	msgbox CapeTown_Sanctum_Text_Mask, MSGBOX_SIGN
	end

CapeTown_Sanctum_EventScript_Lantern::
	msgbox CapeTown_Sanctum_Text_Lantern, MSGBOX_SIGN
	end

CapeTown_Sanctum_EventScript_Glass::
	msgbox CapeTown_Sanctum_Text_Glass, MSGBOX_SIGN
	end

CapeTown_Sanctum_EventScript_Key::
	msgbox CapeTown_Sanctum_Text_Key, MSGBOX_SIGN
	end

CapeTown_Sanctum_EventScript_Book::
	msgbox CapeTown_Sanctum_Text_Book, MSGBOX_SIGN
	end

CapeTown_Sanctum_EventScript_Globe::
	msgbox CapeTown_Sanctum_Text_Globe, MSGBOX_SIGN
	end

CapeTown_Sanctum_Text_Hello:
	.string "DR. ODD: There you are. It's been\n"
	.string "hanging in my window all day, pretending\l"
	.string "to be a curtain.$"

CapeTown_Sanctum_Text_Cape:
	.string "DR. ODD: It only took my relics to see if\n"
	.string "you'd come after it. You did.\p"
	.string "I think it wants to play. Catch it three\n"
	.string "times and it'll listen to you.\p"
	.string "I couldn't manage twice.$"

CapeTown_Sanctum_Text_OddHint0:
	.string "DR. ODD: Just walk up to it. That's how\n"
	.string "it starts.\p"
	.string "I should warn you. It cheats.$"

CapeTown_Sanctum_Text_OddHint1:
	.string "DR. ODD: That's one. It was only being\n"
	.string "polite.$"

CapeTown_Sanctum_Text_OddHint2:
	.string "DR. ODD: Your left is your right now, I\n"
	.string "think. And your up is your down.\p"
	.string "Don't think about it. Thinking is how I\n"
	.string "walked into the globe.$"

CapeTown_Sanctum_Text_OddHint3:
	.string "DR. ODD: Oh, it LIKES you. It never did\n"
	.string "the mirrors for me.\p"
	.string "Two of those are only pictures of a\n"
	.string "cape. A picture hangs still.$"

CapeTown_Sanctum_Text_Catch1:
	.string "You get hold of a corner!\p"
	.string "…\p"
	.string "The cape pats you on the head and slips\n"
	.string "away.$"

CapeTown_Sanctum_Text_Catch2:
	.string "You've got it! It wraps itself around\n"
	.string "your head!\p"
	.string "…\p"
	.string "When it lets go, the room feels the\n"
	.string "wrong way round.$"

CapeTown_Sanctum_Text_Catch3:
	.string "You grab it with both hands!\p"
	.string "…\p"
	.string "Something cracks like a mirror. Now\n"
	.string "there are three.$"

CapeTown_Sanctum_Text_Wrong:
	.string "Your hand goes straight through it.\p"
	.string "Behind you, something flaps. It sounds\n"
	.string "a lot like laughing.$"

CapeTown_Sanctum_Text_Right:
	.string "It's warm. It's real.\p"
	.string "This time, it doesn't run.$"

CapeTown_Sanctum_Text_Settle:
	.string "The cape settles on your shoulders. For\n"
	.string "a moment, your feet aren't on the floor.\p"
	.string "Then it folds itself up, very small, and\n"
	.string "climbs into your BAG.$"

CapeTown_Sanctum_Text_OddGive:
	.string "DR. ODD: Eleven years. It never once\n"
	.string "folded itself for ME.\p"
	.string "Give it to a POKéMON to hold, and\n"
	.string "nothing that comes out of the ground\l"
	.string "will touch it.\p"
	.string "It does get bored, though. Halfway\n"
	.string "through a fight it may go and look at\l"
	.string "something else. It always comes back\l"
	.string "afterward.$"

CapeTown_Sanctum_Text_OddTime:
	.string "DR. ODD: One more thing. I looked ahead,\n"
	.string "to see how your trip ends. I looked a\l"
	.string "great many times.\p"
	.string "…\p"
	.string "I'm not going to tell you. It would only\n"
	.string "make you walk slower.\p"
	.string "Be kind to that friend of yours. That's\n"
	.string "all.$"

CapeTown_Sanctum_Text_OddAfter:
	.string "DR. ODD: It's very quiet here now. I talk\n"
	.string "to the globe.\p"
	.string "If the cape asks about me, say I'm\n"
	.string "doing well.$"

CapeTown_Sanctum_Text_OddAfterWestville:
	.string "DR. ODD: The girl in WESTVILLE, SCARLET.\n"
	.string "I felt that from here. I should have\l"
	.string "gone.\p"
	.string "I told myself someone else would. Then\n"
	.string "someone else did. Thank you.$"

CapeTown_Sanctum_Text_Mask:
	.string "A white mask with a very wide smile.\p"
	.string "The label says, “DO NOT TRY ON. It will\n"
	.string "tell you it looks good on you. It tells\l"
	.string "everyone that.”$"

CapeTown_Sanctum_Text_Lantern:
	.string "A small brass lantern, still lit.\p"
	.string "The label says, “Older than the night.\n"
	.string "Please don't blow.”$"

CapeTown_Sanctum_Text_Glass:
	.string "An hourglass full of golden sand.\p"
	.string "The label says, “For eggs.”$"

CapeTown_Sanctum_Text_Key:
	.string "A big golden key.\p"
	.string "The label says, “Opens nothing yet.”$"

CapeTown_Sanctum_Text_Book:
	.string "The book is open on “HOW TO FOLD A\n"
	.string "CAPE”.\p"
	.string "Every page is blank except the last\n"
	.string "one. It says, “Ask nicely.”$"

CapeTown_Sanctum_Text_Globe:
	.string "It's TITAN, turning slowly. Six tiny\n"
	.string "lights are glued on it.\p"
	.string "They aren't glue. They're moving.$"

CapeTown_Sanctum_Text_Leave:
	.string "Go back down to the hall?$"
