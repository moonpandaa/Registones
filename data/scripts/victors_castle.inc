@ Registones: act 3, VICTOR's castle. Made by scripts/post/victor/install_b.py (words in words.py)
@ ------------------------------------------------------------------ the lab at state 32: TEMP_8 NATE and BOB, VAR_TEMP_5 1 = the gauntlet has just been finished
VictorsCastle_EventScript_SetUpLab::
	goto_if_ge VAR_POST_GAME_STATE, 40, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 33, VictorsCastle_EventScript_SetUpLabEmpty
	clearflag FLAG_TEMP_8
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_DOWN
	goto_if_set FLAG_WENT_TO_THE_CASTLE, Common_EventScript_NopReturn
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_UP
	setvar VAR_TEMP_5, 1
	return

VictorsCastle_EventScript_SetUpLabEmpty::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	return

VictorsCastle_EventScript_LabFinished::
	lockall
	setvar VAR_TEMP_5, 0
	applymovement LOCALID_PLAYER, Victor_EventScript_M_WalkIn
	waitmovement LOCALID_PLAYER
	delay 40
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox VictorsCastle_Text_LabIn, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox VictorsCastle_Text_LabThere, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox VictorsCastle_Text_LabNate, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_RIVAL
	msgbox VictorsCastle_Text_LabRound, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_M_STRENGTH
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	msgbox VictorsCastle_Text_LabSlide, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox VictorsCastle_Text_LabInvite, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	msgbox VictorsCastle_Text_LabNice, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox VictorsCastle_Text_LabPlan, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox VictorsCastle_Text_LabComing, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_WENT_TO_THE_CASTLE
	goto VictorsCastle_EventScript_AskDoor

VictorsCastle_EventScript_LabNate::
	lockall
	applymovement LOCALID_VICTOR_LAB_NATE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox VictorsCastle_Text_LabNate2, MSGBOX_DEFAULT
	goto VictorsCastle_EventScript_AskDoorBox

VictorsCastle_EventScript_AskDoor::
	msgbox VictorsCastle_Text_LabAsk2, MSGBOX_DEFAULT
VictorsCastle_EventScript_AskDoorBox::
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, VictorsCastle_EventScript_LabNo
	msgbox VictorsCastle_Text_LabYes, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	playse SE_M_TELEPORT
	goto_if_set FLAG_BEAT_THE_GATE, VictorsCastle_EventScript_WarpPastTheGate
	warpwhitefade MAP_VICTORS_CASTLE, 7, 40
	waitstate
	releaseall
	end

VictorsCastle_EventScript_WarpPastTheGate::
	warpwhitefade MAP_VICTORS_CASTLE, 7, 26
	waitstate
	releaseall
	end

VictorsCastle_EventScript_LabNo::
	msgbox VictorsCastle_Text_LabNo, MSGBOX_DEFAULT
	releaseall
	end

VictorsCastle_EventScript_LabBob::
	lock
	faceplayer
	msgbox VictorsCastle_Text_LabBob, MSGBOX_DEFAULT
	release
	end

VictorsCastle_EventScript_LabRich::
	faceplayer
	msgbox VictorsCastle_Text_LabRich, MSGBOX_DEFAULT
	release
	end

VictorsCastle_EventScript_LabJames::
	faceplayer
	msgbox VictorsCastle_Text_LabJames3, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ the castle. TEMP_11 the gate, 12 NATE and BOB, 13 DR. RICHARDS and JAMES, 14 VICTOR, 15 VICTOR on one knee, 16 the mark
@ VAR_TEMP_1 the greeting, 2 the gate, 3 the throne, 4 which scene starts by itself
VictorsCastle_EventScript_SetUp::
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	goto_if_eq VAR_POST_GAME_STATE, 38, Kaiser_EventScript_SetUpCastle
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setvar VAR_TEMP_3, 1
	setvar VAR_TEMP_4, 2
	goto_if_set FLAG_BEAT_THE_GATE, VictorsCastle_EventScript_SetUpHolding
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	setvar VAR_TEMP_4, 1
	return

