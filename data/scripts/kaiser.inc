@ Registones: act 3, KAISER VICTOR's TITAN and the end. Made by scripts/post/victor/install_d.py (words in words.py). The sky and the people: src/westville.c, src/field_control_avatar.c
Kaiser_EventScript_Folk0::
	msgbox Kaiser_Text_F0, MSGBOX_NPC
	end

Kaiser_EventScript_Folk1::
	msgbox Kaiser_Text_F1, MSGBOX_NPC
	end

Kaiser_EventScript_Folk2::
	msgbox Kaiser_Text_F2, MSGBOX_NPC
	end

Kaiser_EventScript_Folk3::
	msgbox Kaiser_Text_F3, MSGBOX_NPC
	end

Kaiser_EventScript_Folk4::
	msgbox Kaiser_Text_F4, MSGBOX_NPC
	end

Kaiser_EventScript_Folk5::
	msgbox Kaiser_Text_F5, MSGBOX_NPC
	end

Kaiser_EventScript_Folk6::
	msgbox Kaiser_Text_F6, MSGBOX_NPC
	end

Kaiser_EventScript_Folk7::
	msgbox Kaiser_Text_F7, MSGBOX_NPC
	end

Kaiser_EventScript_Folk8::
	msgbox Kaiser_Text_F8, MSGBOX_NPC
	end

Kaiser_EventScript_Folk9::
	msgbox Kaiser_Text_F9, MSGBOX_NPC
	end

@ ------------------------------------------------------------------ BROOKLET TOWN: TEMP_1A the statue, DR. BRUSE and MAGNUS, 1B WADE, 1C everybody at supper, 1D VICTOR and the fence
Kaiser_EventScript_SetUpTown::
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	setflag FLAG_TEMP_1C
	setflag FLAG_TEMP_1D
	goto_if_lt VAR_POST_GAME_STATE, 35, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 40, Kaiser_EventScript_SetUpTownAfter
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_11
	setobjectxyperm LOCALID_PARTY_FAT_MAN, 17, 11
	setobjectxyperm LOCALID_PARTY_BOY, 16, 13
	goto_if_eq VAR_POST_GAME_STATE, 39, Kaiser_EventScript_SetUpSupper
	clearflag FLAG_TEMP_1A
	clearflag FLAG_TEMP_1B
	goto_if_unset FLAG_SAW_KAISERS_TOWN, Kaiser_EventScript_SetUpFirst
	goto_if_unset FLAG_KAISER_NEWS, Common_EventScript_NopReturn
	setvar VAR_TEMP_5, 3
	return

Kaiser_EventScript_SetUpTownAfter::
	call Piper_EventScript_Ring
	clearflag FLAG_TEMP_1B
	clearflag FLAG_TEMP_1D
	return

Kaiser_EventScript_SetUpFirst::
	setobjectxyperm LOCALID_KAISER_MAGNUS, 0, 0
	setvar VAR_TEMP_5, 2
	return

Kaiser_EventScript_SetUpSupper::
	setobjectxyperm LOCALID_LITTLEROOT_TWIN, 0, 0
	setobjectxyperm LOCALID_PARTY_FAT_MAN, 0, 0
	setobjectxyperm LOCALID_PARTY_BOY, 0, 0
	clearflag FLAG_TEMP_1C
	setvar VAR_TEMP_5, 4
	return

Kaiser_EventScript_FirstLook::
	lockall
	setvar VAR_TEMP_5, 0
	setflag FLAG_SAW_KAISERS_TOWN
	delay 50
	msgbox Kaiser_Text_Out, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	msgbox Kaiser_Text_OutW, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_OutB, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_M_HORN_ATTACK
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 5
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox Kaiser_Text_OutBell, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setobjectxyperm LOCALID_KAISER_MAGNUS, 10, 17
	setobjectxy LOCALID_KAISER_MAGNUS, 10, 17
	removeobject LOCALID_KAISER_MAGNUS
	clearflag FLAG_TEMP_1A
	addobject LOCALID_KAISER_MAGNUS
	playse SE_M_STRENGTH
	fadescreen FADE_FROM_BLACK
	delay 20
	msgbox Kaiser_Text_OutM, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_OutM2, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_OutPlan, MSGBOX_DEFAULT
	msgbox Kaiser_Text_OutPlan2, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_OutAsk, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Kaiser_EventScript_TownNews::
	lockall
	setvar VAR_TEMP_5, 0
	clearflag FLAG_KAISER_NEWS
	delay 40
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	call_if_eq VAR_POST_GAME_STATE, 37, Kaiser_EventScript_News37
	call_if_eq VAR_POST_GAME_STATE, 38, Kaiser_EventScript_News38
	releaseall
	end

Kaiser_EventScript_News37::
	msgbox Kaiser_Text_B37, MSGBOX_DEFAULT
	closemessage
	return

Kaiser_EventScript_News38::
	msgbox Kaiser_Text_B38, MSGBOX_DEFAULT
	msgbox Rebirth_Text_News, MSGBOX_DEFAULT
	closemessage
	return

Kaiser_EventScript_Statue::
	msgbox Kaiser_Text_Statue, MSGBOX_SIGN
	end

Kaiser_EventScript_Bruse::
	lock
	faceplayer
	msgbox Kaiser_Text_Bruse, MSGBOX_DEFAULT
	call Rebirth_EventScript_BruseReminds
	closemessage
	playse SE_USE_ITEM
	special HealPlayerParty
	release
	end

Kaiser_EventScript_Wade::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 40, Kaiser_EventScript_WadeAfter
	msgbox Kaiser_Text_WadeT, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_WadeAfter::
	msgbox Kaiser_Text_AW, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, Kaiser_EventScript_WadeNo
	msgbox Kaiser_Text_AWGo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THE_PIT, 1
	clearflag FLAG_PIT_NEWS
	fadescreen FADE_TO_BLACK
	warpsilent MAP_THE_PIT, 3, 27
	waitstate
	releaseall
	end

Kaiser_EventScript_WadeNo::
	msgbox Kaiser_Text_AWNo, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_Fence::
	lock
	faceplayer
	msgbox Kaiser_Text_AV, MSGBOX_DEFAULT
	call Serpent_EventScript_Fence
	release
	end

Kaiser_EventScript_AfterR::
	lockall
	faceplayer
	msgbox Kaiser_Text_AfterR, MSGBOX_DEFAULT
	releaseall
	end

Kaiser_EventScript_AfterJ::
	lockall
	faceplayer
	msgbox Kaiser_Text_AfterJ, MSGBOX_DEFAULT
	releaseall
	end

Kaiser_EventScript_AfterMom::
	lockall
	faceplayer
	msgbox Kaiser_Text_AfterMom, MSGBOX_DEFAULT
	releaseall
	return

Kaiser_EventScript_AfterT::
	lockall
	faceplayer
	msgbox Kaiser_Text_AfterT, MSGBOX_DEFAULT
	releaseall
	end

Kaiser_EventScript_AfterB::
	lockall
	faceplayer
	msgbox Kaiser_Text_AfterB, MSGBOX_DEFAULT
	releaseall
	end

Kaiser_EventScript_AfterS::
	lockall
	faceplayer
	msgbox Kaiser_Text_AfterS, MSGBOX_DEFAULT
	releaseall
	end

Kaiser_EventScript_PitAgain::
	setvar VAR_THE_PIT, 6
	setflag FLAG_SYS_POKEMON_GET
	special HealPlayerParty
	fadedefaultbgm
	delay 40
	msgbox Kaiser_Text_ARing, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_ACan, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	closemessage
	goto Kaiser_EventScript_PitOut

