@ Registones: post-game act 2, NATHANIEL the CONQUEROR. Made by scripts/post/conqueror/install.py (words in words.py)
@ ------------------------------------------------------------------ your kitchen: TEMP_11 him with the helmet, 12 NATE on the stairs, 13 him without it, VAR_TEMP_8 1 = he's been waiting
Conqueror_EventScript_SetUpBrendans::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	goto_if_lt VAR_POST_GAME_STATE, 25, Common_EventScript_NopReturn
	checkplayergender
	goto_if_ne VAR_RESULT, MALE, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 28, Conqueror_EventScript_SetUpAfter
	goto_if_eq VAR_POST_GAME_STATE, 27, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	goto_if_ne VAR_POST_GAME_STATE, 25, Common_EventScript_NopReturn
	setvar VAR_TEMP_8, 1
	return

Conqueror_EventScript_AtTableBrendans::
	lockall
	goto_if_set FLAG_FACED_THE_CONQUEROR, Conqueror_EventScript_Again
	goto_if_set FLAG_HEARD_THE_CONQUEROR, Conqueror_EventScript_Ask
	call Conqueror_EventScript_Tells
	applymovement LOCALID_CONQ_BRENDANS, Common_Movement_WalkInPlaceFasterRight
	clearflag FLAG_TEMP_12
	playse SE_EXIT
	addobject LOCALID_CONQ_NATE_BRENDANS
	waitmovement 0
	msgbox Conqueror_Text_Nate, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CONQ_NATE_BRENDANS, Conqueror_EventScript_M_NateDown
	waitmovement LOCALID_CONQ_NATE_BRENDANS
	msgbox Conqueror_Text_Hello, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Scared, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Others, MSGBOX_DEFAULT
	closemessage
	delay 10
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_CONQ_NATE_BRENDANS
	setflag FLAG_TEMP_12
	fadescreenspeed FADE_FROM_WHITE, 0
	delay 40
	applymovement LOCALID_CONQ_BRENDANS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_CONQ_BRENDANS
	msgbox Conqueror_Text_Odd, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HEARD_THE_CONQUEROR
	goto Conqueror_EventScript_Ask

Conqueror_EventScript_SetUpMays::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	goto_if_lt VAR_POST_GAME_STATE, 25, Common_EventScript_NopReturn
	checkplayergender
	goto_if_ne VAR_RESULT, FEMALE, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 28, Conqueror_EventScript_SetUpAfter
	goto_if_eq VAR_POST_GAME_STATE, 27, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	goto_if_ne VAR_POST_GAME_STATE, 25, Common_EventScript_NopReturn
	setvar VAR_TEMP_8, 1
	return

Conqueror_EventScript_AtTableMays::
	lockall
	goto_if_set FLAG_FACED_THE_CONQUEROR, Conqueror_EventScript_Again
	goto_if_set FLAG_HEARD_THE_CONQUEROR, Conqueror_EventScript_Ask
	call Conqueror_EventScript_Tells
	applymovement LOCALID_CONQ_MAYS, Common_Movement_WalkInPlaceFasterLeft
	clearflag FLAG_TEMP_12
	playse SE_EXIT
	addobject LOCALID_CONQ_NATE_MAYS
	waitmovement 0
	msgbox Conqueror_Text_Nate, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CONQ_NATE_MAYS, Conqueror_EventScript_M_NateDown
	waitmovement LOCALID_CONQ_NATE_MAYS
	msgbox Conqueror_Text_Hello, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Scared, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Others, MSGBOX_DEFAULT
	closemessage
	delay 10
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_CONQ_NATE_MAYS
	setflag FLAG_TEMP_12
	fadescreenspeed FADE_FROM_WHITE, 0
	delay 40
	applymovement LOCALID_CONQ_MAYS, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CONQ_MAYS
	msgbox Conqueror_Text_Odd, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HEARD_THE_CONQUEROR
	goto Conqueror_EventScript_Ask

@ upstairs: NATE has gone to get the others
Conqueror_EventScript_IsNateOut::
	goto_if_set FLAG_HEARD_THE_CONQUEROR, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

Conqueror_EventScript_SetUpAfter::
	call Victor_EventScript_IsMomOut
	clearflag FLAG_TEMP_13
	return

Conqueror_EventScript_Waiting::
	lockall
	setvar VAR_TEMP_8, 0
	delay 30
	msgbox Conqueror_Text_Mom, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_Early, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 26
	releaseall
	end

Conqueror_EventScript_Tells::
	msgbox Conqueror_Text_MomTea, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Face, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Rude, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Conqueror_EventScript_RudeYes
	call_if_eq VAR_RESULT, NO, Conqueror_EventScript_RudeNo
	closemessage
	delay 20
	msgbox Conqueror_Text_Up, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Eleven, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_MomWhat, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Conqueror_Text_Saw, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Conqueror_Text_Toast, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_Houses, MSGBOX_DEFAULT
	closemessage
	delay 20
	return

Conqueror_EventScript_RudeYes::
	msgbox Conqueror_Text_RudeYes, MSGBOX_DEFAULT
	return

