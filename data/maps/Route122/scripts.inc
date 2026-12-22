Route122_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route122_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route122_OnFrame
	.byte 0

@ JAMES (TEMP_11) and the time door (TEMP_12) are only here the moment you step out of it.
@ JAMES also comes to find you if you gave up a POKéMON at the top
Route122_OnTransition:
	call_if_ne VAR_MT_VOR_STATE, 1, Route122_EventScript_NobodyHere
	call_if_eq VAR_MT_VOR_STATE, 5, Route122_EventScript_ItRains
	end

Route122_EventScript_NobodyHere::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	return

Route122_EventScript_ItRains::
	setweather WEATHER_RAIN
	setobjectxyperm LOCALID_ROUTE122_JAMES, 22, 29
	return

Route122_OnFrame:
	map_script_2 VAR_MT_VOR_STATE, 1, Route122_EventScript_OutOfTheTimeDoor
	map_script_2 VAR_MT_VOR_STATE, 5, Route122_EventScript_AtTheWater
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

@ ------------------------------------------------------------------ the stone took what you gave it
Route122_EventScript_AtTheWater::
	lockall
	special BufferGivenUpMon
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 90
	msgbox Route122_Text_YouWakeUp, MSGBOX_DEFAULT
	giveitem ITEM_SOUL_STONE
	closemessage
	delay 60
	playse SE_EXIT
	clearflag FLAG_TEMP_11
	addobject LOCALID_ROUTE122_JAMES
	applymovement LOCALID_ROUTE122_JAMES, Route122_Movement_JamesFindsYou
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Route122_Text_JamesFindsYou, MSGBOX_DEFAULT
	closemessage
	delay 40
	special BufferGivenUpMon
	msgbox Route122_Text_WhereIs, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 90
	msgbox Route122_Text_Oh, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_ROUTE122_JAMES, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 60
	msgbox Route122_Text_AsLongAsYouWant, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	delay 60
	msgbox Route122_Text_LongestQuiet, MSGBOX_DEFAULT
	closemessage
	delay 60
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	delay 40
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitse
	applymovement LOCALID_ROUTE122_JAMES, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Route122_Text_FromTheTop, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUTE122_JAMES, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Route122_Text_MakeItCount, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	warpsilent MAP_MT_PYRE_SUMMIT, 23, 12
	waitstate
	releaseall
	end

Route122_Movement_JamesFindsYou:
	walk_fast_down
	walk_fast_down
	walk_in_place_faster_right
	step_end

Route122_Text_YouWakeUp:
	.string "You wake up next to the water. You\n"
	.string "don't remember walking down.\p"
	.string "There's something small and warm in\n"
	.string "your hand.$"

Route122_Text_JamesFindsYou:
	.string "JAMES: {PLAYER}! There was this LIGHT,\n"
	.string "and then you were GONE, and I ran down\l"
	.string "ALL the stairs, and…\p"
	.string "JAMES: You've got it! That's the stone!\n"
	.string "{PLAYER}, you did it! How did you…$"

Route122_Text_WhereIs:
	.string "JAMES: …Where's {STR_VAR_1}?$"

Route122_Text_Oh:
	.string "JAMES: Oh.$"

Route122_Text_AsLongAsYouWant:
	.string "JAMES: I'm really sorry, {PLAYER}.\p"
	.string "JAMES: We can stay here. As long as you\n"
	.string "want.$"

Route122_Text_LongestQuiet:
	.string "You stay there for a while.\p"
	.string "JAMES doesn't say anything. It's the\n"
	.string "longest he has ever been quiet.$"

Route122_Text_FromTheTop:
	.string "JAMES: …That came from the top.$"

Route122_Text_MakeItCount:
	.string "JAMES: DR. RICHARDS is still up there. I\n"
	.string "looked after your team.\p"
	.string "JAMES: Come on. We're going to make it\n"
	.string "count.$"
