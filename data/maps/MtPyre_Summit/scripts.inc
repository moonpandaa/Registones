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

@ TEMP_11 the two old people, 12 JAMES and DR. RICHARDS, 13 SCHMIDT, 14 the stone face, 15 the hole, 16 HIM,
@ 17 the sisters, 18 the stone with a name on it, 19 the six stones, 1A the gauntlet, 1B REGISOUL after the story
@ VAR_TEMP_2: 1 = the stone face will open its eyes when you come close
MtPyre_Summit_OnTransition:
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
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
	setweather WEATHER_NONE
	setobjectxyperm LOCALID_MT_VOR_JAMES, 24, 8
	setobjectxyperm LOCALID_MT_VOR_RICHARDS, 25, 7
	setobjectmovementtype LOCALID_MT_VOR_JAMES, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_MT_VOR_RICHARDS, MOVEMENT_TYPE_FACE_LEFT
	clearflag FLAG_TEMP_16
	clearflag FLAG_TEMP_17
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
	warpsilent MAP_ROUTE122, 23, 31
	waitstate
	releaseall
	end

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
	setvar VAR_0x8004, STONE_GLOW_SOUL
	setvar VAR_0x8005, LOCALID_MT_VOR_STONE_HEAD
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	playse SE_M_FLAME_WHEEL2
	turnobject LOCALID_MT_VOR_STONE_HEAD, DIR_NORTH
	delay 30
	waitse
	playmoncry SPECIES_REGISOUL, CRY_MODE_ENCOUNTER
	delay 40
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

@ ------------------------------------------------------------------ HIM
MtPyre_Summit_EventScript_HeComes::
	fadeoutbgm 2
	delay 50
	setweather WEATHER_NONE
	doweather
	delay 60
	msgbox MtPyre_Summit_Text_FogMakesRoom, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Common_Movement_WalkUp
	waitmovement 0
	playse SE_M_HYPER_BEAM2
	clearflag FLAG_TEMP_15
	addobject LOCALID_MT_VOR_HOLE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 18
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	delay 50
	setobjectxyperm LOCALID_MT_VOR_THANATOS, 23, 4
	clearflag FLAG_TEMP_16
	addobject LOCALID_MT_VOR_THANATOS
	applymovement LOCALID_MT_VOR_THANATOS, MtPyre_Summit_Movement_OneSlowStepDown
	waitmovement 0
	copyobjectxytoperm LOCALID_MT_VOR_THANATOS
	delay 20
	playse SE_M_SPIT_UP
	removeobject LOCALID_MT_VOR_HOLE
	delay 60
	playbgm MUS_SEALED_CHAMBER, FALSE
	msgbox MtPyre_Summit_Text_AllThatWay, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox MtPyre_Summit_Text_NotThatKindOfDay, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MtPyre_Summit_Text_JamesThatsHim, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox MtPyre_Summit_Text_SayMyName, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox MtPyre_Summit_Text_WhatDoYouWant, MSGBOX_DEFAULT
	msgbox MtPyre_Summit_Text_JustEven, MSGBOX_DEFAULT
	closemessage
	@ the sisters
	setobjectxyperm LOCALID_MT_VOR_SUMMIT_NUCLEA, 22, 12
	setobjectxyperm LOCALID_MT_VOR_SUMMIT_MORA, 22, 13
	clearflag FLAG_TEMP_17
	addobject LOCALID_MT_VOR_SUMMIT_NUCLEA
	addobject LOCALID_MT_VOR_SUMMIT_MORA
	applymovement LOCALID_MT_VOR_SUMMIT_NUCLEA, MtPyre_Summit_Movement_NucleaRunsUp
	applymovement LOCALID_MT_VOR_SUMMIT_MORA, MtPyre_Summit_Movement_MoraRunsUp
	waitmovement 0
	copyobjectxytoperm LOCALID_MT_VOR_SUMMIT_NUCLEA
	copyobjectxytoperm LOCALID_MT_VOR_SUMMIT_MORA
	copyobjectxytoperm LOCALID_MT_VOR_JAMES
	copyobjectxytoperm LOCALID_MT_VOR_RICHARDS
	msgbox MtPyre_Summit_Text_NotGoingToBeMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 40
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_WhatWasItsName
	call_if_unset FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_YouSaidNo
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	@ HE helps HIMSELF
	msgbox MtPyre_Summit_Text_MayI, MSGBOX_DEFAULT
	closemessage
	removeitem ITEM_POWER_STONE
	removeitem ITEM_SPACE_STONE
	removeitem ITEM_TIME_STONE
	removeitem ITEM_MIND_STONE
	removeitem ITEM_REALITY_STONE
	removeitem ITEM_SOUL_STONE
	setflag FLAG_GAUNTLET_HAS_STONES
	playse SE_M_TELEPORT
	delay 40
	msgbox MtPyre_Summit_Text_BagIsLighter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, STONE_GLOW_POWER
	call MtPyre_Summit_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_SPACE
	call MtPyre_Summit_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_TIME
	call MtPyre_Summit_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_MIND
	call MtPyre_Summit_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_REALITY
	call MtPyre_Summit_EventScript_StoneGoesIn
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_StaysDark
	call_if_unset FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_HePays
	delay 30
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Summit_Text_CloseThisHand, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CAMERA, Common_Movement_WalkDown
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_IsThatAllowed, MSGBOX_DEFAULT
	closemessage
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_ShowNameStone
	setvar VAR_MT_VOR_STATE, 6
	releaseall
	end

