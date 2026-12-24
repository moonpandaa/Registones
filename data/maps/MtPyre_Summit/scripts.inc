MtPyre_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtPyre_Summit_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_Summit_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtPyre_Summit_OnFrame
	.byte 0

@ A caught REGI is gone before the screen comes back
MtPyre_Summit_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, MtPyre_Summit_EventScript_TryRemoveRegi
	end

MtPyre_Summit_EventScript_TryRemoveRegi::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_MT_VOR_REGISOUL
	return

@ TEMP_11 the two old people, 12 JAMES and DR. RICHARDS, 13 SCHMIDT, 14 the stone face, 18 the stone with a name on it,
@ 1B REGISOUL after the story. What happens at the end of the path is in MtVor_PathEnd
@ VAR_TEMP_2: 1 = the stone face will open its eyes when you come close
MtPyre_Summit_OnTransition:
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_1B
	goto_if_lt VAR_MT_VOR_STATE, 2, MtPyre_Summit_EventScript_JustTheOldPeople
	goto_if_ge VAR_MT_VOR_STATE, 7, MtPyre_Summit_EventScript_AfterItAll
	setflag FLAG_TEMP_11
	goto_if_eq VAR_MT_VOR_STATE, 6, MtPyre_Summit_EventScript_EverybodyWaits
	goto_if_eq VAR_MT_VOR_STATE, 5, MtPyre_Summit_EventScript_BackUp
	clearflag FLAG_TEMP_14
	call_if_ge VAR_MT_VOR_STATE, 3, MtPyre_Summit_EventScript_TheyMadeRoom
	goto_if_eq VAR_MT_VOR_STATE, 4, MtPyre_Summit_EventScript_StoneIsAlone
	clearflag FLAG_TEMP_13
	end

MtPyre_Summit_EventScript_AfterItAll::
	setweather WEATHER_SUNNY
	call MtPyre_Summit_EventScript_SetUpRegiHome
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_ShowNameStone
MtPyre_Summit_EventScript_JustTheOldPeople::
	setflag FLAG_TEMP_12
	end

MtPyre_Summit_EventScript_ShowNameStone::
	clearflag FLAG_TEMP_18
	return

MtPyre_Summit_EventScript_TheyMadeRoom::
	setobjectxyperm LOCALID_MT_VOR_RICHARDS, 21, 18
	setobjectxyperm LOCALID_MT_VOR_JAMES, 25, 18
	return

MtPyre_Summit_EventScript_StoneIsAlone::
	setvar VAR_TEMP_2, 1
	end

MtPyre_Summit_EventScript_BackUp::
	setweather WEATHER_FOG_HORIZONTAL
	setobjectxyperm LOCALID_MT_VOR_JAMES, 24, 12
	setobjectxyperm LOCALID_MT_VOR_RICHARDS, 25, 7
	setobjectmovementtype LOCALID_MT_VOR_JAMES, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_MT_VOR_RICHARDS, MOVEMENT_TYPE_FACE_DOWN
	end

MtPyre_Summit_EventScript_EverybodyWaits::
	setweather WEATHER_FOG_HORIZONTAL
	setflag FLAG_TEMP_12
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_ShowNameStone
	end

MtPyre_Summit_OnFrame:
	map_script_2 VAR_MT_VOR_STATE, 5, MtPyre_Summit_EventScript_WalkBackUp
	.2byte 0

@ ------------------------------------------------------------------ JAMES and DR. RICHARDS
MtPyre_Summit_EventScript_FoundThem::
	lockall
	playse SE_PIN
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_MT_VOR_RICHARDS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Summit_Text_FoundHim, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_ComeCloser
	waitmovement 0
	msgbox MtPyre_Summit_Text_ALeftNote, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox MtPyre_Summit_Text_ScaredToGo, MSGBOX_DEFAULT
	msgbox MtPyre_Summit_Text_SkullOnTheStairs, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_MT_VOR_RICHARDS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_SayHi, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Summit_Text_AllThePotions, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox MtPyre_Summit_Text_GoodPlaceToSave, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_JAMES, MtPyre_Summit_Movement_JamesMakesRoom
	applymovement LOCALID_MT_VOR_RICHARDS, MtPyre_Summit_Movement_RichardsMakesRoom
	waitmovement 0
	copyobjectxytoperm LOCALID_MT_VOR_JAMES
	copyobjectxytoperm LOCALID_MT_VOR_RICHARDS
	setvar VAR_MT_VOR_STATE, 3
	releaseall
	end

MtPyre_Summit_EventScript_James::
	lock
	faceplayer
	msgbox MtPyre_Summit_Text_JamesHeal, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	call_if_eq VAR_MT_VOR_STATE, 6, MtPyre_Summit_EventScript_JamesReady
	call_if_lt VAR_MT_VOR_STATE, 6, MtPyre_Summit_EventScript_JamesGoodLuck
	release
	end

MtPyre_Summit_EventScript_JamesReady::
	msgbox MtPyre_Summit_Text_JamesReady, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_JamesGoodLuck::
	msgbox MtPyre_Summit_Text_JamesGoodLuck, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_Richards::
	lock
	faceplayer
	switch VAR_MT_VOR_STATE
	case 4, MtPyre_Summit_EventScript_RichardsSayNo
	case 6, MtPyre_Summit_EventScript_RichardsPolite
	msgbox MtPyre_Summit_Text_RichardsThisOneAsks, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_RichardsSayNo::
	msgbox MtPyre_Summit_Text_RichardsSayNo, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_RichardsPolite::
	msgbox MtPyre_Summit_Text_RichardsPolite, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ SCHMIDT, what is left of him
MtPyre_Summit_EventScript_SchmidtAgain::
	msgbox MtPyre_Summit_Text_SchmidtAgain, MSGBOX_DEFAULT
	goto MtPyre_Summit_EventScript_SchmidtFight

MtPyre_Summit_EventScript_Schmidt::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	goto_if_set FLAG_HEARD_SCHMIDT, MtPyre_Summit_EventScript_SchmidtAgain
	setflag FLAG_HEARD_SCHMIDT
	msgbox MtPyre_Summit_Text_SchmidtWelcome, MSGBOX_DEFAULT
	msgbox MtPyre_Summit_Text_SchmidtSenseOfHumor, MSGBOX_DEFAULT
	closemessage
	delay 40
	playbgm MUS_ENCOUNTER_SUSPICIOUS, FALSE
	msgbox MtPyre_Summit_Text_SchmidtNobodyWalksPast, MSGBOX_DEFAULT
