@ Registones: the big experiment in DR. RICHARDS's LAB, where the starters come from (Noah, Dec 24).
@ The room is painted by scripts/experiment, the light and the meteor are in src/experiment.c
@ VAR_BIRCH_LAB_STATE 0 = the machine still works, 1 = it blew up and somebody has to help him, 3 = you have your POKéMON
@ VAR_TEMP_9: 1 = the scene before the blast plays, 2 = the one after it. VAR_TEMP_A: the light in the room

Experiment_OnResume:
	goto_if_eq VAR_TEMP_A, 0, Experiment_OnResume_End
	copyvar VAR_0x8004, VAR_TEMP_A
	special SetLabLight
Experiment_OnResume_End:
	end

Experiment_EventScript_SetUp::
	goto_if_eq VAR_BIRCH_LAB_STATE, 0, Experiment_EventScript_SetUpBefore
	goto_if_eq VAR_BIRCH_LAB_STATE, 1, Experiment_EventScript_SetUpAfter
	clearflag FLAG_TEMP_4
	goto_if_set FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_eq VAR_STARTER_MON, 0, Experiment_EventScript_ShowPiplup
	goto_if_eq VAR_STARTER_MON, 1, Experiment_EventScript_ShowChespin
	clearflag FLAG_TEMP_A
	return

Experiment_EventScript_ShowPiplup::
	clearflag FLAG_TEMP_B
	return

Experiment_EventScript_ShowChespin::
	clearflag FLAG_TEMP_5
	return

Experiment_EventScript_SetUpBefore::
	setmaplayoutindex LAYOUT_LAB_EXPERIMENT
	clearflag FLAG_TEMP_3
	clearflag FLAG_TEMP_4
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 19, 8
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 23, 8
	setobjectmovementtype LOCALID_BIRCHS_LAB_AIDE, MOVEMENT_TYPE_FACE_UP
	goto_if_eq VAR_LITTLEROOT_TOWN_STATE, 0, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 22, 9
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_UP
	setvar VAR_TEMP_9, 1
	return

Experiment_EventScript_SetUpAfter::
	clearflag FLAG_TEMP_4
	clearflag FLAG_TEMP_5
	clearflag FLAG_TEMP_A
	clearflag FLAG_TEMP_B
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 16, 10
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 26, 9
	setobjectmovementtype LOCALID_BIRCHS_LAB_AIDE, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 23, 9
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_LAB_ZIGZAGOON, 14, 5
	setvar VAR_TEMP_9, 2
	setvar VAR_TEMP_A, 4
	return

@ You came here before you said hello to JAMES
Experiment_EventScript_NotYet::
	lockall
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Experiment_Text_NotYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Experiment_Movement_OneLeft
	waitmovement 0
	releaseall
	end

Experiment_EventScript_DontGo::
	lockall
	msgbox Experiment_Text_DontGo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Experiment_Movement_OneRight
	waitmovement 0
	releaseall
	end