MtPyre_Summit_EventScript_StoneGoesIn::
	setvar VAR_0x8005, LOCALID_MT_VOR_THANATOS
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	return

MtPyre_Summit_EventScript_WhatWasItsName::
	msgbox MtPyre_Summit_Text_ThisChildMadeSure, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_WhatWasItsName, MSGBOX_DEFAULT
	closemessage
	return

MtPyre_Summit_EventScript_YouSaidNo::
	msgbox MtPyre_Summit_Text_IMeantItToBe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	msgbox MtPyre_Summit_Text_YouSaidNo, MSGBOX_DEFAULT
	closemessage
	return

MtPyre_Summit_EventScript_StaysDark::
	delay 40
	msgbox MtPyre_Summit_Text_StaysDark, MSGBOX_DEFAULT
	closemessage
	return

@ You refused, so HE has to pay for the stone HIMSELF
MtPyre_Summit_EventScript_HePays::
	delay 40
	msgbox MtPyre_Summit_Text_ItWantsToBePaid, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 40
	msgbox MtPyre_Summit_Text_TheDayIFoundYou, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	setvar VAR_0x8004, STONE_GLOW_SOUL
	call MtPyre_Summit_EventScript_StoneGoesIn
	delay 90
	msgbox MtPyre_Summit_Text_Father, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox MtPyre_Summit_Text_HaveWeMet, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox MtPyre_Summit_Text_HeDoesntKnowUs, MSGBOX_DEFAULT
	closemessage
	fadeinbgm 1
	return

MtPyre_Summit_EventScript_Mora::
	lock
	faceplayer
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_MoraPaid
	call_if_unset FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_MoraRefused
	release
	end

MtPyre_Summit_EventScript_MoraPaid::
	msgbox MtPyre_Summit_Text_MoraPaid, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_MoraRefused::
	msgbox MtPyre_Summit_Text_MoraRefused, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_Nuclea::
	msgbox MtPyre_Summit_Text_Nuclea, MSGBOX_NPC
	end

MtPyre_Summit_EventScript_NameStone::
	lockall
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_NameStone, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ ------------------------------------------------------------------ the last battle
MtPyre_Summit_EventScript_Thanatos::
	lockall
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	call_if_eq VAR_TEMP_3, 22, MtPyre_Summit_EventScript_InFrontFromLeft
	call_if_eq VAR_TEMP_3, 24, MtPyre_Summit_EventScript_InFrontFromRight
	msgbox MtPyre_Summit_Text_AreYouReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_TakeYourTime
	closemessage
	applymovement LOCALID_MT_VOR_JAMES, MtPyre_Summit_Movement_JamesStepsUp
	waitmovement 0
	msgbox MtPyre_Summit_Text_LastStop, MSGBOX_DEFAULT
	msgbox MtPyre_Summit_Text_ChooseThree, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_ne VAR_RESULT, 0, MtPyre_Summit_EventScript_LastBattle
	special LoadPlayerParty
	lockall
	applymovement LOCALID_MT_VOR_JAMES, MtPyre_Summit_Movement_JamesStepsBack
	waitmovement 0
