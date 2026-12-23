@ Registones: the bunker under DR. RICHARDS's lab, lowest floor. Made by scripts/post/bunker/story2.py
BrookletBunker_B3F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BrookletBunker_B3F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, BrookletBunker_B3F_OnTransition
	.byte 0

BrookletBunker_B3F_OnLoad:
	call_if_ge VAR_POST_GAME_STATE, 7, BrookletBunker_B3F_EventScript_Unplugged
	end

BrookletBunker_B3F_EventScript_Unplugged::
	setvar VAR_0x8004, BUNKER_BLOCKS_UNPLUGGED
	special SetBunkerBlocks
	return

@ TEMP_11 the face, 12 NUMBER TWO, 13 the gym guide, 14 the PORYGON
BrookletBunker_B3F_OnTransition:
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	call_if_ge VAR_POST_GAME_STATE, 7, BrookletBunker_B3F_EventScript_NobodyIsHome
	end

BrookletBunker_B3F_EventScript_NobodyIsHome::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setvar VAR_TEMP_2, 1
	savebgm MUS_ABANDONED_SHIP
	goto_if_set FLAG_RECEIVED_BUNKER_PORYGON, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_14
	return

BrookletBunker_B3F_EventScript_ComeCloser10::
	lockall
	setvar VAR_TEMP_2, 1
	call BrookletBunker_B3F_EventScript_FirstWords
	applymovement LOCALID_PLAYER, BrookletBunker_B3F_Movement_You10
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_James10
	waitmovement 0
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	goto BrookletBunker_B3F_EventScript_InFrontOfTheScreen
	end

BrookletBunker_B3F_EventScript_ComeCloser11::
	lockall
	setvar VAR_TEMP_2, 1
	call BrookletBunker_B3F_EventScript_FirstWords
	applymovement LOCALID_PLAYER, BrookletBunker_B3F_Movement_You11
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_James11
	waitmovement 0
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	goto BrookletBunker_B3F_EventScript_InFrontOfTheScreen
	end

BrookletBunker_B3F_EventScript_ComeCloser12::
	lockall
	setvar VAR_TEMP_2, 1
	call BrookletBunker_B3F_EventScript_FirstWords
	applymovement LOCALID_PLAYER, BrookletBunker_B3F_Movement_You12
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_James12
	waitmovement 0
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	goto BrookletBunker_B3F_EventScript_InFrontOfTheScreen
	end

BrookletBunker_B3F_EventScript_ComeCloser13::
	lockall
	setvar VAR_TEMP_2, 1
	call BrookletBunker_B3F_EventScript_FirstWords
	applymovement LOCALID_PLAYER, BrookletBunker_B3F_Movement_You13
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_James13
	waitmovement 0
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	goto BrookletBunker_B3F_EventScript_InFrontOfTheScreen
	end

BrookletBunker_B3F_EventScript_FirstWords::
	goto_if_set FLAG_MET_ARNIM, Common_EventScript_NopReturn
	msgbox BrookletBunker_B3F_Text_ComeCloser, MSGBOX_DEFAULT
	closemessage
	return