MtPyre_Summit_EventScript_SchmidtFight::
	trainerbattle_no_intro TRAINER_GRUNT_MT_PYRE_4, MtPyre_Summit_Text_SchmidtDefeat
	setvar VAR_MT_VOR_STATE, 4
	delay 30
	msgbox MtPyre_Summit_Text_TellHimAboutTheCoin, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox MtPyre_Summit_Text_SchmidtTheCoin, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox MtPyre_Summit_Text_SchmidtTheGift, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_MT_VOR_SCHMIDT
	fadescreen FADE_FROM_WHITE
	delay 20
	msgbox MtPyre_Summit_Text_SchmidtGone, MSGBOX_DEFAULT
	setvar VAR_TEMP_2, 1
	releaseall
	end

@ ------------------------------------------------------------------ the question
MtPyre_Summit_EventScript_StoneWakesUp::
	lockall
	setvar VAR_TEMP_2, 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox MtPyre_Summit_Text_StoneFace, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MOONLIGHT
	turnobject LOCALID_MT_VOR_STONE_HEAD, DIR_WEST
	delay 50
	goto MtPyre_Summit_EventScript_TheQuestion
	end

MtPyre_Summit_EventScript_StoneHead::
	lockall
	playse SE_M_MOONLIGHT
	turnobject LOCALID_MT_VOR_STONE_HEAD, DIR_WEST
	setvar VAR_TEMP_2, 0
	delay 30
MtPyre_Summit_EventScript_TheQuestion::
	special FindUnevolvedRegimon
	call_if_eq VAR_RESULT, LONELY_REGIMON_HERE, MtPyre_Summit_EventScript_NotFinished
	call_if_eq VAR_RESULT, LONELY_REGIMON_IN_PC, MtPyre_Summit_EventScript_LeftInTheDark
	msgbox MtPyre_Summit_Text_WhatWouldYouGiveUp, MSGBOX_DEFAULT
MtPyre_Summit_EventScript_AskAgain::
	message MtPyre_Summit_Text_TheRules
	waitmessage
	dynmultichoice 18, 5, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, MtPyre_Summit_Text_OptionPokemon, MtPyre_Summit_Text_OptionNothing, MtPyre_Summit_Text_OptionNotYet
	switch VAR_RESULT
	case 0, MtPyre_Summit_EventScript_GiveSomebodyUp
	case 1, MtPyre_Summit_EventScript_GiveNothingUp
	msgbox MtPyre_Summit_Text_ItWaits, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_MT_VOR_STONE_HEAD, DIR_SOUTH
	releaseall
	end

@ ---- somebody you love
MtPyre_Summit_EventScript_GiveSomebodyUp::
	msgbox MtPyre_Summit_Text_Who, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	special ChoosePartyMon
	waitstate
	special CheckGiftForTheStone
	lockall
	switch VAR_RESULT
	case GIFT_CANCELLED, MtPyre_Summit_EventScript_AskAgain
	case GIFT_EGG, MtPyre_Summit_EventScript_AnEgg
	case GIFT_REGIMON, MtPyre_Summit_EventScript_Regimon
	case GIFT_TOO_FEW_LEFT, MtPyre_Summit_EventScript_TooFewLeft
	case GIFT_NOT_MISSED, MtPyre_Summit_EventScript_NotMissed
	msgbox MtPyre_Summit_Text_ItSaysTheName, MSGBOX_DEFAULT
	msgbox MtPyre_Summit_Text_GiveUpThisOne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_AskAgain
	message MtPyre_Summit_Text_NotEverAgain
	waitmessage
	@ this can't be undone, so the arrow starts on NO
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, gText_Yes, gText_No
	goto_if_ne VAR_RESULT, 0, MtPyre_Summit_EventScript_AskAgain
	closemessage
	fadeoutbgm 3
	delay 60
	msgbox MtPyre_Summit_Text_OpenTheBall, MSGBOX_DEFAULT
	closemessage
	special GiveUpChosenMon
	special BufferGivenUpMon
	copyvar VAR_0x8009, VAR_RESULT
	playmoncry VAR_0x8009, CRY_MODE_NORMAL
	waitmoncry
	delay 40
	msgbox MtPyre_Summit_Text_ItLooksBack, MSGBOX_DEFAULT
	closemessage
	delay 30
	setvar VAR_0x8004, STONE_GLOW_SOUL
	setvar VAR_0x8005, LOCALID_MT_VOR_STONE_HEAD
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	playmoncry VAR_0x8009, CRY_MODE_NORMAL
	delay 20
	fadescreenspeed FADE_TO_WHITE, 4
	waitmoncry
	setflag FLAG_PAID_THE_STONE
	setvar VAR_MT_VOR_STATE, 5
	delay 60
	fadescreen FADE_TO_BLACK
	delay 90
	warpsilent MAP_MT_VOR_STILL_WATER, 8, 8
	waitstate
	releaseall
	end

MtPyre_Summit_EventScript_NotFinished::
	msgbox MtPyre_Summit_Text_NotFinished, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_LeftInTheDark::
	msgbox MtPyre_Summit_Text_LeftInTheDark, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_AnEgg::
	msgbox MtPyre_Summit_Text_AnEgg, MSGBOX_DEFAULT
	goto MtPyre_Summit_EventScript_AskAgain
	end

MtPyre_Summit_EventScript_Regimon::
	msgbox MtPyre_Summit_Text_AlreadyMadeOfUs, MSGBOX_DEFAULT
	goto MtPyre_Summit_EventScript_AskAgain
	end

MtPyre_Summit_EventScript_TooFewLeft::
	msgbox MtPyre_Summit_Text_TooFewLeft, MSGBOX_DEFAULT
	goto MtPyre_Summit_EventScript_AskAgain
	end

MtPyre_Summit_EventScript_NotMissed::
	msgbox MtPyre_Summit_Text_NotMissed, MSGBOX_DEFAULT
	goto MtPyre_Summit_EventScript_AskAgain
	end

@ ---- nobody. It has never heard that one
MtPyre_Summit_EventScript_GiveNothingUp::
	msgbox MtPyre_Summit_Text_Nothing, MSGBOX_DEFAULT
	closemessage
	playse SE_ICE_CRACK
	turnobject LOCALID_MT_VOR_STONE_HEAD, DIR_EAST
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	call MtPyre_Summit_EventScript_BackToTheMiddle
	fadeoutbgm 1
	delay 20
	setvar VAR_0x8005, SPECIES_REGISOUL
	special ShowRegiTrueForm
	waitstate
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_REGISOUL, 60
	createmon 1, 0, SPECIES_REGISOUL, 60, abilityNum=0, hpIv=15, atkIv=15, defIv=15, speedIv=15, spAtkIv=15, spDefIv=15, move1=MOVE_SHADOW_CLAW, move2=MOVE_ROCK_SLIDE, move3=MOVE_FIRE_PUNCH, move4=MOVE_WILL_O_WISP
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtPyre_Summit_EventScript_BeatRegisoul
	turnobject LOCALID_MT_VOR_STONE_HEAD, DIR_SOUTH
	releaseall
	end

