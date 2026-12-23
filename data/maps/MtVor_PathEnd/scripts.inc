@ Registones: the end of the path on MT. VOR, where HE comes out of the eclipse. Made by scripts/vor/scenes/install_arena.py
@ What they say and most of how they walk is still in MtPyre_Summit
MtVor_PathEnd_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtVor_PathEnd_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtVor_PathEnd_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, MtVor_PathEnd_OnWarp
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, MtVor_PathEnd_OnReturnToField
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtVor_PathEnd_OnFrame
	.byte 0

MtVor_PathEnd_OnResume:
	special StartPathEnd
	end

@ TEMP_15 the open eclipse, 16 HIM, 17 the sisters, 19 the six stones, 1A the gauntlet
MtVor_PathEnd_OnTransition:
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
	goto_if_eq VAR_MT_VOR_STATE, 6, MtVor_PathEnd_EventScript_EverybodyWaits
	end

MtVor_PathEnd_EventScript_EverybodyWaits::
	setobjectxyperm LOCALID_PATH_END_JAMES, 10, 9
	setobjectxyperm LOCALID_PATH_END_RICHARDS, 11, 8
	setobjectmovementtype LOCALID_PATH_END_RICHARDS, MOVEMENT_TYPE_FACE_LEFT
	clearflag FLAG_TEMP_16
	clearflag FLAG_TEMP_17
	end

MtVor_PathEnd_OnWarp:
	map_script_2 VAR_MT_VOR_STATE, 6, MtVor_PathEnd_OnReturnToField
	.2byte 0

MtVor_PathEnd_OnReturnToField:
	special SetHisGauntlet
	end

MtVor_PathEnd_OnFrame:
	map_script_2 VAR_MT_VOR_STATE, 5, MtVor_PathEnd_EventScript_HeComes
	.2byte 0

