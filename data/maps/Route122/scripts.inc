Route122_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route122_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route122_OnFrame
	.byte 0

@ JAMES (TEMP_11) and the time door (TEMP_12) are only here the moment you step out of it.
Route122_OnTransition:
	call_if_ne VAR_MT_VOR_STATE, 1, Route122_EventScript_NobodyHere
	end

Route122_EventScript_NobodyHere::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	return

Route122_OnFrame:
	map_script_2 VAR_MT_VOR_STATE, 1, Route122_EventScript_OutOfTheTimeDoor
	.2byte 0

Route122_EventScript_OutOfTheTimeDoor::
	lockall
	setvar VAR_MT_VOR_STATE, 2
	setvar VAR_MT_VOR_CLIMB, 1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 40
	playse SE_M_MORNING_SUN
	turnobject LOCALID_ROUTE122_TIME_DOOR, DIR_WEST
	delay 6
	turnobject LOCALID_ROUTE122_TIME_DOOR, DIR_EAST
	delay 6
	turnobject LOCALID_ROUTE122_TIME_DOOR, DIR_NORTH
	delay 14
	removeobject LOCALID_ROUTE122_TIME_DOOR
	delay 40
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Route122_Text_NotGoingToThinkAboutIt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE122_JAMES, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	msgbox Route122_Text_TopOfTheMountain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE122_JAMES, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Route122_Text_AllThePotions, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE122_JAMES, Route122_Movement_JamesGoesIn
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_ROUTE122_JAMES
	releaseall
	end

Route122_Movement_JamesGoesIn:
	walk_fast_up
	walk_fast_left
	walk_fast_up
	set_invisible
	step_end

Route122_Text_NotGoingToThinkAboutIt:
	.string "JAMES: We were in a BUILDING.\p"
	.string "JAMES: Now there's a mountain.\p"
	.string "JAMES: I'm not going to think about it.\n"
	.string "I'm just… not going to think about it.$"

Route122_Text_TopOfTheMountain:
	.string "JAMES: DR. RICHARDS is up there. So is\n"
	.string "HE.\p"
	.string "JAMES: I worked for HIM, {PLAYER}. I\n"
	.string "don't remember much. But I remember\l"
	.string "nobody ever stood up when HE walked in.$"

Route122_Text_AllThePotions:
	.string "JAMES: I'll go ahead and look for DR.\n"
	.string "RICHARDS. You get your team ready.\p"
	.string "JAMES: Buy POTIONS. Buy ALL the\n"
	.string "POTIONS.\p"
	.string "JAMES: See you at the top.$"