MtPyre_Summit_EventScript_BeatRegisoul::
	lockall
	showobjectat LOCALID_MT_VOR_STONE_HEAD, MAP_MT_PYRE_SUMMIT
	turnobject LOCALID_MT_VOR_STONE_HEAD, DIR_NORTH
	delay 40
	msgbox MtPyre_Summit_Text_NobodySaidNo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FLAME_WHEEL2
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_MT_VOR_STONE_HEAD
	fadescreen FADE_FROM_WHITE
	delay 20
	msgbox MtPyre_Summit_Text_StoneLeftBehind, MSGBOX_DEFAULT
	giveitem ITEM_SOUL_STONE
	msgbox MtPyre_Summit_Text_SixOutOfSix, MSGBOX_DEFAULT
	closemessage
	call MtPyre_Summit_EventScript_BackToTheMiddle
	@ JAMES and DR. RICHARDS run up the stairs
	removeobject LOCALID_MT_VOR_JAMES
	removeobject LOCALID_MT_VOR_RICHARDS
	setobjectxyperm LOCALID_MT_VOR_RICHARDS, 24, 12
	setobjectxyperm LOCALID_MT_VOR_JAMES, 24, 13
	clearflag FLAG_TEMP_12
	addobject LOCALID_MT_VOR_RICHARDS
	addobject LOCALID_MT_VOR_JAMES
	applymovement LOCALID_MT_VOR_RICHARDS, MtPyre_Summit_Movement_RichardsRunsUp
	applymovement LOCALID_MT_VOR_JAMES, MtPyre_Summit_Movement_JamesRunsUp
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_JamesSawTheFire, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_MT_VOR_RICHARDS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto MtPyre_Summit_EventScript_HeComes
	end

@ Wherever you were standing, end up on (23, 8), looking at the altar
MtPyre_Summit_EventScript_BackToTheMiddle::
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	call_if_eq VAR_TEMP_4, 5, MtPyre_Summit_EventScript_BackDown1
	call_if_le VAR_TEMP_4, 6, MtPyre_Summit_EventScript_BackDown2
	call_if_eq VAR_TEMP_3, 22, MtPyre_Summit_EventScript_BackRight
	call_if_eq VAR_TEMP_3, 24, MtPyre_Summit_EventScript_BackLeft
	return

MtPyre_Summit_EventScript_BackDown1::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_BackDown1
	waitmovement 0
	return

MtPyre_Summit_EventScript_BackDown2::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_BackDown2
	waitmovement 0
	return

MtPyre_Summit_EventScript_BackRight::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_BackRight
	waitmovement 0
	return

MtPyre_Summit_EventScript_BackLeft::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_BackLeft
	waitmovement 0
	return

@ You paid for it, and you are coming back up from the water with JAMES
MtPyre_Summit_EventScript_WalkBackUp::
	lockall
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_WalkUp4
	applymovement LOCALID_MT_VOR_JAMES, MtPyre_Summit_Movement_WalkUp4
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_RichardsYouPaid, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_MT_VOR_RICHARDS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto MtPyre_Summit_EventScript_HeComes
	end

@ ------------------------------------------------------------------ the fog makes room, and there is more mountain than there was
MtPyre_Summit_EventScript_HeComes::
	setvar VAR_MT_VOR_STATE, 5
	fadeoutbgm 2
	delay 50
	setweather WEATHER_NONE
	doweather
	delay 60
	msgbox MtPyre_Summit_Text_FogMakesRoom, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_WalkUp2
	applymovement LOCALID_MT_VOR_JAMES, MtPyre_Summit_Movement_WalkUp2
	waitmovement 0
	fadescreen FADE_TO_BLACK
	warpsilent MAP_MT_VOR_PATH_END, 9, 13
	waitstate
	releaseall
	end

@ They are all up there already, and HE is waiting
MtPyre_Summit_EventScript_MoreStairs::
	lockall
	playse SE_EXIT
	warpsilent MAP_MT_VOR_PATH_END, 9, 14
	waitstate
	releaseall
	end

MtPyre_Summit_Movement_WalkUp2:
	walk_up
	walk_up
	step_end

MtPyre_Summit_EventScript_NameStone::
	lockall
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_NameStone, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ ------------------------------------------------------------------ the two old people. They only know the legend of the stone that asks a question
MtPyre_Summit_EventScript_OldMan::
	lock
	faceplayer
	goto_if_ge VAR_MT_VOR_STATE, 7, MtPyre_Summit_EventScript_OldManAfter
	msgbox MtPyre_Summit_Text_WillYouHearOutMyTale, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_OldManTale
	call_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_DeclineOldManTale
	release
	end

MtPyre_Summit_EventScript_OldManTale::
	msgbox MtPyre_Summit_Text_StoneTale, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_DeclineOldManTale::
	msgbox MtPyre_Summit_Text_WellThatTooIsFine, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_OldManAfter::
	goto_if_unset FLAG_TEMP_1B, MtPyre_Summit_EventScript_OldManWithRegisoul
	msgbox MtPyre_Summit_Text_GoodKindOfQuiet, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_OldLadyAfter::
	goto_if_unset FLAG_TEMP_1B, MtPyre_Summit_EventScript_OldLadyWithRegisoul
	goto_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_OldLadyFlowers
	msgbox MtPyre_Summit_Text_SomebodySaidNo, MSGBOX_NPC
	end

MtPyre_Summit_EventScript_OldLadyFlowers::
	msgbox MtPyre_Summit_Text_FlowersByIt, MSGBOX_NPC
	end

MtPyre_Summit_EventScript_OldLady::
	goto_if_ge VAR_MT_VOR_STATE, 7, MtPyre_Summit_EventScript_OldLadyAfter
	msgbox MtPyre_Summit_Text_SomebodyAtTheEdge, MSGBOX_NPC
	end

MtPyre_Summit_Movement_ComeCloser:
	walk_up
	walk_up
	step_end

MtPyre_Summit_Movement_JamesMakesRoom:
	walk_right
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_RichardsMakesRoom:
	walk_left
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_RichardsRunsUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_JamesRunsUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_NucleaRunsUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_MoraRunsUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_up
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_BackDown1:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

MtPyre_Summit_Movement_BackDown2:
	lock_facing_direction
	walk_down
	walk_down
	unlock_facing_direction
	step_end

MtPyre_Summit_Movement_BackRight:
	walk_right
	walk_in_place_faster_up
	step_end

MtPyre_Summit_Movement_BackLeft:
	walk_left
	walk_in_place_faster_up
	step_end

MtPyre_Summit_Movement_WalkUp4:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

MtPyre_Summit_Movement_OneSlowStepDown:
	walk_slow_down
	step_end

MtPyre_Summit_Movement_JamesStepsUp:
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_JamesStepsBack:
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

MtPyre_Summit_Movement_InFrontFromLeft:
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

MtPyre_Summit_Movement_InFrontFromRight:
	walk_down
	walk_left
	walk_in_place_faster_up
	step_end