BrookletBunker_B3F_EventScript_InFrontOfTheScreen::
	setvar VAR_0x8004, ARNIM_FACE_STATIC
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 30
	goto_if_set FLAG_MET_ARNIM, BrookletBunker_B3F_EventScript_Again
	msgbox BrookletBunker_B3F_Text_FindingMyFace, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_ON
	setvar VAR_0x8004, ARNIM_FACE_GLITCH
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 40
	setvar VAR_0x8004, ARNIM_FACE_CALM
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 40
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_HowDoILook, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_CALM
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_TheTvTalks, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_NotATelevision, MSGBOX_DEFAULT
	msgbox BrookletBunker_B3F_Text_InMyHead, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_CALM
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_FiftyOneYears, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_CALM
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_EverybodyKnows, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_YouCameBack, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_SMILING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_IKickedIt, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_ANGRY
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_Antique, MSGBOX_DEFAULT
	msgbox BrookletBunker_B3F_Text_WhereAreTheMasks, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_OnFaces, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_SMILING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	closemessage
	delay 40
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_IfYouStillWork, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, ARNIM_FACE_SMILING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 20
	setvar VAR_0x8004, ARNIM_FACE_GLITCH
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	playse SE_M_THUNDER_WAVE
	msgbox BrookletBunker_B3F_Text_Noodles, MSGBOX_DEFAULT
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_JamesShakes
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	setvar VAR_0x8004, ARNIM_FACE_GLITCH
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	playse SE_M_THUNDER_WAVE
	msgbox BrookletBunker_B3F_Text_Seventeen, MSGBOX_DEFAULT
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_JamesShakes
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	setvar VAR_0x8004, ARNIM_FACE_GLITCH
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	playse SE_M_THUNDER_WAVE
	msgbox BrookletBunker_B3F_Text_Lawnmower, MSGBOX_DEFAULT
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_JamesShakes
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	closemessage
	setvar VAR_0x8004, ARNIM_FACE_SMILING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	message BrookletBunker_B3F_Text_JamesIsntMoving
	waitmessage
	dynmultichoice 17, 3, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, BrookletBunker_B3F_Text_OptionJames, BrookletBunker_B3F_Text_OptionNewspaper, BrookletBunker_B3F_Text_OptionLunch
	copyvar VAR_TEMP_3, VAR_RESULT
	closemessage
	setvar VAR_0x8004, ARNIM_FACE_GLITCH
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	playse SE_M_THUNDER_WAVE
	msgbox BrookletBunker_B3F_Text_Homework, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, ARNIM_FACE_SMILING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 100
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	switch VAR_TEMP_3
	case 0, BrookletBunker_B3F_EventScript_HeardJames
	case 1, BrookletBunker_B3F_EventScript_HeardNewspaper
	msgbox BrookletBunker_B3F_Text_HeardLunch, MSGBOX_DEFAULT
	goto BrookletBunker_B3F_EventScript_NeverInMyLife
	end

BrookletBunker_B3F_EventScript_HeardJames::
	msgbox BrookletBunker_B3F_Text_HeardJames, MSGBOX_DEFAULT
	goto BrookletBunker_B3F_EventScript_NeverInMyLife
	end

BrookletBunker_B3F_EventScript_HeardNewspaper::
	msgbox BrookletBunker_B3F_Text_HeardNewspaper, MSGBOX_DEFAULT
	goto BrookletBunker_B3F_EventScript_NeverInMyLife
	end

BrookletBunker_B3F_EventScript_NeverInMyLife::
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox BrookletBunker_B3F_Text_NeverInMyLife, MSGBOX_DEFAULT
	setflag FLAG_MET_ARNIM
	goto BrookletBunker_B3F_EventScript_GetThem
	end

BrookletBunker_B3F_EventScript_Again::
	setvar VAR_0x8004, ARNIM_FACE_CALM
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_Again, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_CALM
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace

BrookletBunker_B3F_EventScript_GetThem::
	setvar VAR_0x8004, ARNIM_FACE_ANGRY
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_GetThem, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BUNKER_NUMBER_TWO, BrookletBunker_B3F_Movement_NumberTwoSteps
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox BrookletBunker_B3F_Text_Yo, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, BrookletBunker_B3F_EventScript_Boss0
	case 1, BrookletBunker_B3F_EventScript_Boss1
	case 2, BrookletBunker_B3F_EventScript_Boss2
	end

BrookletBunker_B3F_EventScript_Boss0::
	multi_2_vs_2 TRAINER_ARNIM, BrookletBunker_B3F_Text_ArnimDefeat, TRAINER_NUMBER_TWO, BrookletBunker_B3F_Text_NumberTwoDefeat, PARTNER_JAMES_BUNKER_ARMAROUGE
	goto BrookletBunker_B3F_EventScript_AfterTheBattle
	end

