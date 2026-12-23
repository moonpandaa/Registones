@ Registones: STRIKE's copy of the school, in steel. Made by scripts/post/part3/install.py (words in words.py). The states are in src/post_game.c
StrikesSchool_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, StrikesSchool_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, StrikesSchool_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, StrikesSchool_OnFrame
	.byte 0

StrikesSchool_OnLoad:
	goto_if_ge VAR_POST_GAME_STATE, 12, StrikesSchool_EventScript_AllOpen
	call_if_set FLAG_STEEL_SCHOOL_GATE_OPEN, StrikesSchool_EventScript_B_Gate
	call_if_set FLAG_STEEL_SCHOOL_QUIET, StrikesSchool_EventScript_B_Quiet
	call_if_set FLAG_STEEL_SCHOOL_BOBBY, StrikesSchool_EventScript_B_Freezer
	call_if_set FLAG_STEEL_SCHOOL_STEAM_GONE, StrikesSchool_EventScript_B_Steam
	call_if_set FLAG_STEEL_SCHOOL_VAULT_OPEN, StrikesSchool_EventScript_B_Vault
	end

StrikesSchool_EventScript_AllOpen::
	call StrikesSchool_EventScript_B_Gate
	call StrikesSchool_EventScript_B_Quiet
	call StrikesSchool_EventScript_B_Freezer
	call StrikesSchool_EventScript_B_Vault
	setvar VAR_0x8004, SCHOOL_BLOCKS_WAY_OUT
	special SetSchoolBlocks
	end

StrikesSchool_EventScript_B_Gate::
	setvar VAR_0x8004, SCHOOL_BLOCKS_GATE_OPEN
	special SetSchoolBlocks
	return

StrikesSchool_EventScript_B_Quiet::
	setvar VAR_0x8004, SCHOOL_BLOCKS_LOUDSPEAKER_BROKEN
	special SetSchoolBlocks
	return

StrikesSchool_EventScript_B_Freezer::
	setvar VAR_0x8004, SCHOOL_BLOCKS_FREEZER_OPEN
	special SetSchoolBlocks
	return

StrikesSchool_EventScript_B_Steam::
	setvar VAR_0x8004, SCHOOL_BLOCKS_STEAM_GONE
	special SetSchoolBlocks
	return

StrikesSchool_EventScript_B_Vault::
	setvar VAR_0x8004, SCHOOL_BLOCKS_VAULT_OPEN
	special SetSchoolBlocks
	return

@ TEMP_11 KITTY, 12 WADE at the painted door, 13 GARY, PHIL and GUS, 14 JEAN, 15 BOBBY, 16 DOUG and LEN, 17 the dormitory
@ VAR_TEMP_1: 1 = WADE is with you. VAR_TEMP_2: 1 = the loudspeaker will turn you round. VAR_TEMP_3: 1 = DOUG and LEN are waiting
StrikesSchool_OnTransition:
	setflag FLAG_TEMP_12
	goto_if_ge VAR_POST_GAME_STATE, 12, StrikesSchool_EventScript_NobodyLeft
	call_if_unset FLAG_STEEL_SCHOOL_WELCOME, StrikesSchool_EventScript_WadeAtTheDoor
	call_if_unset FLAG_STEEL_SCHOOL_TURNED_AROUND, StrikesSchool_EventScript_ItIsListening
	call_if_unset FLAG_STEEL_SCHOOL_BOBBY, StrikesSchool_EventScript_NoBobby
	call_if_set FLAG_STEEL_SCHOOL_STEAM_GONE, StrikesSchool_EventScript_BobbyAtTheVault
	call_if_set FLAG_STEEL_SCHOOL_GATE_OPEN, StrikesSchool_EventScript_JeanInTheDormitory
	setvar VAR_TEMP_3, 1
	call_if_defeated TRAINER_SCHOOL_GUARD_DOUG, StrikesSchool_EventScript_DougAndLenLeft
	end

StrikesSchool_EventScript_NobodyLeft::
	setvar VAR_TEMP_1, 1
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	savebgm MUS_ABANDONED_SHIP
	end

StrikesSchool_EventScript_WadeAtTheDoor::
	clearflag FLAG_TEMP_12
	return

StrikesSchool_EventScript_ItIsListening::
	setvar VAR_TEMP_2, 1
	return

StrikesSchool_EventScript_NoBobby::
	setflag FLAG_TEMP_15
	return

StrikesSchool_EventScript_BobbyAtTheVault::
	setobjectxyperm LOCALID_STEEL_BOBBY, 21, 7
	setobjectmovementtype LOCALID_STEEL_BOBBY, MOVEMENT_TYPE_FACE_LEFT
	return

StrikesSchool_EventScript_JeanInTheDormitory::
	setobjectxyperm LOCALID_STEEL_JEAN, 6, 7
	setobjectmovementtype LOCALID_STEEL_JEAN, MOVEMENT_TYPE_FACE_DOWN
	return

StrikesSchool_EventScript_DougAndLenLeft::
	setflag FLAG_TEMP_16
	setvar VAR_TEMP_3, 0
	return

StrikesSchool_OnFrame:
	map_script_2 VAR_TEMP_1, 0, StrikesSchool_EventScript_Arrive
	.2byte 0