Conqueror_EventScript_RudeNo::
	msgbox Conqueror_Text_RudeNo, MSGBOX_DEFAULT
	return

Conqueror_EventScript_Ask::
	msgbox Conqueror_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Conqueror_EventScript_AskNo
	msgbox Conqueror_Text_AskYes, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	playse SE_M_TELEPORT
	warpwhitefade MAP_EVERY_CHAIR, 7, 37
	waitstate
	releaseall
	end

Conqueror_EventScript_AskNo::
	msgbox Conqueror_Text_AskNo, MSGBOX_DEFAULT
	releaseall
	end

Conqueror_EventScript_Again::
	msgbox Conqueror_Text_Again, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Conqueror_EventScript_AskNo
	closemessage
	fadeoutbgm 0
	playse SE_M_TELEPORT
	warpwhitefade MAP_EVERY_CHAIR, 9, 12
	waitstate
	releaseall
	end

Conqueror_EventScript_Mom::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 28, Conqueror_EventScript_MomAfter
	msgbox Conqueror_Text_MomWait, MSGBOX_DEFAULT
	return

Conqueror_EventScript_MomAfter::
	msgbox Conqueror_Text_MomAfter, MSGBOX_DEFAULT
	return

Conqueror_EventScript_After::
	lock
	faceplayer
	goto_if_unset FLAG_GOT_DIALGA, Conqueror_EventScript_StillThere
	random 2
	goto_if_eq VAR_RESULT, 1, Conqueror_EventScript_AfterTwo
	msgbox Conqueror_Text_After, MSGBOX_DEFAULT
	release
	end

Conqueror_EventScript_AfterTwo::
	msgbox Conqueror_Text_AfterTwo, MSGBOX_DEFAULT
	release
	end

Conqueror_EventScript_StillThere::
	call Conqueror_EventScript_Dialga
	release
	end

Conqueror_EventScript_NateAfter::
	msgbox Conqueror_Text_NateAfter, MSGBOX_DEFAULT
	release
	end

Conqueror_EventScript_Board::
	msgbox Conqueror_Text_Board, MSGBOX_SIGN
	end

@ the reward. He asks again in the kitchen if every box was full
Conqueror_EventScript_Dialga::
	msgbox Conqueror_Text_Gift, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DIALGA, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_DIALGA
	givemon SPECIES_DIALGA, 95, ITEM_ADAMANT_ORB
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Conqueror_EventScript_DialgaFull
	setflag FLAG_GOT_DIALGA
	call DinnerAtLast_EventScript_GotAPokemon
	closemessage
	return

Conqueror_EventScript_DialgaFull::
	msgbox Conqueror_Text_Full, MSGBOX_DEFAULT
	closemessage
	return


Conqueror_EventScript_M_NateDown:
	walk_fast_down
	step_end
@ ------------------------------------------------------------------ the hall. TEMP_1 1 = the aisle goes round; TEMP_4 1 first visit, 2 behind his chair, 3 another try, 4 back by the door
Conqueror_EventScript_SetUp::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setvar VAR_TEMP_4, 3
	goto_if_set FLAG_FACED_THE_CONQUEROR, Conqueror_EventScript_SetUpStanding
	setvar VAR_TEMP_4, 2
	clearflag FLAG_TEMP_11
	goto_if_set FLAG_WENT_OUT_THE_WAY_IN, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 4
	goto_if_set FLAG_HALL_WENT_ROUND, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 1
	return

Conqueror_EventScript_SetUpStanding::
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	return

Conqueror_EventScript_Facing::
	map_script_2 VAR_TEMP_4, 1, Conqueror_EventScript_FaceUp
	map_script_2 VAR_TEMP_4, 2, Conqueror_EventScript_FaceDown
	map_script_2 VAR_TEMP_4, 3, Conqueror_EventScript_FaceLeft
	map_script_2 VAR_TEMP_4, 4, Conqueror_EventScript_FaceUp
	.2byte 0

Conqueror_EventScript_FaceUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

Conqueror_EventScript_FaceDown::
	turnobject LOCALID_PLAYER, DIR_SOUTH
	end

Conqueror_EventScript_FaceLeft::
	turnobject LOCALID_PLAYER, DIR_WEST
	end

Conqueror_EventScript_OnFrame::
	map_script_2 VAR_TEMP_4, 1, Conqueror_EventScript_Arrive
	map_script_2 VAR_TEMP_4, 2, Conqueror_EventScript_Behind
	map_script_2 VAR_TEMP_4, 3, Conqueror_EventScript_Retry
	map_script_2 VAR_TEMP_4, 4, Conqueror_EventScript_ByTheDoor
	.2byte 0

Conqueror_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_4, 0
	delay 50
	msgbox Conqueror_Text_Arrive, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_Voice, MSGBOX_DEFAULT
	closemessage
	msgbox Conqueror_Text_DoorHint, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_1, 1
	releaseall
	end