BrookletBunker_B3F_EventScript_Boss1::
	multi_2_vs_2 TRAINER_ARNIM, BrookletBunker_B3F_Text_ArnimDefeat, TRAINER_NUMBER_TWO, BrookletBunker_B3F_Text_NumberTwoDefeat, PARTNER_JAMES_BUNKER_EMPOLEON
	goto BrookletBunker_B3F_EventScript_AfterTheBattle
	end

BrookletBunker_B3F_EventScript_Boss2::
	multi_2_vs_2 TRAINER_ARNIM, BrookletBunker_B3F_Text_ArnimDefeat, TRAINER_NUMBER_TWO, BrookletBunker_B3F_Text_NumberTwoDefeat, PARTNER_JAMES_BUNKER_CHESNAUGHT
	goto BrookletBunker_B3F_EventScript_AfterTheBattle
	end

BrookletBunker_B3F_EventScript_AfterTheBattle::
	switch VAR_RESULT
	case B_OUTCOME_WON, BrookletBunker_B3F_EventScript_TheMaskCracks
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

BrookletBunker_B3F_EventScript_TheMaskCracks::
	lockall
	settrainerflag TRAINER_ARNIM
	settrainerflag TRAINER_NUMBER_TWO
	setvar VAR_0x8004, ARNIM_FACE_GLITCH
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 40
	playse SE_ICE_CRACK
	applymovement LOCALID_BUNKER_NUMBER_TWO, BrookletBunker_B3F_Movement_JamesShakes
	waitmovement 0
	delay 20
	playse SE_ICE_BREAK
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_BUNKER_NUMBER_TWO
	clearflag FLAG_TEMP_13
	addobject LOCALID_BUNKER_B3F_GYM_GUIDE
	delay 20
	fadescreen FADE_FROM_WHITE
	delay 60
	msgbox BrookletBunker_B3F_Text_YoAgain, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox BrookletBunker_B3F_Text_TheGymGuide, MSGBOX_DEFAULT
	msgbox BrookletBunker_B3F_Text_AllEight, MSGBOX_DEFAULT
	msgbox BrookletBunker_B3F_Text_JustMyJob, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GYM_GUIDE_FOUND
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_IKeptEveryName, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_SMILING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_WhoStrong, MSGBOX_DEFAULT
	setvar VAR_0x8004, ARNIM_FACE_TALKING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_OnlyBeingPolite, MSGBOX_DEFAULT
	msgbox BrookletBunker_B3F_Text_OldFriend, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, ARNIM_FACE_SMILING
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	delay 20
	msgbox BrookletBunker_B3F_Text_OrdinaryPlug, MSGBOX_DEFAULT
	msgbox BrookletBunker_B3F_Text_PullThePlug, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, NO, BrookletBunker_B3F_EventScript_JamesPulls
	applymovement LOCALID_PLAYER, BrookletBunker_B3F_Movement_ToThePlug
	waitmovement 0
	goto BrookletBunker_B3F_EventScript_LastWords
	end

BrookletBunker_B3F_EventScript_JamesPulls::
	msgbox BrookletBunker_B3F_Text_IveGotTheArm, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B3F_Movement_ToThePlug
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
BrookletBunker_B3F_EventScript_LastWords::
	setvar VAR_0x8004, ARNIM_FACE_ANGRY
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	msgbox BrookletBunker_B3F_Text_KnockOneDown, MSGBOX_DEFAULT
	closemessage
	playse SE_SWITCH
	setvar VAR_0x8004, ARNIM_FACE_OFF
	setvar VAR_0x8005, LOCALID_BUNKER_ARNIM
	special SetArnimFace
	setvar VAR_0x8004, BUNKER_BLOCKS_UNPLUGGED
	special SetBunkerBlocks
	special DrawWholeMapView
	fadeoutbgm 1
	playse SE_PC_OFF
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	delay 100
	msgbox BrookletBunker_B3F_Text_TheDot, MSGBOX_DEFAULT
	closemessage
	delay 50
	removeobject LOCALID_BUNKER_ARNIM
	delay 30
	msgbox BrookletBunker_B3F_Text_ThenItsGone, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_VEND
	delay 40
	clearflag FLAG_TEMP_14
	addobject LOCALID_BUNKER_PORYGON
	playse SE_FALL
	applymovement LOCALID_BUNKER_PORYGON, BrookletBunker_B3F_Movement_PorygonLands
	waitmovement 0
	playmoncry SPECIES_PORYGON, CRY_MODE_NORMAL
	waitmoncry
	msgbox BrookletBunker_B3F_Text_SomethingFellOut, MSGBOX_DEFAULT
	msgbox BrookletBunker_B3F_Text_ItWantsToCome, MSGBOX_DEFAULT
	call BrookletBunker_B3F_EventScript_GivePorygon
	msgbox BrookletBunker_B3F_Text_LetsGoUp, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 7
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	warpsilent MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 8
	waitstate
	end