Kaiser_EventScript_PitWade::
	msgbox Kaiser_Text_WOut, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	closemessage
	goto_if_eq VAR_RESULT, NO, Kaiser_EventScript_PitStay
	setflag FLAG_SYS_POKEMON_GET
Kaiser_EventScript_PitOut::
	fadescreen FADE_TO_BLACK
	warpsilent MAP_LITTLEROOT_TOWN, 5, 18
	waitstate
	releaseall
	end

Kaiser_EventScript_PitStay::
	release
	end

Kaiser_EventScript_Magnus::
	lock
	faceplayer
	goto_if_eq VAR_POST_GAME_STATE, 37, Kaiser_EventScript_Ride37
	goto_if_eq VAR_POST_GAME_STATE, 38, Kaiser_EventScript_Ride38
	goto Kaiser_EventScript_Ride35

Kaiser_EventScript_Ride35::
	msgbox Kaiser_Text_M35, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, Kaiser_EventScript_RideNo
	msgbox Kaiser_Text_MGo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FLY
	warpwhitefade MAP_MOSSDEEP_CITY, 39, 14
	waitstate
	releaseall
	end

Kaiser_EventScript_Ride37::
	msgbox Kaiser_Text_M37, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, Kaiser_EventScript_RideNo
	msgbox Kaiser_Text_MGo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FLY
	warpwhitefade MAP_RUSTBORO_CITY, 25, 42
	waitstate
	releaseall
	end

Kaiser_EventScript_Ride38::
	msgbox Kaiser_Text_M38, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, Kaiser_EventScript_RideNo
	msgbox Kaiser_Text_MGo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FLY
	warpwhitefade MAP_VICTORS_CASTLE, 7, 33
	waitstate
	releaseall
	end

Kaiser_EventScript_RideNo::
	msgbox Kaiser_Text_MNo, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_HomeWithNews::
	setflag FLAG_KAISER_NEWS
	fadescreen FADE_TO_BLACK
	warpsilent MAP_LITTLEROOT_TOWN, 7, 17
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ WESTVILLE: TEMP_1A SCARLET, 1B her father
Kaiser_EventScript_SetUpWest::
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	goto_if_ne VAR_POST_GAME_STATE, 35, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1A
	return

Kaiser_EventScript_WTommy::
	lock
	faceplayer
	msgbox Kaiser_Text_WTommy, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_WBilly::
	lock
	faceplayer
	msgbox Kaiser_Text_WBilly, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_WSent::
	lock
	faceplayer
	msgbox Kaiser_Text_WSent, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_Scarlet::
	lockall
	faceplayer
	msgbox Kaiser_Text_SHi, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Kaiser_Text_SBoys, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_SCrack, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_SFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_KAISERS_SCARLET, Kaiser_Text_SDef
	lockall
	fadeoutbgm 0
	delay 40
	msgbox Kaiser_Text_SToast, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_SToast2, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_SEat, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Kaiser_Text_SKnow, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 37
	playbgm MUS_RS_HEROES, FALSE
	special BringColorsBack
	waitstate
	msgbox Kaiser_Text_SColour, MSGBOX_DEFAULT
	closemessage
	delay 40
	clearflag FLAG_TEMP_1B
	addobject LOCALID_KAISER_WEST_MAGNUS
	delay 20
	applymovement LOCALID_KAISER_SCARLET, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_KAISER_SCARLET
	msgbox Kaiser_Text_SDad, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_KAISER_SCARLET, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Kaiser_Text_SGo, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	goto Kaiser_EventScript_HomeWithNews

@ ------------------------------------------------------------------ EXPO CITY: TEMP_1A DR. RICHARDS and MAGNUS, 1B the SENTINEL
Kaiser_EventScript_SetUpExpo::
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	goto_if_lt VAR_POST_GAME_STATE, 35, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 40, Common_EventScript_NopReturn
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	goto_if_ne VAR_POST_GAME_STATE, 37, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1A
	clearflag FLAG_TEMP_1B
	return

Kaiser_EventScript_ExpoMagnus::
	lock
	faceplayer
	msgbox Kaiser_Text_M37b, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_Richards::
	lockall
	applymovement LOCALID_KAISER_RICHARDS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Kaiser_Text_RHi, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Kaiser_Text_RHerald, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_RMag, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_RPocket, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_RSent, MSGBOX_DEFAULT
	closemessage
	multi_2_vs_2 TRAINER_KAISERS_RICHARDS, Kaiser_Text_RDef, TRAINER_KAISERS_SENTINEL, Kaiser_Text_R2Def, PARTNER_MAGNUS
	switch VAR_RESULT
	case B_OUTCOME_WON, Kaiser_EventScript_RichardsWon
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

Kaiser_EventScript_RichardsWon::
	lockall
	fadeoutbgm 0
	call Victor_EventScript_Heavy
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_KAISER_EXPO_SENTINEL
	setflag FLAG_TEMP_1B
	fadescreen FADE_FROM_BLACK
	delay 40
	msgbox Kaiser_Text_RSit, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_RFour, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_RJames, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Kaiser_Text_RWhat, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_RLetter, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_RCar, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_RUp, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 38
	special HealPlayerParty
	goto Kaiser_EventScript_HomeWithNews

@ ------------------------------------------------------------------ the castle again. TEMP_17 the KAISER, 18 JAMES in the glass, 19 ARCEUS; the others as in victors_castle.inc
Kaiser_EventScript_SetUpCastle::
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	clearflag FLAG_TEMP_17
	clearflag FLAG_TEMP_18
	setvar VAR_TEMP_3, 1
	setobjectxyperm LOCALID_CASTLE_NATE, 6, 30
	setobjectxyperm LOCALID_CASTLE_BOB, 8, 30
	setobjectmovementtype LOCALID_CASTLE_NATE, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_CASTLE_BOB, MOVEMENT_TYPE_FACE_DOWN
	clearflag FLAG_TEMP_13
	setobjectxyperm LOCALID_CASTLE_JAMES, 0, 0
	setobjectxyperm LOCALID_CASTLE_RICHARDS, 9, 19
	setobjectmovementtype LOCALID_CASTLE_RICHARDS, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_TEMP_4, 3
	setvar VAR_TEMP_6, 1
	goto_if_unset FLAG_SAW_THE_KITCHEN, Common_EventScript_NopReturn
	setvar VAR_TEMP_6, 0
	goto_if_unset FLAG_KAISER_NEWS, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 4
	return

Kaiser_EventScript_CastleArrive::
	lockall
	setvar VAR_TEMP_4, 0
	delay 40
	goto_if_set FLAG_SAW_THE_KITCHEN, Kaiser_EventScript_CastleQuiet
	msgbox Kaiser_Text_KNate, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_KNate2, MSGBOX_DEFAULT
	closemessage
Kaiser_EventScript_CastleQuiet::
	releaseall
	end

Kaiser_EventScript_CastleNate::
	goto_if_ne VAR_POST_GAME_STATE, 38, Kaiser_EventScript_Nothing
	lock
	faceplayer
	msgbox Kaiser_Text_KNate2, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_CastleBob::
	goto_if_ne VAR_POST_GAME_STATE, 38, Kaiser_EventScript_Nothing
	lock
	faceplayer
	msgbox Kaiser_Text_KBob, MSGBOX_DEFAULT
	release
	end

Kaiser_EventScript_Nothing::
	end

Kaiser_EventScript_Frame::
	lockall
	setvar VAR_TEMP_6, 0
	playse SE_M_MOONLIGHT
	delay 20
	msgbox Kaiser_Text_KFrame, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_CASTLE_RICHARDS, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_RICHARDS
	msgbox Kaiser_Text_KFrame2, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	playse SE_M_TELEPORT
	warpwhitefade MAP_THE_OLD_KITCHEN, 7, 8
	waitstate
	releaseall
	end