@ up the middle, and you're back where you started
Conqueror_EventScript_Loop::
	lockall
	setvar VAR_TEMP_1, 0
	goto_if_unset FLAG_HALL_WENT_ROUND, Conqueror_EventScript_LoopOne
	goto_if_unset FLAG_HALL_WENT_ROUND_AGAIN, Conqueror_EventScript_LoopTwo
	msgbox Conqueror_Text_LoopMore, MSGBOX_DEFAULT
	closemessage
	goto Conqueror_EventScript_GoesRound

Conqueror_EventScript_LoopOne::
	setflag FLAG_HALL_WENT_ROUND
	msgbox Conqueror_Text_LoopOne, MSGBOX_DEFAULT
	closemessage
	goto Conqueror_EventScript_GoesRound

Conqueror_EventScript_LoopTwo::
	setflag FLAG_HALL_WENT_ROUND_AGAIN
	msgbox Conqueror_Text_LoopTwo, MSGBOX_DEFAULT
	closemessage
Conqueror_EventScript_GoesRound::
	playse SE_M_TELEPORT
	warpwhitefade MAP_EVERY_CHAIR, 7, 37
	waitstate
	releaseall
	end

Conqueror_EventScript_ByTheDoor::
	lockall
	setvar VAR_TEMP_4, 0
	delay 20
	call_if_unset FLAG_HALL_WENT_ROUND_AGAIN, Conqueror_EventScript_SayBack
	call_if_set FLAG_HALL_WENT_ROUND_AGAIN, Conqueror_EventScript_SayHint
	closemessage
	setvar VAR_TEMP_1, 1
	releaseall
	end

Conqueror_EventScript_SayBack::
	msgbox Conqueror_Text_LoopBack, MSGBOX_DEFAULT
	return

Conqueror_EventScript_SayHint::
	msgbox Conqueror_Text_LoopHint, MSGBOX_DEFAULT
	return

Conqueror_EventScript_TurnRound::
	lockall
	setvar VAR_TEMP_1, 0
	msgbox Conqueror_Text_Turn, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_TurnTwo, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_WENT_OUT_THE_WAY_IN
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_EVERY_CHAIR, 7, 8
	waitstate
	releaseall
	end

Conqueror_EventScript_SHigh::
	msgbox Conqueror_Text_SHigh, MSGBOX_SIGN
	end

Conqueror_EventScript_SWheel::
	msgbox Conqueror_Text_SWheel, MSGBOX_SIGN
	end

Conqueror_EventScript_SShoe::
	msgbox Conqueror_Text_SShoe, MSGBOX_SIGN
	end

Conqueror_EventScript_STwins::
	msgbox Conqueror_Text_STwins, MSGBOX_SIGN
	end

Conqueror_EventScript_STrain::
	msgbox Conqueror_Text_STrain, MSGBOX_SIGN
	end

Conqueror_EventScript_SLate::
	msgbox Conqueror_Text_SLate, MSGBOX_SIGN
	end

Conqueror_EventScript_SWheelTwo::
	msgbox Conqueror_Text_SWheelTwo, MSGBOX_SIGN
	end

Conqueror_EventScript_SDriver::
	msgbox Conqueror_Text_SDriver, MSGBOX_SIGN
	end

Conqueror_EventScript_Behind::
	lockall
	setvar VAR_TEMP_4, 0
	delay 50
	msgbox Conqueror_Text_Behind, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Conqueror_Text_Where, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Conqueror_Text_Cough, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PIN
	msgbox Conqueror_Text_Aah, MSGBOX_DEFAULT
	closemessage
	fadescreenspeed FADE_TO_BLACK, 0
	removeobject LOCALID_CONQ_SEATED
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	addobject LOCALID_CONQ_CHAIR
	addobject LOCALID_CONQ_STANDING
	turnobject LOCALID_CONQ_STANDING, DIR_NORTH
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Conqueror_EventScript_M_CamDown
	waitmovement 0
	fadescreenspeed FADE_FROM_BLACK, 0
	msgbox Conqueror_Text_Jump, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_Back, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Conqueror_EventScript_M_CamUp
	waitmovement 0
	special RemoveCameraObject
	delay 10
	applymovement LOCALID_PLAYER, Conqueror_EventScript_M_Round
	applymovement LOCALID_CONQ_STANDING, Conqueror_EventScript_M_Watches
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_CONQ_STANDING
	delay 20
	msgbox Conqueror_Text_Yours, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CONQ_STANDING, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CONQ_STANDING
	delay 20
	msgbox Conqueror_Text_Gone, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CONQ_STANDING, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CONQ_STANDING
	msgbox Conqueror_Text_Sit, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Conqueror_EventScript_SitYes
	call_if_eq VAR_RESULT, NO, Conqueror_EventScript_SitNo
	closemessage
	delay 30
	msgbox Conqueror_Text_Then, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Mind, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_FACED_THE_CONQUEROR
	goto Conqueror_EventScript_Battle