@ ------------------------------------------------------------------ before the blast
Experiment_EventScript_Begin::
	lockall
	setvar VAR_TEMP_9, 0
	delay 20
	msgbox Experiment_Text_InHere, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_7, VAR_TEMP_8
	call_if_eq VAR_TEMP_7, 7, Experiment_EventScript_OneLeft
	applymovement LOCALID_PLAYER, Experiment_Movement_ToTheMachine
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Experiment_Movement_CameraUp
	waitmovement 0
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Experiment_Text_DontTouchOrange, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Experiment_Text_TheRock, MSGBOX_DEFAULT
	msgbox Experiment_Text_VeryLargeAmount, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Experiment_Text_NiceAndSlow, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MAGNEZONE, CRY_MODE_NORMAL
	applymovement LOCALID_LAB_MAGNEZONE, Experiment_Movement_MagnezoneCharges
	waitmoncry
	waitmovement 0
	fadeoutbgm 1
	playse SE_M_CHARGE
	setvar VAR_0x8004, 1
	special SetLabLight
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 50
	playse SE_M_THUNDERBOLT
	delay 40
	msgbox Experiment_Text_Fifty, MSGBOX_DEFAULT
	closemessage
	playse SE_M_THUNDERBOLT2
	call Experiment_EventScript_SmallShake
	delay 20
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Experiment_Text_NumbersAreWrong, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 2
	special SetLabLight
	playbgm MUS_HELP, FALSE
	call Experiment_EventScript_SmallShake
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Experiment_Text_FineLastTime, MSGBOX_DEFAULT
	closemessage
	playse SE_M_THUNDERBOLT
	applymovement LOCALID_LAB_MAGNEZONE, Experiment_Movement_MagnezoneCharges
	call Experiment_EventScript_BigShake
	waitmovement 0
	msgbox Experiment_Text_TurnItOff, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_M_HYPER_BEAM
	call Experiment_EventScript_BigShake
	fadeoutbgm 0
	playse SE_THUNDER
	setvar VAR_0x8004, 3
	special SetLabLight
	delay 24
	playse SE_PC_OFF
	delay 100
	msgbox Experiment_Text_SupposedToBeDark, MSGBOX_DEFAULT
	closemessage
	delay 40
	special SplitMeteor
	msgbox Experiment_Text_NotARock, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EXPLOSION
	setvar VAR_BIRCH_LAB_STATE, 1
	warpwhitefade MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 21, 9
	waitstate
	releaseall
	end

Experiment_EventScript_OneLeft::
	applymovement LOCALID_PLAYER, Experiment_Movement_OneLeft
	waitmovement 0
	return

Experiment_EventScript_SmallShake::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

Experiment_EventScript_BigShake::
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

@ ------------------------------------------------------------------ after it
Experiment_EventScript_AfterTheBlast::
	lockall
	setvar VAR_TEMP_9, 0
	setvar VAR_0x8004, 4
	special SetLabLight
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Experiment_Movement_CameraUpFast
	waitmovement 0
	special ShowStartersForm
	playmoncry SPECIES_CHESPIN, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_CHARCADET, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_PIPLUP, CRY_MODE_NORMAL
	waitmoncry
	msgbox Experiment_Text_AllYourArms, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_BANG
	applymovement LOCALID_CAMERA, Experiment_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
	clearflag FLAG_TEMP_C
	addobject LOCALID_LAB_ZIGZAGOON
	playbgm MUS_HELP, FALSE
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_LAB_ZIGZAGOON, Experiment_Movement_ZigzagoonComes
	waitmovement 0
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox Experiment_Text_OnlyTheZigzagoon, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_LAB_ZIGZAGOON, Experiment_Movement_ZigzagoonJumps
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Experiment_Movement_RichardsTrembles
	waitmovement 0
	msgbox Experiment_Text_Help, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Experiment_Text_PickOne, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ ------------------------------------------------------------------ the three
Experiment_EventScript_Chespin::
	lock
	faceplayer
	goto_if_ge VAR_BIRCH_LAB_STATE, 3, Experiment_EventScript_ChespinStays
	playmoncry SPECIES_CHESPIN, CRY_MODE_NORMAL
	showmonpic SPECIES_CHESPIN, 10, 3
	msgbox Experiment_Text_TakeChespin, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, Experiment_EventScript_StillLooking
	closemessage
	lockall
	playse SE_M_ICY_WIND
	applymovement LOCALID_LAB_CHESPIN, Experiment_Movement_JumpsOut
	waitmovement 0
	playse SE_BALL_OPEN
	removeobject LOCALID_LAB_CHESPIN
	setflag FLAG_TEMP_5
	applymovement LOCALID_PLAYER, Experiment_Movement_RunToHimL
	waitmovement 0
	setvar VAR_RESULT, 0
	goto Experiment_EventScript_Fight
	end