StrikesSchool_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_1, 1
	checkfollowernpc
	goto_if_eq VAR_RESULT, TRUE, StrikesSchool_EventScript_Arrived
	goto_if_set FLAG_STEEL_SCHOOL_WELCOME, StrikesSchool_EventScript_WadeIsBack
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_STEEL_KITTY, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_STEEL_KITTY
	msgbox StrikesSchool_Text_KittyHere, MSGBOX_DEFAULT
	closemessage
	playse SE_WALL_HIT
	delay 14
	playse SE_WALL_HIT
	delay 20
	msgbox StrikesSchool_Text_WadeOpen, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_STEEL_KITTY, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_STEEL_KITTY
	delay 20
	playse SE_PIN
	applymovement LOCALID_STEEL_WADE, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_STEEL_WADE
	applymovement LOCALID_STEEL_WADE, Common_Movement_ExclamationMark
	waitmovement LOCALID_STEEL_WADE
	msgbox StrikesSchool_Text_PaintedOn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_STEEL_WADE, StrikesSchool_EventScript_M_WadeComes
	waitmovement LOCALID_STEEL_WADE
	msgbox StrikesSchool_Text_AnHour, MSGBOX_DEFAULT
	msgbox StrikesSchool_Text_Music, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox StrikesSchool_Text_KittyDoor, MSGBOX_DEFAULT
	msgbox StrikesSchool_Text_LetsGo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_STEEL_WADE, Common_Movement_WalkUp
	waitmovement LOCALID_STEEL_WADE
	removeobject LOCALID_STEEL_WADE
	setflag FLAG_STEEL_SCHOOL_WELCOME
	setvar VAR_POST_GAME_STATE, 11
	createfollowernpc OBJ_EVENT_GFX_WADE, FNPC_WHITE_OUT, 0, PARTNER_WADE
StrikesSchool_EventScript_Arrived::
	releaseall
	end

StrikesSchool_EventScript_WadeIsBack::
	createfollowernpc OBJ_EVENT_GFX_WADE, FNPC_WHITE_OUT, 0, PARTNER_WADE
	msgbox StrikesSchool_Text_WadeIsBack, MSGBOX_DEFAULT
	releaseall
	end

@ ---- KITTY is the way out
StrikesSchool_EventScript_Kitty::
	lock
	faceplayer
	msgbox StrikesSchool_Text_KittyOut, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StrikesSchool_EventScript_KittyStay
	closemessage
	playse SE_M_TELEPORT
	fadescreen FADE_TO_BLACK
	delay 30
	special LeaveCompanionBehind
	warpsilent MAP_AQUA_HIDEOUT_1F, 12, 3
	waitstate
	end

StrikesSchool_EventScript_KittyStay::
	msgbox StrikesSchool_Text_KittyStay, MSGBOX_DEFAULT
	release
	end

@ ---- talking to WADE while he follows you
StrikesSchool_EventScript_WadeFollows::
	lock
	facefollowernpc
	call StrikesSchool_EventScript_WadeSays
	msgbox StrikesSchool_Text_WadeTaco, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StrikesSchool_EventScript_NoTaco
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox StrikesSchool_Text_TacoWorked, MSGBOX_DEFAULT
	release
	end

StrikesSchool_EventScript_NoTaco::
	msgbox StrikesSchool_Text_NoTaco, MSGBOX_DEFAULT
	release
	end

StrikesSchool_EventScript_WadeSays::
	goto_if_set FLAG_STEEL_SCHOOL_VAULT_OPEN, StrikesSchool_EventScript_WadeSaysVault
	goto_if_set FLAG_STEEL_SCHOOL_STEAM_GONE, StrikesSchool_EventScript_WadeSaysWord
	goto_if_set FLAG_STEEL_SCHOOL_QUIET, StrikesSchool_EventScript_WadeSaysSteam
	goto_if_set FLAG_STEEL_SCHOOL_TURNED_AROUND, StrikesSchool_EventScript_WadeSaysGate
	msgbox StrikesSchool_Text_WadeStart, MSGBOX_DEFAULT
	return

StrikesSchool_EventScript_WadeSaysGate::
	msgbox StrikesSchool_Text_WadeGate, MSGBOX_DEFAULT
	return

StrikesSchool_EventScript_WadeSaysSteam::
	msgbox StrikesSchool_Text_WadeSteam, MSGBOX_DEFAULT
	return

StrikesSchool_EventScript_WadeSaysWord::
	msgbox StrikesSchool_Text_WadeWord, MSGBOX_DEFAULT
	return

StrikesSchool_EventScript_WadeSaysVault::
	msgbox StrikesSchool_Text_WadeVault, MSGBOX_DEFAULT
	return

@ ---- the loudspeaker
StrikesSchool_EventScript_TurnAround::
	lockall
	setvar VAR_TEMP_2, 0
	setflag FLAG_STEEL_SCHOOL_TURNED_AROUND
	playse SE_PC_ON
	delay 20
	msgbox StrikesSchool_Text_TurnAround, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_PLAYER, StrikesSchool_EventScript_M_TwoDown
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, StrikesSchool_EventScript_M_TwoDown
	waitmovement LOCALID_PLAYER
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	delay 40
	msgbox StrikesSchool_Text_YouDidnt, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkInPlaceFasterUp
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	msgbox StrikesSchool_Text_HisVoice, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