Conqueror_EventScript_SitYes::
	closemessage
	fadescreen FADE_TO_BLACK
	fadeoutbgm 1
	msgbox Conqueror_Text_SatOne, MSGBOX_DEFAULT
	closemessage
	delay 80
	playse SE_POKENAV_CALL
	msgbox Conqueror_Text_SatRing, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Conqueror_Text_SatMom, MSGBOX_DEFAULT
	closemessage
	fadeinbgm 1
	fadescreen FADE_FROM_BLACK
	msgbox Conqueror_Text_SatUp, MSGBOX_DEFAULT
	return

Conqueror_EventScript_SitNo::
	msgbox Conqueror_Text_SitNo, MSGBOX_DEFAULT
	return

Conqueror_EventScript_Retry::
	lockall
	setvar VAR_TEMP_4, 0
	delay 30
	call BossMemory_EventScript_NathanielCounts
	msgbox Conqueror_Text_Retry, MSGBOX_DEFAULT
	closemessage
Conqueror_EventScript_Battle::
	trainerbattle_no_intro TRAINER_CONQUEROR, Conqueror_Text_Defeat
	lockall
	delay 40
	msgbox Conqueror_Text_Hands, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Conqueror_Text_Off, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_CONQ_STANDING
	setflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	addobject LOCALID_CONQ_BARE
	fadescreenspeed FADE_FROM_WHITE, 0
	delay 30
	msgbox Conqueror_Text_Head, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_Wrong, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_DOOR
	msgbox Conqueror_Text_Creak, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_CONQ_BARE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_CONQ_BARE
	clearflag FLAG_TEMP_15
	addobject LOCALID_CONQ_NATE
	addobject LOCALID_CONQ_TUT
	addobject LOCALID_CONQ_CENTURION
	addobject LOCALID_CONQ_IMMORTAL
	applymovement LOCALID_CONQ_NATE, Conqueror_EventScript_M_Up4
	applymovement LOCALID_CONQ_TUT, Conqueror_EventScript_M_Up4
	applymovement LOCALID_CONQ_CENTURION, Conqueror_EventScript_M_Up4
	applymovement LOCALID_CONQ_IMMORTAL, Conqueror_EventScript_M_Up4
	waitmovement LOCALID_CONQ_NATE
	waitmovement LOCALID_CONQ_TUT
	waitmovement LOCALID_CONQ_CENTURION
	waitmovement LOCALID_CONQ_IMMORTAL
	msgbox Conqueror_Text_Told, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Conqueror_Text_Tut, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Imm, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Cent, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Conqueror_Text_Only, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Conqueror_Text_Nine, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_CONQ_BARE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_CONQ_BARE
	delay 40
	applymovement LOCALID_CONQ_BARE, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CONQ_BARE
	delay 40
	applymovement LOCALID_CONQ_BARE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CONQ_BARE
	msgbox Conqueror_Text_Look, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Conqueror_Text_Asked, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Conqueror_Text_Vee, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Conqueror_Text_Victor, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_CONQ_BARE, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_CONQ_BARE
	waitmovement LOCALID_PLAYER
	msgbox Conqueror_Text_Tell, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_CONQ_BARE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CONQ_BARE
	msgbox Conqueror_Text_Now, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	setvar VAR_POST_GAME_STATE, 27
	playse SE_M_TELEPORT
	warpwhitefade MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 8
	waitstate
	releaseall
	end


Conqueror_EventScript_M_Round:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

Conqueror_EventScript_M_Watches:
	delay_16
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

Conqueror_EventScript_M_Up4:
	walk_up
	walk_up
	walk_up
	step_end

Conqueror_EventScript_M_CamDown:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

Conqueror_EventScript_M_CamUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end
@ ------------------------------------------------------------------ DR. RICHARDS's lab: TEMP_1D is NATHANIEL
Conqueror_EventScript_SetUpLab::
	setflag FLAG_TEMP_1D
	return

Conqueror_EventScript_SetUpLabPeople::
	clearflag FLAG_TEMP_1D
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 9, 6
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_LEFT
	setflag FLAG_TEMP_11
	end

Conqueror_EventScript_Grandson::
	lockall
	delay 50
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox Conqueror_Text_Who, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Conqueror_Text_Hi, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Conqueror_EventScript_M_Down2
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 20
	msgbox Conqueror_Text_Ears, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Conqueror_Text_Grand, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox Conqueror_Text_James, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox Conqueror_Text_Franklin, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Do, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Conqueror_Text_Laugh, MSGBOX_DEFAULT
	closemessage
	delay 50
	fadeoutbgm 0
	msgbox Conqueror_Text_Coming, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Conqueror_Text_Quiet, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Conqueror_Text_Friend, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Conqueror_Text_Stones, MSGBOX_DEFAULT
	msgbox Conqueror_Text_Fix, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 30
	msgbox Conqueror_Text_Gauntlet, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox Conqueror_Text_Finish, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Conqueror_EventScript_M_Up2
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	fadeinbgm 0
	delay 30
	applymovement LOCALID_CONQ_LAB, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CONQ_LAB
	waitmovement LOCALID_PLAYER
	msgbox Conqueror_Text_Word, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CONQ_LAB, Conqueror_EventScript_M_Down2
	applymovement LOCALID_PLAYER, Conqueror_EventScript_M_Down2
	waitmovement LOCALID_CONQ_LAB
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_CONQ_LAB, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CONQ_LAB
	waitmovement LOCALID_PLAYER
	delay 20
	msgbox Conqueror_Text_Page, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CONQ_LAB, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_CONQ_LAB
	delay 40
	msgbox Conqueror_Text_Him, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_CONQ_LAB, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_CONQ_LAB
	msgbox Conqueror_Text_Soup, MSGBOX_DEFAULT
	closemessage
	delay 30
	call Conqueror_EventScript_Dialga
	delay 20
	msgbox Conqueror_Text_Bye, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 28
	applymovement LOCALID_CONQ_LAB, Conqueror_EventScript_M_Down2
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CONQ_LAB
	setflag FLAG_TEMP_1D
	releaseall
	end