MtVor_PathEnd_EventScript_BackDown::
	lockall
	playse SE_EXIT
	warpsilent MAP_MT_PYRE_SUMMIT, 23, 8
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ HIM
MtVor_PathEnd_EventScript_HeComes::
	lockall
	delay 30
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_WalkUp4
	applymovement LOCALID_PATH_END_JAMES, MtPyre_Summit_Movement_WalkUp4
	applymovement LOCALID_PATH_END_RICHARDS, MtVor_PathEnd_Movement_RichardsKeepsUp
	waitmovement 0
	waitmovement LOCALID_PATH_END_RICHARDS
	applymovement LOCALID_PATH_END_RICHARDS, Common_Movement_WalkInPlaceFasterUp
	delay 30
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, MtVor_PathEnd_Movement_LookUp
	waitmovement 0
	delay 80
	@ the light goes out of the ring around the sun, and then a different light comes on
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	setvar VAR_0x8004, ECLIPSE_LIGHT_PORTAL
	setvar VAR_0x8005, FALSE
	special ChangeEclipseLight
	waitstate
	delay 20
	playse SE_M_HYPER_BEAM2
	clearflag FLAG_TEMP_15
	addobject LOCALID_PATH_END_PORTAL
	setvar VAR_0x8004, DIR_SOUTH
	special TurnPortal
	delay 100
	clearflag FLAG_TEMP_16
	addobject LOCALID_PATH_END_THANATOS
	special SetHisGauntlet
	special HeStepsOut
	waitstate
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	delay 70
	setvar VAR_0x8004, DIR_NORTH
	special TurnPortal
	playse SE_M_SPIT_UP
	delay 24
	removeobject LOCALID_PATH_END_PORTAL
	delay 30
	applymovement LOCALID_CAMERA, MtVor_PathEnd_Movement_LookDown
	waitmovement 0
	delay 60
	playbgm MUS_SEALED_CHAMBER, FALSE
	msgbox MtPyre_Summit_Text_AllThatWay, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox MtPyre_Summit_Text_NotThatKindOfDay, MSGBOX_DEFAULT
	closemessage
	delay 90
	applymovement LOCALID_PATH_END_JAMES, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MtPyre_Summit_Text_JamesThatsHim, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PATH_END_JAMES, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox MtPyre_Summit_Text_SayMyName, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox MtPyre_Summit_Text_WhatDoYouWant, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 40
	msgbox MtPyre_Summit_Text_Hunger, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox MtPyre_Summit_Text_JustEven, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 30
	msgbox MtPyre_Summit_Text_Half, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_PATH_END_RICHARDS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox MtPyre_Summit_Text_Planted, MSGBOX_DEFAULT
	closemessage
	delay 40
	@ the sisters
	setobjectxyperm LOCALID_PATH_END_NUCLEA, 8, 13
	setobjectxyperm LOCALID_PATH_END_MORA, 8, 14
	clearflag FLAG_TEMP_17
	addobject LOCALID_PATH_END_NUCLEA
	addobject LOCALID_PATH_END_MORA
	applymovement LOCALID_PATH_END_NUCLEA, MtPyre_Summit_Movement_NucleaRunsUp
	applymovement LOCALID_PATH_END_MORA, MtPyre_Summit_Movement_MoraRunsUp
	waitmovement 0
	copyobjectxytoperm LOCALID_PATH_END_NUCLEA
	copyobjectxytoperm LOCALID_PATH_END_MORA
	copyobjectxytoperm LOCALID_PATH_END_JAMES
	copyobjectxytoperm LOCALID_PATH_END_RICHARDS
	msgbox MtPyre_Summit_Text_NotGoingToBeMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 40
	call_if_set FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_WhatWasItsName
	call_if_unset FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_YouSaidNo
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterDown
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
	call MtVor_PathEnd_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_SPACE
	call MtVor_PathEnd_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_TIME
	call MtVor_PathEnd_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_MIND
	call MtVor_PathEnd_EventScript_StoneGoesIn
	setvar VAR_0x8004, STONE_GLOW_REALITY
	call MtVor_PathEnd_EventScript_StoneGoesIn
	call_if_set FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_StaysDark
	call_if_unset FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_HePays
	delay 30
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Summit_Text_CloseThisHand, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox MtPyre_Summit_Text_YourChance, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CAMERA, Common_Movement_WalkDown
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_PATH_END_JAMES, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_IsThatAllowed, MSGBOX_DEFAULT
	closemessage
	setvar VAR_MT_VOR_STATE, 6
	releaseall
	end

MtVor_PathEnd_EventScript_StoneGoesIn::
	setvar VAR_0x8005, TRUE
	special SetHisGauntletStone
	setvar VAR_0x8005, LOCALID_PATH_END_THANATOS
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	return

MtVor_PathEnd_EventScript_WhatWasItsName::
	msgbox MtPyre_Summit_Text_ThisChildMadeSure, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_WhatWasItsName, MSGBOX_DEFAULT
	closemessage
	delay 90
	special BufferGivenUpMon
	msgbox MtPyre_Summit_Text_ThankYou, MSGBOX_DEFAULT
	closemessage
	return

MtVor_PathEnd_EventScript_YouSaidNo::
	msgbox MtPyre_Summit_Text_IMeantItToBe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	msgbox MtPyre_Summit_Text_YouSaidNo, MSGBOX_DEFAULT
	closemessage
	return

MtVor_PathEnd_EventScript_StaysDark::
	delay 40
	msgbox MtPyre_Summit_Text_StaysDark, MSGBOX_DEFAULT
	closemessage
	return

@ You refused, so HE has to pay for the stone HIMSELF
MtVor_PathEnd_EventScript_HePays::
	delay 40
	msgbox MtPyre_Summit_Text_ItWantsToBePaid, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 40
	msgbox MtPyre_Summit_Text_TheDayIFoundYou, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	setvar VAR_0x8004, STONE_GLOW_SOUL
	call MtVor_PathEnd_EventScript_StoneGoesIn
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

MtVor_PathEnd_EventScript_Mora::
	lock
	faceplayer
	call_if_set FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_MoraPaid
	call_if_unset FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_MoraRefused
	release
	end