StrikesSchool_EventScript_GoToBed::
	lockall
	setvar VAR_TEMP_3, 0
	goto_if_set FLAG_STEEL_SCHOOL_QUIET, StrikesSchool_EventScript_DougAgain
	playse SE_PC_ON
	delay 20
	msgbox StrikesSchool_Text_GoToBed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	delay 20
	msgbox StrikesSchool_Text_WadeNo, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, StrikesSchool_EventScript_M_Hop
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	playse SE_BREAKABLE_DOOR
	setvar VAR_0x8004, SCHOOL_BLOCKS_LOUDSPEAKER_BROKEN
	special SetSchoolBlocks
	special DrawWholeMapView
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setflag FLAG_STEEL_SCHOOL_QUIET
	delay 30
	msgbox StrikesSchool_Text_IFailed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	playse SE_PIN
	applymovement LOCALID_STEEL_DOUG, Common_Movement_ExclamationMark
	applymovement LOCALID_STEEL_LEN, Common_Movement_ExclamationMark
	waitmovement LOCALID_STEEL_DOUG
	waitmovement LOCALID_STEEL_LEN
	msgbox StrikesSchool_Text_DougLen, MSGBOX_DEFAULT
	goto StrikesSchool_EventScript_DougFight

StrikesSchool_EventScript_DougAgain::
	msgbox StrikesSchool_Text_DougAgain, MSGBOX_DEFAULT
StrikesSchool_EventScript_DougFight::
	multi_2_vs_2 TRAINER_SCHOOL_GUARD_DOUG, StrikesSchool_Text_DougDefeat, TRAINER_SCHOOL_GUARD_LEN, StrikesSchool_Text_LenDefeat, PARTNER_WADE
	switch VAR_RESULT
	case B_OUTCOME_WON, StrikesSchool_EventScript_DougLost
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

StrikesSchool_EventScript_DougLost::
	lockall
	settrainerflag TRAINER_SCHOOL_GUARD_DOUG
	settrainerflag TRAINER_SCHOOL_GUARD_LEN
	msgbox StrikesSchool_Text_DougAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_16
	removeobject LOCALID_STEEL_DOUG
	removeobject LOCALID_STEEL_LEN
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

StrikesSchool_EventScript_Doug::
StrikesSchool_EventScript_Len::
	end

@ ---- the lesson
StrikesSchool_EventScript_Gary::
	trainerbattle_single TRAINER_SUBSTITUTE_GARY, StrikesSchool_Text_GaryIntro, StrikesSchool_Text_GaryDefeat
	msgbox StrikesSchool_Text_GaryAfter, MSGBOX_AUTOCLOSE
	end

StrikesSchool_EventScript_Jean::
	lock
	goto_if_set FLAG_STEEL_SCHOOL_GATE_OPEN, StrikesSchool_EventScript_JeanLater
	goto_if_set FLAG_STEEL_SCHOOL_CODE, StrikesSchool_EventScript_JeanAgain
	msgbox StrikesSchool_Text_Jean, MSGBOX_DEFAULT
	msgbox StrikesSchool_Text_JeanCode, MSGBOX_DEFAULT
	setflag FLAG_STEEL_SCHOOL_CODE
	release
	end

StrikesSchool_EventScript_JeanAgain::
	msgbox StrikesSchool_Text_JeanCode, MSGBOX_DEFAULT
	release
	end

StrikesSchool_EventScript_JeanLater::
	faceplayer
	msgbox StrikesSchool_Text_JeanLater, MSGBOX_DEFAULT
	release
	end

@ ---- the gate. JEAN heard 1174, and GARY thinks it backwards
StrikesSchool_EventScript_Keypad::
	lockall
	message StrikesSchool_Text_Keypad
	waitmessage
	dynmultichoice 1, 1, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, StrikesSchool_Text_O1174, StrikesSchool_Text_O4711, StrikesSchool_Text_O7411, StrikesSchool_Text_O1234
	closemessage
	goto_if_eq VAR_RESULT, 1, StrikesSchool_EventScript_GateOpens
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, StrikesSchool_EventScript_Nothing
	playse SE_FAILURE
	delay 30
	msgbox StrikesSchool_Text_SitDown, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, StrikesSchool_EventScript_M_Sink
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, StrikesSchool_EventScript_M_Sink
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	waitmovement 0
	msgbox StrikesSchool_Text_WhyFloor, MSGBOX_DEFAULT
StrikesSchool_EventScript_Nothing::
	releaseall
	end

StrikesSchool_EventScript_GateOpens::
	playse SE_SUCCESS
	delay 40
	playse SE_BREAKABLE_DOOR
	setvar VAR_0x8004, SCHOOL_BLOCKS_GATE_OPEN
	special SetSchoolBlocks
	special DrawWholeMapView
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setflag FLAG_STEEL_SCHOOL_GATE_OPEN
	msgbox StrikesSchool_Text_GateOpens, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_STEEL_JEAN
	clearflag FLAG_TEMP_14
	setobjectxyperm LOCALID_STEEL_JEAN, 6, 7
	setobjectmovementtype LOCALID_STEEL_JEAN, MOVEMENT_TYPE_FACE_DOWN
	releaseall
	end