Conqueror_EventScript_M_Down2:
	walk_down
	walk_down
	step_end

Conqueror_EventScript_M_Up2:
	walk_up
	walk_up
	step_end

Conqueror_Text_Mom:
	.string "MOM: There you are! Your friend's been\n"
	.string "waiting. He SAID that you'd be in now.$"

Conqueror_Text_Early:
	.string "NATHANIEL: Four fourteen, and\n"
	.string "fifty-one seconds.\p"
	.string "NATHANIEL: You wiped your feet. You\n"
	.string "don't usually. Come and sit down,\l"
	.string "{PLAYER}. The tea's just right. I poured\l"
	.string "it before you were born.$"

Conqueror_Text_MomTea:
	.string "MOM: He won't have a biscuit, love. He\n"
	.string "says that he knows what it tastes like.$"

Conqueror_Text_Face:
	.string "It's a tall purple helmet. There's a blue\n"
	.string "light inside it, and inside the light\l"
	.string "there's NATHANIEL.\p"
	.string "At the LEAGUE he had an apple, and a\n"
	.string "grin. He looks a thousand years older\l"
	.string "than that.$"

Conqueror_Text_Rude:
	.string "NATHANIEL: I gave you some advice,\n"
	.string "once. “If you meet somebody with my\l"
	.string "face and worse manners, be rude back.”\p"
	.string "{NARRATOR}Be rude?$"

Conqueror_Text_RudeYes:
	.string "You tell him that it's a stupid hat.\p"
	.string "NATHANIEL: …Yes. It's always the hat.\p"
	.string "MOM: {PLAYER}!$"

Conqueror_Text_RudeNo:
	.string "NATHANIEL: No. You never are. You've\n"
	.string "been too well brought up.\p"
	.string "MOM: Thank you.$"

Conqueror_Text_Up:
	.string "NATHANIEL: When you beat me, I stood\n"
	.string "up. I walked out of that room, and I\l"
	.string "didn't know what came next.\p"
	.string "NATHANIEL: I bought a sandwich. I had\n"
	.string "no idea what was in it. It was the best\l"
	.string "day that I've ever had.$"

Conqueror_Text_Eleven:
	.string "NATHANIEL: I lasted eleven days. Then I\n"
	.string "couldn't sleep. So I put the helmet\l"
	.string "back on, and I looked.$"

Conqueror_Text_MomWhat:
	.string "MOM: What did you see, love?$"

Conqueror_Text_Saw:
	.string "NATHANIEL: Somebody's coming for the\n"
	.string "stones. All six. I've watched {PLAYER}\l"
	.string "stand in front of him four thousand\l"
	.string "times.\p"
	.string "NATHANIEL: I've never once had to\n"
	.string "watch the end. You can tell by the\l"
	.string "sound.$"

Conqueror_Text_Toast:
	.string "MOM: …I'll put some toast on.$"

Conqueror_Text_Houses:
	.string "NATHANIEL: He rented my other selves\n"
	.string "four nice houses, to keep you busy. I\l"
	.string "let him. I thought, if you're busy, you'll\l"
	.string "never get there.\p"
	.string "NATHANIEL: And you were FINISHED by\n"
	.string "SUNDAY.$"

Conqueror_Text_Nate:
	.string "???: Take your hands off that TEAPOT!$"

Conqueror_Text_Hello:
	.string "NATHANIEL: Hello, NATE. You've got egg\n"
	.string "on your armour.$"

Conqueror_Text_Scared:
	.string "NATE: I'm not SCARED of you!\p"
	.string "NATHANIEL: Yes, you are. I remember it.$"

Conqueror_Text_Others:
	.string "NATE: I'm getting the OTHERS! I'm\n"
	.string "getting ALL of them!$"

Conqueror_Text_Odd:
	.string "NATHANIEL: There aren't any others.\p"
	.string "NATHANIEL: …That's funny. I don't\n"
	.string "remember saying that.$"

Conqueror_Text_Ask:
	.string "NATHANIEL: I've got a place, {PLAYER}.\n"
	.string "He can't find you there. Nobody can.\l"
	.string "I've had a chair made.\p"
	.string "NATHANIEL: Come and see it. It'll only\n"
	.string "take a minute. It only ever takes a\l"
	.string "minute.$"