MtPyre_Summit_Movement_StoneFliesNorthWest:
	walk_diag_northwest
	walk_diag_northwest
	walk_diag_northwest
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

MtPyre_Summit_Movement_StoneFliesNorth:
	walk_up
	walk_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

MtPyre_Summit_Movement_StoneFliesNorthEast:
	walk_diag_northeast
	walk_diag_northeast
	walk_diag_northeast
	walk_diag_northeast
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

MtPyre_Summit_Movement_StoneFliesWest:
	walk_left
	walk_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	set_invisible
	step_end

MtPyre_Summit_Movement_StoneFliesEast:
	walk_diag_northeast
	walk_diag_northeast
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	set_invisible
	step_end

MtPyre_Summit_Movement_SoulStoneComesToYou:
	walk_slow_down
	walk_slow_down
	walk_slow_right
	walk_slow_down
	step_end

MtPyre_Summit_Movement_SoulStoneGoesHome:
	walk_slow_up
	walk_up
	walk_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

MtPyre_Summit_Movement_HeLeaves:
	walk_in_place_faster_up
	delay_16
	delay_16
	walk_slow_up
	set_invisible
	step_end

MtPyre_Summit_Movement_RichardsToGauntlet:
	walk_up
	walk_left
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_RichardsToYou:
	walk_left
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Text_WillYouHearOutMyTale:
	.string "MT. VOR is where we say goodbye. To\n"
	.string "POKéMON. To people, too, sometimes.\p"
	.string "There's an old story about this\n"
	.string "mountain. It isn't a happy one.\p"
	.string "Do you want to hear it?$"

MtPyre_Summit_Text_StoneTale:
	.string "They say a stone sleeps inside MT. VOR.\p"
	.string "It isn't the strongest one. It isn't the\n"
	.string "brightest. But it's the only one that\l"
	.string "asks a question.\p"
	.string "“What would you give up?”\p"
	.string "A lot of people have climbed up here to\n"
	.string "answer it.\p"
	.string "Every one of them walked back down\n"
	.string "alone.$"

MtPyre_Summit_Text_WellThatTooIsFine:
	.string "That's smart. Some stories want\n"
	.string "something back.$"

MtPyre_Summit_Text_SomebodyAtTheEdge:
	.string "Somebody was sitting at the edge last\n"
	.string "night. I said good evening.\p"
	.string "He said, “Is it?” and he didn't turn\n"
	.string "around.\p"
	.string "There's only one path up here, dear. I\n"
	.string "was standing on it.$"

MtPyre_Summit_Text_GoodKindOfQuiet:
	.string "It's quiet up here now.\p"
	.string "It was always quiet. But this is the\n"
	.string "GOOD kind.$"

MtPyre_Summit_Text_SomebodySaidNo:
	.string "The stone that asked a question isn't\n"
	.string "asking anymore. Somebody told it no, I\l"
	.string "heard.\p"
	.string "Good for them, dear. Somebody should\n"
	.string "have done that YEARS ago.$"

MtPyre_Summit_Text_FlowersByIt:
	.string "There's a little stone over there with a\n"
	.string "name on it. Somebody must have loved\l"
	.string "that one very much.\p"
	.string "I put some flowers by it. I hope that's\n"
	.string "all right, dear.$"

MtPyre_Summit_Text_FoundHim:
	.string "JAMES: {PLAYER}! Up here! I found him!\n"
	.string "He's FINE!\p"
	.string "DR. RICHARDS: I'm not fine. I'm stuck.$"

MtPyre_Summit_Text_ALeftNote:
	.string "DR. RICHARDS: I left a note, {PLAYER}. It\n"
	.string "said don't follow me.\p"
	.string "JAMES: The note was about SOUP!\p"
	.string "DR. RICHARDS: It's good soup.$"

MtPyre_Summit_Text_ScaredToGo:
	.string "DR. RICHARDS: …I've sent you after\n"
	.string "every one of those stones. I always\l"
	.string "had a reason why it couldn't be me.\p"
	.string "DR. RICHARDS: The real reason is that I\n"
	.string "was scared. So I came up here to do the\l"
	.string "last one myself.\p"
	.string "DR. RICHARDS: I got as far as these\n"
	.string "stairs.$"

MtPyre_Summit_Text_SkullOnTheStairs:
	.string "DR. RICHARDS: SCHMIDT is up there. He's\n"
	.string "been standing in front of the stone all\l"
	.string "day. He hasn't touched it once.\p"
	.string "DR. RICHARDS: I asked him why. He\n"
	.string "laughed until I went away.$"

MtPyre_Summit_Text_SayHi:
	.string "JAMES: Oh! Some guy with a really big\n"
	.string "chair says hi.\p"
	.string "DR. RICHARDS: Which guy?\p"
	.string "JAMES: He said you wouldn't know. “Not\n"
	.string "yet.”\p"
	.string "DR. RICHARDS: That's… not a comforting\n"
	.string "thing to be told.$"

MtPyre_Summit_Text_AllThePotions:
	.string "JAMES: Okay. HE isn't here yet, so we've\n"
	.string "got time. Hold still, {PLAYER}.\p"
	.string "JAMES: I bought POTIONS. I bought ALL\n"
	.string "the POTIONS.$"

MtPyre_Summit_Text_GoodPlaceToSave:
	.string "JAMES: There. I've got about forty left,\n"
	.string "so come back whenever you need them.\p"
	.string "JAMES: Also, this would be a really good\n"
	.string "place to save.\p"
	.string "JAMES: …I don't know why I said that. It\n"
	.string "just felt right.$"

MtPyre_Summit_Text_JamesHeal:
	.string "JAMES: Come here. Let me see everybody.$"

MtPyre_Summit_Text_JamesGoodLuck:
	.string "JAMES: Good as new. Go on. We're right\n"
	.string "behind you.$"

MtPyre_Summit_Text_JamesReady:
	.string "JAMES: Good as new. Talk to HIM when\n"
	.string "you're ready. We only bring three each,\l"
	.string "so pick your best three.\p"
	.string "JAMES: And save first. I still don't\n"
	.string "know why I keep saying that.$"

MtPyre_Summit_Text_RichardsThisOneAsks:
	.string "DR. RICHARDS: The other five stones\n"
	.string "each DO something. The sixth one is\l"
	.string "different.\p"
	.string "DR. RICHARDS: It ASKS you something.$"

MtPyre_Summit_Text_RichardsSayNo:
	.string "DR. RICHARDS: Listen to me, {PLAYER}.\n"
	.string "Whatever that thing asks you for,\l"
	.string "you're allowed to say no.\p"
	.string "DR. RICHARDS: Nobody ever tells people\n"
	.string "that part.$"

MtPyre_Summit_Text_RichardsPolite:
	.string "DR. RICHARDS: I've read every book\n"
	.string "there is about HIM. Not one of them\l"
	.string "said that he'd be POLITE.$"