@ ---- the PORYGON. It waits here if there was no room for it
BrookletBunker_B3F_EventScript_Porygon::
	lock
	faceplayer
	playmoncry SPECIES_PORYGON, CRY_MODE_NORMAL
	waitmoncry
	msgbox BrookletBunker_B3F_Text_ItWantsToCome, MSGBOX_DEFAULT
	call BrookletBunker_B3F_EventScript_GivePorygon
	release
	end

BrookletBunker_B3F_EventScript_GivePorygon::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PORYGON
	givemon SPECIES_PORYGON, 60, ITEM_UPGRADE, move1=MOVE_TRI_ATTACK, move2=MOVE_THUNDERBOLT, move3=MOVE_ICE_BEAM, move4=MOVE_RECOVER
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, BrookletBunker_B3F_EventScript_PorygonToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, BrookletBunker_B3F_EventScript_PorygonToPC
	msgbox BrookletBunker_B3F_Text_NoRoomForIt, MSGBOX_DEFAULT
	return

BrookletBunker_B3F_EventScript_PorygonToParty::
	call BrookletBunker_B3F_EventScript_PorygonFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NopReturn
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

BrookletBunker_B3F_EventScript_PorygonToPC::
	call BrookletBunker_B3F_EventScript_PorygonFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BrookletBunker_B3F_EventScript_PorygonSentToPC
	call Common_EventScript_NameReceivedBoxMon
BrookletBunker_B3F_EventScript_PorygonSentToPC::
	call Common_EventScript_TransferredToPC
	return

BrookletBunker_B3F_EventScript_PorygonFanfare::
	setflag FLAG_RECEIVED_BUNKER_PORYGON
	bufferspeciesname STR_VAR_2, SPECIES_PORYGON
	removeobject LOCALID_BUNKER_PORYGON
	playfanfare MUS_OBTAIN_ITEM
	message BrookletBunker_B3F_Text_PorygonJoined
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_PORYGON
	return

BrookletBunker_B3F_EventScript_Screen::
	msgbox BrookletBunker_B3F_Text_Screen, MSGBOX_SIGN
	end

BrookletBunker_B3F_EventScript_Tape::
	msgbox BrookletBunker_B3F_Text_Tape, MSGBOX_SIGN
	end

BrookletBunker_B3F_Movement_You10:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_James10:
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_You11:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_James11:
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_You12:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_James12:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_You13:
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_James13:
	walk_up
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BrookletBunker_B3F_Movement_JamesShakes:
	walk_in_place_fast_up
	walk_in_place_fast_up
	step_end

BrookletBunker_B3F_Movement_NumberTwoSteps:
	walk_down
	walk_right
	step_end

BrookletBunker_B3F_Movement_ToThePlug:
	walk_up
	step_end

BrookletBunker_B3F_Movement_PorygonLands:
	jump_in_place_down
	delay_16
	walk_in_place_fast_left
	walk_in_place_fast_right
	walk_in_place_fast_down
	step_end

BrookletBunker_B3F_Text_Screen:
	.string "The screen is dark. You can see\n"
	.string "yourself in it.$"