Conqueror_Text_AskNo:
	.string "NATHANIEL: Finish your tea, then. I'll\n"
	.string "wait. I'm sorry to say that I'm very\l"
	.string "good at it.$"

Conqueror_Text_AskYes:
	.string "MOM: Back by SIX, please! It's\n"
	.string "sausages!$"

Conqueror_Text_Again:
	.string "NATHANIEL: There you are. I've kept\n"
	.string "your tea warm.\p"
	.string "NATHANIEL: You see? You lost, and\n"
	.string "nothing happened. You're only back in\l"
	.string "the kitchen. HE won't be so nice about\l"
	.string "it. Shall we?$"

Conqueror_Text_MomWait:
	.string "MOM: He's so polite. I don't like it.\n"
	.string "Nobody's THAT polite unless they're\l"
	.string "sad.$"

Conqueror_Text_After:
	.string "NATHANIEL: I've no idea what's for\n"
	.string "pudding. Don't TELL me.$"

Conqueror_Text_AfterTwo:
	.string "NATHANIEL: Your mum says that I can\n"
	.string "stay until THURSDAY. Everybody in this\l"
	.string "house is staying until THURSDAY.$"

Conqueror_Text_MomAfter:
	.string "MOM: He does all of the washing up. He\n"
	.string "used to do it before anybody had\l"
	.string "EATEN.$"

Conqueror_Text_NateAfter:
	.string "NATE: He snores. I snore. We're both\n"
	.string "FURIOUS about it.$"

Conqueror_Text_Arrive:
	.string "Chairs. Hundreds and hundreds of\n"
	.string "chairs, going up into the dark on both\l"
	.string "sides.\p"
	.string "There's nobody in any of them.$"

Conqueror_Text_Voice:
	.string "NATHANIEL: Do come up! Mind the wheels!$"

Conqueror_Text_DoorHint:
	.string "Behind you, the door's still open. It\n"
	.string "says “IN”. It doesn't say anything\l"
	.string "about OUT.$"

Conqueror_Text_LoopOne:
	.string "NATHANIEL: And you stop just there.\n"
	.string "You ALWAYS stop just there. You're\l"
	.string "wondering how many steps there are.$"

Conqueror_Text_LoopBack:
	.string "You're standing by the door.$"

Conqueror_Text_LoopTwo:
	.string "NATHANIEL: That's twice. Isn't it nice?\n"
	.string "Nobody gets hurt. Nobody gets any\l"
	.string "older. You can read all of the labels.\p"
	.string "NATHANIEL: I could do this for ever,\n"
	.string "{PLAYER}. I'm doing it NOW.$"

Conqueror_Text_LoopMore:
	.string "NATHANIEL: And again. It's all right.\n"
	.string "You always come up the middle. I've\l"
	.string "never seen you do anything else.$"

Conqueror_Text_LoopHint:
	.string "You're standing by the door again.\n"
	.string "Nobody has ever tried going out of it.$"

Conqueror_Text_Turn:
	.string "You turn round, and you go home.$"

Conqueror_Text_TurnTwo:
	.string "NATHANIEL: …{PLAYER}? What are you\n"
	.string "doing?\p"
	.string "NATHANIEL: No, that's the… Nobody goes\n"
	.string "THAT way. {PLAYER}?$"

Conqueror_Text_SHigh:
	.string "A high chair. “THE FIRST ONE. HE CRIED\n"
	.string "WHEN THE STARS WENT IN.”$"

Conqueror_Text_SWheel:
	.string "It's got wheels. “THE FASTEST OF US. WE\n"
	.string "NEVER CAUGHT HIM. HE LEFT WHEN HE FELT\l"
	.string "LIKE IT.”$"

Conqueror_Text_SShoe:
	.string "A chair with one red shoe under it. “THE\n"
	.string "ONE WHO SOLD SHOES. HE WAS HAPPY. I\l"
	.string "DIDN'T KNOW WHAT TO DO ABOUT HIM.”$"

Conqueror_Text_STwins:
	.string "A high chair. “TWINS. THEY HAD TO\n"
	.string "SHARE.”$"

Conqueror_Text_STrain:
	.string "“THE ONE WHO GOT TO BE A TRAIN.”$"

Conqueror_Text_SLate:
	.string "One red shoe. “THE ONE WHO'S ALWAYS\n"
	.string "LATE. HE HASN'T HEARD YET.”$"

Conqueror_Text_SWheelTwo:
	.string "“THE ONE WHO INVENTED THE WHEEL.\n"
	.string "TWICE.”$"

Conqueror_Text_SDriver:
	.string "“THE ONE WHO DROVE THE TRAIN.” It's\n"
	.string "facing the other one, across the hall.$"

Conqueror_Text_Behind:
	.string "There's a little door behind the chair.\n"
	.string "You come out of it.\p"
	.string "He's got his back to you. He's leaning\n"
	.string "forward, and looking down the hall.$"

Conqueror_Text_Where:
	.string "NATHANIEL: They were right THERE. They\n"
	.string "were right there by the DOOR.$"