@ ---- lunch
StrikesSchool_EventScript_Phil::
	trainerbattle_single TRAINER_SCHOOL_GUARD_DINNER, StrikesSchool_Text_PhilIntro, StrikesSchool_Text_PhilDefeat
	msgbox StrikesSchool_Text_PhilAfter, MSGBOX_AUTOCLOSE
	end

StrikesSchool_EventScript_Freezer::
	lockall
	goto_if_set FLAG_STEEL_SCHOOL_BOBBY, StrikesSchool_EventScript_FreezerEmpty
	goto_if_not_defeated TRAINER_SCHOOL_GUARD_DINNER, StrikesSchool_EventScript_FreezerLocked
	msgbox StrikesSchool_Text_FreezerOpens, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	delay 30
	playse SE_ICE_BREAK
	setvar VAR_0x8004, SCHOOL_BLOCKS_FREEZER_OPEN
	special SetSchoolBlocks
	special DrawWholeMapView
	delay 20
	applymovement LOCALID_PLAYER, StrikesSchool_EventScript_M_StepBack
	waitmovement LOCALID_PLAYER
	setobjectxyperm LOCALID_STEEL_BOBBY, 25, 14
	setobjectmovementtype LOCALID_STEEL_BOBBY, MOVEMENT_TYPE_FACE_DOWN
	clearflag FLAG_TEMP_15
	addobject LOCALID_STEEL_BOBBY
	applymovement LOCALID_STEEL_BOBBY, Common_Movement_WalkDown
	waitmovement LOCALID_STEEL_BOBBY
	msgbox StrikesSchool_Text_Bobby1, MSGBOX_DEFAULT
	msgbox StrikesSchool_Text_Bobby2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox StrikesSchool_Text_Bobby3, MSGBOX_DEFAULT
	msgbox StrikesSchool_Text_Bobby4, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_STEEL_SCHOOL_BOBBY
	playse SE_M_ICY_WIND
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_STEEL_BOBBY
	clearflag FLAG_TEMP_15
	setobjectxyperm LOCALID_STEEL_BOBBY, 14, 17
	setobjectmovementtype LOCALID_STEEL_BOBBY, MOVEMENT_TYPE_FACE_UP
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

StrikesSchool_EventScript_FreezerLocked::
	msgbox StrikesSchool_Text_FreezerLocked, MSGBOX_DEFAULT
	releaseall
	end

StrikesSchool_EventScript_FreezerEmpty::
	msgbox StrikesSchool_Text_FreezerEmpty, MSGBOX_DEFAULT
	releaseall
	end

StrikesSchool_EventScript_Bobby::
	lock
	faceplayer
	goto_if_set FLAG_STEEL_SCHOOL_STEAM_GONE, StrikesSchool_EventScript_BobbyVault
	msgbox StrikesSchool_Text_BobbyHall, MSGBOX_DEFAULT
	release
	end

StrikesSchool_EventScript_BobbyVault::
	msgbox StrikesSchool_Text_BobbyVault, MSGBOX_DEFAULT
	release
	end

StrikesSchool_EventScript_Steam::
	goto_if_set FLAG_STEEL_SCHOOL_STEAM_GONE, WadesDoor_EventScript_End
	lockall
	goto_if_set FLAG_STEEL_SCHOOL_BOBBY, StrikesSchool_EventScript_BobbyComes
	msgbox StrikesSchool_Text_Steam, MSGBOX_DEFAULT
	releaseall
	end

StrikesSchool_EventScript_BobbyComes::
	msgbox StrikesSchool_Text_SteamHot, MSGBOX_DEFAULT
	msgbox StrikesSchool_Text_BobbyComes, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ICY_WIND
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_STEEL_BOBBY
	clearflag FLAG_TEMP_15
	setobjectxyperm LOCALID_STEEL_BOBBY, 21, 7
	setobjectmovementtype LOCALID_STEEL_BOBBY, MOVEMENT_TYPE_FACE_LEFT
	addobject LOCALID_STEEL_BOBBY
	setvar VAR_0x8004, SCHOOL_BLOCKS_STEAM_GONE
	special SetSchoolBlocks
	special DrawWholeMapView
	setflag FLAG_STEEL_SCHOOL_STEAM_GONE
	playse SE_ICE_BREAK
	delay 30
	fadescreen FADE_FROM_WHITE
	msgbox StrikesSchool_Text_SteamGone, MSGBOX_DEFAULT
	releaseall
	end

@ ---- the magic word
StrikesSchool_EventScript_Vault::
	goto_if_set FLAG_STEEL_SCHOOL_VAULT_OPEN, WadesDoor_EventScript_End
	lockall
	message StrikesSchool_Text_Vault
	waitmessage
	dynmultichoice 1, 1, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, StrikesSchool_Text_OOpen, StrikesSchool_Text_ONow, StrikesSchool_Text_OPlease
	closemessage
	goto_if_eq VAR_RESULT, 2, StrikesSchool_EventScript_MagicWord
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, StrikesSchool_EventScript_Nothing
	playse SE_FAILURE
	delay 20
	msgbox StrikesSchool_Text_WrongWord, MSGBOX_DEFAULT
	releaseall
	end

