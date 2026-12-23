@ Registones: DR. PIMM's ant hill. Written by scripts/missions/pimm/rooms_install.py. Sugar goes to the DURANT that block the way (a pushed cube on MB_STRENGTH_BUTTON runs the script of the trigger there)
FriscoSprings_AntHill_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FriscoSprings_AntHill_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, FriscoSprings_AntHill_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FriscoSprings_AntHill_OnWarp
	.byte 0

FriscoSprings_AntHill_OnTransition:
	setflag FLAG_SYS_USE_STRENGTH
	setflag FLAG_TEMP_18
	call_if_set FLAG_DURANT_FED, FriscoSprings_AntHill_EventScript_AllClear
	call_if_set FLAG_HEATMOR_GONE, FriscoSprings_AntHill_EventScript_Safe
	end

FriscoSprings_AntHill_OnLoad:
	setflag FLAG_SYS_USE_STRENGTH
	end

FriscoSprings_AntHill_EventScript_AllClear::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	return

FriscoSprings_AntHill_EventScript_Safe::
	clearflag FLAG_TEMP_18
	return

FriscoSprings_AntHill_OnWarp:
	map_script_2 VAR_TEMP_0, 0, FriscoSprings_AntHill_EventScript_Look
	.2byte 0

FriscoSprings_AntHill_EventScript_Look::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_lt VAR_0x8009, 5, FriscoSprings_AntHill_EventScript_LookDown
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

FriscoSprings_AntHill_EventScript_LookDown::
	turnobject LOCALID_PLAYER, DIR_SOUTH
	return

FriscoSprings_AntHill_EventScript_ToLab::
	lockall
	playse SE_EXIT
	warpsilent MAP_FRISCO_SPRINGS_PIMM_LAB, 11, 4
	waitstate
	releaseall
	end

FriscoSprings_AntHill_EventScript_ToNest::
	lockall
	playse SE_EXIT
	warpsilent MAP_FRISCO_SPRINGS_ANT_NEST, 8, 12
	waitstate
	releaseall
	end

FriscoSprings_AntHill_EventScript_Ant::
	lock
	faceplayer
	playmoncry SPECIES_DURANT, CRY_MODE_WEAK
	msgbox FriscoSprings_AntHill_Text_Ant, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceDown
	waitmovement 0
	release
	end

FriscoSprings_AntHill_EventScript_Worker::
	lock
	faceplayer
	playmoncry SPECIES_DURANT, CRY_MODE_NORMAL
	msgbox FriscoSprings_AntHill_Text_AntFed, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FriscoSprings_AntHill_EventScript_BigEater::
	msgbox FriscoSprings_AntHill_Text_EatsMore, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_AntHill_EventScript_Berries::
	lockall
	goto_if_set FLAG_ATE_THE_BERRY, FriscoSprings_AntHill_EventScript_BerriesAfter
	msgbox FriscoSprings_AntHill_Text_Berries, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_ATE_THE_BERRY
	releaseall
	end

FriscoSprings_AntHill_EventScript_BerriesAfter::
	msgbox FriscoSprings_AntHill_Text_BerriesAfter, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_AntHill_Movement_Munch:
	jump_in_place_down
	jump_in_place_down
	jump_in_place_down
	step_end

FriscoSprings_AntHill_Movement_Leave:
	walk_in_place_faster_up
	walk_fast_up
	step_end

FriscoSprings_AntHill_EventScript_Fed1::
	lockall
	delay 12
	playse SE_PIN
	applymovement LOCALID_HILL_ANT_1, Common_Movement_ExclamationMark
	waitmovement 0
	call FriscoSprings_AntHill_EventScript_Eat1
	addvar VAR_TEMP_3, 1
	goto_if_eq VAR_TEMP_3, 1, FriscoSprings_AntHill_EventScript_BigEater
	msgbox FriscoSprings_AntHill_Text_Eats, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DURANT, CRY_MODE_NORMAL
	applymovement LOCALID_HILL_ANT_1, FriscoSprings_AntHill_Movement_Leave
	waitmovement 0
	removeobject LOCALID_HILL_ANT_1
	waitmoncry
	setflag FLAG_DURANT_FED
	playse SE_M_EARTHQUAKE
	msgbox FriscoSprings_AntHill_Text_AllFed, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_AntHill_EventScript_Eat1::
	setvar VAR_0x8004, 10
	setvar VAR_0x8005, 3
	specialvar VAR_TEMP_4, GetPersonAt
	applymovement LOCALID_HILL_ANT_1, FriscoSprings_AntHill_Movement_Munch
	playse SE_M_BITE
	delay 16
	playse SE_M_BITE
	delay 16
	playse SE_M_BITE
	removeobject VAR_TEMP_4
	waitmovement 0
	return