Kaiser_EventScript_CastleBack::
	lockall
	setvar VAR_TEMP_4, 0
	clearflag FLAG_KAISER_NEWS
	setvar VAR_RESULT, 0
	delay 60
	applymovement LOCALID_CASTLE_RICHARDS, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_RICHARDS
	msgbox Kaiser_Text_MBack, MSGBOX_DEFAULT
	closemessage
	delay 20
	call_if_set FLAG_READ_THE_LETTER, Kaiser_EventScript_BackYes
	call_if_unset FLAG_READ_THE_LETTER, Kaiser_EventScript_BackNo
	delay 30
	msgbox Kaiser_Text_MBack2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CASTLE_RICHARDS, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_CASTLE_RICHARDS
	releaseall
	end

Kaiser_EventScript_BackYes::
	msgbox Kaiser_Text_MBackYes, MSGBOX_DEFAULT
	closemessage
	return

Kaiser_EventScript_BackNo::
	msgbox Kaiser_Text_MBackNo, MSGBOX_DEFAULT
	closemessage
	return

@ ------------------------------------------------------------------ the old kitchen. You're VICTOR (src/field_player_avatar.c)
Kaiser_EventScript_SetUpKitchen::
	setflag FLAG_TEMP_HIDE_FOLLOWER
	setvar VAR_TEMP_1, 1
	end

Kaiser_EventScript_KitchenFrame::
	map_script_2 VAR_TEMP_1, 1, Kaiser_EventScript_Sunday
	.2byte 0

Kaiser_EventScript_Sunday::
	lockall
	setvar VAR_TEMP_1, 0
	delay 60
	msgbox Kaiser_Text_MStart, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Kaiser_EventScript_Valeria::
	lock
	faceplayer
	goto_if_ne VAR_TEMP_2, 0, Kaiser_EventScript_Valeria2
	msgbox Kaiser_Text_MVal, MSGBOX_DEFAULT
	setvar VAR_TEMP_2, 1
	release
	end

Kaiser_EventScript_Valeria2::
	msgbox Kaiser_Text_MVal2, MSGBOX_DEFAULT
	setvar VAR_TEMP_2, 0
	release
	end

Kaiser_EventScript_Kris::
	lock
	faceplayer
	goto_if_ne VAR_TEMP_3, 0, Kaiser_EventScript_Kris2
	msgbox Kaiser_Text_MKris, MSGBOX_DEFAULT
	setvar VAR_TEMP_3, 1
	release
	end

Kaiser_EventScript_Kris2::
	msgbox Kaiser_Text_MKris2, MSGBOX_DEFAULT
	setvar VAR_TEMP_3, 0
	release
	end

Kaiser_EventScript_Stove::
	msgbox Kaiser_Text_MStove, MSGBOX_SIGN
	end

Kaiser_EventScript_Window::
	msgbox Kaiser_Text_MWindow, MSGBOX_SIGN
	end

Kaiser_EventScript_KitchenTable::
	msgbox Kaiser_Text_MTable, MSGBOX_SIGN
	end

Kaiser_EventScript_KitchenDoor::
	msgbox Kaiser_Text_MDoor, MSGBOX_SIGN
	end

Kaiser_EventScript_Letter::
	lockall
	msgbox Kaiser_Text_MLetterAsk, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, Kaiser_EventScript_LetterNo
	setflag FLAG_READ_THE_LETTER
	msgbox Kaiser_Text_MLetter, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_MLetter2, MSGBOX_DEFAULT
	releaseall
	end

Kaiser_EventScript_LetterNo::
	msgbox Kaiser_Text_MLetterNo, MSGBOX_DEFAULT
	releaseall
	end

Kaiser_EventScript_Switch::
	lockall
	msgbox Kaiser_Text_MSwitch, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, Kaiser_EventScript_Pull
	msgbox Kaiser_Text_MStay, MSGBOX_DEFAULT
	closemessage
	delay 70
	msgbox Kaiser_Text_MStay2, MSGBOX_DEFAULT
Kaiser_EventScript_Pull2::
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, Kaiser_EventScript_Pull
	closemessage
	delay 40
	msgbox Kaiser_Text_MStay3, MSGBOX_DEFAULT
	goto Kaiser_EventScript_Pull2

Kaiser_EventScript_Pull::
	closemessage
	playse SE_PC_ON
	delay 40
	fadeoutbgm 0
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement LOCALID_KAISER_VALERIA, Common_Movement_FacePlayer
	applymovement LOCALID_KAISER_KRIS, Common_Movement_FacePlayer
	waitmovement LOCALID_KAISER_VALERIA
	waitmovement LOCALID_KAISER_KRIS
	msgbox Kaiser_Text_MPull, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SELF_DESTRUCT
	fadescreenspeed FADE_TO_WHITE, 0
	delay 40
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 12
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 70
	delay 60
	msgbox Kaiser_Text_MLight, MSGBOX_DEFAULT
	closemessage
	delay 80
	fadescreenspeed FADE_TO_BLACK, 2
	special HideStillPicture
	delay 60
	msgbox Kaiser_Text_MNames, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox Kaiser_Text_MMask, MSGBOX_DEFAULT
	closemessage
	delay 60
	setflag FLAG_SAW_THE_KITCHEN
	setflag FLAG_KAISER_NEWS
	warpsilent MAP_VICTORS_CASTLE, 7, 21
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ the KAISER
Kaiser_EventScript_Throne::
	applymovement LOCALID_CASTLE_RICHARDS, Kaiser_EventScript_M_ToSide
	call VictorsCastle_EventScript_WalkToMiddle
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Kaiser_EventScript_M_CamUp
	waitmovement 0
	goto_if_set FLAG_FACED_KAISER, Kaiser_EventScript_Retry
	fadeoutbgm 1
	delay 30
	applymovement LOCALID_KAISER_THRONE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_KAISER_THRONE
	delay 20
	msgbox Kaiser_Text_K1, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_K2, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	msgbox Kaiser_Text_KAskN, MSGBOX_DEFAULT
	yesnobox 20, 8
	call_if_eq VAR_RESULT, YES, Kaiser_EventScript_NearlyYes
	call_if_eq VAR_RESULT, NO, Kaiser_EventScript_NearlyNo
	closemessage
	delay 30
	msgbox Kaiser_Text_K4, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_K5, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KAISER_THRONE, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_KAISER_THRONE
	delay 60
	msgbox Kaiser_Text_K6, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_K7, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_KAISER_THRONE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_KAISER_THRONE
	msgbox Kaiser_Text_K8, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_K9, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_K10, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadescreen FADE_TO_BLACK
	playbgm MUS_RS_FIRST_LINE, FALSE
	setvar VAR_0x8004, 23
	special ShowStillPicture
	special ShowKaiserShadow
	fadescreen FADE_FROM_BLACK
	special KaiserRises
	msgbox Kaiser_Text_K11, MSGBOX_DEFAULT
	closemessage
	delay 40
	fadeoutbgm 0
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	fadescreen FADE_FROM_BLACK
	setflag FLAG_FACED_KAISER
	goto Kaiser_EventScript_LastFight

Kaiser_EventScript_NearlyYes::
	msgbox Kaiser_Text_K3Y, MSGBOX_DEFAULT
	return

Kaiser_EventScript_NearlyNo::
	msgbox Kaiser_Text_K3N, MSGBOX_DEFAULT
	return

Kaiser_EventScript_Retry::
	applymovement LOCALID_KAISER_THRONE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_KAISER_THRONE
	msgbox Kaiser_Text_KRetry, MSGBOX_DEFAULT
	closemessage