VictorsCastle_EventScript_SetUpHolding::
	clearflag FLAG_TEMP_12
	setobjectxyperm LOCALID_CASTLE_NATE, 6, 30
	setobjectxyperm LOCALID_CASTLE_BOB, 8, 30
	setobjectmovementtype LOCALID_CASTLE_NATE, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_CASTLE_BOB, MOVEMENT_TYPE_FACE_DOWN
	return

VictorsCastle_EventScript_Facing::
	map_script_2 VAR_TEMP_4, 3, VictorsCastle_EventScript_FaceUp
	map_script_2 VAR_TEMP_4, 4, VictorsCastle_EventScript_FaceUp
	map_script_2 VAR_TEMP_4, 1, VictorsCastle_EventScript_FaceUp
	map_script_2 VAR_TEMP_4, 2, VictorsCastle_EventScript_FaceUp
	.2byte 0

VictorsCastle_EventScript_FaceUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

VictorsCastle_EventScript_OnFrame::
	map_script_2 VAR_TEMP_4, 3, Kaiser_EventScript_CastleArrive
	map_script_2 VAR_TEMP_4, 4, Kaiser_EventScript_CastleBack
	map_script_2 VAR_TEMP_4, 1, VictorsCastle_EventScript_Arrive
	.2byte 0

VictorsCastle_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_4, 0
	delay 50
	msgbox VictorsCastle_Text_Arrive, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox VictorsCastle_Text_ArrJames, MSGBOX_DEFAULT
	msgbox VictorsCastle_Text_ArrBob, MSGBOX_DEFAULT
	msgbox VictorsCastle_Text_ArrNate, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_CASTLE_NATE
	removeobject LOCALID_CASTLE_BOB
	removeobject LOCALID_CASTLE_RICHARDS
	removeobject LOCALID_CASTLE_JAMES
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	fadescreen FADE_FROM_BLACK
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_2, 1
	releaseall
	end

VictorsCastle_EventScript_Leave::
	lockall
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	warpsilent MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 10
	waitstate
	releaseall
	end

VictorsCastle_EventScript_Evening::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_CASTLE_S1, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_CASTLE_S2, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PC_LOGIN
	delay 24
	applymovement LOCALID_CASTLE_S3, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_CASTLE_S4, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PC_LOGIN
	delay 24
	msgbox VictorsCastle_Text_Evening, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

VictorsCastle_EventScript_Heads::
	msgbox VictorsCastle_Text_Heads, MSGBOX_SIGN
	end

VictorsCastle_EventScript_Table::
	msgbox VictorsCastle_Text_Table, MSGBOX_SIGN
	end

VictorsCastle_EventScript_Drawing::
	msgbox VictorsCastle_Text_Drawing, MSGBOX_SIGN
	end

VictorsCastle_EventScript_Gate::
	lockall
	setvar VAR_TEMP_2, 0
	msgbox VictorsCastle_Text_Gate, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox VictorsCastle_Text_GateTwo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_8, 1
	setwildbattle SPECIES_SENTINEL, 98, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_SENTINEL, 98, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_HEAVY_SLAM, move2=MOVE_THUNDER_PUNCH, move3=MOVE_ICE_PUNCH, move4=MOVE_PROTECT
	special HasEnoughMonsForDoubleBattle
	call_if_eq VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, VictorsCastle_EventScript_BothOfThem
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	copyvar VAR_0x8004, VAR_TEMP_8
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartSentinelBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Victor_EventScript_End
	lockall
	setflag FLAG_BEAT_THE_GATE
	delay 20
	msgbox VictorsCastle_Text_GateWon, MSGBOX_DEFAULT
	closemessage
	call Victor_EventScript_Heavy
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_CASTLE_GATE_1
	removeobject LOCALID_CASTLE_GATE_2
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	setobjectxy LOCALID_CASTLE_NATE, 6, 34
	setobjectxy LOCALID_CASTLE_BOB, 8, 34
	setobjectxy LOCALID_CASTLE_RICHARDS, 9, 33
	setobjectxy LOCALID_CASTLE_JAMES, 5, 33
	setobjectxyperm LOCALID_CASTLE_NATE, 6, 34
	setobjectxyperm LOCALID_CASTLE_BOB, 8, 34
	setobjectxyperm LOCALID_CASTLE_RICHARDS, 9, 33
	setobjectxyperm LOCALID_CASTLE_JAMES, 5, 33
	addobject LOCALID_CASTLE_NATE
	addobject LOCALID_CASTLE_BOB
	addobject LOCALID_CASTLE_RICHARDS
	addobject LOCALID_CASTLE_JAMES
	fadescreen FADE_FROM_BLACK
	delay 20
	call Victor_EventScript_Heavy
	call Victor_EventScript_Heavy
	applymovement LOCALID_CASTLE_NATE, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_CASTLE_BOB, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_NATE
	waitmovement LOCALID_CASTLE_BOB
	msgbox VictorsCastle_Text_GateThud, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_CASTLE_NATE, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_CASTLE_NATE
	msgbox VictorsCastle_Text_GateHold, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CASTLE_NATE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_NATE
	delay 10
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_CASTLE_RICHARDS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_CASTLE_RICHARDS
	playse SE_USE_ITEM
	special HealPlayerParty
	msgbox VictorsCastle_Text_GateHeal, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