MtPyre_Summit_EventScript_TakeYourTime::
	msgbox MtPyre_Summit_Text_TakeYourTime, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

MtPyre_Summit_EventScript_InFrontFromLeft::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_InFrontFromLeft
	waitmovement 0
	return

MtPyre_Summit_EventScript_InFrontFromRight::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_InFrontFromRight
	waitmovement 0
	return

MtPyre_Summit_EventScript_LastBattle::
	goto_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_LastBattlePaid
	switch VAR_STARTER_MON
	case 0, MtPyre_Summit_EventScript_RefusedArmarouge
	case 1, MtPyre_Summit_EventScript_RefusedEmpoleon
	case 2, MtPyre_Summit_EventScript_RefusedChesnaught
	end

MtPyre_Summit_EventScript_RefusedArmarouge::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_15, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_ARMAROUGE
	goto MtPyre_Summit_EventScript_AfterTheLastBattle
	end

MtPyre_Summit_EventScript_RefusedEmpoleon::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_15, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_EMPOLEON
	goto MtPyre_Summit_EventScript_AfterTheLastBattle
	end

MtPyre_Summit_EventScript_RefusedChesnaught::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_15, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_CHESNAUGHT
	goto MtPyre_Summit_EventScript_AfterTheLastBattle
	end

MtPyre_Summit_EventScript_LastBattlePaid::
	switch VAR_STARTER_MON
	case 0, MtPyre_Summit_EventScript_PaidArmarouge
	case 1, MtPyre_Summit_EventScript_PaidEmpoleon
	case 2, MtPyre_Summit_EventScript_PaidChesnaught
	end

MtPyre_Summit_EventScript_PaidArmarouge::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_14, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_ARMAROUGE
	goto MtPyre_Summit_EventScript_AfterTheLastBattle
	end

MtPyre_Summit_EventScript_PaidEmpoleon::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_14, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_EMPOLEON
	goto MtPyre_Summit_EventScript_AfterTheLastBattle
	end

MtPyre_Summit_EventScript_PaidChesnaught::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_14, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_CHESNAUGHT
	goto MtPyre_Summit_EventScript_AfterTheLastBattle
	end

MtPyre_Summit_EventScript_AfterTheLastBattle::
	switch VAR_RESULT
	case 1, MtPyre_Summit_EventScript_TheEnd
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