Experiment_EventScript_ChespinStays::
	playmoncry SPECIES_CHESPIN, CRY_MODE_NORMAL
	msgbox Experiment_Text_ChespinStays, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Experiment_EventScript_Charcadet::
	lock
	faceplayer
	goto_if_ge VAR_BIRCH_LAB_STATE, 3, Experiment_EventScript_CharcadetStays
	playmoncry SPECIES_CHARCADET, CRY_MODE_NORMAL
	showmonpic SPECIES_CHARCADET, 10, 3
	msgbox Experiment_Text_TakeCharcadet, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, Experiment_EventScript_StillLooking
	closemessage
	lockall
	playse SE_M_ICY_WIND
	applymovement LOCALID_LAB_CHARCADET, Experiment_Movement_JumpsOut
	waitmovement 0
	playse SE_BALL_OPEN
	removeobject LOCALID_LAB_CHARCADET
	setflag FLAG_TEMP_A
	applymovement LOCALID_PLAYER, Experiment_Movement_RunToHimM
	waitmovement 0
	setvar VAR_RESULT, 1
	goto Experiment_EventScript_Fight
	end

Experiment_EventScript_CharcadetStays::
	playmoncry SPECIES_CHARCADET, CRY_MODE_NORMAL
	msgbox Experiment_Text_CharcadetStays, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Experiment_EventScript_Piplup::
	lock
	faceplayer
	goto_if_ge VAR_BIRCH_LAB_STATE, 3, Experiment_EventScript_PiplupStays
	playmoncry SPECIES_PIPLUP, CRY_MODE_NORMAL
	showmonpic SPECIES_PIPLUP, 10, 3
	msgbox Experiment_Text_TakePiplup, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, Experiment_EventScript_StillLooking
	closemessage
	lockall
	playse SE_M_ICY_WIND
	applymovement LOCALID_LAB_PIPLUP, Experiment_Movement_JumpsOut
	waitmovement 0
	playse SE_BALL_OPEN
	removeobject LOCALID_LAB_PIPLUP
	setflag FLAG_TEMP_B
	applymovement LOCALID_PLAYER, Experiment_Movement_RunToHimR
	waitmovement 0
	setvar VAR_RESULT, 2
	goto Experiment_EventScript_Fight
	end

Experiment_EventScript_PiplupStays::
	playmoncry SPECIES_PIPLUP, CRY_MODE_NORMAL
	msgbox Experiment_Text_PiplupStays, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Experiment_EventScript_StillLooking::
	msgbox Experiment_Text_StillLooking, MSGBOX_DEFAULT
	release
	end

Experiment_EventScript_Fight::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	playse SE_PIN
	applymovement LOCALID_LAB_ZIGZAGOON, Experiment_Movement_ZigzagoonTurns
	waitmovement 0
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	special StartStarterBattle
	@ The battle is over, and so is whatever was in its head
	fadeoutbgm 0
	special HealPlayerParty
	delay 30
	applymovement LOCALID_LAB_ZIGZAGOON, Route101_Movement_ZigzagoonWakesUp
	waitmovement 0
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox Experiment_Text_ZigzagoonBlinks, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement LOCALID_LAB_ZIGZAGOON, Experiment_Movement_ZigzagoonGoesHome
	waitmovement 0
	removeobject LOCALID_LAB_ZIGZAGOON
	setflag FLAG_TEMP_C
	delay 20
	playse SE_CLICK
	delay 20
	playse SE_PC_ON
	setvar VAR_0x8004, 0
	special SetLabLight
	delay 50
	savebgm MUS_DUMMY
	fadedefaultbgm
	msgbox Experiment_Text_LightsOn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_AIDE, Experiment_Movement_BruseComes
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Experiment_Movement_OneRight
	waitmovement 0
	msgbox Experiment_Text_ItStopped, MSGBOX_DEFAULT
	bufferleadmonspeciesname STR_VAR_1
	msgbox Experiment_Text_ItWentQuiet, MSGBOX_DEFAULT
	message Experiment_Text_Received
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhyNotGiveNicknameToMon, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Experiment_EventScript_Nickname
	closemessage
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Experiment_Text_OtherTwo, MSGBOX_DEFAULT
	closemessage
	switch VAR_STARTER_MON
	case 0, Experiment_EventScript_JamesCharcadet
	case 1, Experiment_EventScript_JamesPiplup
	case 2, Experiment_EventScript_JamesChespin
	end

Experiment_EventScript_Nickname::
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
	return