VictorsCastle_EventScript_BothOfThem::
	setvar VAR_TEMP_8, 2
	setwildbattle SPECIES_SENTINEL, 98, ITEM_LEFTOVERS, SPECIES_SENTINEL, 98, ITEM_SITRUS_BERRY
	createmon 1, 0, SPECIES_SENTINEL, 98, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_HEAVY_SLAM, move2=MOVE_THUNDER_PUNCH, move3=MOVE_ICE_PUNCH, move4=MOVE_PROTECT
	createmon 1, 1, SPECIES_SENTINEL, 98, item=ITEM_SITRUS_BERRY, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_HAMMER_ARM, move2=MOVE_FIRE_PUNCH, move3=MOVE_ROCK_SLIDE, move4=MOVE_PROTECT
	return

VictorsCastle_EventScript_Throne::
	lockall
	setvar VAR_TEMP_3, 0
	goto_if_eq VAR_POST_GAME_STATE, 38, Kaiser_EventScript_Throne
	clearflag FLAG_TEMP_13
	removeobject LOCALID_CASTLE_RICHARDS
	removeobject LOCALID_CASTLE_JAMES
	clearflag FLAG_TEMP_13
	setobjectxyperm LOCALID_CASTLE_RICHARDS, 8, 20
	setobjectxyperm LOCALID_CASTLE_JAMES, 6, 20
	setobjectmovementtype LOCALID_CASTLE_RICHARDS, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_CASTLE_JAMES, MOVEMENT_TYPE_FACE_UP
	addobject LOCALID_CASTLE_RICHARDS
	addobject LOCALID_CASTLE_JAMES
	applymovement LOCALID_CASTLE_RICHARDS, VictorsCastle_EventScript_M_Up3
	applymovement LOCALID_CASTLE_JAMES, VictorsCastle_EventScript_M_Up3
	call VictorsCastle_EventScript_WalkToMiddle
	waitmovement 0
	goto_if_set FLAG_FACED_VICTOR, VictorsCastle_EventScript_Retry
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, VictorsCastle_EventScript_M_CamUp
	waitmovement 0
	delay 50
	msgbox VictorsCastle_Text_Roof, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_CAMERA, VictorsCastle_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 30
	applymovement LOCALID_CASTLE_VICTOR, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_VICTOR
	delay 20
	msgbox VictorsCastle_Text_Feet, MSGBOX_DEFAULT
	msgbox VictorsCastle_Text_Where, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox VictorsCastle_Text_Explain, MSGBOX_DEFAULT
	msgbox VictorsCastle_Text_Nearly, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox VictorsCastle_Text_Names, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox VictorsCastle_Text_Put, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox VictorsCastle_Text_Would, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	call_if_eq VAR_RESULT, YES, VictorsCastle_EventScript_WouldYes
	call_if_eq VAR_RESULT, NO, VictorsCastle_EventScript_WouldNo
	closemessage
	delay 30
	msgbox VictorsCastle_Text_Please, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox VictorsCastle_Text_Proper, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_FACED_VICTOR
	goto VictorsCastle_EventScript_Fight