MtPyre_Summit_Text_SchmidtWelcome:
	.string "???: Welcome, {PLAYER} of BROOKLET\n"
	.string "TOWN. Eight TROPHIES. Five stones. One\l"
	.string "good friend.\p"
	.string "???: Forgive me. You don't know me\n"
	.string "without my manners.\p"
	.string "SCHMIDT: I was a LEADER once. I had a\n"
	.string "STRONGHOLD. I had a face.$"

MtPyre_Summit_Text_SchmidtSenseOfHumor:
	.string "SCHMIDT: I held up my CUBE, and I told\n"
	.string "it to take me to the stones. It has a\l"
	.string "sense of humor. It brought me HERE.\p"
	.string "SCHMIDT: I can see the stone. I can\n"
	.string "explain it to people. I can never have\l"
	.string "it.\p"
	.string "SCHMIDT: It asks you for somebody you\n"
	.string "love. I looked, child. I looked\l"
	.string "everywhere.\p"
	.string "SCHMIDT: I have nothing that it wants.$"

MtPyre_Summit_Text_SchmidtNobodyWalksPast:
	.string "SCHMIDT: So this is what I am now. A\n"
	.string "sign on a mountain. I'm supposed to\l"
	.string "show other people the way up.\p"
	.string "SCHMIDT: I find that I don't care to.\p"
	.string "SCHMIDT: If I can't have it, NOBODY\n"
	.string "walks past me!$"

MtPyre_Summit_Text_SchmidtAgain:
	.string "SCHMIDT: You came back. Nobody ever\n"
	.string "comes back.\p"
	.string "SCHMIDT: It's almost nice to have\n"
	.string "visitors. NOBODY walks past me!$"

MtPyre_Summit_Text_SchmidtDefeat:
	.string "…Ah. So it still burns.\n"
	.string "I wasn't sure.$"

MtPyre_Summit_Text_TellHimAboutTheCoin:
	.string "You tell SCHMIDT what MAGNUS asked you\n"
	.string "to tell him.\p"
	.string "That he moved the coin.$"

MtPyre_Summit_Text_SchmidtTheCoin:
	.string "SCHMIDT: … … …\p"
	.string "SCHMIDT: Did he.\p"
	.string "SCHMIDT: I always knew that he could. I\n"
	.string "was only ever wrong about why.$"

MtPyre_Summit_Text_SchmidtTheGift:
	.string "SCHMIDT: Go up, then. I'll do my job.\n"
	.string "Listen carefully.\p"
	.string "SCHMIDT: It will ask you what you would\n"
	.string "give up. It doesn't mean a THING. It\l"
	.string "means a SOMEBODY. And it doesn't give\l"
	.string "them back.\p"
	.string "SCHMIDT: The ones who say yes walk\n"
	.string "down with a stone. The ones who say no\l"
	.string "have to fight it for one.\p"
	.string "SCHMIDT: Nobody has ever won that way.\n"
	.string "But then, nobody else ever got this far\l"
	.string "with friends.$"

MtPyre_Summit_Text_SchmidtGone:
	.string "The blue light goes out.\p"
	.string "There's nobody there. There's only an\n"
	.string "old hood, and then there isn't even\l"
	.string "that.$"

MtPyre_Summit_Text_StoneFace:
	.string "There's a huge stone face at the edge\n"
	.string "of the mountain. You thought it was\l"
	.string "part of the rock.$"

MtPyre_Summit_Text_WhatWouldYouGiveUp:
	.string "It doesn't have a mouth. You hear it\n"
	.string "anyway.\p"
	.string "“WHAT WOULD YOU GIVE UP?”$"

MtPyre_Summit_Text_TheRules:
	.string "If you give up a POKéMON, it's gone for\n"
	.string "good. If you give up nothing, you'll\l"
	.string "have to fight for the stone.$"

MtPyre_Summit_Text_OptionPokemon:
	.string "A POKéMON$"

MtPyre_Summit_Text_OptionNothing:
	.string "NOTHING$"

MtPyre_Summit_Text_OptionNotYet:
	.string "NOT YET$"

MtPyre_Summit_Text_ItWaits:
	.string "“I HAVE WAITED LONGER THAN THIS.”$"

MtPyre_Summit_Text_Who:
	.string "“WHO?”$"

MtPyre_Summit_Text_ItSaysTheName:
	.string "“{STR_VAR_1}.”\p"
	.string "It already knows the name.$"

MtPyre_Summit_Text_GiveUpThisOne:
	.string "Give up {STR_VAR_1}?$"

MtPyre_Summit_Text_NotEverAgain:
	.string "{STR_VAR_1} won't be in a BOX. It won't\n"
	.string "come back later. This is goodbye.\p"
	.string "Are you sure?$"

MtPyre_Summit_Text_OpenTheBall:
	.string "You open the POKéBALL.$"

MtPyre_Summit_Text_ItLooksBack:
	.string "{STR_VAR_1} walks up to the stone face,\n"
	.string "and sits down next to it.\p"
	.string "Then it looks back at you. It isn't\n"
	.string "scared. It just wants to know that\l"
	.string "you're still there.\p"
	.string "You are.$"

MtPyre_Summit_Text_NotFinished:
	.string "It looks past you, at {STR_VAR_1}.\p"
	.string "“THAT ONE IS STILL EMPTY. IT IS WAITING\n"
	.string "FOR A SOUL. SOMEBODY WOULD HAVE TO\l"
	.string "GIVE IT ONE.”$"

MtPyre_Summit_Text_LeftInTheDark:
	.string "“ONE OF MINE IS IN A BOX, IN THE DARK.\n"
	.string "IT IS STILL EMPTY. I COULD FILL IT, IF\l"
	.string "IT WERE HERE. AND IF YOU PAID.”$"

MtPyre_Summit_Text_AnEgg:
	.string "“IT HASN'T EVEN MET YOU YET.”$"

MtPyre_Summit_Text_AlreadyMadeOfUs:
	.string "“THAT ONE IS MADE OF US. YOU CAN'T GIVE\n"
	.string "ME WHAT IS MINE.”$"

MtPyre_Summit_Text_TooFewLeft:
	.string "“YOU WILL NEED SOMEBODY WITH YOU\n"
	.string "AFTERWARDS.”\p"
	.string "You need at least three other POKéMON\n"
	.string "with you.$"

MtPyre_Summit_Text_NotMissed:
	.string "“{STR_VAR_1}? YOU HAVEN'T KNOWN IT\n"
	.string "LONG ENOUGH TO MISS IT.”$"

MtPyre_Summit_Text_Nothing:
	.string "“NOTHING?”\p"
	.string "… … …\p"
	.string "“THEN WHY DID YOU CLIMB?”$"

MtPyre_Summit_Text_NobodySaidNo:
	.string "The fire goes low. REGISOUL sits down\n"
	.string "on the grass, like somebody who has\l"
	.string "been standing for a very long time.\p"
	.string "“EVERYBODY ALWAYS SAYS YES.”\p"
	.string "“I WAS SO TIRED OF YES.”$"

