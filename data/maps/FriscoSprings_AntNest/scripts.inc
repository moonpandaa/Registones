@ Registones: the DURANT's nest and the giant HEATMOR. Written by scripts/missions/pimm/rooms_install.py
FriscoSprings_AntNest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FriscoSprings_AntNest_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FriscoSprings_AntNest_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FriscoSprings_AntNest_OnWarp
	.byte 0

FriscoSprings_AntNest_OnTransition:
	setflag FLAG_TEMP_2
	end

FriscoSprings_AntNest_OnWarp:
	map_script_2 VAR_TEMP_0, 0, FriscoSprings_AntNest_EventScript_LookUp
	.2byte 0

FriscoSprings_AntNest_EventScript_LookUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

FriscoSprings_AntNest_OnFrame:
	map_script_2 VAR_TEMP_0, 0, FriscoSprings_AntNest_EventScript_ComeIn
	.2byte 0

FriscoSprings_AntNest_EventScript_ComeIn::
	lockall
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_HEATMOR_GONE, FriscoSprings_AntNest_EventScript_Ready
	msgbox FriscoSprings_AntNest_Text_Warm, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, FriscoSprings_AntNest_Movement_ComeIn
	waitmovement 0
	fadeoutbgm 1
	delay 30
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	msgbox FriscoSprings_AntNest_Text_Breath, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	addobject LOCALID_NEST_HEATMOR
	playmoncry SPECIES_HEATMOR, CRY_MODE_ENCOUNTER
	applymovement LOCALID_PLAYER, FriscoSprings_AntNest_Movement_Startle
	waitmovement 0
	waitmoncry
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox FriscoSprings_AntNest_Text_Face, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NEST_ANT_1, FriscoSprings_AntNest_Movement_Guard
	applymovement LOCALID_NEST_ANT_2, FriscoSprings_AntNest_Movement_Guard
	applymovement LOCALID_NEST_ANT_5, FriscoSprings_AntNest_Movement_Guard
	waitmovement 0
	goto FriscoSprings_AntNest_EventScript_Ask

FriscoSprings_AntNest_EventScript_Ready::
	releaseall
	end

FriscoSprings_AntNest_EventScript_Heatmor::
	lockall
FriscoSprings_AntNest_EventScript_Ask::
	msgbox FriscoSprings_AntNest_Text_Stand, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FriscoSprings_AntNest_EventScript_No
	msgbox FriscoSprings_AntNest_Text_Yes, MSGBOX_DEFAULT
	closemessage
	playse SE_M_BITE
	delay 20
	playmoncry SPECIES_HEATMOR, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_HEATMOR, 35
	createmon 1, 0, SPECIES_HEATMOR, 35, hpIv=25, atkIv=25, defIv=20, speedIv=20, spAtkIv=25, spDefIv=20, move1=MOVE_FIRE_LASH, move2=MOVE_SLASH, move3=MOVE_BUG_BITE, move4=MOVE_INCINERATE
	settotemboost B_POSITION_OPPONENT_LEFT, 1, 1, 0, 0, 1
	dowildbattle
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, FriscoSprings_AntNest_EventScript_Won
	msgbox FriscoSprings_AntNest_Text_Still, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_AntNest_EventScript_No::
	msgbox FriscoSprings_AntNest_Text_No, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_AntNest_EventScript_Won::
	setflag FLAG_HEATMOR_GONE
	msgbox FriscoSprings_AntNest_Text_Won, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HEATMOR, CRY_MODE_FAINT
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	removeobject LOCALID_NEST_HEATMOR
	waitmoncry
	delay 30
	playmoncry SPECIES_DURANT, CRY_MODE_NORMAL
	applymovement LOCALID_NEST_ANT_1, FriscoSprings_AntNest_Movement_Joy
	applymovement LOCALID_NEST_ANT_2, FriscoSprings_AntNest_Movement_Joy
	applymovement LOCALID_NEST_ANT_3, FriscoSprings_AntNest_Movement_Joy
	applymovement LOCALID_NEST_ANT_4, FriscoSprings_AntNest_Movement_Joy
	applymovement LOCALID_NEST_ANT_5, FriscoSprings_AntNest_Movement_Joy
	waitmovement 0
	msgbox FriscoSprings_AntNest_Text_Lift, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, FriscoSprings_AntNest_Movement_Carried
	waitmovement 0
	special HealPlayerParty
	fadescreen FADE_TO_BLACK
	warpsilent MAP_FRISCO_SPRINGS_PIMM_LAB, 8, 8
	waitstate
	releaseall
	end