BrookletBunker_B3F_Text_Tape:
	.string "Fifty-one years of BROOKLET TOWN.\n"
	.string "Every tape stands still.$"


BrookletBunker_B3F_Text_ComeCloser:
	.string "???: Come closer. I don't bite. I haven't\n"
	.string "had teeth since the war.$"


BrookletBunker_B3F_Text_FindingMyFace:
	.string "???: One moment. I'm looking for my\n"
	.string "face.$"


BrookletBunker_B3F_Text_HowDoILook:
	.string "???: There. How do I look?$"


BrookletBunker_B3F_Text_TheTvTalks:
	.string "JAMES: …The TV's talking.$"


BrookletBunker_B3F_Text_NotATelevision:
	.string "ARNIM: I am not a TELEVISION. I am DR.\n"
	.string "ARNIM.\p"
	.string "ARNIM: My body gave out a long time ago,\n"
	.string "so I moved.$"


BrookletBunker_B3F_Text_InMyHead:
	.string "ARNIM: You're standing in my head.\n"
	.string "Those are my memories, going around\l"
	.string "behind you. Please don't lean on\l"
	.string "anything.$"


BrookletBunker_B3F_Text_FiftyOneYears:
	.string "ARNIM: Fifty-one years of BROOKLET\n"
	.string "TOWN, all of it on tape. I know what you\l"
	.string "had for breakfast.\p"
	.string "ARNIM: I know about the NEWSPAPER in\n"
	.string "your SHOES.$"


BrookletBunker_B3F_Text_EverybodyKnows:
	.string "JAMES: How does EVERYBODY know about\n"
	.string "the newspaper?$"


BrookletBunker_B3F_Text_YouCameBack:
	.string "ARNIM: And JAMES. My best customer. Did\n"
	.string "you like the chair?$"


BrookletBunker_B3F_Text_IKickedIt:
	.string "JAMES: I kicked it.$"


BrookletBunker_B3F_Text_Antique:
	.string "ARNIM: …That was an ANTIQUE.$"


BrookletBunker_B3F_Text_WhereAreTheMasks:
	.string "JAMES: There were SIX masks. Where are\n"
	.string "the rest?$"


BrookletBunker_B3F_Text_OnFaces:
	.string "ARNIM: On faces, of course. Where else\n"
	.string "would you wear a mask?$"


BrookletBunker_B3F_Text_IfYouStillWork:
	.string "ARNIM: But let's see if YOU still work,\n"
	.string "JAMES.$"


BrookletBunker_B3F_Text_Noodles:
	.string "ARNIM: NOODLES.$"


BrookletBunker_B3F_Text_Seventeen:
	.string "ARNIM: SEVENTEEN.$"


BrookletBunker_B3F_Text_Lawnmower:
	.string "ARNIM: LAWNMOWER.$"


BrookletBunker_B3F_Text_JamesIsntMoving:
	.string "JAMES isn't moving. He's staring at the\n"
	.string "screen. What do you shout?$"


BrookletBunker_B3F_Text_Homework:
	.string "ARNIM: …HOMEWORK.$"


BrookletBunker_B3F_Text_HeardJames:
	.string "JAMES: I heard you! I was just letting\n"
	.string "him finish.$"


BrookletBunker_B3F_Text_HeardNewspaper:
	.string "JAMES: Not so LOUD! There are people\n"
	.string "here!$"


BrookletBunker_B3F_Text_HeardLunch:
	.string "JAMES: Where?!$"


BrookletBunker_B3F_Text_NeverInMyLife:
	.string "JAMES: And HOMEWORK? That one was\n"
	.string "never going to work.\p"
	.string "JAMES: I've never done homework in my\n"
	.string "LIFE.$"


BrookletBunker_B3F_Text_Again:
	.string "ARNIM: Again? I have all the time in the\n"
	.string "world. I'm a BASEMENT.$"