MtPyre_Summit_Text_StoneLeftBehind:
	.string "The big stone face is gone. Something\n"
	.string "small and orange is lying in the grass.$"

MtPyre_Summit_Text_SixOutOfSix:
	.string "The sixth stone is warm, like a hand.\p"
	.string "That's all six.$"

MtPyre_Summit_Text_JamesSawTheFire:
	.string "JAMES: {PLAYER}! We saw the FIRE! Are\n"
	.string "you okay? Did it ask you? What did you\l"
	.string "SAY?\p"
	.string "JAMES: You said NO? You can just say\n"
	.string "NO?\p"
	.string "DR. RICHARDS: Apparently you can.$"

MtPyre_Summit_Text_RichardsYouPaid:
	.string "DR. RICHARDS: {PLAYER}. …You paid it.\p"
	.string "DR. RICHARDS: I would have tried to\n"
	.string "stop you. I don't know if I would have\l"
	.string "been right.\p"
	.string "DR. RICHARDS: I'm so sorry. I should\n"
	.string "have been the one to climb these\l"
	.string "stairs.$"

MtPyre_Summit_Text_FogMakesRoom:
	.string "All at once, the fog is gone.\p"
	.string "It doesn't blow away. It makes room.\p"
	.string "Behind the stone there are more stairs.\n"
	.string "They weren't there before.$"

MtPyre_Summit_Text_AllThatWay:
	.string "???: You walked the whole way up.\p"
	.string "???: I could hear you coming. You\n"
	.string "stopped, more than once, so that\l"
	.string "nobody would be left behind.\p"
	.string "???: I noticed that.$"

MtPyre_Summit_Text_NotThatKindOfDay:
	.string "???: Look down there a moment, before\n"
	.string "we begin. I always do.\p"
	.string "???: Every one of those lights is\n"
	.string "somebody sitting down to supper.$"

MtPyre_Summit_Text_JamesThatsHim:
	.string "JAMES: {PLAYER}. That's HIM. That's…\n"
	.string "HIM.$"

MtPyre_Summit_Text_SayMyName:
	.string "???: You can say my name, JAMES. The\n"
	.string "whispering was never my idea.\p"
	.string "THANATOS: THANATOS. There. Nothing\n"
	.string "happened.\p"
	.string "THANATOS: People go quiet around the\n"
	.string "things they don't want to understand.\p"
	.string "JAMES: …How does he know MY name?\p"
	.string "THANATOS: You carried my orders for a\n"
	.string "while. You didn't choose to.\p"
	.string "THANATOS: I learn the name of\n"
	.string "everybody I owe.$"

MtPyre_Summit_Text_WhatDoYouWant:
	.string "DR. RICHARDS: What do you WANT them\n"
	.string "for? All six?\p"
	.string "THANATOS: My world was green, DOCTOR.\n"
	.string "We had so much of everything that\l"
	.string "nobody ever counted it.\p"
	.string "THANATOS: I counted it.$"

MtPyre_Summit_Text_JustEven:
	.string "THANATOS: Half of us could have lived. I\n"
	.string "stood in the square with my numbers,\l"
	.string "and they told me that I was cruel.\p"
	.string "THANATOS: They were kind, all of them.\n"
	.string "They were kind right up to the end.$"

MtPyre_Summit_Text_Hunger:
	.string "THANATOS: Do you know what hunger\n"
	.string "sounds like? It's loud, at first.\p"
	.string "THANATOS: Then one morning it is quiet.\n"
	.string "And you lie there, and you are grateful\l"
	.string "for the quiet.\p"
	.string "THANATOS: Until you understand it.$"

MtPyre_Summit_Text_Half:
	.string "THANATOS: So. Half. The good and the\n"
	.string "bad, the rich and the poor. Nobody\l"
	.string "chooses, so nobody is to blame.\p"
	.string "DR. RICHARDS: YOU would be to blame.\p"
	.string "THANATOS: Yes.\p"
	.string "THANATOS: Somebody has to be. I\n"
	.string "thought it should be somebody who\l"
	.string "could carry it.$"

MtPyre_Summit_Text_Planted:
	.string "DR. RICHARDS: You had all of that in one\n"
	.string "hand. And you never thought of\l"
	.string "PLANTING something?\p"
	.string "THANATOS: … … …\p"
	.string "THANATOS: People have shouted at me\n"
	.string "for a very long time. Nobody ever asked\l"
	.string "me that.\p"
	.string "THANATOS: I'll think about it.\n"
	.string "Afterwards.$"

MtPyre_Summit_Text_ThankYou:
	.string "THANATOS: {STR_VAR_1}.\p"
	.string "THANATOS: Thank you.\p"
	.string "THANATOS: They will tell you that it\n"
	.string "gets lighter. It doesn't. You get\l"
	.string "stronger. It isn't the same thing.\p"
	.string "JAMES: Don't you talk like you two are\n"
	.string "the SAME.\p"
	.string "THANATOS: We aren't. {PLAYER} is allowed\n"
	.string "to be sorry.$"

MtPyre_Summit_Text_YourChance:
	.string "THANATOS: When I close it, it's done.\p"
	.string "THANATOS: You'll want to stop me. In\n"
	.string "your place, I would want to be given\l"
	.string "the chance.\p"
	.string "THANATOS: So get ready. The sun will\n"
	.string "wait for us.$"

MtPyre_Summit_Text_NotGoingToBeMe:
	.string "MORA: It isn't going to be me.$"

MtPyre_Summit_Text_ThisChildMadeSure:
	.string "THANATOS: No, MORA. Not today. This\n"
	.string "child saw to that.$"

MtPyre_Summit_Text_WhatWasItsName:
	.string "THANATOS: I came here to pay for it,\n"
	.string "{PLAYER}. I had been getting ready\l"
	.string "for years.\p"
	.string "THANATOS: And then I felt somebody\n"
	.string "else do it first.\p"
	.string "THANATOS: Would you tell me the name?$"

MtPyre_Summit_Text_IMeantItToBe:
	.string "THANATOS: It was going to be you, MORA.\n"
	.string "I won't insult you by saying it wasn't.\p"
	.string "THANATOS: The stone asks for what you\n"
	.string "love. My list is two names long.$"

MtPyre_Summit_Text_YouSaidNo:
	.string "THANATOS: And you, {PLAYER}. It asked\n"
	.string "you, and you told it no.\p"
	.string "THANATOS: All those years of people\n"
	.string "climbing up here, and we only ever\l"
	.string "argued about the price.$"

MtPyre_Summit_Text_MayI:
	.string "THANATOS: May I?$"

MtPyre_Summit_Text_BagIsLighter:
	.string "Your BAG is lighter. You never saw him\n"
	.string "move.\p"
	.string "All six stones are in his hand. He puts\n"
	.string "them in one by one. He's very careful\l"
	.string "with them.$"