@ ------------------------------------------------------------------ the end
MtPyre_Summit_EventScript_TheEnd::
	lockall
	fadeoutbgm 1
	delay 60
	msgbox MtPyre_Summit_Text_NeverLostBefore, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_ICE_CRACK
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	delay 20
	msgbox MtPyre_Summit_Text_GetBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_BackDown2
	applymovement LOCALID_MT_VOR_JAMES, MtPyre_Summit_Movement_BackDown2
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Common_Movement_WalkUp
	waitmovement 0
	clearflag FLAG_TEMP_19
	playse SE_ICE_CRACK
	addobject LOCALID_MT_VOR_POWER_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_MT_VOR_POWER_STONE, MtPyre_Summit_Movement_StoneFliesNorthWest
	delay 44
	playse SE_ICE_CRACK
	addobject LOCALID_MT_VOR_SPACE_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_MT_VOR_SPACE_STONE, MtPyre_Summit_Movement_StoneFliesNorth
	delay 44
	playse SE_ICE_CRACK
	addobject LOCALID_MT_VOR_TIME_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_MT_VOR_TIME_STONE, MtPyre_Summit_Movement_StoneFliesNorthEast
	delay 44
	playse SE_ICE_CRACK
	addobject LOCALID_MT_VOR_MIND_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_MT_VOR_MIND_STONE, MtPyre_Summit_Movement_StoneFliesWest
	delay 44
	playse SE_ICE_CRACK
	addobject LOCALID_MT_VOR_REALITY_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_MT_VOR_REALITY_STONE, MtPyre_Summit_Movement_StoneFliesEast
	delay 44
	waitmovement 0
	removeobject LOCALID_MT_VOR_POWER_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_MT_VOR_SPACE_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_MT_VOR_TIME_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_MT_VOR_MIND_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_MT_VOR_REALITY_STONE
	clearflag FLAG_TEMP_19
	@ the last one is in no hurry
	playse SE_ICE_CRACK
	addobject LOCALID_MT_VOR_SOUL_STONE
	delay 20
	applymovement LOCALID_MT_VOR_SOUL_STONE, MtPyre_Summit_Movement_SoulStoneComesToYou
	waitmovement 0
	delay 40
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_YouHearIt
	call_if_unset FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_ItLooksAtYou
	playse SE_M_MORNING_SUN
	applymovement LOCALID_MT_VOR_SOUL_STONE, MtPyre_Summit_Movement_SoulStoneGoesHome
	waitmovement 0
	removeobject LOCALID_MT_VOR_SOUL_STONE
	clearflag FLAG_GAUNTLET_HAS_STONES
	delay 20
	@ the orange runs out of the mountain
	special DrainStoneHue
	waitstate
	setvar VAR_MT_VOR_STATE, 7
	setweather WEATHER_SUNNY
	doweather
	delay 40
	playbgm MUS_MT_PYRE_EXTERIOR, FALSE
	msgbox MtPyre_Summit_Text_TheyreGoingHome, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_M_STRENGTH
	clearflag FLAG_TEMP_1A
	addobject LOCALID_MT_VOR_GAUNTLET
	delay 40
	msgbox MtPyre_Summit_Text_StillLoud, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox MtPyre_Summit_Text_ListenToIt, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	call_if_set FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_GoodbyePaid
	call_if_unset FLAG_PAID_THE_STONE, MtPyre_Summit_EventScript_GoodbyeRefused
	delay 30
	playse SE_M_HYPER_BEAM2
	clearflag FLAG_TEMP_15
	addobject LOCALID_MT_VOR_HOLE
	delay 40
	applymovement LOCALID_MT_VOR_THANATOS, MtPyre_Summit_Movement_HeLeaves
	waitmovement 0
	removeobject LOCALID_MT_VOR_THANATOS
	delay 20
	playse SE_M_SPIT_UP
	removeobject LOCALID_MT_VOR_HOLE
	delay 80
	applymovement LOCALID_MT_VOR_SUMMIT_NUCLEA, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_WhatDoWeDoNow, MSGBOX_DEFAULT
	closemessage
	delay 20
	@ what HE left behind
	applymovement LOCALID_MT_VOR_RICHARDS, MtPyre_Summit_Movement_RichardsToGauntlet
	waitmovement 0
	delay 20
	playse SE_CLICK
	removeobject LOCALID_MT_VOR_GAUNTLET
	delay 20
	applymovement LOCALID_MT_VOR_RICHARDS, MtPyre_Summit_Movement_RichardsToYou
	waitmovement 0
	msgbox MtPyre_Summit_Text_KeepThis, MSGBOX_DEFAULT
	giveitem ITEM_BROKEN_GAUNTLET
	msgbox MtPyre_Summit_Text_RatherItWasYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Common_Movement_WalkDown
	waitmovement 0
	special RemoveCameraObject
	delay 30
	applymovement LOCALID_MT_VOR_JAMES, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_DidWeWin, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox MtPyre_Summit_Text_Soup, MSGBOX_DEFAULT
	closemessage
	delay 30
	call EverGrandeCity_HallOfFame_EventScript_SetGameClearFlags
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, MtPyre_Summit_EventScript_GameClearMale
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	goto MtPyre_Summit_EventScript_GameClear
	end

MtPyre_Summit_EventScript_GameClearMale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
MtPyre_Summit_EventScript_GameClear::
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	releaseall
	end