Kaiser_EventScript_LastFight::
	applymovement LOCALID_CAMERA, Kaiser_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	trainerbattle_no_intro TRAINER_KAISER_VICTOR, Kaiser_Text_KDef
	lockall
	fadeoutbgm 0
	delay 30
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Kaiser_EventScript_M_CamUp
	waitmovement 0
	delay 20
	msgbox Kaiser_Text_E1, MSGBOX_DEFAULT
	closemessage
	fadescreenspeed FADE_TO_WHITE, 1
	removeobject LOCALID_KAISER_THRONE
	setflag FLAG_TEMP_17
	clearflag FLAG_TEMP_15
	addobject LOCALID_CASTLE_KNEEL
	delay 20
	fadescreenspeed FADE_FROM_WHITE, 1
	delay 40
	msgbox Kaiser_Text_E2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_E3, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_CASTLE_RICHARDS, Kaiser_EventScript_M_ToHim
	waitmovement LOCALID_CASTLE_RICHARDS
	msgbox Kaiser_Text_E4, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Kaiser_Text_E5, MSGBOX_DEFAULT
	closemessage
	delay 50
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_CASTLE_KNEEL
	setflag FLAG_TEMP_15
	clearflag FLAG_TEMP_14
	setobjectxyperm LOCALID_CASTLE_VICTOR, 7, 11
	setobjectmovementtype LOCALID_CASTLE_VICTOR, MOVEMENT_TYPE_FACE_RIGHT
	addobject LOCALID_CASTLE_VICTOR
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_CASTLE_RICHARDS, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_RICHARDS
	msgbox Kaiser_Text_E6, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_E7, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_M_MOONLIGHT
	delay 40
	fadescreenspeed FADE_TO_WHITE, 2
	setvar VAR_POST_GAME_STATE, 39
	delay 60
	playbgm MUS_RS_OLD_KITCHEN, FALSE
	fadescreenspeed FADE_FROM_WHITE, 2
	delay 40
	msgbox Kaiser_Text_E8, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Kaiser_Text_E9, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_UNLOCK
	msgbox Kaiser_Text_E10, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_KAISER_JAMES
	setflag FLAG_TEMP_18
	setobjectxy LOCALID_CASTLE_JAMES, 10, 12
	setobjectxyperm LOCALID_CASTLE_JAMES, 10, 12
	setobjectmovementtype LOCALID_CASTLE_JAMES, MOVEMENT_TYPE_FACE_LEFT
	clearflag FLAG_TEMP_13
	addobject LOCALID_CASTLE_JAMES
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_CASTLE_RICHARDS, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CASTLE_RICHARDS
	delay 40
	msgbox Kaiser_Text_J1, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CASTLE_RICHARDS, Kaiser_EventScript_M_Run
	waitmovement LOCALID_CASTLE_RICHARDS
	msgbox Kaiser_Text_J2, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Kaiser_Text_J3, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_M_MORNING_SUN
	clearflag FLAG_TEMP_19
	addobject LOCALID_KAISER_ARCEUS
	playmoncry SPECIES_ARCEUS, CRY_MODE_NORMAL
	waitmoncry
	msgbox Kaiser_Text_A1, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	msgbox Kaiser_Text_A2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Kaiser_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ARCEUS
	givemon SPECIES_ARCEUS, 100, ITEM_LEFTOVERS, ball=BALL_MASTER, nature=NATURE_JOLLY, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_JUDGMENT, move2=MOVE_EXTREME_SPEED, move3=MOVE_EARTHQUAKE, move4=MOVE_RECOVER
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Kaiser_EventScript_ArceusNo
	setflag FLAG_GOT_ARCEUS
	removeobject LOCALID_KAISER_ARCEUS
	setflag FLAG_TEMP_19
	call DinnerAtLast_EventScript_GotAPokemon
	goto Kaiser_EventScript_Invite

Kaiser_EventScript_ArceusNo::
	msgbox Kaiser_Text_AFull, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_KAISER_ARCEUS
	setflag FLAG_TEMP_19
Kaiser_EventScript_Invite::
	closemessage
	delay 30
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Kaiser_EventScript_M_CamUp
	waitmovement 0
	applymovement LOCALID_CASTLE_JAMES, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_CASTLE_VICTOR, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CASTLE_JAMES
	waitmovement LOCALID_CASTLE_VICTOR
	msgbox Kaiser_Text_V1, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_CASTLE_VICTOR, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_CASTLE_VICTOR
	msgbox Kaiser_Text_V2, MSGBOX_DEFAULT
	closemessage
	delay 40
	special HealPlayerParty
	fadescreenspeed FADE_TO_BLACK, 2
	delay 40
	warpsilent MAP_LITTLEROOT_TOWN, 8, 18
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ supper
Kaiser_EventScript_Supper::
	lockall
	setvar VAR_TEMP_5, 0
	savebgm MUS_RS_HOMECOMING
	playbgm MUS_RS_HOMECOMING, FALSE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	delay 50
	msgbox Kaiser_Text_S1, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_KAISER_S_JAMES, Kaiser_EventScript_M_Hop
	waitmovement LOCALID_KAISER_S_JAMES
	msgbox Kaiser_Text_S2, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_S3, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Kaiser_Text_S4, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_KAISER_S_MOM, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_KAISER_S_MOM
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	msgbox Kaiser_Text_S5, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 60
	applymovement LOCALID_KAISER_S_VICTOR, Kaiser_EventScript_M_Shy
	waitmovement LOCALID_KAISER_S_VICTOR
	delay 30
	msgbox Kaiser_Text_S6, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_KAISER_S_VICTOR, Kaiser_EventScript_M_Sit
	waitmovement LOCALID_KAISER_S_VICTOR
	playbgm MUS_RS_OLD_KITCHEN, FALSE
	msgbox Kaiser_Text_S7, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Kaiser_Text_S8, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox Kaiser_Text_S9, MSGBOX_DEFAULT
	closemessage
	delay 40
	fadescreenspeed FADE_TO_BLACK, 2
	setvar VAR_0x8004, 13
	special ShowStillPicture
	fadescreenspeed FADE_FROM_BLACK, 2
	delay 160
	msgbox Kaiser_Text_S10, MSGBOX_DEFAULT
	closemessage
	delay 120
	msgbox Kaiser_Text_S11, MSGBOX_DEFAULT
	closemessage
	delay 90
	fadescreenspeed FADE_TO_BLACK, 2
	special HideStillPicture
	setvar VAR_POST_GAME_STATE, 40
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	savebgm MUS_DUMMY
	delay 60
	warpsilent MAP_LITTLEROOT_TOWN, 8, 18
	waitstate
	releaseall
	end


Kaiser_EventScript_M_CamUp:
	walk_slow_up
	walk_slow_up
	step_end

Kaiser_EventScript_M_CamDown:
	walk_down
	walk_down
	step_end

Kaiser_EventScript_M_ToSide:
	walk_up
	walk_up
	walk_up
	step_end

Kaiser_EventScript_M_ToHim:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_in_place_faster_left
	step_end

Kaiser_EventScript_M_Run:
	walk_fast_right
	step_end

Kaiser_EventScript_M_Hop:
	jump_in_place_down
	jump_in_place_down
	step_end

Kaiser_EventScript_M_Shy:
	walk_slow_right
	step_end

Kaiser_EventScript_M_Sit:
	walk_right
	walk_right
	walk_in_place_faster_right
	step_end

Kaiser_Text_Out:
	.string "It's BROOKLET TOWN.\p"
	.string "It's been tidied.$"

Kaiser_Text_OutW:
	.string "WADE: There's a STATUE. There's a\n"
	.string "statue of him, and he's holding a\l"
	.string "WATERING CAN.$"

Kaiser_Text_OutB:
	.string "DR. BRUSE: Nobody's shouting. Nobody's\n"
	.string "in a hurry. The fence has been painted.\p"
	.string "DR. BRUSE: Why do I want to cry?$"