MtPyre_Summit_Text_StaysDark:
	.string "He puts the orange one in last. It\n"
	.string "stays dark.\p"
	.string "THANATOS: …No. It won't know me. It\n"
	.string "belongs to the one who did the grieving.\p"
	.string "THANATOS: Five, then. Five will be\n"
	.string "slower. I'm in no hurry.$"

MtPyre_Summit_Text_ItWantsToBePaid:
	.string "He puts the orange one in last. It\n"
	.string "stays dark.\p"
	.string "THANATOS: It gave itself to you. It\n"
	.string "won't do that for me.\p"
	.string "THANATOS: …I know. I know what\n"
	.string "you want.$"

MtPyre_Summit_Text_TheDayIFoundYou:
	.string "THANATOS: You both ran from me. I was\n"
	.string "angry for an hour. Then I was glad.\p"
	.string "THANATOS: That was how I found out\n"
	.string "what this would cost.\p"
	.string "THANATOS: Take the day I found them.\n"
	.string "And the day after it. Take every one\l"
	.string "of them.\p"
	.string "NUCLEA: FATHER. Don't.$"

MtPyre_Summit_Text_Father:
	.string "MORA: …FATHER?$"

MtPyre_Summit_Text_HaveWeMet:
	.string "THANATOS: I'm sorry, young lady. Have we\n"
	.string "met?$"

MtPyre_Summit_Text_HeDoesntKnowUs:
	.string "NUCLEA: He doesn't know us. MORA, he\n"
	.string "doesn't KNOW us.\p"
	.string "MORA: …I know. I heard him.$"

MtPyre_Summit_Text_CloseThisHand:
	.string "THANATOS: There.\p"
	.string "THANATOS: It's strange. You carry a\n"
	.string "thing your whole life. And when you get\l"
	.string "there, you are only standing on a hill,\l"
	.string "with a tired hand.$"

MtPyre_Summit_Text_IsThatAllowed:
	.string "JAMES: He's… he's WAITING for us? Is\n"
	.string "that ALLOWED?\p"
	.string "JAMES: Okay. Okay! We can do this. Talk\n"
	.string "to me if you need POTIONS.\p"
	.string "JAMES: And then we go and get him. You\n"
	.string "and me.$"

MtPyre_Summit_Text_MoraPaid:
	.string "MORA: You paid what he wouldn't let\n"
	.string "himself pay. I saw his face. He's\l"
	.string "jealous of you.\p"
	.string "MORA: Don't ever let anybody be proud\n"
	.string "of that.$"

MtPyre_Summit_Text_MoraRefused:
	.string "MORA: He taught me to read. He taught\n"
	.string "me to walk without making a sound.\p"
	.string "MORA: Now I'm the only one of us who\n"
	.string "knows that.$"

MtPyre_Summit_Text_Nuclea:
	.string "NUCLEA: Hit him for me. My arm is still\n"
	.string "warm from hitting you.$"

MtPyre_Summit_Text_NameStone:
	.string "“{STR_VAR_1}”\p"
	.string "That's JAMES's handwriting. He got the\n"
	.string "spelling right.$"

MtPyre_Summit_Text_AreYouReady:
	.string "THANATOS: Are you ready?$"

MtPyre_Summit_Text_TakeYourTime:
	.string "THANATOS: Then take your time. Nobody\n"
	.string "should be hurried into a thing like this.$"

MtPyre_Summit_Text_LastStop:
	.string "JAMES: I'm with you, {PLAYER}. All the\n"
	.string "way to the last stop.$"

MtPyre_Summit_Text_ChooseThree:
	.string "Choose three POKéMON. JAMES brings\n"
	.string "three of his own.$"

MtPyre_Summit_Text_ThanatosDefeat:
	.string "…Ah.\n"
	.string "So there was another answer.$"

MtPyre_Summit_Text_NeverLostBefore:
	.string "THANATOS: … … …\p"
	.string "THANATOS: I was sure. I want you to\n"
	.string "know that. I would never have done any\l"
	.string "of it if I had not been sure.\p"
	.string "JAMES: That's the scary part.\p"
	.string "THANATOS: Yes. I'm beginning to think\n"
	.string "so too.$"

MtPyre_Summit_Text_GetBack:
	.string "A crack runs across the gauntlet.\p"
	.string "DR. RICHARDS: Get back! It can't hold\n"
	.string "them!$"

MtPyre_Summit_Text_ItIsWarm:
	.string "The orange one stops in front of you.\n"
	.string "It's warm.$"

MtPyre_Summit_Text_ThenItGoes:
	.string "{STR_VAR_1} sounds happy.\p"
	.string "Then the light goes after the others.$"

MtPyre_Summit_Text_ItLooksAtYou:
	.string "The orange one stops in front of you.\n"
	.string "You can tell it's looking at you.\p"
	.string "“NO,” it says. It sounds like it's been\n"
	.string "practicing.\p"
	.string "Then it goes after the others.$"

MtPyre_Summit_Text_TheyreGoingHome:
	.string "DR. RICHARDS: They're going home. All\n"
	.string "six. Back to the places where they were\l"
	.string "sleeping.\p"
	.string "DR. RICHARDS: Nobody's going to be able\n"
	.string "to wear them again. Not like that.$"

MtPyre_Summit_Text_StillLoud:
	.string "THANATOS: All those lights. And all\n"
	.string "that noise.$"

MtPyre_Summit_Text_ListenToIt:
	.string "THANATOS: …Listen to it, though.\p"
	.string "THANATOS: It doesn't sound hungry.\p"
	.string "JAMES: That's just supper. It always\n"
	.string "sounds like that.\p"
	.string "THANATOS: Does it?\p"
	.string "THANATOS: I never stayed for supper.$"

MtPyre_Summit_Text_GoodbyePaid:
	.string "THANATOS: MORA. NUCLEA. I told you that\n"
	.string "only one of you could be the best.\p"
	.string "THANATOS: That was a lie. I didn't know\n"
	.string "how to love two things at once, so I\l"
	.string "made it a contest.\p"
	.string "NUCLEA: Don't come back.\p"
	.string "THANATOS: No.\p"
	.string "THANATOS: DOCTOR. I'm going to find out\n"
	.string "if anything still grows there.$"

MtPyre_Summit_Text_KindEyes:
	.string "THANATOS: You have kind eyes, young\n"
	.string "lady. Somebody must have raised you\l"
	.string "well.$"

MtPyre_Summit_Text_IHadASister:
	.string "MORA: …No. But I had a sister.$"

MtPyre_Summit_Text_SomewhereGreen:
	.string "THANATOS: That's good. Keep her.\p"
	.string "THANATOS: Somebody asked me something\n"
	.string "today, about planting. I think it was\l"
	.string "important.\p"
	.string "THANATOS: I'd like to go and find out if\n"
	.string "anything still grows there.$"

