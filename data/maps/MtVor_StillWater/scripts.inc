@ Registones: where you wake up after paying for the SOUL STONE. Made by scripts/vor/scenes/install_water.py
MtVor_StillWater_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtVor_StillWater_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtVor_StillWater_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtVor_StillWater_OnFrame
	.byte 0

MtVor_StillWater_OnResume:
	special StartStillWater
	end

@ TEMP_11 JAMES, TEMP_12 the stone
MtVor_StillWater_OnTransition:
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	end

MtVor_StillWater_OnFrame:
	map_script_2 VAR_MT_VOR_STATE, 5, MtVor_StillWater_EventScript_WakeUp
	.2byte 0

MtVor_StillWater_EventScript_WakeUp::
	lockall
	special BufferGivenUpMon
	delay 70
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, MtVor_StillWater_Movement_LookUp
	waitmovement 0
	delay 100
	applymovement LOCALID_CAMERA, MtVor_StillWater_Movement_LookDown
	waitmovement 0
	msgbox MtVor_StillWater_Text_YouWakeUp, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ the stone comes down to you
	playse SE_M_MORNING_SUN
	clearflag FLAG_TEMP_12
	addobject LOCALID_STILL_WATER_STONE
	applymovement LOCALID_STILL_WATER_STONE, MtVor_StillWater_Movement_StoneComesDown
	waitmovement 0
	delay 30
	setvar VAR_0x8004, STONE_GLOW_SOUL
	setvar VAR_0x8005, LOCALID_STILL_WATER_STONE
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox MtVor_StillWater_Text_SmallAndWarm, MSGBOX_DEFAULT
	removeobject LOCALID_STILL_WATER_STONE
	giveitem ITEM_SOUL_STONE
	closemessage
	delay 60
	special FindUnevolvedRegimon
	call_if_eq VAR_RESULT, LONELY_REGIMON_HERE, MtVor_StillWater_EventScript_AnEmptyOne
	clearflag FLAG_TEMP_11
	addobject LOCALID_STILL_WATER_JAMES
	applymovement LOCALID_STILL_WATER_JAMES, MtVor_StillWater_Movement_JamesFindsYou
	delay 50
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtVor_StillWater_Text_JamesFindsYou, MSGBOX_DEFAULT
	closemessage
	delay 40
	special BufferGivenUpMon
	msgbox MtVor_StillWater_Text_WhereIs, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 90
	msgbox MtVor_StillWater_Text_Oh, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_STILL_WATER_JAMES, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 60
	msgbox MtVor_StillWater_Text_AsLongAsYouWant, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_STILL_WATER_JAMES, MtVor_StillWater_Movement_StandNextToYou
	waitmovement 0
	delay 20
	applymovement LOCALID_CAMERA, MtVor_StillWater_Movement_LookUpAgain
	waitmovement 0
	delay 120
	msgbox MtVor_StillWater_Text_LongestQuiet, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	delay 100
	@ and then the light changes
	fadeoutbgm 1
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	special FlashEclipse
	waitstate
	waitse
	delay 30
	msgbox MtVor_StillWater_Text_FromTheTop, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_STILL_WATER_JAMES, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtVor_StillWater_Text_MakeItCount, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	warpsilent MAP_MT_PYRE_SUMMIT, 23, 12
	waitstate
	releaseall
	end