FriscoSprings_AntNest_EventScript_Ant::
	lock
	faceplayer
	playmoncry SPECIES_DURANT, CRY_MODE_NORMAL
	goto_if_set FLAG_HEATMOR_GONE, FriscoSprings_AntNest_EventScript_AntSafe
	msgbox FriscoSprings_AntNest_Text_Ant, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FriscoSprings_AntNest_EventScript_AntSafe::
	msgbox FriscoSprings_AntNest_Text_AntSafe, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FriscoSprings_AntNest_EventScript_Exit::
	lockall
	playse SE_EXIT
	warpsilent MAP_FRISCO_SPRINGS_ANT_HILL, 10, 3
	waitstate
	releaseall
	end

FriscoSprings_AntNest_EventScript_Hole::
	goto_if_unset FLAG_HEATMOR_GONE, FriscoSprings_AntNest_EventScript_Heatmor
	msgbox FriscoSprings_AntNest_Text_Hole, MSGBOX_SIGN
	end

FriscoSprings_AntNest_Movement_Startle:
	emote_exclamation_mark
	walk_in_place_faster_up
	delay_16
	step_end

FriscoSprings_AntNest_Movement_Guard:
	walk_fast_up
	walk_in_place_faster_up
	walk_in_place_faster_up
	step_end

FriscoSprings_AntNest_Movement_Joy:
	jump_in_place_down
	jump_in_place_down
	jump_in_place_down
	step_end

FriscoSprings_AntNest_Movement_Carried:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

FriscoSprings_AntNest_Movement_ComeIn:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

FriscoSprings_AntNest_EventScript_Eggs::
	msgbox FriscoSprings_AntNest_Text_Eggs, MSGBOX_SIGN
	end

FriscoSprings_AntNest_Text_Warm:
	.string "It's hot in here. It didn't use to be.$"

FriscoSprings_AntNest_Text_Breath:
	.string "Something behind the wall breathes in.\n"
	.string "The whole room leans toward it.$"

FriscoSprings_AntNest_Text_Face:
	.string "It's a HEATMOR.\p"
	.string "From down here, you can't see where it\n"
	.string "ends.$"

FriscoSprings_AntNest_Text_Stand:
	.string "The DURANT close in around the eggs.\n"
	.string "There are thousands of them, and\l"
	.string "they're all looking at you.\p"
	.string "Stand in front of them?$"

FriscoSprings_AntNest_Text_No:
	.string "You take a step back. So do they.\p"
	.string "The tongue of fire comes a little\n"
	.string "closer.$"

FriscoSprings_AntNest_Text_Yes:
	.string "You step between the eggs and the\n"
	.string "fire.\p"
	.string "Behind you, thousands of jaws go\n"
	.string "CLICK.$"

FriscoSprings_AntNest_Text_Won:
	.string "The HEATMOR blinks. It looks at you,\n"
	.string "then at the wall of red eyes behind you.\p"
	.string "It decides that it was never very\n"
	.string "hungry.$"

FriscoSprings_AntNest_Text_Still:
	.string "The HEATMOR is still there, breathing.$"

FriscoSprings_AntNest_Text_Lift:
	.string "The ground moves. No, it's not the\n"
	.string "ground. It's the DURANT.\p"
	.string "They've picked you up. All of them.$"

FriscoSprings_AntNest_Text_Ant:
	.string "The DURANT is standing in front of the\n"
	.string "eggs. It isn't going anywhere.$"

FriscoSprings_AntNest_Text_AntSafe:
	.string "The DURANT carries an egg past you,\n"
	.string "stops, and comes back to show it to\l"
	.string "you.$"

FriscoSprings_AntNest_Text_Eggs:
	.string "Eggs as tall as you are. One of them\n"
	.string "kicks.$"

FriscoSprings_AntNest_Text_Hole:
	.string "Fresh air comes in through the hole.\n"
	.string "You can see one star.$"