MtVor_PathEnd_EventScript_MoraPaid::
	msgbox MtPyre_Summit_Text_MoraPaid, MSGBOX_DEFAULT
	return

MtVor_PathEnd_EventScript_MoraRefused::
	msgbox MtPyre_Summit_Text_MoraRefused, MSGBOX_DEFAULT
	return

MtVor_PathEnd_EventScript_Nuclea::
	msgbox MtPyre_Summit_Text_Nuclea, MSGBOX_NPC
	end

@ ------------------------------------------------------------------ the last battle
MtVor_PathEnd_EventScript_Thanatos::
	lockall
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	call_if_eq VAR_TEMP_3, 8, MtVor_PathEnd_EventScript_InFrontFromLeft
	call_if_eq VAR_TEMP_3, 10, MtVor_PathEnd_EventScript_InFrontFromRight
	msgbox MtPyre_Summit_Text_AreYouReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtVor_PathEnd_EventScript_TakeYourTime
	closemessage
	applymovement LOCALID_PATH_END_JAMES, MtPyre_Summit_Movement_JamesStepsUp
	waitmovement 0
	msgbox MtPyre_Summit_Text_LastStop, MSGBOX_DEFAULT
	msgbox MtPyre_Summit_Text_ChooseThree, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_ne VAR_RESULT, 0, MtVor_PathEnd_EventScript_LastBattle
	special LoadPlayerParty
	lockall
	applymovement LOCALID_PATH_END_JAMES, MtPyre_Summit_Movement_JamesStepsBack
	waitmovement 0
MtVor_PathEnd_EventScript_TakeYourTime::
	msgbox MtPyre_Summit_Text_TakeYourTime, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

MtVor_PathEnd_EventScript_InFrontFromLeft::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_InFrontFromLeft
	waitmovement 0
	return

MtVor_PathEnd_EventScript_InFrontFromRight::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_InFrontFromRight
	waitmovement 0
	return

MtVor_PathEnd_EventScript_LastBattle::
	goto_if_set FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_LastBattlePaid
	switch VAR_STARTER_MON
	case 0, MtVor_PathEnd_EventScript_RefusedArmarouge
	case 1, MtVor_PathEnd_EventScript_RefusedEmpoleon
	case 2, MtVor_PathEnd_EventScript_RefusedChesnaught
	end

MtVor_PathEnd_EventScript_RefusedArmarouge::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_15, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_ARMAROUGE
	goto MtVor_PathEnd_EventScript_AfterTheLastBattle
	end

MtVor_PathEnd_EventScript_RefusedEmpoleon::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_15, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_EMPOLEON
	goto MtVor_PathEnd_EventScript_AfterTheLastBattle
	end

MtVor_PathEnd_EventScript_RefusedChesnaught::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_15, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_CHESNAUGHT
	goto MtVor_PathEnd_EventScript_AfterTheLastBattle
	end

MtVor_PathEnd_EventScript_LastBattlePaid::
	switch VAR_STARTER_MON
	case 0, MtVor_PathEnd_EventScript_PaidArmarouge
	case 1, MtVor_PathEnd_EventScript_PaidEmpoleon
	case 2, MtVor_PathEnd_EventScript_PaidChesnaught
	end

MtVor_PathEnd_EventScript_PaidArmarouge::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_14, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_ARMAROUGE
	goto MtVor_PathEnd_EventScript_AfterTheLastBattle
	end

MtVor_PathEnd_EventScript_PaidEmpoleon::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_14, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_EMPOLEON
	goto MtVor_PathEnd_EventScript_AfterTheLastBattle
	end

MtVor_PathEnd_EventScript_PaidChesnaught::
	multi_2_vs_1 TRAINER_GRUNT_MAGMA_HIDEOUT_14, MtPyre_Summit_Text_ThanatosDefeat, PARTNER_JAMES_FINAL_CHESNAUGHT
	goto MtVor_PathEnd_EventScript_AfterTheLastBattle
	end

MtVor_PathEnd_EventScript_AfterTheLastBattle::
	switch VAR_RESULT
	case 1, MtVor_PathEnd_EventScript_TheEnd
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