@ You paid, and you brought a REGIMON that never became anything
MtVor_StillWater_EventScript_AnEmptyOne::
	msgbox MtVor_StillWater_Text_ABallOpens, MSGBOX_DEFAULT
	msgbox MtVor_StillWater_Text_LetItTouch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtVor_StillWater_EventScript_StaysEmpty
	closemessage
	applymovement LOCALID_CAMERA, MtVor_StillWater_Movement_LookDown
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ It holds the gem, and the gem gets into it
	setobjectxyperm LOCALID_STILL_WATER_STONE, 8, 6
	clearflag FLAG_TEMP_12
	addobject LOCALID_STILL_WATER_STONE
	fadeoutbgm 1
	setvar VAR_0x8004, LOCALID_STILL_WATER_STONE
	setvar VAR_0x8005, SPECIES_REGISOUL
	special ShowRegiTrueForm
	waitstate
	waitmoncry
	playse SE_M_MORNING_SUN
	fadescreenspeed FADE_TO_WHITE, 4
	setflag FLAG_TEMP_12
	special RegimonBecomesRegisoul
	waitstate
	lockall
	removeobject LOCALID_STILL_WATER_STONE
	delay 40
	special BufferGivenUpMon
	msgbox MtVor_StillWater_Text_ForOneSecond, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, MtVor_StillWater_Movement_LookUpAgain
	waitmovement 0
	delay 60
	return

MtVor_StillWater_EventScript_StaysEmpty::
	msgbox MtVor_StillWater_Text_StaysEmpty, MSGBOX_DEFAULT
	closemessage
	delay 40
	return

MtVor_StillWater_Movement_LookUp:
	walk_slow_up
	walk_slow_up
	step_end

MtVor_StillWater_Movement_LookDown:
	walk_slow_down
	step_end

MtVor_StillWater_Movement_LookUpAgain:
	walk_slow_up
	step_end

MtVor_StillWater_Movement_StoneComesDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

MtVor_StillWater_Movement_JamesFindsYou:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

MtVor_StillWater_Movement_StandNextToYou:
	walk_slow_left
	walk_in_place_faster_up
	step_end

MtVor_StillWater_Text_YouWakeUp:
	.string "You wake up standing on water.\p"
	.string "It isn't cold. It isn't anything. You\n"
	.string "don't remember walking here.$"

MtVor_StillWater_Text_SmallAndWarm:
	.string "Something small and warm comes down\n"
	.string "into your hand.$"

MtVor_StillWater_Text_ABallOpens:
	.string "A POKéBALL opens by itself.\p"
	.string "{STR_VAR_1} is standing next to you on\n"
	.string "the water. It can't stop looking at the\l"
	.string "stone.$"

MtVor_StillWater_Text_LetItTouch:
	.string "Let {STR_VAR_1} hold the stone?$"

MtVor_StillWater_Text_ForOneSecond:
	.string "It opens its eyes.\p"
	.string "For one second, it looks at you exactly\n"
	.string "the way {STR_VAR_1} used to.$"

MtVor_StillWater_Text_StaysEmpty:
	.string "It nods, and goes back into its BALL.\p"
	.string "It doesn't seem to mind waiting.$"

MtVor_StillWater_Text_JamesFindsYou:
	.string "JAMES: {PLAYER}! There was this LIGHT,\n"
	.string "and then you were GONE, and I ran down\l"
	.string "ALL the stairs, and…\p"
	.string "JAMES: You've got it! That's the stone!\n"
	.string "{PLAYER}, you did it! How did you…$"

MtVor_StillWater_Text_WhereIs:
	.string "JAMES: …Where's {STR_VAR_1}?$"

MtVor_StillWater_Text_Oh:
	.string "JAMES: Oh.$"

MtVor_StillWater_Text_AsLongAsYouWant:
	.string "JAMES: I'm really sorry, {PLAYER}.\p"
	.string "JAMES: We can stay here. As long as you\n"
	.string "want.$"

MtVor_StillWater_Text_LongestQuiet:
	.string "You stay there for a while.\p"
	.string "JAMES doesn't say anything. It's the\n"
	.string "longest he has ever been quiet.$"

MtVor_StillWater_Text_FromTheTop:
	.string "JAMES: …That came from the top.$"

MtVor_StillWater_Text_MakeItCount:
	.string "JAMES: DR. RICHARDS is still up there. I\n"
	.string "looked after your team.\p"
	.string "JAMES: Come on. We're going to make it\n"
	.string "count.$"