Kaiser_Text_OutBell:
	.string "BONG.\p"
	.string "The letter box by the lab unfolds\n"
	.string "itself.$"

Kaiser_Text_OutM:
	.string "MAGNUS: At LAST. I've been a letter box\n"
	.string "for two YEARS.\p"
	.string "MAGNUS: I told you. Look for something\n"
	.string "made of metal.$"

Kaiser_Text_OutM2:
	.string "MAGNUS: They kept putting LETTERS in\n"
	.string "me. They're all to him. They all say\l"
	.string "“thank you”.$"

Kaiser_Text_OutPlan:
	.string "MAGNUS: He's shared it out. My\n"
	.string "daughter's got WESTVILLE. Your DR.\l"
	.string "RICHARDS has got EXPO CITY. They don't\l"
	.string "know who they are. They only know that\l"
	.string "they're HAPPY.$"

Kaiser_Text_OutPlan2:
	.string "MAGNUS: While those two hold it up for\n"
	.string "him, nothing falls down. So we go and\l"
	.string "get them.\p"
	.string "MAGNUS: SCARLET first.$"

Kaiser_Text_OutAsk:
	.string "MAGNUS: I can't fight her, {PLAYER}. I'm\n"
	.string "her FATHER. I've done quite enough to\l"
	.string "her already.\p"
	.string "MAGNUS: Would you?$"

Kaiser_Text_Bruse:
	.string "DR. BRUSE: Sit down. Breathe in. Let me\n"
	.string "look at them.\p"
	.string "…\p"
	.string "DR. BRUSE: There. They're all right. Are\n"
	.string "YOU all right?$"

Kaiser_Text_WadeT:
	.string "WADE: I keep reading the last page.\n"
	.string "Then I forget it. Then I read it again.\p"
	.string "WADE: It's a really good trick. I wish\n"
	.string "that I hadn't done it.$"

Kaiser_Text_Statue:
	.string "KAISER VICTOR.\p"
	.string "“HE FIXED IT.”\p"
	.string "Under it, scratched in with a nail, very\n"
	.string "small: “who was here before?”$"

Kaiser_Text_M35:
	.string "MAGNUS: WESTVILLE. I'll put you down\n"
	.string "outside her door. Are you ready?$"

Kaiser_Text_M37:
	.string "MAGNUS: EXPO CITY. I'm coming with you\n"
	.string "this time. He's got a VICTRON with him,\l"
	.string "and I still owe them for the plastic\l"
	.string "one. Are you ready?$"

Kaiser_Text_M38:
	.string "MAGNUS: His house. We'll put you down on\n"
	.string "the front step. RICHARDS says that\l"
	.string "he's walking in with you, and that\l"
	.string "nobody's to argue. Are you ready?$"

Kaiser_Text_MNo:
	.string "MAGNUS: Then don't stand there LOOKING\n"
	.string "ready.$"

Kaiser_Text_MGo:
	.string "MAGNUS: Hold on to your buttons.$"

Kaiser_Text_F0:
	.string "It's always a nice day. I asked\n"
	.string "somebody when it last rained, and we\l"
	.string "both had to sit down.$"

Kaiser_Text_F1:
	.string "KAISER VICTOR fixed my knee. I didn't\n"
	.string "have a bad knee. It's EXTREMELY good\l"
	.string "now.$"

Kaiser_Text_F2:
	.string "Good morning! Good morning! …I've got a\n"
	.string "feeling that I used to say something\l"
	.string "else.$"

Kaiser_Text_F3:
	.string "You're not in a queue. Everybody's in a\n"
	.string "queue. What's the queue FOR? It's for\l"
	.string "queueing.$"

Kaiser_Text_F4:
	.string "I used to have a brother. No, I didn't.\n"
	.string "No. That's a funny thing to say, isn't\l"
	.string "it?$"

Kaiser_Text_F5:
	.string "There isn't any crime. I left my door\n"
	.string "open, and somebody came in and did the\l"
	.string "washing up.$"

Kaiser_Text_F6:
	.string "We all clap at six. You don't have to.\n"
	.string "Everybody does, though.$"

Kaiser_Text_F7:
	.string "I cried yesterday, and a big purple man\n"
	.string "came and asked me to stop. He was very\l"
	.string "nice about it.$"

Kaiser_Text_F8:
	.string "My husband snores exactly once a night\n"
	.string "now. At ten. It's PERFECT.\p"
	.string "I lie there and I wait for it.$"

Kaiser_Text_F9:
	.string "Do you ever walk round a place on the\n"
	.string "pavement, and you don't know why?\p"
	.string "No. Me neither.$"

Kaiser_Text_WTommy:
	.string "TOMMY: She's BACK! She came back! And\n"
	.string "she made us a really good tea, and she…\p"
	.string "TOMMY: She asked me what my NAME was.$"

Kaiser_Text_WBilly:
	.string "BILLY: She does everything right. She\n"
	.string "never burns it. She never shouts.\p"
	.string "BILLY: I broke a window to see. She only\n"
	.string "smiled.$"

Kaiser_Text_WSent:
	.string "VICTRON: I AM NOT THEIR MOTHER ANY\n"
	.string "MORE. THE KAISER SENT A BETTER ONE.\p"
	.string "VICTRON: I HAVE KEPT THE TOASTER. I\n"
	.string "DO NOT KNOW WHY.$"

Kaiser_Text_SHi:
	.string "SCARLET: Hello! Welcome to WESTVILLE.\n"
	.string "What a lovely day. Have you come to see\l"
	.string "the KAISER's flowers?$"

Kaiser_Text_SBoys:
	.string "You tell her that she's got two sons.\p"
	.string "SCARLET: How lovely! I'd remember that,\n"
	.string "though.\p"
	.string "{NARRATOR}TOMMY and BILLY are standing right\n"
	.string "next to her.$"

Kaiser_Text_SCrack:
	.string "SCARLET: You're upset. People aren't\n"
	.string "upset here.\p"
	.string "SCARLET: I'm supposed to hold it all up,\n"
	.string "you see. If I think about anything\l"
	.string "else, it WOBBLES. So please don't make\l"
	.string "me think.$"

Kaiser_Text_SFight:
	.string "SCARLET: Please. I'm so HAPPY.$"

Kaiser_Text_SDef:
	.string "SCARLET: It's wobbling. It's…$"

Kaiser_Text_SToast:
	.string "Nobody says anything.\p"
	.string "Then the VICTRON walks over, very\n"
	.string "slowly, and it holds out a slice of\l"
	.string "toast. It's black.$"

Kaiser_Text_SToast2:
	.string "VICTRON: I LOOKED IN NINE THOUSAND\n"
	.string "BOOKS.\p"
	.string "VICTRON: IT WAS NOT IN THE BOOKS. THE\n"
	.string "BOYS TOLD ME. “MUM ALWAYS BURNS IT.”$"

Kaiser_Text_SEat:
	.string "SCARLET takes the toast. She has a\n"
	.string "bite.\p"
	.string "SCARLET: This is AWFUL.\p"
	.string "SCARLET: This is… This is MINE. This is\n"
	.string "how I…$"

Kaiser_Text_SKnow:
	.string "SCARLET: TOMMY. BILLY. Who broke that\n"
	.string "WINDOW?!\p"
	.string "TOMMY: SHE'S SHOUTING!\p"
	.string "BILLY: She's SHOUTING at us! MUM!$"

Kaiser_Text_SColour:
	.string "The colours come back, one after\n"
	.string "another. Even the wrong ones.$"