VictorsCastle_EventScript_WalkToMiddle::
	getplayerxy VAR_0x8006, VAR_0x8007
	call_if_eq VAR_0x8006, 5, VictorsCastle_EventScript_Right2
	call_if_eq VAR_0x8006, 6, VictorsCastle_EventScript_Right1
	call_if_eq VAR_0x8006, 8, VictorsCastle_EventScript_Left1
	call_if_eq VAR_0x8006, 9, VictorsCastle_EventScript_Left2
	applymovement LOCALID_PLAYER, VictorsCastle_EventScript_M_FaceUp
	return

VictorsCastle_EventScript_Right2::
	applymovement LOCALID_PLAYER, VictorsCastle_EventScript_M_Right2
	waitmovement LOCALID_PLAYER
	return

VictorsCastle_EventScript_Right1::
	applymovement LOCALID_PLAYER, VictorsCastle_EventScript_M_Right1
	waitmovement LOCALID_PLAYER
	return

VictorsCastle_EventScript_Left1::
	applymovement LOCALID_PLAYER, VictorsCastle_EventScript_M_Left1
	waitmovement LOCALID_PLAYER
	return

VictorsCastle_EventScript_Left2::
	applymovement LOCALID_PLAYER, VictorsCastle_EventScript_M_Left2
	waitmovement LOCALID_PLAYER
	return

VictorsCastle_EventScript_WouldYes::
	msgbox VictorsCastle_Text_WouldYes, MSGBOX_DEFAULT
	return

VictorsCastle_EventScript_WouldNo::
	msgbox VictorsCastle_Text_WouldNo, MSGBOX_DEFAULT
	return

VictorsCastle_EventScript_Retry::
	delay 20
	applymovement LOCALID_CASTLE_VICTOR, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_VICTOR
	msgbox VictorsCastle_Text_Retry, MSGBOX_DEFAULT
	closemessage