StrikesSchool_EventScript_MagicWord::
	delay 60
	msgbox StrikesSchool_Text_MagicWord, MSGBOX_DEFAULT
	closemessage
	playse SE_VEND
	delay 30
	playse SE_BREAKABLE_DOOR
	setvar VAR_0x8004, SCHOOL_BLOCKS_VAULT_OPEN
	special SetSchoolBlocks
	special DrawWholeMapView
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setflag FLAG_STEEL_SCHOOL_VAULT_OPEN
	msgbox StrikesSchool_Text_VaultOpens, MSGBOX_DEFAULT
	releaseall
	end

StrikesSchool_EventScript_Loudspeaker::
	lockall
	goto_if_set FLAG_STEEL_SCHOOL_QUIET, StrikesSchool_EventScript_LoudspeakerBroken
	msgbox StrikesSchool_Text_Loudspeaker, MSGBOX_DEFAULT
	releaseall
	end

StrikesSchool_EventScript_LoudspeakerBroken::
	msgbox StrikesSchool_Text_LoudspeakerBroken, MSGBOX_DEFAULT
	releaseall
	end

StrikesSchool_EventScript_PaintedDoor::
	goto_if_ge VAR_POST_GAME_STATE, 12, WadesDoor_EventScript_End
	msgbox StrikesSchool_Text_PaintedDoor, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Gus::
	trainerbattle_single TRAINER_SCHOOL_GUARD_STUDY, StrikesSchool_Text_GusIntro, StrikesSchool_Text_GusDefeat
	msgbox StrikesSchool_Text_GusAfter, MSGBOX_AUTOCLOSE
	end

@ ---- the dormitory
StrikesSchool_EventScript_Slim::
	msgbox StrikesSchool_Text_Slim, MSGBOX_NPC
	end

StrikesSchool_EventScript_Penny::
	lock
	faceplayer
	msgbox StrikesSchool_Text_Penny, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox StrikesSchool_Text_PennyAfter, MSGBOX_DEFAULT
	release
	end

StrikesSchool_EventScript_Item1::
	finditem ITEM_ASSAULT_VEST
	end

StrikesSchool_EventScript_Item2::
	finditem ITEM_MAX_REVIVE
	end

StrikesSchool_EventScript_Item3::
	finditem ITEM_FULL_RESTORE
	end

StrikesSchool_EventScript_Item4::
	finditem ITEM_METAL_COAT
	end

StrikesSchool_EventScript_Blackboard::
	msgbox StrikesSchool_Text_Blackboard, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Poster::
	msgbox StrikesSchool_Text_Poster, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Poster2::
	msgbox StrikesSchool_Text_Poster2, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Phone::
	msgbox StrikesSchool_Text_Phone, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Clock::
	msgbox StrikesSchool_Text_Clock, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Awards::
	msgbox StrikesSchool_Text_Awards, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Stairs::
	msgbox StrikesSchool_Text_Stairs, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Sun::
	msgbox StrikesSchool_Text_Sun, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Seat::
	msgbox StrikesSchool_Text_Seat, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Table::
	msgbox StrikesSchool_Text_Table, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Bed::
	msgbox StrikesSchool_Text_Bed, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Report::
	msgbox StrikesSchool_Text_Report, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Letter::
	msgbox StrikesSchool_Text_Letter, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Helmets::
	msgbox StrikesSchool_Text_Helmets, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Chess::
	msgbox StrikesSchool_Text_Chess, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Fire::
	msgbox StrikesSchool_Text_Fire, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Books::
	msgbox StrikesSchool_Text_Books, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Desk::
	msgbox StrikesSchool_Text_Desk, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Toaster::
	msgbox StrikesSchool_Text_Toaster, MSGBOX_SIGN
	end

StrikesSchool_EventScript_Milk::
	msgbox StrikesSchool_Text_Milk, MSGBOX_SIGN
	end


StrikesSchool_EventScript_M_WadeComes:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

StrikesSchool_EventScript_M_Hop:
	jump_in_place_up
	step_end

StrikesSchool_EventScript_M_TwoDown:
	walk_down
	walk_down
	step_end

StrikesSchool_EventScript_M_Sink:
	walk_in_place_faster_down
	delay_16
	walk_in_place_faster_up
	step_end

StrikesSchool_EventScript_M_StepBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

StrikesSchool_Text_KittyHere:
	.string "KITTY: This is it. It's our school.\p"
	.string "… … …\p"
	.string "KITTY: It's not, though.$"

StrikesSchool_Text_WadeOpen:
	.string "VOICE: Open! OPEN! Who LOCKS a SCHOOL?$"

StrikesSchool_Text_PaintedOn:
	.string "WADE: It's PAINTED ON! {PLAYER}, look at\n"
	.string "this! Who PAINTS a DOOR?$"

StrikesSchool_Text_AnHour:
	.string "WADE: I came in with the milk an hour\n"
	.string "ago. I've been trying to leave ever\l"
	.string "since.\p"
	.string "WADE: They copied everything. The\n"
	.string "clock. The plants. There's a SUN on that\l"
	.string "wall, and it's a STICKER.$"

StrikesSchool_Text_Music:
	.string "WADE: They even copied the MUSIC.\n"
	.string "Listen.\p"
	.string "WADE: It's the same song. It just isn't\n"
	.string "having any fun.$"