Kaiser_Text_SDad:
	.string "SCARLET: Who brought you here? …Is he\n"
	.string "behind the bus shelter?\p"
	.string "MAGNUS: No.\p"
	.string "SCARLET: Dad. Come and have some\n"
	.string "toast.\p"
	.string "MAGNUS: …It's burnt.\p"
	.string "SCARLET: Dad.\p"
	.string "MAGNUS: It's very nice.$"

Kaiser_Text_SGo:
	.string "SCARLET: I'm staying here. If he pulls\n"
	.string "at this town again, I'm pulling back.\p"
	.string "SCARLET: Go and get RICHARDS. He\n"
	.string "looked so pleased, {PLAYER}. That's how\l"
	.string "I knew, at the end. He never looks\l"
	.string "pleased.$"

Kaiser_Text_B37:
	.string "DR. BRUSE: One.\p"
	.string "WADE: “And one corner of the world went\n"
	.string "back to being untidy.” That's a good\l"
	.string "line. I'm keeping that.$"

Kaiser_Text_RHi:
	.string "DR. RICHARDS: Ah, visitors! Do stand on\n"
	.string "the lines. They're new. I drew them.$"

Kaiser_Text_RHerald:
	.string "DR. RICHARDS: I'm the KAISER's herald. I\n"
	.string "go in front, and I tell everybody how\l"
	.string "good it's going to be.\p"
	.string "DR. RICHARDS: I've got it all worked out.\n"
	.string "I've checked every line. It's quite\l"
	.string "good, actually.$"

Kaiser_Text_RMag:
	.string "MAGNUS: RICHARDS. You've got a SON, you\n"
	.string "ridiculous man.\p"
	.string "DR. RICHARDS: I'm sure that I'd have\n"
	.string "written it down.$"

Kaiser_Text_RPocket:
	.string "MAGNUS: What's in your POCKET?\p"
	.string "DR. RICHARDS: A sandwich. There's\n"
	.string "always a sandwich. I make it in the\l"
	.string "morning, and I cut it into four, and\l"
	.string "then I stand there for a bit.\p"
	.string "DR. RICHARDS: I don't like that\n"
	.string "question. VICTRON, would you help me?$"

Kaiser_Text_RSent:
	.string "VICTRON: WITH PLEASURE, DOCTOR. I AM\n"
	.string "NOT PLASTIC, MAGNUS.\p"
	.string "MAGNUS: Oh, GOOD.$"

Kaiser_Text_RDef:
	.string "DR. RICHARDS: But I CHECKED it…$"

Kaiser_Text_R2Def:
	.string "VICTRON: PLEASE TELL THE LETTER BOX…\n"
	.string "THAT WAS VERY GOOD.$"

Kaiser_Text_RSit:
	.string "DR. RICHARDS sits down on the edge of\n"
	.string "the fountain. The green's gone out of\l"
	.string "his eyes.\p"
	.string "He takes the sandwich out, and he looks\n"
	.string "at it.$"

Kaiser_Text_RFour:
	.string "DR. RICHARDS: Into four. EXACTLY four.\n"
	.string "I don't even like egg.\p"
	.string "DR. RICHARDS: Who do I cut sandwiches\n"
	.string "into four for?$"

Kaiser_Text_RJames:
	.string "You tell him.\p"
	.string "It takes him a long time to say it.\p"
	.string "DR. RICHARDS: …JAMES.$"

Kaiser_Text_RWhat:
	.string "DR. RICHARDS: I gave it to him. I walked\n"
	.string "past my own son, and I gave it to him,\l"
	.string "and I was HAPPY.$"

Kaiser_Text_RLetter:
	.string "DR. RICHARDS: We were at school\n"
	.string "together, VICTOR and I. He built a\l"
	.string "machine once. He sent me the sums. The\l"
	.string "third line was wrong. Only by a little.\p"
	.string "DR. RICHARDS: So I wrote him a LETTER.$"

Kaiser_Text_RCar:
	.string "DR. RICHARDS: He was going to switch it\n"
	.string "on that Sunday, and I wrote him a\l"
	.string "letter.\p"
	.string "DR. RICHARDS: I should have got in the\n"
	.string "CAR, {PLAYER}.$"

Kaiser_Text_RUp:
	.string "He gets up. He wraps the sandwich\n"
	.string "again, and he puts it back in his\l"
	.string "pocket.\p"
	.string "DR. RICHARDS: Take me to his house. I'm\n"
	.string "not writing, this time.$"

Kaiser_Text_B38:
	.string "WADE: Two! Nothing's holding it up now\n"
	.string "but him.\p"
	.string "DR. BRUSE: I packed plasters. I packed\n"
	.string "a LOT of plasters.$"

Kaiser_Text_KNate:
	.string "NATE: YOU! You're ALIVE! We've been\n"
	.string "holding this gate for TWO YEARS!\p"
	.string "BOB: Nobody told us to stop.$"

Kaiser_Text_KNate2:
	.string "NATE: Time doesn't forget things.\n"
	.string "Neither does BOB. He's been saying\l"
	.string "JAMES's name every morning, so that it\l"
	.string "wouldn't go out.\p"
	.string "BOB: JAMES. …That's today's.$"

Kaiser_Text_KBob:
	.string "BOB: I know what it's like to be the\n"
	.string "whole sky. It's very quiet up there.\p"
	.string "BOB: He'll say that he's not lonely.\n"
	.string "Don't let him.$"

Kaiser_Text_KFrame:
	.string "The drawing in the gold frame is\n"
	.string "humming.\p"
	.string "ME AND MUM AND DAD. The sun in the\n"
	.string "corner has started to MOVE.$"

Kaiser_Text_KFrame2:
	.string "DR. RICHARDS: That's the kitchen.\n"
	.string "That's the old kitchen.\p"
	.string "DR. RICHARDS: That's the only day that\n"
	.string "he couldn't fix, so he KEPT it. Go on,\l"
	.string "{PLAYER}. I can't look.$"

Kaiser_Text_MStart:
	.string "It's a Sunday.\p"
	.string "You've got a green jumper on.\n"
	.string "Somebody's knitted it for you. One of\l"
	.string "the sleeves is too long, and you've\l"
	.string "never said so.$"

Kaiser_Text_MKris:
	.string "KRIS: DAD! I did a drawing! It's US!\n"
	.string "That's you. I ran out of black, so you're\l"
	.string "HAPPY.$"

Kaiser_Text_MKris2:
	.string "KRIS: Are you going to turn it ON? Can I\n"
	.string "watch? Can I wear the GOGGLES?$"

Kaiser_Text_MVal:
	.string "VALERIA: Five minutes, VICTOR. I've put\n"
	.string "the plates out.\p"
	.string "VALERIA: It's been broken since MARCH,\n"
	.string "my love. It can be broken till after\l"
	.string "lunch.$"

Kaiser_Text_MVal2:
	.string "VALERIA: There's a letter there from\n"
	.string "RICHARDS. You haven't opened it.\p"
	.string "VALERIA: You've got your\n"
	.string "I-know-what-it-says face on.$"

Kaiser_Text_MStove:
	.string "Soup. She's put too much pepper in. She\n"
	.string "always does. You've never said so.$"

Kaiser_Text_MWindow:
	.string "The whole village. Third house from the\n"
	.string "bridge, the roof's leaking again. You\l"
	.string "keep saying that you'll do it on Monday.$"

Kaiser_Text_MTable:
	.string "Three plates. One of them's got a chip\n"
	.string "in it. That's yours. You like that one.$"

Kaiser_Text_MDoor:
	.string "You're not going anywhere. Lunch is in\n"
	.string "five minutes.$"

Kaiser_Text_MLetterAsk:
	.string "It's from RICHARDS. You know what it\n"
	.string "says. He always finds something.\p"
	.string "Open it?$"