VictorsCastle_EventScript_Fight::
	call Serpent_EventScript_Remember
	trainerbattle_no_intro TRAINER_KING_VICTOR, VictorsCastle_Text_Defeat
	lockall
	fadeoutbgm 0
	delay 40
	playse SE_M_STRENGTH
	removeobject LOCALID_CASTLE_VICTOR
	setflag FLAG_TEMP_14
	clearflag FLAG_TEMP_15
	addobject LOCALID_CASTLE_KNEEL
	delay 30
	msgbox VictorsCastle_Text_Knee, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_CASTLE_JAMES, VictorsCastle_EventScript_M_Hop
	waitmovement LOCALID_CASTLE_JAMES
	applymovement LOCALID_CASTLE_JAMES, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CASTLE_JAMES
	msgbox VictorsCastle_Text_Did, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_CASTLE_RICHARDS, VictorsCastle_EventScript_M_PastYou
	waitmovement LOCALID_CASTLE_RICHARDS
	msgbox VictorsCastle_Text_Walks, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CASTLE_RICHARDS, VictorsCastle_EventScript_M_ToHim
	waitmovement LOCALID_CASTLE_RICHARDS
	delay 30
	msgbox VictorsCastle_Text_Here, MSGBOX_DEFAULT
	closemessage
	delay 40
	fadescreen FADE_TO_BLACK
	playbgm MUS_RS_IN_ORDER, FALSE
	setvar VAR_0x8004, 10
	special ShowStillPicture
	special ShowHerald
	fadescreen FADE_FROM_BLACK
	special HeraldTurns
	msgbox VictorsCastle_Text_Smile, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox VictorsCastle_Text_Eyes, MSGBOX_DEFAULT
	closemessage
	delay 20
	special HeraldGives
	msgbox VictorsCastle_Text_Shout, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	removeobject LOCALID_CASTLE_KNEEL
	setflag FLAG_TEMP_15
	clearflag FLAG_TEMP_14
	setobjectxyperm LOCALID_CASTLE_VICTOR, 7, 11
	setobjectmovementtype LOCALID_CASTLE_VICTOR, MOVEMENT_TYPE_FACE_DOWN
	addobject LOCALID_CASTLE_VICTOR
	turnobject LOCALID_CASTLE_VICTOR, DIR_SOUTH
	turnobject LOCALID_CASTLE_RICHARDS, DIR_SOUTH
	fadescreen FADE_FROM_BLACK
	delay 30
	msgbox VictorsCastle_Text_After, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_M_MOONLIGHT
	msgbox VictorsCastle_Text_Stones, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_ON
	delay 40
	msgbox VictorsCastle_Text_More, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox VictorsCastle_Text_NotYou, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_CASTLE_JAMES, VictorsCastle_EventScript_M_InFront
	waitmovement LOCALID_CASTLE_JAMES
	delay 10
	msgbox VictorsCastle_Text_Alone, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox VictorsCastle_Text_See, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox VictorsCastle_Text_One, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playbgm MUS_RS_FOR_NOTHING, FALSE
	setvar VAR_0x8004, 11
	special ShowStillPicture
	special ShowForNothing
	fadescreen FADE_FROM_BLACK
	delay 50
	special StonesWakeUp
	msgbox VictorsCastle_Text_Sorry, MSGBOX_DEFAULT
	closemessage
	special JamesLooks
	msgbox VictorsCastle_Text_Tell, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 2
	special JamesGoes
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	removeobject LOCALID_CASTLE_JAMES
	clearflag FLAG_TEMP_16
	addobject LOCALID_CASTLE_MARK
	delay 60
	fadescreenspeed FADE_FROM_BLACK, 2
	delay 60
	msgbox VictorsCastle_Text_Mark, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox VictorsCastle_Text_Sleep, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_CLICK
	msgbox VictorsCastle_Text_Click, MSGBOX_DEFAULT
	closemessage
	fadescreenspeed FADE_TO_BLACK, 2
	delay 90
	msgbox VictorsCastle_Text_Plates, MSGBOX_DEFAULT
	closemessage
	delay 60
	setvar VAR_POST_GAME_STATE, 33
	special HealPlayerParty
	goto ThePit_EventScript_GoIn


VictorsCastle_EventScript_M_Up3:
	walk_up
	walk_up
	walk_up
	step_end

VictorsCastle_EventScript_M_CamUp:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

VictorsCastle_EventScript_M_CamDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

VictorsCastle_EventScript_M_FaceUp:
	walk_in_place_faster_up
	step_end

VictorsCastle_EventScript_M_Right2:
	walk_right
	walk_right
	step_end

VictorsCastle_EventScript_M_Right1:
	walk_right
	step_end

VictorsCastle_EventScript_M_Left1:
	walk_left
	step_end

VictorsCastle_EventScript_M_Left2:
	walk_left
	walk_left
	step_end

VictorsCastle_EventScript_M_Hop:
	jump_in_place_up
	jump_in_place_up
	step_end

VictorsCastle_EventScript_M_PastYou:
	walk_slow_up
	walk_slow_up
	step_end

VictorsCastle_EventScript_M_ToHim:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_in_place_faster_left
	delay_16
	step_end

VictorsCastle_EventScript_M_InFront:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_in_place_faster_up
	step_end
@ ------------------------------------------------------------------ until part C is there
VictorsCastle_EventScript_WhatNext::
	fadescreen FADE_TO_BLACK
	warpsilent MAP_LITTLEROOT_TOWN, 7, 17
	waitstate
	releaseall
	end

VictorsCastle_EventScript_MomLater::
	goto_if_eq VAR_POST_GAME_STATE, 33, ThePit_EventScript_Sleepy
	lock
	faceplayer
	msgbox VictorsCastle_Text_ContMom, MSGBOX_DEFAULT
	return


VictorsCastle_Text_LabIn:
	.string "DR. RICHARDS turns round.\p"
	.string "He's holding the gauntlet in both\n"
	.string "hands. There isn't one crack in it.$"