Experiment_EventScript_JamesChespin::
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Experiment_Movement_JamesToL
	waitmovement 0
	bufferspeciesname STR_VAR_1, SPECIES_CHESPIN
	playmoncry SPECIES_CHESPIN, CRY_MODE_NORMAL
	msgbox Experiment_Text_BitMe, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_BALL_OPEN
	removeobject LOCALID_LAB_CHESPIN
	setflag FLAG_TEMP_5
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Experiment_Movement_JamesFromL
	waitmovement 0
	goto Experiment_EventScript_TheEnd
	end

Experiment_EventScript_JamesCharcadet::
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Experiment_Movement_JamesToM
	waitmovement 0
	bufferspeciesname STR_VAR_1, SPECIES_CHARCADET
	playmoncry SPECIES_CHARCADET, CRY_MODE_NORMAL
	msgbox Experiment_Text_BitMe, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_BALL_OPEN
	removeobject LOCALID_LAB_CHARCADET
	setflag FLAG_TEMP_A
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Experiment_Movement_JamesFromM
	waitmovement 0
	goto Experiment_EventScript_TheEnd
	end

Experiment_EventScript_JamesPiplup::
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Experiment_Movement_JamesToR
	waitmovement 0
	bufferspeciesname STR_VAR_1, SPECIES_PIPLUP
	playmoncry SPECIES_PIPLUP, CRY_MODE_NORMAL
	msgbox Experiment_Text_BitMe, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	playse SE_BALL_OPEN
	removeobject LOCALID_LAB_PIPLUP
	setflag FLAG_TEMP_B
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Experiment_Movement_JamesFromR
	waitmovement 0
	goto Experiment_EventScript_TheEnd
	end

Experiment_EventScript_TheEnd::
	msgbox Experiment_Text_OnMyShoe, MSGBOX_DEFAULT
	msgbox Experiment_Text_SomethingAnswered, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Experiment_Movement_JamesLeaves
	applymovement LOCALID_PLAYER, Experiment_Movement_WatchJames
	waitmovement 0
	removeobject LOCALID_BIRCHS_LAB_RIVAL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call Experiment_EventScript_TheRescueIsOver
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival
	end

@ Everything the old rescue on ROUTE 101 used to leave behind
Experiment_EventScript_TheRescueIsOver::
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setvar VAR_ROUTE101_STATE, 3
	setvar VAR_BIRCH_LAB_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Route101_EventScript_HideMayInBedroom
	call_if_eq VAR_RESULT, FEMALE, Route101_EventScript_HideBrendanInBedroom
	return

@ ------------------------------------------------------------------ things to look at
Experiment_EventScript_Magnezone::
	lock
	playmoncry SPECIES_MAGNEZONE, CRY_MODE_NORMAL
	call_if_eq VAR_BIRCH_LAB_STATE, 1, Experiment_EventScript_MagnezoneSleeps
	call_if_ne VAR_BIRCH_LAB_STATE, 1, Experiment_EventScript_MagnezoneHums
	waitmoncry
	release
	end

Experiment_EventScript_MagnezoneSleeps::
	msgbox Experiment_Text_MagnezoneSleeps, MSGBOX_DEFAULT
	return

Experiment_EventScript_MagnezoneHums::
	msgbox Experiment_Text_MagnezoneHums, MSGBOX_DEFAULT
	return

Experiment_EventScript_Zigzagoon::
	lock
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox Experiment_Text_ZigzagoonGrowls, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Experiment_EventScript_RichardsNeedsHelp::
	msgbox Experiment_Text_RichardsNeedsHelp, MSGBOX_DEFAULT
	release
	end

Experiment_EventScript_BruseIsBusy::
	msgbox Experiment_Text_BruseIsBusy, MSGBOX_DEFAULT
	release
	end

Experiment_EventScript_JamesPoints::
	msgbox Experiment_Text_JamesPoints, MSGBOX_DEFAULT
	release
	end