StrikesSchool_Text_KittyDoor:
	.string "KITTY: I'll stay by the wall. I'm the\n"
	.string "door.\p"
	.string "KITTY: Can you bring everybody?\n"
	.string "There's eleven. And MR. CHARLES.$"

StrikesSchool_Text_LetsGo:
	.string "WADE: Okay! I'll walk behind you and\n"
	.string "make remarks. It's what I'm for.$"

StrikesSchool_Text_WadeIsBack:
	.string "WADE: There you are! I waited right\n"
	.string "here. I've named all of the tiles.$"

StrikesSchool_Text_KittyOut:
	.string "KITTY: Do you want to go back outside?\n"
	.string "I'm a good door.$"

StrikesSchool_Text_KittyStay:
	.string "KITTY: Okay. I'm counting. I'm on forty.$"

StrikesSchool_Text_WadeTaco:
	.string "WADE: You look terrible, by the way. Bite\n"
	.string "of my taco? It fixes POKéMON. I don't\l"
	.string "ask questions.$"

StrikesSchool_Text_TacoWorked:
	.string "WADE: See? Medicine. Don't look at\n"
	.string "what's in it.$"

StrikesSchool_Text_NoTaco:
	.string "WADE: More for me!$"

StrikesSchool_Text_WadeStart:
	.string "WADE: So there's a gate, and it has a\n"
	.string "keypad. That means somebody in here\l"
	.string "knows a number.$"

StrikesSchool_Text_WadeGate:
	.string "WADE: That voice goes in at your ears\n"
	.string "and comes out at your feet. I hate it.\p"
	.string "WADE: We need the number for the gate.\n"
	.string "Ask the kid in the classroom. She\l"
	.string "always knows.$"

StrikesSchool_Text_WadeSteam:
	.string "WADE: I could walk through that steam!\n"
	.string "I'd grow back!\p"
	.string "WADE: …You wouldn't. We need something\n"
	.string "COLD. Where do people keep cold things?$"

StrikesSchool_Text_WadeWord:
	.string "WADE: A door that wants a WORD. I've\n"
	.string "tried all of mine. Two of them made it\l"
	.string "blush.\p"
	.string "WADE: What would STRIKE say? No. What\n"
	.string "would STRIKE NEVER say?$"

StrikesSchool_Text_WadeVault:
	.string "WADE: That's the last room. You can tell.\n"
	.string "The music's changed and there's nobody\l"
	.string "selling anything.\p"
	.string "WADE: Did you save? I did.$"

StrikesSchool_Text_TurnAround:
	.string "LOUDSPEAKER: STUDENTS. TURN AROUND.$"

StrikesSchool_Text_YouDidnt:
	.string "You're facing the other way.\p"
	.string "You didn't decide to.$"

StrikesSchool_Text_HisVoice:
	.string "WADE: Did I do that? I didn't do that.\p"
	.string "WADE: It's STRIKE. Everybody just DOES\n"
	.string "what he says. I thought it was the hat.\p"
	.string "WADE: KITTY had her fingers in her ears.\n"
	.string "Smart kid.$"

StrikesSchool_Text_GoToBed:
	.string "LOUDSPEAKER: STUDENTS. IT IS LATE. GO\n"
	.string "TO B-$"

StrikesSchool_Text_WadeNo:
	.string "WADE: Nope. Nope, nope, nope. I had a\n"
	.string "whole YEAR of that voice.$"

StrikesSchool_Text_IFailed:
	.string "WADE: I'm not a STUDENT. I failed\n"
	.string "EVERYTHING.$"

StrikesSchool_Text_DougLen:
	.string "DOUG: That was a GOOD loudspeaker.\p"
	.string "LEN: He'll think that it was us, DOUG. He\n"
	.string "always thinks that it was us.\p"
	.string "DOUG: Then we'd better have something\n"
	.string "to show him.$"

StrikesSchool_Text_DougAgain:
	.string "DOUG: They came back.\p"
	.string "LEN: They always come back, DOUG. It's\n"
	.string "like the damp.$"

StrikesSchool_Text_DougDefeat:
	.string "DOUG: I'm telling him it was the damp…$"

StrikesSchool_Text_LenDefeat:
	.string "LEN: I liked that loudspeaker, too…$"

StrikesSchool_Text_DougAfter:
	.string "LEN: DOUG? Do we even want to be here?\p"
	.string "… … …\p"
	.string "DOUG: You know, nobody's ever ASKED me.\p"
	.string "DOUG: It's very quiet without the\n"
	.string "loudspeaker. I can hear what I think. I\l"
	.string "think that I want to go home.$"

StrikesSchool_Text_GaryIntro:
	.string "GARY: Sit DOWN! I'm the SUBSTITUTE!\n"
	.string "I've got a WHISTLE!$"

StrikesSchool_Text_GaryDefeat:
	.string "GARY: Was that the bell? Please say\n"
	.string "that was the bell.$"

StrikesSchool_Text_GaryAfter:
	.string "GARY: I unplugged ONE machine. ONE. And\n"
	.string "now I teach maths.\p"
	.string "GARY: They know the answers before\n"
	.string "I've asked. One of them knew what I\l"
	.string "wanted for my BIRTHDAY.$"