Kaiser_Text_MLetterNo:
	.string "You put it under the other ones. You'll\n"
	.string "read it after lunch.$"

Kaiser_Text_MLetter:
	.string "“VICTOR, please don't switch it on yet.\n"
	.string "Look at the third line again. It's\l"
	.string "NEARLY right.\p"
	.string "“It's only out by a little. I'm sure it's\n"
	.string "nothing. Love to VALERIA and the boy.\l"
	.string "R.”$"

Kaiser_Text_MLetter2:
	.string "You look at the third line.\p"
	.string "It's fine. It's YOUR third line. He's only\n"
	.string "cross that he didn't think of it.$"

Kaiser_Text_MSwitch:
	.string "It's ready. You only have to pull the\n"
	.string "switch.\p"
	.string "Pull it?$"

Kaiser_Text_MStay:
	.string "You take your hand away. You turn\n"
	.string "round, and you go and have lunch.$"

Kaiser_Text_MStay2:
	.string "…No. You didn't. You'd give anything in\n"
	.string "the world to have done that.\p"
	.string "Pull it?$"

Kaiser_Text_MStay3:
	.string "You've stood here every night for\n"
	.string "thirty years. You've never once been\l"
	.string "able to walk away.\p"
	.string "Pull it?$"

Kaiser_Text_MPull:
	.string "VALERIA: VICTOR? What's that noise?\p"
	.string "KRIS: It's all GREEN, Dad! LOOK!$"

Kaiser_Text_MLight:
	.string "It was only out by a little.$"

Kaiser_Text_MNames:
	.string "VALERIA.\p"
	.string "KRIS.$"

Kaiser_Text_MMask:
	.string "They found him two days later. He'd\n"
	.string "been picking up the plates.\p"
	.string "He'd made himself a mask out of what\n"
	.string "was left of the machine, so that nobody\l"
	.string "would have to look.$"

Kaiser_Text_MBack:
	.string "…You've got your own hands again.\p"
	.string "DR. RICHARDS: Did he open it? The\n"
	.string "letter?$"

Kaiser_Text_MBackYes:
	.string "You tell him.\p"
	.string "DR. RICHARDS: …All these years, I've\n"
	.string "hoped that he hadn't. I'd have sooner\l"
	.string "been slow than been IGNORED.$"

Kaiser_Text_MBackNo:
	.string "You tell him that it was still under the\n"
	.string "pile.\p"
	.string "DR. RICHARDS: …It wouldn't have\n"
	.string "changed anything. He'd have said that I\l"
	.string "was being difficult.$"

Kaiser_Text_MBack2:
	.string "DR. RICHARDS: Come on. He's laid the\n"
	.string "table for three every day for thirty\l"
	.string "years. Somebody ought to go up and tell\l"
	.string "him that he's got visitors.$"

Kaiser_Text_K1:
	.string "KAISER VICTOR: You wiped your feet.\n"
	.string "Even now.\p"
	.string "KAISER VICTOR: You can't have been\n"
	.string "comfortable down there. I'm sorry. You\l"
	.string "didn't fit, and I didn't like to rub you\l"
	.string "out.$"

Kaiser_Text_K2:
	.string "KAISER VICTOR: It hasn't rained on\n"
	.string "anybody who didn't want it to. There's\l"
	.string "no war. There's no hunger. The third\l"
	.string "house from the bridge is DRY.\p"
	.string "KAISER VICTOR: Tell me what's wrong\n"
	.string "with it.$"

Kaiser_Text_KAskN:
	.string "Tell him that it's nearly right?$"

Kaiser_Text_K3Y:
	.string "KAISER VICTOR: …\p"
	.string "KAISER VICTOR: Don't say that.\n"
	.string "Somebody else used to say that.$"

Kaiser_Text_K3N:
	.string "KAISER VICTOR: You can't think of\n"
	.string "anything. No. Neither can I.\p"
	.string "KAISER VICTOR: So why does nobody\n"
	.string "LAUGH?$"

Kaiser_Text_K4:
	.string "DR. RICHARDS: Where are they, VICTOR?\p"
	.string "KAISER VICTOR: Hello, RICHARDS. You're\n"
	.string "awake. That's a pity. You were so\l"
	.string "pleased.\p"
	.string "DR. RICHARDS: You had all six stones.\n"
	.string "It's the first thing that you'd have\l"
	.string "done. Where ARE they?$"

Kaiser_Text_K5:
	.string "He doesn't say anything for a long time.$"

Kaiser_Text_K6:
	.string "KAISER VICTOR: I had them both back on\n"
	.string "the first morning.\p"
	.string "KAISER VICTOR: They were very kind. She\n"
	.string "didn't put too much pepper in. He'd got\l"
	.string "enough black for the drawing. They\l"
	.string "laughed in all the right places.$"

Kaiser_Text_K7:
	.string "KAISER VICTOR: They were made out of\n"
	.string "what I REMEMBER, you see. And I'd only\l"
	.string "remembered them being nice.\p"
	.string "KAISER VICTOR: By lunch, I'd put them\n"
	.string "away again. I washed the plates.$"

Kaiser_Text_K8:
	.string "DR. RICHARDS: VICTOR. Give me back my\n"
	.string "boy.\p"
	.string "KAISER VICTOR: He's what's holding it\n"
	.string "shut. If I let him go, it all comes\l"
	.string "undone. Every roof.$"

Kaiser_Text_K9:
	.string "KAISER VICTOR: So I'm going to try\n"
	.string "again. I'm going to go right back, and do\l"
	.string "the first line, and the second line. And\l"
	.string "I'll keep on until it's right.\p"
	.string "KAISER VICTOR: And I can't have\n"
	.string "anybody stopping me who KNOWS.$"

Kaiser_Text_K10:
	.string "KAISER VICTOR: I've borrowed one from\n"
	.string "each of you. I wanted to know what it\l"
	.string "was that you all had.\p"
	.string "KAISER VICTOR: And I've borrowed two\n"
	.string "from the sky. The green one was meant\l"
	.string "for you.$"

Kaiser_Text_K11:
	.string "KAISER VICTOR: From the first line,\n"
	.string "then.$"

Kaiser_Text_KRetry:
	.string "KAISER VICTOR: You came back up. All\n"
	.string "those stairs.\p"
	.string "DR. RICHARDS: We'll come up as many\n"
	.string "times as it takes. I've cleared my WHOLE\l"
	.string "week.$"

Kaiser_Text_KDef:
	.string "KAISER VICTOR: The third line. It was\n"
	.string "the THIRD LINE.$"

Kaiser_Text_E1:
	.string "The white comes off him, like paint in\n"
	.string "the rain.$"

Kaiser_Text_E2:
	.string "VICTOR: He TOLD me. He wrote it down,\n"
	.string "and he told me, and he put “I'm sure it's\l"
	.string "nothing”, so that I wouldn't feel\l"
	.string "STUPID.\p"
	.string "VICTOR: You'd have got it right,\n"
	.string "RICHARDS. You'd have done all of it\l"
	.string "better than me.$"

Kaiser_Text_E3:
	.string "DR. RICHARDS: No. I'd have got a\n"
	.string "different line wrong. Everybody does.\p"
	.string "DR. RICHARDS: I'd have got somebody to\n"
	.string "CHECK it. That's all that it is, VICTOR.\l"
	.string "That's the only trick there's ever been.$"

Kaiser_Text_E4:
	.string "DR. RICHARDS holds out his hand.\p"
	.string "It isn't for the gauntlet. It's just his\n"
	.string "hand.$"

Kaiser_Text_E5:
	.string "VICTOR looks at it for a while. Then he\n"
	.string "takes the gauntlet off, and he gives\l"
	.string "him that, and then he takes the hand as\l"
	.string "well.$"