VictorsCastle_Text_LabThere:
	.string "DR. RICHARDS: There. Six holes, and six\n"
	.string "stones to go in them. It closes now.$"

VictorsCastle_Text_LabNate:
	.string "NATE: That's for REGIMON. Right?\n"
	.string "Somebody say that it's for REGIMON.\p"
	.string "DR. RICHARDS: Who else would it be for?$"

VictorsCastle_Text_LabRound:
	.string "JAMES: He turned ROUND, {PLAYER}! See?\n"
	.string "He's fine. He was only tired.$"

VictorsCastle_Text_LabSlide:
	.string "Something slides under the door. It's a\n"
	.string "card, on very thick paper.$"

VictorsCastle_Text_LabInvite:
	.string "“VICTOR requests the pleasure of your\n"
	.string "company this evening.\p"
	.string "“Bring the stones. Bring a coat. The\n"
	.string "stairs are cold.”$"

VictorsCastle_Text_LabNice:
	.string "BOB: That's nice of him.\p"
	.string "NATE: It's a TRAP, BOB.\p"
	.string "BOB: It can be both.$"

VictorsCastle_Text_LabPlan:
	.string "NATE: So we go in, we get BRUSE and\n"
	.string "SCARLET out, and nobody gives him\l"
	.string "ANYTHING. I'll do a door.$"

VictorsCastle_Text_LabComing:
	.string "JAMES: I'm coming too. I'm not waiting\n"
	.string "at the window again.\p"
	.string "DR. RICHARDS: I'll carry the gauntlet.\n"
	.string "You'll want your hands free.\p"
	.string "DR. RICHARDS: He always said that I'd\n"
	.string "like his house.$"

VictorsCastle_Text_LabAsk2:
	.string "NATE: Is everybody ready?$"

VictorsCastle_Text_LabNo:
	.string "NATE: Take your time. Buy things. Stand\n"
	.string "on one leg. Whatever you do before\l"
	.string "these.$"

VictorsCastle_Text_LabYes:
	.string "NATE: Hold hands, everybody. It's not\n"
	.string "for the door. I'm just scared.$"

VictorsCastle_Text_LabNate2:
	.string "NATE: The door's still warm. Again?$"

VictorsCastle_Text_LabBob:
	.string "BOB: I counted the ones on the roads.\n"
	.string "Four hundred and six. They've all got\l"
	.string "the same shoes.$"

VictorsCastle_Text_LabRich:
	.string "DR. RICHARDS: After you. I've got the\n"
	.string "gauntlet. I won't let go of it.$"

VictorsCastle_Text_LabJames3:
	.string "JAMES: He made me a sandwich, {PLAYER}.\n"
	.string "He never remembers sandwiches.\p"
	.string "JAMES: …It was cut into four. Exactly\n"
	.string "four.$"

VictorsCastle_Text_Arrive:
	.string "VICTOR's castle.\p"
	.string "It's pouring with rain, and every\n"
	.string "window's clean.$"

VictorsCastle_Text_ArrJames:
	.string "JAMES: It's… NICE. Why is it NICE?$"

VictorsCastle_Text_ArrBob:
	.string "BOB: There's a light on in every house\n"
	.string "down there. Nobody's shouting. I\l"
	.string "listened.$"

VictorsCastle_Text_ArrNate:
	.string "NATE: You go first, {PLAYER}. We're right\n"
	.string "behind you.\p"
	.string "NATE: We're QUITE FAR behind you.$"

VictorsCastle_Text_Evening:
	.string "VICTRON: GOOD EVENING.\p"
	.string "VICTRON: GOOD EVENING.\p"
	.string "VICTRON: GOOD EVENING.\p"
	.string "VICTRON: …HAS SOMEBODY SAID GOOD\n"
	.string "EVENING?$"

VictorsCastle_Text_Gate:
	.string "VICTRON: WELCOME. YOU ARE EXPECTED.\n"
	.string "PLEASE WIPE YOUR FEET.\p"
	.string "{NARRATOR}You wipe your feet.\p"
	.string "VICTRON: THANK YOU. NOBODY EVER DOES.$"