FriscoSprings_AntHill_EventScript_Fed2::
	lockall
	delay 12
	playse SE_PIN
	applymovement LOCALID_HILL_ANT_2, Common_Movement_ExclamationMark
	waitmovement 0
	call FriscoSprings_AntHill_EventScript_Eat2
	msgbox FriscoSprings_AntHill_Text_Eats, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DURANT, CRY_MODE_NORMAL
	applymovement LOCALID_HILL_ANT_2, FriscoSprings_AntHill_Movement_Leave
	waitmovement 0
	removeobject LOCALID_HILL_ANT_2
	waitmoncry

	releaseall
	end

FriscoSprings_AntHill_EventScript_Eat2::
	setvar VAR_0x8004, 14
	setvar VAR_0x8005, 9
	specialvar VAR_TEMP_4, GetPersonAt
	applymovement LOCALID_HILL_ANT_2, FriscoSprings_AntHill_Movement_Munch
	playse SE_M_BITE
	delay 16
	playse SE_M_BITE
	delay 16
	playse SE_M_BITE
	removeobject VAR_TEMP_4
	waitmovement 0
	return

FriscoSprings_AntHill_EventScript_Fed3::
	lockall
	delay 12
	playse SE_PIN
	applymovement LOCALID_HILL_ANT_3, Common_Movement_ExclamationMark
	waitmovement 0
	call FriscoSprings_AntHill_EventScript_Eat3
	msgbox FriscoSprings_AntHill_Text_Eats, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DURANT, CRY_MODE_NORMAL
	applymovement LOCALID_HILL_ANT_3, FriscoSprings_AntHill_Movement_Leave
	waitmovement 0
	removeobject LOCALID_HILL_ANT_3
	waitmoncry

	releaseall
	end

FriscoSprings_AntHill_EventScript_Eat3::
	setvar VAR_0x8004, 10
	setvar VAR_0x8005, 15
	specialvar VAR_TEMP_4, GetPersonAt
	applymovement LOCALID_HILL_ANT_3, FriscoSprings_AntHill_Movement_Munch
	playse SE_M_BITE
	delay 16
	playse SE_M_BITE
	delay 16
	playse SE_M_BITE
	removeobject VAR_TEMP_4
	waitmovement 0
	return

FriscoSprings_AntHill_Text_Ant:
	.string "The DURANT doesn't move. It's shaking.\p"
	.string "It's staring at the SUGAR.$"

FriscoSprings_AntHill_Text_AntFed:
	.string "The DURANT rubs its feelers on your\n"
	.string "leg.$"

FriscoSprings_AntHill_Text_Eats:
	.string "CRUNCH! CRUNCH! CRUNCH!\p"
	.string "The DURANT looks at you for a long time.\n"
	.string "Then it steps aside.$"

FriscoSprings_AntHill_Text_EatsMore:
	.string "CRUNCH! It's gone in one bite.\p"
	.string "This one's a big eater. It opens its\n"
	.string "jaws again and waits.$"

FriscoSprings_AntHill_Text_AllFed:
	.string "Somewhere behind the wall, a lot of\n"
	.string "little feet start moving.$"

FriscoSprings_AntHill_Text_Berries:
	.string "Two berries, each as big as you. The\n"
	.string "DURANT must have been saving them.\p"
	.string "One of them nudges a piece toward you.\n"
	.string "It's all right.$"

FriscoSprings_AntHill_Text_BerriesAfter:
	.string "The DURANT have already filled the\n"
	.string "hole.$"

FriscoSprings_AntHill_EventScript_Sugar::
	msgbox FriscoSprings_AntHill_Text_Sugar, MSGBOX_SIGN
	end

FriscoSprings_AntHill_Text_Sugar:
	.string "A cube of sugar, up to your chin. It\n"
	.string "slides if you lean on it.$"