MtPyre_Summit_Text_WhatDoWeDoNow:
	.string "NUCLEA: What do we do now?\p"
	.string "MORA: Whatever we want.\p"
	.string "NUCLEA: …I don't know how to do that.\p"
	.string "MORA: Me neither. We could start with\n"
	.string "breakfast.$"

MtPyre_Summit_Text_KeepThis:
	.string "DR. RICHARDS: {PLAYER}. I think this\n"
	.string "should go with you.$"

MtPyre_Summit_Text_RatherItWasYou:
	.string "DR. RICHARDS: It's broken. But a broken\n"
	.string "thing always makes somebody want to\l"
	.string "fix it.\p"
	.string "DR. RICHARDS: I'd sleep better if I knew\n"
	.string "it was with you.$"

MtPyre_Summit_Text_DidWeWin:
	.string "JAMES: So… is that it? Did we win?\p"
	.string "DR. RICHARDS: I think we did.\p"
	.string "JAMES: We WON! {PLAYER}! We did it! We\n"
	.string "actually DID it!\p"
	.string "JAMES: …I have so much to tell my mom.$"

MtPyre_Summit_Text_Soup:
	.string "DR. RICHARDS: The LEAGUE has been\n"
	.string "calling me all day. They have a\l"
	.string "CHAMPION, and they can't find anybody\l"
	.string "to write down.\p"
	.string "DR. RICHARDS: We'd better go and tell\n"
	.string "them your name.\p"
	.string "JAMES: And after that?\p"
	.string "DR. RICHARDS: After that, there's soup.$"

@ ------------------------------------------------------------------ after the story: the REGI is back, and this time it can be caught
MtPyre_Summit_EventScript_SetUpRegiHome::
	goto_if_eq VAR_POST_GAME_STATE, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_REGISOUL, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1B
	return

MtPyre_Summit_EventScript_OldManWithRegisoul::
	msgbox MtPyre_Summit_Text_Home_Scarf, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_OldLadyWithRegisoul::
	msgbox MtPyre_Summit_Text_Home_Company, MSGBOX_NPC
	end

MtPyre_Summit_EventScript_Regisoul::
	lock
	faceplayer
	setvar VAR_0x8004, STONE_GLOW_SOUL
	setvar VAR_0x8005, LOCALID_MT_VOR_REGISOUL
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	goto_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_RegisoulHasSomebody
	msgbox MtPyre_Summit_Text_Home_YouSaidNo, MSGBOX_DEFAULT
	closemessage
	goto MtPyre_Summit_EventScript_RegiHomeFight
	end

MtPyre_Summit_EventScript_RegisoulHasSomebody::
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_Home_FarAway, MSGBOX_DEFAULT
	closemessage
	delay 60
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_Home_WhatTheySaw, MSGBOX_DEFAULT
	closemessage
	goto MtPyre_Summit_EventScript_RegiHomeFight
	end

@ Only if you gave somebody up
MtPyre_Summit_EventScript_NameStoneIsWarm::
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_Home_NameStoneIsWarm, MSGBOX_DEFAULT
	return

MtPyre_Summit_Text_Home_Scarf:
	.string "It came home on the same night as the\n"
	.string "stones. It just sat down next to us.\p"
	.string "My wife knitted it a scarf. It burned\n"
	.string "the scarf.\p"
	.string "It felt TERRIBLE about it.$"


MtPyre_Summit_Text_Home_Company:
	.string "Are you taking it with you, dear? Oh,\n"
	.string "good. Good.\p"
	.string "It shouldn't have to sit up here with\n"
	.string "only us old people to talk to.$"


MtPyre_Summit_Text_Home_YouSaidNo:
	.string "REGISOUL burns quietly. It's nice and\n"
	.string "warm up here now.\p"
	.string "It knows who you are. You're the one\n"
	.string "who said no.\p"
	.string "Nobody ever said no before. It has been\n"
	.string "thinking about that every day.\p"
	.string "It gets up. It wants to know what that\n"
	.string "feels like!$"


MtPyre_Summit_Text_Home_FarAway:
	.string "REGISOUL burns quietly. It's nice and\n"
	.string "warm up here now.\p"
	.string "It knows who you are. Something moves,\n"
	.string "deep down in the fire.\p"
	.string "…You can hear {STR_VAR_1}.\p"
	.string "It's very far away. It doesn't sound\n"
	.string "sad at all.$"


MtPyre_Summit_Text_Home_WhatTheySaw:
	.string "REGISOUL gets up. {STR_VAR_1} must\n"
	.string "have told it a lot about you.\p"
	.string "It wants to see for itself!$"


MtPyre_Summit_Text_Home_NameStoneIsWarm:
	.string "The stone with {STR_VAR_1}'s name on it\n"
	.string "is warm. It stays warm.$"


MtPyre_Summit_EventScript_RegiHomeFight::
	waitse
	setvar VAR_0x8004, SPECIES_REGISOUL
	special RegiRoars
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGISOUL, 65
	@ Its own signature move, and nothing that takes you down with it
	createmon 1, 0, SPECIES_REGISOUL, 65, move1=MOVE_SOUL_FLARE, move2=MOVE_STONE_EDGE, move3=MOVE_BODY_PRESS, move4=MOVE_STEALTH_ROCK
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MtPyre_Summit_EventScript_CaughtRegi
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtPyre_Summit_EventScript_RegiFainted
	msgbox MtPyre_Summit_Text_Home_RegiStays, MSGBOX_DEFAULT
	releaseall
	end

MtPyre_Summit_EventScript_CaughtRegi::
	setflag FLAG_CAUGHT_REGISOUL
	setflag FLAG_TEMP_1B
	@ The stone's colour goes with it
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox MtPyre_Summit_Text_Home_CaughtRegi, MSGBOX_DEFAULT
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_NameStoneIsWarm
	call PostGame_EventScript_CountRegis
	releaseall
	end

@ It isn't gone. It is back the next time you come in
MtPyre_Summit_EventScript_RegiFainted::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_MT_VOR_REGISOUL
	fadescreen FADE_FROM_WHITE
	msgbox MtPyre_Summit_Text_Home_RegiFainted, MSGBOX_DEFAULT
	releaseall
	end

MtPyre_Summit_Text_Home_CaughtRegi:
	.string "The orange light goes down the\n"
	.string "mountain with you, like a sunset.\p"
	.string "REGISOUL is as warm as a cup of tea.$"


MtPyre_Summit_Text_Home_RegiFainted:
	.string "REGISOUL burned down to one little\n"
	.string "flame.\p"
	.string "The old lady puts a bit of wood on it.\n"
	.string "It'll be back.$"


MtPyre_Summit_Text_Home_RegiStays:
	.string "REGISOUL sits back down.\p"
	.string "It leaves a warm spot for you.$"