MtPyre_Summit_EventScript_YouHearIt::
	special BufferGivenUpMon
	copyvar VAR_0x8009, VAR_RESULT
	msgbox MtPyre_Summit_Text_ItIsWarm, MSGBOX_DEFAULT
	closemessage
	delay 30
	playmoncry VAR_0x8009, CRY_MODE_NORMAL
	waitmoncry
	delay 60
	msgbox MtPyre_Summit_Text_ThenItGoes, MSGBOX_DEFAULT
	closemessage
	return

MtPyre_Summit_EventScript_ItLooksAtYou::
	msgbox MtPyre_Summit_Text_ItLooksAtYou, MSGBOX_DEFAULT
	closemessage
	return

MtPyre_Summit_EventScript_GoodbyePaid::
	msgbox MtPyre_Summit_Text_GoodbyePaid, MSGBOX_DEFAULT
	closemessage
	return

MtPyre_Summit_EventScript_GoodbyeRefused::
	msgbox MtPyre_Summit_Text_KindEyes, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox MtPyre_Summit_Text_IHadASister, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_MT_VOR_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Summit_Text_SomewhereGreen, MSGBOX_DEFAULT
	closemessage
	return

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
	.string "each DO something. The SOUL STONE is\l"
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
	.string "GYM. I had a face.$"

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
	.string "The SOUL STONE is warm, like a hand.\p"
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
	.string "It doesn't blow away. It makes room.$"

MtPyre_Summit_Text_AllThatWay:
	.string "???: You climbed all that way. Thank\n"
	.string "you.\p"
	.string "???: Please, sit down if you're tired. I\n"
	.string "won't mind.$"

MtPyre_Summit_Text_NotThatKindOfDay:
	.string "???: No? You're right. It isn't that kind\n"
	.string "of day.$"

MtPyre_Summit_Text_JamesThatsHim:
	.string "JAMES: {PLAYER}. That's HIM. That's…\n"
	.string "HIM.$"

MtPyre_Summit_Text_SayMyName:
	.string "???: You can say my name, JAMES. It\n"
	.string "doesn't hurt anybody. I never asked\l"
	.string "them to whisper.\p"
	.string "THANATOS: I'm THANATOS.\p"
	.string "JAMES: …How does he know MY name?\p"
	.string "THANATOS: You worked for me. I know\n"
	.string "everybody who works for me.\p"
	.string "THANATOS: I'm sorry about IVORY. He was\n"
	.string "always too thorough.$"

MtPyre_Summit_Text_WhatDoYouWant:
	.string "DR. RICHARDS: What do you WANT them\n"
	.string "for? All six?\p"
	.string "THANATOS: My home was green. It was\n"
	.string "loud, too, like this one. Then there were\l"
	.string "too many of us, and not enough of\l"
	.string "anything else.\p"
	.string "THANATOS: And then, one day, there\n"
	.string "weren't any of us.$"

MtPyre_Summit_Text_JustEven:
	.string "THANATOS: I won't watch that twice. So:\n"
	.string "half. Half of everybody, everywhere.\l"
	.string "Nobody chooses who.\p"
	.string "THANATOS: It's the only fair thing\n"
	.string "anybody ever thought of.\p"
	.string "DR. RICHARDS: That isn't fair. That's\n"
	.string "only EVEN.\p"
	.string "THANATOS: … … …\p"
	.string "THANATOS: Nobody ever put it to me like\n"
	.string "that. I'll think about it afterwards.$"

MtPyre_Summit_Text_NotGoingToBeMe:
	.string "MORA: It isn't going to be me.$"

MtPyre_Summit_Text_ThisChildMadeSure:
	.string "THANATOS: No, MORA. This child made sure\n"
	.string "of that.$"

MtPyre_Summit_Text_WhatWasItsName:
	.string "THANATOS: I came here to pay for it,\n"
	.string "too, {PLAYER}. You got here first.\p"
	.string "THANATOS: What was its name?\p"
	.string "THANATOS: {STR_VAR_1}. That's a good\n"
	.string "name. I'll remember it.\p"
	.string "JAMES: Don't you say that name. Don't\n"
	.string "you DARE.\p"
	.string "THANATOS: …You're right. That was rude\n"
	.string "of me.$"