Conqueror_Text_Cough:
	.string "You cough.$"

Conqueror_Text_Aah:
	.string "NATHANIEL: {HUGE}AAAH!$"

Conqueror_Text_Jump:
	.string "Nobody has made him jump for nine\n"
	.string "hundred years. You can tell. He's got\l"
	.string "tea all down him.$"

Conqueror_Text_Back:
	.string "NATHANIEL: You came in the BACK! There\n"
	.string "isn't a back! It's… I haven't got\l"
	.string "anything written down for the BACK!$"

Conqueror_Text_Yours:
	.string "NATHANIEL: …Never mind. You're here.\n"
	.string "Look. That one's yours. I had them do\l"
	.string "your name on it.$"

Conqueror_Text_Gone:
	.string "NATHANIEL: There used to be one of us\n"
	.string "in every seat. They argued. They wanted\l"
	.string "things. One by one, I asked them all to\l"
	.string "leave.\p"
	.string "NATHANIEL: It's very peaceful.$"

Conqueror_Text_Sit:
	.string "NATHANIEL: You'd never lose here,\n"
	.string "{PLAYER}. You'd never lose ANYBODY. Not\l"
	.string "one POKéMON. Not ever again.\p"
	.string "NATHANIEL: Please. Sit down.$"

Conqueror_Text_SatOne:
	.string "You sit down. It's very comfortable.\n"
	.string "It's exactly your size.\p"
	.string "… … …\p"
	.string "It's quiet.\p"
	.string "… … …\p"
	.string "Nothing happens. It goes on not\n"
	.string "happening.$"

Conqueror_Text_SatRing:
	.string "{HUGE}BRRRING. BRRRING.$"

Conqueror_Text_SatMom:
	.string "MOM: {PLAYER}, love? It's gone SIX.$"

Conqueror_Text_SatUp:
	.string "You stand up.\p"
	.string "NATHANIEL: …She got THROUGH?$"

Conqueror_Text_SitNo:
	.string "NATHANIEL: No. You never do. I have to\n"
	.string "ask, though. I'd never forgive myself.$"

Conqueror_Text_Then:
	.string "NATHANIEL: Then I'll have to beat you,\n"
	.string "and keep you here. I'm sorry. It's the\l"
	.string "only thing that I've ever been good at.\p"
	.string "NATHANIEL: I've borrowed one from each\n"
	.string "of me. They won't mind. They weren't\l"
	.string "using them.$"

Conqueror_Text_Mind:
	.string "NATHANIEL: And mind the clock. It goes\n"
	.string "both ways.$"

Conqueror_Text_Retry:
	.string "NATHANIEL: You haven't sat down. You\n"
	.string "COULD just sit down.\p"
	.string "NATHANIEL: Very well. Mind the clock.$"

Conqueror_Text_Defeat:
	.string "…What was THAT?$"

Conqueror_Text_Hands:
	.string "He's looking at his hands.\p"
	.string "NATHANIEL: I didn't see that. I didn't\n"
	.string "see ANY of that.\p"
	.string "NATHANIEL: Four thousand times, and\n"
	.string "you've never come in the BACK.$"

Conqueror_Text_Off:
	.string "He takes off the helmet. The blue goes\n"
	.string "with it. It was only a light.$"

Conqueror_Text_Head:
	.string "NATHANIEL: It gives me SUCH a\n"
	.string "headache.$"

Conqueror_Text_Wrong:
	.string "NATHANIEL: Then perhaps you don't\n"
	.string "lose. Perhaps I've been reading the\l"
	.string "wrong BOOK.$"

Conqueror_Text_Creak:
	.string "CREAK.$"

Conqueror_Text_Told:
	.string "NATE: I TOLD you that I'd get the\n"
	.string "others!$"

Conqueror_Text_Tut:
	.string "TUT: Is this the place? Isn't it CLEAN!\n"
	.string "Hello, lad! I've brought a fish!$"

Conqueror_Text_Imm:
	.string "IMMORTAL: I've brought some soup. I was\n"
	.string "only a little late.$"

Conqueror_Text_Cent:
	.string "CENTURION: I'm sitting SECOND! I called\n"
	.string "it on the STAIRS!$"

Conqueror_Text_Only:
	.string "NATHANIEL: You can't all come in. You\n"
	.string "can't… There's only one chair. There's\l"
	.string "only ever been ONE CHAIR.$"

Conqueror_Text_Nine:
	.string "NATE: There's about nine HUNDRED, you\n"
	.string "muppet.$"

Conqueror_Text_Look:
	.string "NATHANIEL looks round. He looks at all\n"
	.string "of them, for a long time. He looks as\l"
	.string "though he's never seen them before.\p"
	.string "Then he sits down on the step, next to\n"
	.string "the fish.$"

Conqueror_Text_Asked:
	.string "NATHANIEL: I'm sorry that I asked you\n"
	.string "to leave.\p"
	.string "CENTURION: Did you? I thought that I'd\n"
	.string "WON something.$"

Conqueror_Text_Vee:
	.string "TUT: So who's this other fellow? The one\n"
	.string "with the nice handwriting?$"