@ ------------------------------------------------------------------ the end
MtVor_PathEnd_EventScript_TheEnd::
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
	applymovement LOCALID_PATH_END_JAMES, MtPyre_Summit_Movement_BackDown2
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, MtVor_PathEnd_Movement_LookUpAgain
	waitmovement 0
	clearflag FLAG_TEMP_19
	playse SE_ICE_CRACK
	setvar VAR_0x8004, STONE_GLOW_POWER
	setvar VAR_0x8005, FALSE
	special SetHisGauntletStone
	addobject LOCALID_PATH_END_POWER_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_PATH_END_POWER_STONE, MtPyre_Summit_Movement_StoneFliesNorthWest
	delay 44
	playse SE_ICE_CRACK
	setvar VAR_0x8004, STONE_GLOW_SPACE
	setvar VAR_0x8005, FALSE
	special SetHisGauntletStone
	addobject LOCALID_PATH_END_SPACE_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_PATH_END_SPACE_STONE, MtPyre_Summit_Movement_StoneFliesNorth
	delay 44
	playse SE_ICE_CRACK
	setvar VAR_0x8004, STONE_GLOW_TIME
	setvar VAR_0x8005, FALSE
	special SetHisGauntletStone
	addobject LOCALID_PATH_END_TIME_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_PATH_END_TIME_STONE, MtPyre_Summit_Movement_StoneFliesNorthEast
	delay 44
	playse SE_ICE_CRACK
	setvar VAR_0x8004, STONE_GLOW_MIND
	setvar VAR_0x8005, FALSE
	special SetHisGauntletStone
	addobject LOCALID_PATH_END_MIND_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_PATH_END_MIND_STONE, MtPyre_Summit_Movement_StoneFliesWest
	delay 44
	playse SE_ICE_CRACK
	setvar VAR_0x8004, STONE_GLOW_REALITY
	setvar VAR_0x8005, FALSE
	special SetHisGauntletStone
	addobject LOCALID_PATH_END_REALITY_STONE
	delay 8
	playse SE_M_MORNING_SUN
	applymovement LOCALID_PATH_END_REALITY_STONE, MtPyre_Summit_Movement_StoneFliesEast
	delay 44
	waitmovement 0
	removeobject LOCALID_PATH_END_POWER_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_PATH_END_SPACE_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_PATH_END_TIME_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_PATH_END_MIND_STONE
	clearflag FLAG_TEMP_19
	removeobject LOCALID_PATH_END_REALITY_STONE
	clearflag FLAG_TEMP_19
	@ the last one is in no hurry
	playse SE_ICE_CRACK
	setvar VAR_0x8004, STONE_GLOW_SOUL
	setvar VAR_0x8005, FALSE
	special SetHisGauntletStone
	addobject LOCALID_PATH_END_SOUL_STONE
	delay 20
	applymovement LOCALID_PATH_END_SOUL_STONE, MtVor_PathEnd_Movement_SoulStoneComesToYou
	waitmovement 0
	delay 40
	call_if_set FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_YouHearIt
	call_if_unset FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_ItLooksAtYou
	playse SE_M_MORNING_SUN
	applymovement LOCALID_PATH_END_SOUL_STONE, MtPyre_Summit_Movement_SoulStoneGoesHome
	waitmovement 0
	removeobject LOCALID_PATH_END_SOUL_STONE
	clearflag FLAG_GAUNTLET_HAS_STONES
	delay 20
	@ and the sun comes back
	playse SE_M_MORNING_SUN
	fadescreenspeed FADE_TO_WHITE, 3
	setvar VAR_0x8004, ECLIPSE_LIGHT_MORNING
	setvar VAR_0x8005, TRUE
	special ChangeEclipseLight
	setvar VAR_MT_VOR_STATE, 7
	delay 40
	fadescreenspeed FADE_FROM_WHITE, 3
	delay 40
	playbgm MUS_MT_PYRE_EXTERIOR, FALSE
	msgbox MtPyre_Summit_Text_TheyreGoingHome, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_M_STRENGTH
	clearflag FLAG_TEMP_1A
	addobject LOCALID_PATH_END_GAUNTLET
	delay 40
	msgbox MtPyre_Summit_Text_StillLoud, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox MtPyre_Summit_Text_ListenToIt, MSGBOX_DEFAULT
	closemessage
	delay 90
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	call_if_set FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_GoodbyePaid
	call_if_unset FLAG_PAID_THE_STONE, MtVor_PathEnd_EventScript_GoodbyeRefused
	delay 30
	applymovement LOCALID_CAMERA, MtVor_PathEnd_Movement_LookUpAgain
	waitmovement 0
	playse SE_M_HYPER_BEAM2
	clearflag FLAG_TEMP_15
	addobject LOCALID_PATH_END_PORTAL
	setvar VAR_0x8004, DIR_SOUTH
	special TurnPortal
	delay 60
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 40
	special HeStepsBack
	waitstate
	removeobject LOCALID_PATH_END_THANATOS
	delay 30
	setvar VAR_0x8004, DIR_NORTH
	special TurnPortal
	playse SE_M_SPIT_UP
	delay 24
	removeobject LOCALID_PATH_END_PORTAL
	delay 80
	applymovement LOCALID_CAMERA, MtVor_PathEnd_Movement_LookDown
	waitmovement 0
	applymovement LOCALID_PATH_END_NUCLEA, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Summit_Text_WhatDoWeDoNow, MSGBOX_DEFAULT
	closemessage
	delay 20
	@ what HE left behind
	applymovement LOCALID_PATH_END_RICHARDS, MtPyre_Summit_Movement_RichardsToGauntlet
	waitmovement 0
	delay 20
	playse SE_CLICK
	removeobject LOCALID_PATH_END_GAUNTLET
	delay 20
	applymovement LOCALID_PATH_END_RICHARDS, MtPyre_Summit_Movement_RichardsToYou
	waitmovement 0
	msgbox MtPyre_Summit_Text_KeepThis, MSGBOX_DEFAULT
	giveitem ITEM_BROKEN_GAUNTLET
	msgbox MtPyre_Summit_Text_RatherItWasYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, MtVor_PathEnd_Movement_LookDown
	waitmovement 0
	special RemoveCameraObject
	delay 30
	applymovement LOCALID_PATH_END_JAMES, Common_Movement_WalkInPlaceFasterLeft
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
	goto_if_eq VAR_RESULT, MALE, MtVor_PathEnd_EventScript_GameClearMale
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
	goto MtVor_PathEnd_EventScript_GameClear
	end