MtPyre_Summit_Text_IMeantItToBe:
	.string "THANATOS: No, MORA. It isn't.\p"
	.string "THANATOS: I meant it to be. I want to be\n"
	.string "honest about that.$"

MtPyre_Summit_Text_YouSaidNo:
	.string "THANATOS: You told it no, {PLAYER}, and\n"
	.string "it gave you the stone. I didn't know\l"
	.string "that you could do that.\p"
	.string "THANATOS: I never even thought to ask.$"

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
	.string "THANATOS: It won't answer me. …No. Of\n"
	.string "course not. You're the one who paid for\l"
	.string "it.\p"
	.string "THANATOS: Then five will have to do.$"

MtPyre_Summit_Text_ItWantsToBePaid:
	.string "He puts the orange one in last. It\n"
	.string "stays dark.\p"
	.string "THANATOS: You had to win it. I have to\n"
	.string "buy it. …I know. I know what you want.$"

MtPyre_Summit_Text_TheDayIFoundYou:
	.string "THANATOS: You both ran from me. I was\n"
	.string "angry for an hour. Then I was glad.\p"
	.string "THANATOS: That's how I knew what this\n"
	.string "would really cost.\p"
	.string "THANATOS: Take the day I found them.\n"
	.string "Take every day after that.\p"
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
	.string "THANATOS: There. It's heavier than I\n"
	.string "thought it would be.\p"
	.string "THANATOS: When I close this hand, it's\n"
	.string "done. If you want to stop me, you\l"
	.string "should be allowed to try.\p"
	.string "THANATOS: It's only fair. Get your\n"
	.string "POKéMON ready. I'll wait.$"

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
	.string "THANATOS: Take your time. I once waited\n"
	.string "eleven years for somebody to write\l"
	.string "back.$"

MtPyre_Summit_Text_LastStop:
	.string "JAMES: I'm with you, {PLAYER}. All the\n"
	.string "way to the last stop.$"

MtPyre_Summit_Text_ChooseThree:
	.string "Choose three POKéMON. JAMES brings\n"
	.string "three of his own.$"

MtPyre_Summit_Text_ThanatosDefeat:
	.string "…Oh.\n"
	.string "So that's what that's like.$"

MtPyre_Summit_Text_NeverLostBefore:
	.string "THANATOS: … … …\p"
	.string "THANATOS: I've never lost before. What\n"
	.string "happens now?\p"
	.string "JAMES: Um. Usually you give us some\n"
	.string "money.\p"
	.string "THANATOS: …I don't have any money.$"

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
	.string "THANATOS: All that way. And it's still so\n"
	.string "loud down there.$"

MtPyre_Summit_Text_ListenToIt:
	.string "THANATOS: …Listen to it, though.\p"
	.string "THANATOS: It doesn't sound hungry.\p"
	.string "JAMES: That's just people. And POKéMON.\n"
	.string "It's always like that.\p"
	.string "THANATOS: Is it?$"

MtPyre_Summit_Text_GoodbyePaid:
	.string "THANATOS: MORA. NUCLEA. I told you that\n"
	.string "only one of you could be the best.\p"
	.string "THANATOS: That was a lie. I just didn't\n"
	.string "know what to do with two.\p"
	.string "NUCLEA: Don't come back.\p"
	.string "THANATOS: No. I think I'd like to sit\n"
	.string "down now. Somewhere green.$"

MtPyre_Summit_Text_KindEyes:
	.string "THANATOS: You have kind eyes, young\n"
	.string "lady. Somebody must have raised you\l"
	.string "well.$"

MtPyre_Summit_Text_IHadASister:
	.string "MORA: …No. But I had a sister.$"

MtPyre_Summit_Text_SomewhereGreen:
	.string "THANATOS: That's good. Everybody\n"
	.string "should have somebody.\p"
	.string "THANATOS: I think I'd like to sit down\n"
	.string "now. Somewhere green.$"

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
	playmoncry SPECIES_REGISOUL, CRY_MODE_ENCOUNTER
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