Conqueror_Text_Victor:
	.string "NATHANIEL: VICTOR.$"

Conqueror_Text_Tell:
	.string "NATHANIEL: I've got to go and tell\n"
	.string "somebody. I've been putting it off for\l"
	.string "a thousand years. Will you come with me,\l"
	.string "{PLAYER}? I don't know what he'll SAY.$"

Conqueror_Text_Now:
	.string "NATE: Do you want the helmet?\p"
	.string "NATHANIEL: …No. Leave it on the chair.\n"
	.string "Somebody might need to sit there.$"

Conqueror_Text_Who:
	.string "DR. RICHARDS: {PLAYER}! I was just… Oh.\n"
	.string "Hello. Have we met?$"

Conqueror_Text_Hi:
	.string "NATHANIEL: Hi.\p"
	.string "{NARRATOR}He's been practising for a thousand\n"
	.string "years. That's all that comes out.$"

Conqueror_Text_Ears:
	.string "DR. RICHARDS: That's odd. You've got my\n"
	.string "ears.$"

Conqueror_Text_Grand:
	.string "NATHANIEL: I've got your nose, too,\n"
	.string "under this. I'm your grandson. There's a\l"
	.string "few “greats” in front of it.\p"
	.string "DR. RICHARDS: How many?\p"
	.string "NATHANIEL: Thirty-one.$"

Conqueror_Text_James:
	.string "JAMES: He's your GRANDSON? He's older\n"
	.string "than YOU!$"

Conqueror_Text_Franklin:
	.string "DR. RICHARDS: So FRANKLIN…\p"
	.string "NATHANIEL: FRANKLIN's fine. FRANKLIN's\n"
	.string "better than fine. I'm not going to say\l"
	.string "any more. I'd like you to be SURPRISED.$"

Conqueror_Text_Do:
	.string "DR. RICHARDS: And what do you do?\p"
	.string "NATHANIEL: I conquered everything.\n"
	.string "Twice.\p"
	.string "DR. RICHARDS: Ah.\p"
	.string "DR. RICHARDS: Do you like soup?$"

Conqueror_Text_Laugh:
	.string "NATHANIEL laughs. Then he has to look\n"
	.string "at the ceiling for a bit.$"

Conqueror_Text_Coming:
	.string "NATHANIEL: Grandad. VICTOR's coming.$"

Conqueror_Text_Quiet:
	.string "It goes very quiet.$"

Conqueror_Text_Friend:
	.string "DR. RICHARDS: He was at my wedding.$"

Conqueror_Text_Stones:
	.string "NATHANIEL: He wants the stones. He's\n"
	.string "built men out of iron, as tall as houses,\l"
	.string "and painted them purple. They'll be\l"
	.string "standing on your roads before you've\l"
	.string "finished your breakfast.$"

Conqueror_Text_Fix:
	.string "NATHANIEL: He isn't even angry. Nobody\n"
	.string "ever believes that part. He thinks that\l"
	.string "he's going to FIX it.$"

Conqueror_Text_Gauntlet:
	.string "DR. RICHARDS: Then I'd better fix\n"
	.string "something first.\p"
	.string "{NARRATOR}He's looking at the broken gauntlet. He\n"
	.string "hasn't touched it for weeks.$"

Conqueror_Text_Finish:
	.string "DR. RICHARDS: {PLAYER}. Get some rest.\n"
	.string "I'm going to finish this.$"

Conqueror_Text_Word:
	.string "NATHANIEL: {PLAYER}. A word.$"

Conqueror_Text_Page:
	.string "He keeps his voice down.\p"
	.string "NATHANIEL: I've read every page there\n"
	.string "is. All but one. Somebody's stuck it\l"
	.string "down at the corners, very neatly.\p"
	.string "NATHANIEL: It's got HIS name at the\n"
	.string "top.$"

Conqueror_Text_Him:
	.string "He's looking at DR. RICHARDS.$"

Conqueror_Text_Soup:
	.string "NATHANIEL: It's probably nothing. He\n"
	.string "probably spilled some soup on it.$"

Conqueror_Text_Gift:
	.string "NATHANIEL: Take this one. It's been\n"
	.string "going round and round with me since the\l"
	.string "beginning. I think that it'd like to go\l"
	.string "FORWARDS.$"

Conqueror_Text_Full:
	.string "NATHANIEL: You've got no room? I didn't\n"
	.string "see THAT coming. It'll wait for you,\l"
	.string "then. It's very patient. Come and see\l"
	.string "me at your mum's.$"

Conqueror_Text_Bye:
	.string "NATHANIEL: I'm going to go and see if\n"
	.string "there are any sausages. I honestly\l"
	.string "don't KNOW!$"

Conqueror_Text_Board:
	.string "MISSIONS. Somebody has taken\n"
	.string "everything down. The pins are in a neat\l"
	.string "row, in order of size.\p"
	.string "There's one card left. It's in green ink,\n"
	.string "and it's beautiful handwriting.\p"
	.string "“THANK YOU. THAT WILL BE ALL. V.”$"