Experiment_EventScript_BigMachine::
	goto_if_set FLAG_REBIRTH_SEEN, Rebirth_EventScript_Machine
	lockall
	call_if_eq VAR_BIRCH_LAB_STATE, 0, Experiment_EventScript_MachineWorks
	call_if_ne VAR_BIRCH_LAB_STATE, 0, Experiment_EventScript_MachineIsBroken
	releaseall
	end

Experiment_EventScript_MachineWorks::
	msgbox Experiment_Text_MachineWorks, MSGBOX_DEFAULT
	return

Experiment_EventScript_MachineIsBroken::
	msgbox Experiment_Text_MachineIsBroken, MSGBOX_DEFAULT
	return

Experiment_EventScript_Tube::
	goto_if_set FLAG_REBIRTH_SEEN, Rebirth_EventScript_Machine
	msgbox Experiment_Text_Tube, MSGBOX_SIGN
	end

Experiment_EventScript_Lever::
	goto_if_set FLAG_REBIRTH_SEEN, Rebirth_EventScript_Machine
	msgbox Experiment_Text_Lever, MSGBOX_SIGN
	end

Experiment_EventScript_Battery::
	msgbox Experiment_Text_Battery, MSGBOX_SIGN
	end

Experiment_Movement_OneLeft:
	walk_left
	step_end

Experiment_Movement_OneRight:
	walk_right
	step_end

Experiment_Movement_ToTheMachine:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_in_place_faster_up
	step_end

Experiment_Movement_CameraUp:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Experiment_Movement_CameraUpFast:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Experiment_Movement_CameraDown:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Experiment_Movement_MagnezoneCharges:
	jump_in_place_down
	delay_8
	face_left
	delay_4
	face_right
	delay_4
	face_left
	delay_4
	face_right
	delay_4
	face_down
	step_end

Experiment_Movement_ZigzagoonComes:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_up
	walk_fast_right
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_left
	step_end

Experiment_Movement_ZigzagoonJumps:
	jump_in_place_left
	jump_in_place_left
	delay_8
	jump_in_place_left
	step_end

Experiment_Movement_RichardsTrembles:
	walk_in_place_faster_right
	walk_in_place_faster_right
	walk_in_place_faster_right
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_right
	walk_in_place_faster_right
	walk_in_place_faster_right
	step_end

Experiment_Movement_JumpsOut:
	jump_in_place_down
	delay_8
	jump_in_place_down
	step_end

Experiment_Movement_RunToHimL:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_fast_right
	walk_in_place_faster_left
	step_end

Experiment_Movement_RunToHimM:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Experiment_Movement_RunToHimR:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Experiment_Movement_ZigzagoonTurns:
	face_right
	emote_exclamation_mark
	delay_16
	jump_in_place_right
	step_end

Experiment_Movement_ZigzagoonGoesHome:
	jump_in_place_down
	delay_16
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Experiment_Movement_BruseComes:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_in_place_faster_down
	step_end

Experiment_Movement_JamesToL:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_in_place_faster_up
	step_end

Experiment_Movement_JamesToM:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_in_place_faster_up
	step_end

Experiment_Movement_JamesToR:
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_in_place_faster_up
	step_end

Experiment_Movement_JamesFromL:
	walk_down
	walk_right
	walk_right
	walk_down
	walk_in_place_faster_down
	step_end

Experiment_Movement_JamesFromM:
	walk_down
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_down
	step_end

Experiment_Movement_JamesFromR:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_down
	step_end

Experiment_Movement_JamesLeaves:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Experiment_Movement_WatchJames:
	delay_16
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_left
	step_end

Experiment_Text_NotYet:
	.string "DR. BRUSE: Whoa! Hold it right there!\n"
	.string "It isn't even switched on yet.\p"
	.string "DR. BRUSE: Oh! You're {PLAYER}! JAMES\n"
	.string "has been talking about you all week.\p"
	.string "DR. BRUSE: Go and say hi to him first.\n"
	.string "He's right next door, and he'd never\l"
	.string "forgive us if he missed this.$"

Experiment_Text_DontGo:
	.string "DR. RICHARDS: Wh-Where are you going?!\n"
	.string "Don't leave me like this!$"

Experiment_Text_InHere:
	.string "DR. RICHARDS: Is that {PLAYER}? In\n"
	.string "here, quick! You're just in time!$"