MtVor_PathEnd_EventScript_GameClearMale::
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
MtVor_PathEnd_EventScript_GameClear::
	fadescreenspeed FADE_TO_BLACK, 24
	special GameClear
	releaseall
	end

MtVor_PathEnd_EventScript_YouHearIt::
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

MtVor_PathEnd_EventScript_ItLooksAtYou::
	msgbox MtPyre_Summit_Text_ItLooksAtYou, MSGBOX_DEFAULT
	closemessage
	return

MtVor_PathEnd_EventScript_GoodbyePaid::
	msgbox MtPyre_Summit_Text_GoodbyePaid, MSGBOX_DEFAULT
	closemessage
	return

MtVor_PathEnd_EventScript_GoodbyeRefused::
	msgbox MtPyre_Summit_Text_KindEyes, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox MtPyre_Summit_Text_IHadASister, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_PATH_END_THANATOS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Summit_Text_SomewhereGreen, MSGBOX_DEFAULT
	closemessage
	return

MtVor_PathEnd_Movement_LookUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

MtVor_PathEnd_Movement_LookDown:
	walk_down
	walk_down
	walk_down
	step_end

MtVor_PathEnd_Movement_RichardsKeepsUp:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

MtVor_PathEnd_Movement_LookUpAgain:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

MtVor_PathEnd_Movement_SoulStoneComesToYou:
	walk_slow_down
	walk_slow_down
	walk_slow_left
	walk_slow_down
	step_end