StrikesSchool_Text_Jean:
	.string "JEAN: Don't look at me. Look at the\n"
	.string "board.\p"
	.string "JEAN: Hi, {PLAYER}. You're thinking very\n"
	.string "loudly. It's nice.\p"
	.string "JEAN: The guards' helmets make them all\n"
	.string "quiet inside. But GARY forgot his. He's\l"
	.string "thinking about the number for the\l"
	.string "gate, so that he won't forget that, too.$"

StrikesSchool_Text_JeanCode:
	.string "JEAN: It's 1174.\p"
	.string "… … …\p"
	.string "JEAN: He's thinking it backwards. He\n"
	.string "thinks that's very clever.$"

StrikesSchool_Text_JeanLater:
	.string "JEAN: I walked out. He was counting to\n"
	.string "ten with his eyes shut, to calm down.\p"
	.string "JEAN: MR. CHARLES is behind the round\n"
	.string "door. He's trying to think about chess,\l"
	.string "so that I won't hear how much it hurts.$"

StrikesSchool_Text_Keypad:
	.string "A keypad. Four of its buttons are worn.$"

StrikesSchool_Text_O1174:
	.string "1174$"

StrikesSchool_Text_O4711:
	.string "4711$"

StrikesSchool_Text_O7411:
	.string "7411$"

StrikesSchool_Text_O1234:
	.string "1234$"

StrikesSchool_Text_SitDown:
	.string "LOUDSPEAKER: WRONG. SIT DOWN.$"

StrikesSchool_Text_WhyFloor:
	.string "WADE: …Why am I on the floor?\p"
	.string "WADE: Why are YOU on the floor?$"

StrikesSchool_Text_GateOpens:
	.string "The gate goes up.\p"
	.string "Somebody small runs past you in her\n"
	.string "socks and says thank you without\l"
	.string "opening her mouth.$"

StrikesSchool_Text_PhilIntro:
	.string "PHIL: I'm on my break. …The FREEZER?\n"
	.string "You don't want him. He's HAPPY in there.\l"
	.string "It's creepy.$"

StrikesSchool_Text_PhilDefeat:
	.string "PHIL: My sandwich…$"

StrikesSchool_Text_PhilAfter:
	.string "PHIL: Go on, it's open. He's had nine\n"
	.string "tubs of ice cream. That was for the\l"
	.string "whole TERM.$"

StrikesSchool_Text_FreezerLocked:
	.string "A freezer with a lock on the outside.\p"
	.string "Somebody in there is singing.$"

StrikesSchool_Text_FreezerOpens:
	.string "The guard's key fits. Somebody in there\n"
	.string "stops singing.$"

StrikesSchool_Text_FreezerEmpty:
	.string "An empty freezer. There's a snowman in\n"
	.string "it. It's got a helmet on.$"

StrikesSchool_Text_Bobby1:
	.string "BOBBY: Aw. Is it over? Already?$"

StrikesSchool_Text_Bobby2:
	.string "BOBBY: They said that it was a\n"
	.string "PUNISHMENT! They put me in a room\l"
	.string "that's cold ALL the time! With ICE\l"
	.string "CREAM!\p"
	.string "BOBBY: It's the best day of my LIFE!$"

StrikesSchool_Text_Bobby3:
	.string "BOBBY: …I sang so that the others\n"
	.string "could hear me.\p"
	.string "BOBBY: Nobody sang back.$"

StrikesSchool_Text_Bobby4:
	.string "BOBBY: Is KITTY okay? Did she get to a\n"
	.string "hundred? I've got to tell her about the\l"
	.string "ICE CREAM!$"

StrikesSchool_Text_BobbyHall:
	.string "BOBBY: KITTY's a door today! I'm going\n"
	.string "to be the FLOOR!\p"
	.string "BOBBY: If you find anything hot in here,\n"
	.string "shout. I HATE hot.$"

StrikesSchool_Text_BobbyVault:
	.string "BOBBY: I did that! ME! And I didn't even\n"
	.string "break the clock!\p"
	.string "BOBBY: The round door talks. It asked\n"
	.string "me for a word. I said FLAKES.$"

StrikesSchool_Text_Steam:
	.string "Boiling hot steam. You can't get\n"
	.string "through.\p"
	.string "Something very cold would help. Or\n"
	.string "somebody.$"

StrikesSchool_Text_SteamHot:
	.string "Boiling hot steam. You can't get\n"
	.string "through.$"

StrikesSchool_Text_BobbyComes:
	.string "BOBBY: HOT! I heard HOT! Mind your FEET!$"

StrikesSchool_Text_SteamGone:
	.string "It's snowing indoors.\p"
	.string "BOBBY: That's better.$"

StrikesSchool_Text_Vault:
	.string "VAULT: SAY THE WORD.$"

StrikesSchool_Text_OOpen:
	.string "OPEN.$"

StrikesSchool_Text_ONow:
	.string "NOW.$"

StrikesSchool_Text_OPlease:
	.string "PLEASE.$"

StrikesSchool_Text_WrongWord:
	.string "VAULT: NO. EVERYBODY SAYS THAT.$"

StrikesSchool_Text_MagicWord:
	.string "VAULT: … … …\p"
	.string "VAULT: OH.\p"
	.string "VAULT: THANK YOU. NOBODY EVER DOES.$"