BrookletBunker_B3F_Text_GetThem:
	.string "ARNIM: NUMBER TWO! Get them out of my\n"
	.string "head!$"


BrookletBunker_B3F_Text_Yo:
	.string "NUMBER TWO: Yo! …I mean: INTRUDERS.$"


BrookletBunker_B3F_Text_ArnimDefeat:
	.string "My memory! You've scratched my MEMORY!$"


BrookletBunker_B3F_Text_NumberTwoDefeat:
	.string "…Yo.$"


BrookletBunker_B3F_Text_YoAgain:
	.string "NUMBER TWO: …Yo. How's it going,\n"
	.string "CHAMPION {PLAYER}?$"


BrookletBunker_B3F_Text_TheGymGuide:
	.string "It's the GUIDE. The one who's always\n"
	.string "waiting by the door.\p"
	.string "JAMES: By WHICH door?$"


BrookletBunker_B3F_Text_AllEight:
	.string "GUIDE: …All of them. I was in all eight\n"
	.string "of them.\p"
	.string "GUIDE: How did I get around so fast?\n"
	.string "Did I ever SLEEP?$"


BrookletBunker_B3F_Text_JustMyJob:
	.string "GUIDE: I told everybody how to win. And\n"
	.string "then I came down here, and told HIM\l"
	.string "who'd won.\p"
	.string "GUIDE: I thought it was just my JOB.$"


BrookletBunker_B3F_Text_IKeptEveryName:
	.string "ARNIM: And I kept every name. The\n"
	.string "strong ones. The GIFTED ones.$"


BrookletBunker_B3F_Text_WhoStrong:
	.string "JAMES: It's over! You lost! Your face is\n"
	.string "all wobbly!$"


BrookletBunker_B3F_Text_OnlyBeingPolite:
	.string "ARNIM: Oh, I lost. But my list left the\n"
	.string "building four minutes ago. I was only\l"
	.string "being polite.$"


BrookletBunker_B3F_Text_OldFriend:
	.string "ARNIM: It went to an old friend. A\n"
	.string "soldier. His claws come off at night.$"


BrookletBunker_B3F_Text_OrdinaryPlug:
	.string "There's one thick cable under the\n"
	.string "screen. At the end of it, there's a\l"
	.string "perfectly ordinary plug.$"


BrookletBunker_B3F_Text_PullThePlug:
	.string "Pull the plug?$"


BrookletBunker_B3F_Text_IveGotTheArm:
	.string "JAMES: Let me. I've got the arm for it.$"


BrookletBunker_B3F_Text_KnockOneDown:
	.string "ARNIM: Knock one down, child, and two m$"


BrookletBunker_B3F_Text_TheDot:
	.string "There's a little white dot in the middle\n"
	.string "of the screen. It stays there for a\l"
	.string "while.$"


BrookletBunker_B3F_Text_ThenItsGone:
	.string "Then it's gone.$"


BrookletBunker_B3F_Text_SomethingFellOut:
	.string "Something fell out of the bottom of\n"
	.string "the computer.\p"
	.string "It's a PORYGON. It's been in there for a\n"
	.string "very long time.$"


BrookletBunker_B3F_Text_ItWantsToCome:
	.string "PORYGON looks at you as if you were the\n"
	.string "first real thing it has ever seen. It\l"
	.string "wants to come along!$"


BrookletBunker_B3F_Text_NoRoomForIt:
	.string "But there's no room for it anywhere. It\n"
	.string "will wait right here.$"


BrookletBunker_B3F_Text_PorygonJoined:
	.string "PORYGON joined you!$"


BrookletBunker_B3F_Text_LetsGoUp:
	.string "GUIDE: Can we go up? I'd like to see one\n"
	.string "of those places from the OUTSIDE.$"


BrookletBunker_B3F_Text_OptionJames:
	.string "JAMES!$"

BrookletBunker_B3F_Text_OptionNewspaper:
	.string "NEWSPAPER!$"

BrookletBunker_B3F_Text_OptionLunch:
	.string "LUNCH!$"