VictorsCastle_Text_GateTwo:
	.string "VICTRON: WE ARE THE DOOR.\p"
	.string "VICTRON: THE DOOR OPENS WHEN WE HAVE\n"
	.string "FALLEN DOWN. IT IS A SECURITY FEATURE.$"

VictorsCastle_Text_GateWon:
	.string "VICTRON: PLEASE… COME… IN.$"

VictorsCastle_Text_GateThud:
	.string "{HUGE}THUD. THUD. THUD.\p"
	.string "NATE: There's about FORTY of them on\n"
	.string "the stairs!$"

VictorsCastle_Text_GateHold:
	.string "NATE: Go on! BOB and me have got the\n"
	.string "gate!\p"
	.string "BOB: I'll ask them to sit down.\p"
	.string "NATE: He's going to ask them to SIT\n"
	.string "DOWN.$"

VictorsCastle_Text_GateHeal:
	.string "DR. RICHARDS: Hold still. …There. As\n"
	.string "good as new.\p"
	.string "DR. RICHARDS: After you, {PLAYER}.$"

VictorsCastle_Text_Table:
	.string "A table, laid for three.\p"
	.string "One of the plates gets used. The other\n"
	.string "two only ever get washed.$"

VictorsCastle_Text_Drawing:
	.string "A child's drawing, in a gold frame. A man,\n"
	.string "a woman and a little boy, in the sun.\p"
	.string "“ME AND MUM AND DAD.”\p"
	.string "The dad's got a normal face.$"

VictorsCastle_Text_Heads:
	.string "Its head doesn't move. Its eyes do.$"

VictorsCastle_Text_Roof:
	.string "VICTOR: Do you see the third house from\n"
	.string "the bridge? That roof leaked for nine\l"
	.string "years. I did it on Monday.$"

VictorsCastle_Text_Feet:
	.string "VICTOR: {PLAYER}. Thank you for wiping\n"
	.string "your feet.$"

VictorsCastle_Text_Where:
	.string "JAMES: Where's BRUSE? Where's SCARLET?\p"
	.string "VICTOR: Downstairs. They're warm, and\n"
	.string "they've been fed. He's broken a table.\l"
	.string "I've bought another table.$"

VictorsCastle_Text_Explain:
	.string "VICTOR: I'd like to explain. Nobody ever\n"
	.string "lets me, so I've learned to be quick.$"

VictorsCastle_Text_Nearly:
	.string "VICTOR: I've looked at this world\n"
	.string "harder than anybody's ever looked at\l"
	.string "anything. And it's NEARLY right.\p"
	.string "VICTOR: That's what's so awful about it.\n"
	.string "It's only out by a little.$"

VictorsCastle_Text_Names:
	.string "VICTOR: You've carried a few of yours\n"
	.string "home who didn't open their eyes again.\l"
	.string "You could tell me every one of their\l"
	.string "names.\p"
	.string "VICTOR: I've got two.$"

VictorsCastle_Text_Put:
	.string "VICTOR: I'm not going to hurt anybody.\n"
	.string "I'm going to put it all back, with the\l"
	.string "mistakes taken out.$"

VictorsCastle_Text_Would:
	.string "VICTOR: If you could have yours back…\n"
	.string "Wouldn't you?$"

VictorsCastle_Text_WouldYes:
	.string "VICTOR: …Thank you. Everybody else lies\n"
	.string "about that.\p"
	.string "VICTOR: Then you know why I can't stop.$"

VictorsCastle_Text_WouldNo:
	.string "VICTOR: …Then you're better than I am.\n"
	.string "I've always thought that somebody\l"
	.string "must be.\p"
	.string "VICTOR: I still can't stop.$"

VictorsCastle_Text_Please:
	.string "VICTOR: The stones, please.\p"
	.string "JAMES: {PLAYER}. Don't.\p"
	.string "{NARRATOR}DR. RICHARDS doesn't say anything.$"

VictorsCastle_Text_Proper:
	.string "VICTOR: No. You wouldn't.\p"
	.string "VICTOR: Then we'll do it properly, and I\n"
	.string "won't hold anything back. That would be\l"
	.string "rude.$"