StrikesSchool_Text_VaultOpens:
	.string "The vault swings open. It's trying to do\n"
	.string "it quietly.\p"
	.string "WADE: He picked the one word that none\n"
	.string "of his men would ever try. Huh. That's\l"
	.string "almost smart.$"

StrikesSchool_Text_Loudspeaker:
	.string "A loudspeaker. It's switched on. It's\n"
	.string "breathing in.$"

StrikesSchool_Text_LoudspeakerBroken:
	.string "What's left of a loudspeaker. There's a\n"
	.string "sword-shaped hole in it. Two of them.$"

StrikesSchool_Text_PaintedDoor:
	.string "The door is painted on the wall.\n"
	.string "Somebody has scratched at the handle.\p"
	.string "The scratches are at a child's height.$"

StrikesSchool_Text_GusIntro:
	.string "GUS: Nobody reads the COLONEL's\n"
	.string "papers. I don't even read them, and I'm\l"
	.string "standing NEXT to them.$"

StrikesSchool_Text_GusDefeat:
	.string "GUS: I've only read ONE of them!$"

StrikesSchool_Text_GusAfter:
	.string "GUS: It was the school report. I felt\n"
	.string "bad for him. For about a minute.$"

StrikesSchool_Text_Slim:
	.string "They took my blanket. I'm not supposed\n"
	.string "to open my eyes in here.\p"
	.string "I've been thinking about doing it\n"
	.string "anyway.$"

StrikesSchool_Text_Penny:
	.string "PENNY: You've got a scratch. Hold still.\n"
	.string "I'm the nurse. Nobody said that I was,\l"
	.string "but nobody said that I wasn't.$"

StrikesSchool_Text_PennyAfter:
	.string "PENNY: All better. The chairs are\n"
	.string "screwed to the floor here. I couldn't\l"
	.string "move mine next to anybody.$"

StrikesSchool_Text_Blackboard:
	.string "“I WILL DO AS I AM TOLD.” It's on the\n"
	.string "board a hundred times.\p"
	.string "The last line, very small, says “no”.$"

StrikesSchool_Text_Poster:
	.string "A poster of an ear. “LISTEN.”$"

StrikesSchool_Text_Poster2:
	.string "“A QUIET MEAL IS A FAST MEAL.”\n"
	.string "Somebody has drawn a smile on the fork.$"

StrikesSchool_Text_Phone:
	.string "A steel telephone. It has no numbers on\n"
	.string "it. It only receives.$"

StrikesSchool_Text_Clock:
	.string "The hands are welded to ten past eight.$"

StrikesSchool_Text_Awards:
	.string "Eleven steel cups. “MOST IMPROVED\n"
	.string "WEAPON.” They already have the\l"
	.string "children's names on them.$"

StrikesSchool_Text_Stairs:
	.string "Stairs that go up to a wall. The carpet\n"
	.string "is worn. Somebody has tried it more\l"
	.string "than once.$"

StrikesSchool_Text_Sun:
	.string "A picture of a sun, where the window\n"
	.string "ought to be.$"

StrikesSchool_Text_Seat:
	.string "A steel desk. There are straps on the\n"
	.string "chair.$"

StrikesSchool_Text_Table:
	.string "Lunch for eleven. It's grey. The menu\n"
	.string "says “MONDAY: PASTE. TUESDAY: PASTE.”$"

StrikesSchool_Text_Bed:
	.string "A steel bed. There's a number on it\n"
	.string "where a name should be.\p"
	.string "Under the pillow, somebody has\n"
	.string "scratched “BOBBY WOS HERE”.$"

StrikesSchool_Text_Report:
	.string "An old school report. “STRIKE, age\n"
	.string "nine.”\p"
	.string "“A remarkable boy. The others always do\n"
	.string "whatever he tells them. So do I, and I\l"
	.string "can't think why.”\p"
	.string "“He has never once said PLEASE. I don't\n"
	.string "believe that he has ever needed to.”$"

StrikesSchool_Text_Letter:
	.string "“COLONEL. Your men are kind enough, but\n"
	.string "kindness is slow. I want a MAP. Every\l"
	.string "GIFTED person in TITAN, and where they\l"
	.string "sleep.”\p"
	.string "“Use the man in the wheelchair.”\p"
	.string "“Yours in service, THE SUPREME\n"
	.string "LEADER.”$"

StrikesSchool_Text_Helmets:
	.string "“HELMETS. Lined, so that nobody can\n"
	.string "read the men's minds. To be worn at ALL\l"
	.string "times.”\p"
	.string "“The LEADER will not need one.”$"

StrikesSchool_Text_Chess:
	.string "A chess set. All of the pieces are glued\n"
	.string "down. The white king has already lost.$"

StrikesSchool_Text_Fire:
	.string "A picture of a fire. It's cold.$"

StrikesSchool_Text_Books:
	.string "Eighty copies of the same book.\n"
	.string "“OBEYING, AND OTHER GAMES.”$"

StrikesSchool_Text_Desk:
	.string "A whistle, a red pen, and a half-written\n"
	.string "letter. “Dear COLONEL, about my\l"
	.string "transfer. Signed, GARY.”$"

StrikesSchool_Text_Toaster:
	.string "A toaster. It's on a chain.$"

StrikesSchool_Text_Milk:
	.string "Milk. Eleven cartons, and one red mask's\n"
	.string "worth of crumbs.$"