Experiment_Text_DontTouchOrange:
	.string "DR. RICHARDS: Good, good. Stand right\n"
	.string "there. And don't touch anything that's\l"
	.string "orange.\p"
	.string "JAMES: There's a LOT of orange in here,\n"
	.string "DOCTOR.$"

Experiment_Text_TheRock:
	.string "DR. RICHARDS: That rock fell out of the\n"
	.string "sky a long time ago. It never did\l"
	.string "anything. It was a good rock.\p"
	.string "DR. RICHARDS: Then nine nights ago,\n"
	.string "every wild POKéMON in TITAN woke up\l"
	.string "confused. And the rock began to hum.$"

Experiment_Text_VeryLargeAmount:
	.string "DR. RICHARDS: I want to know what it's\n"
	.string "saying. So we're going to hit it with a\l"
	.string "very large amount of electricity.\p"
	.string "DR. BRUSE: That's not how we wrote it in\n"
	.string "the paperwork.$"

Experiment_Text_NiceAndSlow:
	.string "DR. RICHARDS: MAGNEZONE, old friend.\n"
	.string "Nice and slow.$"

Experiment_Text_Fifty:
	.string "DR. BRUSE: Forty percent… Fifty…\n"
	.string "RICHARDS, it's working! It's humming\l"
	.string "BACK!$"

Experiment_Text_NumbersAreWrong:
	.string "DR. BRUSE: …Wait. These numbers are\n"
	.string "wrong.\p"
	.string "DR. RICHARDS: The numbers are fine.$"

Experiment_Text_FineLastTime:
	.string "DR. BRUSE: You said that LAST time!\p"
	.string "DR. RICHARDS: One more second!$"

Experiment_Text_TurnItOff:
	.string "DR. BRUSE: Turn it OFF!\p"
	.string "DR. RICHARDS: One. More. SECOND!$"

Experiment_Text_SupposedToBeDark:
	.string "JAMES: …Is it supposed to be dark?$"

Experiment_Text_NotARock:
	.string "DR. RICHARDS: That was never a rock…$"

Experiment_Text_AllYourArms:
	.string "JAMES: Everybody still got both arms?\p"
	.string "DR. BRUSE: RICHARDS. The tubes. LOOK at\n"
	.string "the tubes!\p"
	.string "DR. RICHARDS: POKéMON. There were three\n"
	.string "POKéMON asleep in there. All this time.$"

Experiment_Text_OnlyTheZigzagoon:
	.string "DR. RICHARDS: Oh, that's only the\n"
	.string "ZIGZAGOON. It lives behind my books. It\l"
	.string "has never hurt a…\p"
	.string "DR. BRUSE: Get away from it! The blast\n"
	.string "went right through its head!$"

Experiment_Text_Help:
	.string "DR. RICHARDS: Easy! Easy, little one!\n"
	.string "…H-help!$"

Experiment_Text_PickOne:
	.string "JAMES: MAGNEZONE is out cold, and\n"
	.string "BRUSE can't get the lights on!\p"
	.string "JAMES: {PLAYER}! Those three! Pick one!\n"
	.string "Quickly!$"

Experiment_Text_TakeChespin:
	.string "CHESPIN, the GRASS POKéMON. It puts its\n"
	.string "little arms up, like it's holding a\l"
	.string "shield.\p"
	.string "Take CHESPIN with you?$"

Experiment_Text_TakeCharcadet:
	.string "CHARCADET, the FIRE POKéMON. It stands\n"
	.string "in the broken glass like it's wearing\l"
	.string "armor.\p"
	.string "Take CHARCADET with you?$"

Experiment_Text_TakePiplup:
	.string "PIPLUP, the WATER POKéMON. It looks at\n"
	.string "you like you work for it.\p"
	.string "Take PIPLUP with you?$"

Experiment_Text_StillLooking:
	.string "It keeps looking at you.$"

Experiment_Text_ChespinStays:
	.string "CHESPIN is guarding the broken tube.\n"
	.string "Nobody asked it to.$"