VictorsCastle_Text_Retry:
	.string "VICTOR: You came back. You even wiped\n"
	.string "your feet.\p"
	.string "VICTOR: Shall we?$"

VictorsCastle_Text_Defeat:
	.string "VICTOR: So that's how it feels.\n"
	.string "RICHARDS never told me.$"

VictorsCastle_Text_Knee:
	.string "VICTOR goes down on one knee. The\n"
	.string "mask's cracked, right where it was\l"
	.string "cracked before.$"

VictorsCastle_Text_Did:
	.string "JAMES: You DID it! You beat him! Dad, did\n"
	.string "you SEE that?\p"
	.string "JAMES: …Dad?$"

VictorsCastle_Text_Walks:
	.string "DR. RICHARDS walks past you.\p"
	.string "He bumps your arm. He doesn't say sorry.\n"
	.string "He ALWAYS says sorry.$"

VictorsCastle_Text_Here:
	.string "DR. RICHARDS: Here you are, VICTOR. It\n"
	.string "closes now.$"

VictorsCastle_Text_Smile:
	.string "DR. RICHARDS is smiling. It isn't his\n"
	.string "smile.$"

VictorsCastle_Text_Eyes:
	.string "JAMES: What's wrong with his EYES?\p"
	.string "DR. RICHARDS: It's quite good, actually.\n"
	.string "He's put everything in order.$"

VictorsCastle_Text_Shout:
	.string "VICTOR: He came to see me, the night\n"
	.string "after your party. He'd come to shout at\l"
	.string "me.\p"
	.string "VICTOR: I gave him something to finish.\n"
	.string "He's been so happy.$"

VictorsCastle_Text_After:
	.string "VICTOR: You beat me. Everybody does, in\n"
	.string "the end. I stopped planning to win a\l"
	.string "long time ago.\p"
	.string "VICTOR: I only plan for after.$"

VictorsCastle_Text_Stones:
	.string "One by one, the six stones come out of\n"
	.string "the pocket of DR. RICHARDS's coat.\l"
	.string "They go in without a sound.$"

VictorsCastle_Text_More:
	.string "VICTOR: It wants one more thing. It\n"
	.string "always does.\p"
	.string "VICTOR: Somebody who'd do it for\n"
	.string "NOTHING.$"

VictorsCastle_Text_NotYou:
	.string "He looks at you for a long time.\p"
	.string "VICTOR: No. You'd want something. You'd\n"
	.string "want them back.$"

VictorsCastle_Text_Alone:
	.string "JAMES: Leave {PLAYER} ALONE!$"

VictorsCastle_Text_See:
	.string "VICTOR: There's nothing in this for you.\n"
	.string "You do see that?\p"
	.string "JAMES: So?$"

VictorsCastle_Text_One:
	.string "VICTOR: …So.\p"
	.string "VICTOR: Yes. That's the one.$"

VictorsCastle_Text_Sorry:
	.string "VICTOR: I'm sorry. You'll be the first\n"
	.string "thing that I put right.$"

VictorsCastle_Text_Tell:
	.string "JAMES: {PLAYER}? Tell my dad that I…$"

VictorsCastle_Text_Mark:
	.string "There's nobody there.\p"
	.string "There's only a mark on the carpet. It's\n"
	.string "still warm.$"

VictorsCastle_Text_Sleep:
	.string "VICTOR: Go to sleep now, {PLAYER}. When\n"
	.string "you wake up, it'll all be fixed.$"

VictorsCastle_Text_Click:
	.string "Click.$"

VictorsCastle_Text_Plates:
	.string "The rain stops.\p"
	.string "Somewhere in the castle, somebody\n"
	.string "takes two plates down off a shelf.$"

VictorsCastle_Text_Cont:
	.string "(To be continued. KAISER VICTOR's world\n"
	.string "is still being built.)$"

VictorsCastle_Text_ContMom:
	.string "MOM: Good morning, love! Isn't it a\n"
	.string "beautiful day? KAISER VICTOR made it\l"
	.string "himself.\p"
	.string "MOM: …JAMES? Who's JAMES?$"