Kaiser_Text_E6:
	.string "DR. RICHARDS: Right. {PLAYER}, would you\n"
	.string "read this out to me? Slowly. And stop me\l"
	.string "if I do anything clever.$"

Kaiser_Text_E7:
	.string "You read him every line.\p"
	.string "You read him the third line twice.$"

Kaiser_Text_E8:
	.string "The sky goes back to being any old\n"
	.string "colour.\p"
	.string "Somewhere a long way down, it starts to\n"
	.string "rain on somebody's washing, and\l"
	.string "somebody SWEARS.$"

Kaiser_Text_E9:
	.string "VICTOR: One of the roofs. The third one\n"
	.string "from the bridge. Could that…\p"
	.string "DR. RICHARDS: I left that one in.$"

Kaiser_Text_E10:
	.string "The glass opens.$"

Kaiser_Text_J1:
	.string "JAMES: …dad that I…\p"
	.string "JAMES: …\p"
	.string "JAMES: Why's everyone STARING?$"

Kaiser_Text_J2:
	.string "DR. RICHARDS: That you WHAT? Tell your\n"
	.string "dad WHAT, JAMES?!\p"
	.string "JAMES: Huh? Oh.\p"
	.string "JAMES: That I left the SAUSAGES on.$"

Kaiser_Text_J3:
	.string "Nobody says anything.\p"
	.string "Then DR. RICHARDS starts laughing, and\n"
	.string "he can't stop, and then he isn't\l"
	.string "laughing. He's got hold of JAMES, and he\l"
	.string "doesn't let go.\p"
	.string "JAMES: Dad. DAD. You're squashing the\n"
	.string "sandwich.$"

Kaiser_Text_A1:
	.string "Something enormous and white looks\n"
	.string "down at all of you through the hole in\l"
	.string "the roof. It was never his. It was only\l"
	.string "being polite.\p"
	.string "It looks at VICTOR. It looks at the\n"
	.string "hand that he's still holding.$"

Kaiser_Text_A2:
	.string "Then it comes down the stairs of the\n"
	.string "sky, and it stands next to YOU.$"

Kaiser_Text_AFull:
	.string "It looks at your team, and it sees that\n"
	.string "there's no room. It bows, and it goes\l"
	.string "back up.$"

Kaiser_Text_V1:
	.string "VICTOR stays where he is. He's looking\n"
	.string "at the table.\p"
	.string "JAMES: …Are you coming?\p"
	.string "VICTOR: I beg your pardon?\p"
	.string "JAMES: There's LOADS of sausages.\n"
	.string "They're only black on one side.$"

Kaiser_Text_V2:
	.string "VICTOR: I put you in a JAR.\p"
	.string "JAMES: Yeah. Bring a plate, though. We\n"
	.string "haven't got enough plates.$"

Kaiser_Text_S1:
	.string "BROOKLET TOWN, about seven o'clock.\p"
	.string "It's raining a bit, on and off. The\n"
	.string "gutters are leaking. Two people are\l"
	.string "having an argument about a hedge.$"

Kaiser_Text_S2:
	.string "JAMES: That one's yours. That one's\n"
	.string "mine. That one's… It's more of a coal,\l"
	.string "that one.\p"
	.string "DR. BRUSE: I'll have it. I'm hungry. Don't\n"
	.string "make me say it twice.$"

Kaiser_Text_S3:
	.string "SCARLET: Who did the toast?\p"
	.string "VICTRON: I DID. IT IS BURNT ON BOTH\n"
	.string "SIDES. I HAVE IMPROVED IT.$"

Kaiser_Text_S4:
	.string "MAGNUS: I'm not staying.\p"
	.string "{NARRATOR}He's got two plates.$"

Kaiser_Text_S5:
	.string "MOM: There's a man by the gate. He's\n"
	.string "been stood there for ten minutes. He's\l"
	.string "brought his own plate.$"

Kaiser_Text_S6:
	.string "Nobody says anything.\p"
	.string "Then MOM pulls a chair out.\p"
	.string "MOM: You'll be the one who did my\n"
	.string "gutters.$"

Kaiser_Text_S7:
	.string "VICTOR sits down. He puts his plate on\n"
	.string "the table. It's got a chip in it.\p"
	.string "JAMES gives him a sausage. It's\n"
	.string "completely black.$"

Kaiser_Text_S8:
	.string "VICTOR looks at it from the left. He\n"
	.string "looks at it from the right.\p"
	.string "Everybody waits.$"

Kaiser_Text_S9:
	.string "VICTOR: It's nearly right.\p"
	.string "JAMES: It's BURNT.\p"
	.string "VICTOR: Yes.\p"
	.string "VICTOR: …Yes. Leave it. It's perfect.$"

Kaiser_Text_S10:
	.string "POKéMON REGISTONES\p"
	.string "Thank you for playing.$"

Kaiser_Text_S11:
	.string "…\p"
	.string "WADE: “And they all lived.”\p"
	.string "WADE: That's it. That's the last page. I\n"
	.string "didn't want to put “happily”. It felt\l"
	.string "like showing off.$"

Kaiser_Text_AV:
	.string "VICTOR: JAMES asked me to look at the\n"
	.string "fence.\p"
	.string "VICTOR: It's out by a little.\p"
	.string "VICTOR: …I'm leaving it.$"

Kaiser_Text_AW:
	.string "WADE: I kept the PIT chapter. I liked\n"
	.string "the PIT chapter. Shall I read it to you\l"
	.string "again?$"

Kaiser_Text_AWNo:
	.string "WADE: No? It's only the smell, isn't it?\n"
	.string "I'll do the voices for somebody else.$"

Kaiser_Text_AWGo:
	.string "WADE: “{PLAYER} lay down for a second…”$"

Kaiser_Text_ARing:
	.string "VICTRON: FIVE. AGAIN. I HAVE THE FORM\n"
	.string "READY. I HAVE HAD IT LAMINATED.$"

Kaiser_Text_ACan:
	.string "WADE: And {PLAYER} got a prize, because\n"
	.string "I'd got one left in my pocket.$"

Kaiser_Text_WOut:
	.string "WADE: Shall I shut the book? You can\n"
	.string "come back when you like.$"

Kaiser_Text_M37b:
	.string "MAGNUS: He's drawn LINES on the\n"
	.string "pavement. And everybody's standing on\l"
	.string "them. I used to have to THREATEN\l"
	.string "people.$"

Kaiser_Text_AfterR:
	.string "DR. RICHARDS: VICTOR's coming round at\n"
	.string "four. We're going to do the third line\l"
	.string "together.\p"
	.string "DR. RICHARDS: He says that I'm slow.\n"
	.string "He's bringing biscuits.$"

Kaiser_Text_AfterJ:
	.string "JAMES: Two years in a jar, and nobody\n"
	.string "fed my POKéMON.\p"
	.string "JAMES: ...They look great, actually.\n"
	.string "Don't tell them that I noticed.$"

Kaiser_Text_AfterMom:
	.string "MOM: That VICTOR washed up. Every\n"
	.string "plate. He wouldn't let me help.\p"
	.string "MOM: He asked if he could come on\n"
	.string "SUNDAY. I said that he'd better.$"

Kaiser_Text_AfterT:
	.string "TOMMY: Mum's back! She shouted at us\n"
	.string "TWICE before breakfast. It was\l"
	.string "brilliant.$"

Kaiser_Text_AfterB:
	.string "BILLY: Everything's got its colours\n"
	.string "again. I checked. I ran round and I\l"
	.string "checked ALL of it.$"

Kaiser_Text_AfterS:
	.string "VICTRON: I AM THE BABYSITTER ON\n"
	.string "TUESDAYS. THE REST OF THE WEEK I AM A\l"
	.string "CLIMBING FRAME.$"