Experiment_Text_CharcadetStays:
	.string "CHARCADET is warming DR. BRUSE's tea.$"

Experiment_Text_PiplupStays:
	.string "PIPLUP is standing on DR. BRUSE's\n"
	.string "notes. It won't give them back.$"

Experiment_Text_ZigzagoonBlinks:
	.string "{NARRATOR}The ZIGZAGOON blinks, like it just\n"
	.string "woke up from a bad dream.\p"
	.string "{NARRATOR}It takes a long look at you.$"

Experiment_Text_LightsOn:
	.string "DR. BRUSE: Got it! Lights are on!$"

Experiment_Text_ItStopped:
	.string "DR. RICHARDS: …It stopped.\p"
	.string "DR. RICHARDS: I had a whole speech ready\n"
	.string "for that ZIGZAGOON. You stood next to\l"
	.string "it, and it calmed down.$"

Experiment_Text_ItWentQuiet:
	.string "DR. RICHARDS: And listen. Those three\n"
	.string "came out of the rock crying. Then you\l"
	.string "picked up {STR_VAR_1}.\p"
	.string "DR. RICHARDS: And it went quiet. All by\n"
	.string "itself. I can't explain it. You have no\l"
	.string "idea how much I hate saying that.\p"
	.string "DR. RICHARDS: But I know what it looks\n"
	.string "like when a POKéMON makes up its mind.\l"
	.string "That one picked YOU.$"

Experiment_Text_Received:
	.string "{NARRATOR}{PLAYER} received the {STR_VAR_1}!$"

Experiment_Text_OtherTwo:
	.string "JAMES: Hang on. What about the other\n"
	.string "two?$"

Experiment_Text_BitMe:
	.string "JAMES: OW! {STR_VAR_1} bit me!\p"
	.string "JAMES: …I love it. This one's mine.$"

Experiment_Text_OnMyShoe:
	.string "DR. BRUSE: And the last one fell asleep\n"
	.string "on my shoe. I guess I live here now.$"

Experiment_Text_SomethingAnswered:
	.string "DR. RICHARDS: That blast went out over\n"
	.string "all of TITAN, like a shout. And if I'm\l"
	.string "right… something shouted back.\p"
	.string "DR. RICHARDS: I need a little time with\n"
	.string "the machine. JAMES, run to ROUTE 103.\l"
	.string "Count how many are still confused.\p"
	.string "JAMES: On it! Come on, buddy!$"

Experiment_Text_MagnezoneSleeps:
	.string "{NARRATOR}MAGNEZONE gave the machine all it had.\n"
	.string "It's fast asleep, and still floating.$"

Experiment_Text_MagnezoneHums:
	.string "{NARRATOR}MAGNEZONE hums. All your hair stands\n"
	.string "up.$"

Experiment_Text_ZigzagoonGrowls:
	.string "{NARRATOR}Little sparks jump out of its fur. It\n"
	.string "isn't angry. It doesn't know where it\l"
	.string "is.$"

Experiment_Text_RichardsNeedsHelp:
	.string "DR. RICHARDS: The TUBES, {PLAYER}!\n"
	.string "Please!$"

Experiment_Text_BruseIsBusy:
	.string "DR. BRUSE: Come on, come ON! Which one\n"
	.string "of these is the light?!$"

Experiment_Text_JamesPoints:
	.string "JAMES: I'd go myself, but you always did\n"
	.string "the hero part! Pick one!$"

Experiment_Text_MachineWorks:
	.string "The rock floats in the ring. Your teeth\n"
	.string "are humming along with it.$"

Experiment_Text_MachineIsBroken:
	.string "The ring is cracked, and the rock is in\n"
	.string "a thousand pieces.\p"
	.string "Somebody already taped a note to it.\n"
	.string "“DO NOT turn on. This means YOU,\l"
	.string "RICHARDS. - B.”$"

Experiment_Text_Tube:
	.string "A thick glass tube, broken from the\n"
	.string "inside.$"

Experiment_Text_Lever:
	.string "A lever with two settings. ON, and MORE.$"

Experiment_Text_Battery:
	.string "A battery as tall as you are. It's warm.$"

