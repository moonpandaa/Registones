@ Registones: the LEADER. Made by scripts/missions/leader/install.py (words in words.py)
@ ------------------------------------------------------------------ EISEN CITY: BRUSE rings
Leader_EventScript_Ring::
	call Leader_EventScript_IsItTime
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto_if_ne VAR_EISEN_SCENE, 0, Common_EventScript_NopReturn
	goto_if_ne VAR_THE_LEADER, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_GENERAL_RANG, Common_EventScript_NopReturn
	setvar VAR_TEMP_3, 1
	return

Leader_EventScript_Call::
	lockall
	setvar VAR_TEMP_3, 0
	setflag FLAG_GENERAL_RANG
	setvar VAR_THE_LEADER, 1
	delay 40
	pokenavcall Leader_Text_Call
	waitmessage
	delay 30
	msgbox Leader_Text_Hung, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ ------------------------------------------------------------------ ALPENWALD: TEMP_15 the GENERAL, 16 RED MACHOLK, 17 DR. BRUSE. VAR_TEMP_8 1 = you've just noticed, 2 = you stand in front of him
Leader_EventScript_SetUpTown::
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	goto_if_lt VAR_THE_LEADER, 2, Common_EventScript_NopReturn
	goto_if_ge VAR_THE_LEADER, 4, Common_EventScript_NopReturn
	call Leader_EventScript_IsItTime
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto_if_eq VAR_THE_LEADER, 3, Leader_EventScript_Hums
	goto_if_set FLAG_DINNER_SUSAN_SAID_YES, Leader_EventScript_Hums
	goto_if_set FLAG_DINNER_SUSAN_FOUND_1, Common_EventScript_NopReturn
Leader_EventScript_Hums::
	savebgm MUS_RS_FINE
	setobjectmovementtype 1, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype 2, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype 3, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_FORTREE_BOY, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype 5, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_FORTREE_GAMEBOY_KID, MOVEMENT_TYPE_FACE_RIGHT
	goto_if_eq VAR_THE_LEADER, 3, Leader_EventScript_SetUpRed
	goto_if_set FLAG_HEARD_THE_HUM, Common_EventScript_NopReturn
	setvar VAR_TEMP_8, 1
	return

@ VAR_RESULT: is it the right part of the post-game? (28 to 39 belong to VICTOR)
Leader_EventScript_IsItTime::
	setvar VAR_RESULT, FALSE
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_lt VAR_POST_GAME_STATE, 12, Common_EventScript_NopReturn
	goto_if_between VAR_POST_GAME_STATE, 28, 39, Common_EventScript_NopReturn
	setvar VAR_RESULT, TRUE
	return

@ ------------------------------------------------------------------ six people with something green. Any four of them, and the fourth tells you
Leader_EventScript_SetUpGreen::
	setflag FLAG_GREEN_PEOPLE_AWAY
	call Leader_EventScript_IsItTime
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto_if_lt VAR_THE_LEADER, 1, Common_EventScript_NopReturn
	clearflag FLAG_GREEN_PEOPLE_AWAY
	return

Leader_EventScript_Green1::
	lockall
	faceplayer
	goto_if_ge VAR_THE_LEADER, 4, Leader_EventScript_GreenWell
	goto_if_set FLAG_GREEN_1, Leader_EventScript_GreenAgain1
	setflag FLAG_GREEN_1
	msgbox Leader_Text_Green1, MSGBOX_DEFAULT
	closemessage
	goto Leader_EventScript_GreenCount

Leader_EventScript_GreenAgain1::
	msgbox Leader_Text_GreenAgain1, MSGBOX_DEFAULT
	goto Leader_EventScript_End

Leader_EventScript_Green2::
	lockall
	faceplayer
	goto_if_ge VAR_THE_LEADER, 4, Leader_EventScript_GreenWell
	goto_if_set FLAG_GREEN_2, Leader_EventScript_GreenAgain2
	setflag FLAG_GREEN_2
	msgbox Leader_Text_Green2, MSGBOX_DEFAULT
	closemessage
	goto Leader_EventScript_GreenCount

Leader_EventScript_GreenAgain2::
	msgbox Leader_Text_GreenAgain2, MSGBOX_DEFAULT
	goto Leader_EventScript_End

Leader_EventScript_Green3::
	lockall
	faceplayer
	goto_if_ge VAR_THE_LEADER, 4, Leader_EventScript_GreenWell
	goto_if_set FLAG_GREEN_3, Leader_EventScript_GreenAgain3
	setflag FLAG_GREEN_3
	msgbox Leader_Text_Green3, MSGBOX_DEFAULT
	closemessage
	goto Leader_EventScript_GreenCount

Leader_EventScript_GreenAgain3::
	msgbox Leader_Text_GreenAgain3, MSGBOX_DEFAULT
	goto Leader_EventScript_End

Leader_EventScript_Green4::
	lockall
	faceplayer
	goto_if_ge VAR_THE_LEADER, 4, Leader_EventScript_GreenWell
	goto_if_set FLAG_GREEN_4, Leader_EventScript_GreenAgain4
	setflag FLAG_GREEN_4
	msgbox Leader_Text_Green4, MSGBOX_DEFAULT
	closemessage
	goto Leader_EventScript_GreenCount

Leader_EventScript_GreenAgain4::
	msgbox Leader_Text_GreenAgain4, MSGBOX_DEFAULT
	goto Leader_EventScript_End

Leader_EventScript_Green5::
	lockall
	faceplayer
	goto_if_ge VAR_THE_LEADER, 4, Leader_EventScript_GreenWell
	goto_if_set FLAG_GREEN_5, Leader_EventScript_GreenAgain5
	setflag FLAG_GREEN_5
	msgbox Leader_Text_Green5, MSGBOX_DEFAULT
	closemessage
	goto Leader_EventScript_GreenCount

Leader_EventScript_GreenAgain5::
	msgbox Leader_Text_GreenAgain5, MSGBOX_DEFAULT
	goto Leader_EventScript_End

Leader_EventScript_Green6::
	lockall
	faceplayer
	goto_if_ge VAR_THE_LEADER, 4, Leader_EventScript_GreenWell
	goto_if_set FLAG_GREEN_6, Leader_EventScript_GreenAgain6
	setflag FLAG_GREEN_6
	msgbox Leader_Text_Green6, MSGBOX_DEFAULT
	closemessage
	goto Leader_EventScript_GreenCount

Leader_EventScript_GreenAgain6::
	msgbox Leader_Text_GreenAgain6, MSGBOX_DEFAULT
	goto Leader_EventScript_End

Leader_EventScript_GreenWell::
	msgbox Leader_Text_GreenWell, MSGBOX_DEFAULT
	goto Leader_EventScript_End

Leader_EventScript_GreenCount::
	addvar VAR_GREEN_PEOPLE, 1
	goto_if_ne VAR_GREEN_PEOPLE, 4, Leader_EventScript_End
	delay 40
	msgbox Leader_Text_Tell1, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	delay 30
	msgbox Leader_Text_Tell2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Leader_Text_Tell3, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THE_LEADER, 2
	releaseall
	end

Leader_EventScript_SetUpRed::
	clearflag FLAG_TEMP_16
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_ne VAR_TEMP_0, 9, Common_EventScript_NopReturn
	goto_if_ne VAR_TEMP_1, 11, Common_EventScript_NopReturn
	setflag FLAG_TEMP_HIDE_FOLLOWER
	setvar VAR_TEMP_8, 2
	return

Leader_EventScript_EnterTown::
	lockall
	setvar VAR_TEMP_8, 0
	setflag FLAG_HEARD_THE_HUM
	delay 60
	msgbox Leader_Text_Enter, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Leader_EventScript_Hum0::
	lock
	delay 10
	faceplayer
	msgbox Leader_Text_Hum0, MSGBOX_DEFAULT
	closemessage
	setobjectmovementtype VAR_LAST_TALKED, MOVEMENT_TYPE_FACE_RIGHT
	release
	end

Leader_EventScript_Hum1::
	lock
	delay 18
	faceplayer
	msgbox Leader_Text_Hum1, MSGBOX_DEFAULT
	closemessage
	setobjectmovementtype VAR_LAST_TALKED, MOVEMENT_TYPE_FACE_RIGHT
	release
	end

Leader_EventScript_Hum2::
	lock
	delay 26
	msgbox Leader_Text_Hum2, MSGBOX_DEFAULT
	closemessage
	setobjectmovementtype VAR_LAST_TALKED, MOVEMENT_TYPE_FACE_RIGHT
	release
	end

Leader_EventScript_Hum3::
	lock
	delay 34
	faceplayer
	msgbox Leader_Text_Hum3, MSGBOX_DEFAULT
	closemessage
	setobjectmovementtype VAR_LAST_TALKED, MOVEMENT_TYPE_FACE_RIGHT
	release
	end

Leader_EventScript_Hum4::
	lock
	delay 42
	faceplayer
	msgbox Leader_Text_Hum4, MSGBOX_DEFAULT
	closemessage
	setobjectmovementtype VAR_LAST_TALKED, MOVEMENT_TYPE_FACE_RIGHT
	release
	end

@ ------------------------------------------------------------------ in SCORCHED SLAB the GENERAL stands in front of the door. TEMP_11 there, 12 next to it
Leader_EventScript_SetUpSlab::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_ne VAR_THE_LEADER, 2, Common_EventScript_NopReturn
	call Leader_EventScript_IsItTime
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	goto_if_set FLAG_GENERAL_TOLD, Leader_EventScript_SlabTold
	clearflag FLAG_TEMP_11
	return

Leader_EventScript_SlabTold::
	clearflag FLAG_TEMP_12
	return

Leader_EventScript_General::
	lockall
	faceplayer
	msgbox Leader_Text_G1, MSGBOX_DEFAULT
	msgbox Leader_Text_G2, MSGBOX_DEFAULT
	msgbox Leader_Text_G3, MSGBOX_DEFAULT
	msgbox Leader_Text_G4, MSGBOX_DEFAULT
	msgbox Leader_Text_G5, MSGBOX_DEFAULT
	msgbox Leader_Text_G6, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GENERAL_TOLD
	delay 20
	applymovement LOCALID_LEADER_GUARD, Leader_EventScript_M_StepsAside
	waitmovement LOCALID_LEADER_GUARD
	delay 20
	msgbox Leader_Text_G7, MSGBOX_DEFAULT
	releaseall
	end

Leader_EventScript_GeneralAgain::
	lock
	faceplayer
	msgbox Leader_Text_G7, MSGBOX_DEFAULT
	release
	end

Leader_EventScript_OpenTheSlab::
	goto_if_lt VAR_THE_LEADER, 2, Leader_EventScript_SlabShut
	goto_if_between VAR_POST_GAME_STATE, 28, 39, Leader_EventScript_SlabShut
	setmetatile 7, 2, 524, FALSE
Leader_EventScript_SlabShut::
	end

Leader_EventScript_GoIn::
	lockall
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_QUIET_ROOMS, 7, 46
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ under the slab. TEMP_11 to 13 the ones who stand in the quiet room, 14 the GENERAL on a visit. VAR_TEMP_1 all the doors, 2 OTIS, 3 WENDY, 4 what starts by itself
Leader_EventScript_SetUpRooms::
	setflag FLAG_TEMP_HIDE_FOLLOWER
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_2, 1
	setvar VAR_TEMP_3, 1
	call_if_set FLAG_BEAT_OTIS, Leader_EventScript_NoOtis
	call_if_set FLAG_BEAT_WENDY, Leader_EventScript_NoWendy
	call_if_ge VAR_THE_LEADER, 4, Leader_EventScript_VisitingTime
	getplayerxy VAR_TEMP_5, VAR_TEMP_6
	call_if_ge VAR_TEMP_6, 21, Leader_EventScript_NotInTheQuiet
	copyvar VAR_TEMP_4, VAR_QUIET_ROOM
	call_if_ge VAR_QUIET_OBEYED, 1, Leader_EventScript_StandA
	call_if_ge VAR_QUIET_OBEYED, 2, Leader_EventScript_StandB
	call_if_ge VAR_QUIET_OBEYED, 3, Leader_EventScript_StandC
	goto_if_ne VAR_TEMP_4, 4, Leader_EventScript_SetUpEnd
	goto_if_lt VAR_THE_LEADER, 4, Leader_EventScript_SetUpEnd
	setvar VAR_TEMP_4, 0
Leader_EventScript_SetUpEnd::
	end

Leader_EventScript_NoOtis::
	setvar VAR_TEMP_2, 0
	return

Leader_EventScript_NoWendy::
	setvar VAR_TEMP_3, 0
	return

Leader_EventScript_VisitingTime::
	clearflag FLAG_TEMP_14
	return

Leader_EventScript_NotInTheQuiet::
	setvar VAR_QUIET_ROOM, 0
	goto_if_lt VAR_TEMP_6, 46, Common_EventScript_NopReturn
	setvar VAR_QUIET_OBEYED, 0
	goto_if_set FLAG_BEAT_OTIS, Common_EventScript_NopReturn
	setvar VAR_QUIET_ROOM, 5
	return

Leader_EventScript_StandA::
	clearflag FLAG_TEMP_11
	return

Leader_EventScript_StandB::
	clearflag FLAG_TEMP_12
	return

Leader_EventScript_StandC::
	clearflag FLAG_TEMP_13
	return

Leader_EventScript_RoomsFrame::
	map_script_2 VAR_TEMP_4, 1, Leader_EventScript_Voice1
	map_script_2 VAR_TEMP_4, 2, Leader_EventScript_Voice2
	map_script_2 VAR_TEMP_4, 3, Leader_EventScript_Voice3
	map_script_2 VAR_TEMP_4, 4, Leader_EventScript_HisRoom
	map_script_2 VAR_TEMP_4, 5, Leader_EventScript_ComesIn
	.2byte 0

Leader_EventScript_ComesIn::
	lockall
	setvar VAR_TEMP_4, 0
	setvar VAR_QUIET_ROOM, 0
	delay 40
	msgbox Leader_Text_In, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Leader_EventScript_Phone::
	lockall
	msgbox Leader_Text_Phone, MSGBOX_DEFAULT
	msgbox Leader_Text_PhoneAsk, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	closemessage
	goto_if_eq VAR_RESULT, YES, Leader_EventScript_Listen
	goto Leader_EventScript_LeaveIt

Leader_EventScript_Listen::
	msgbox Leader_Text_PhoneYes, MSGBOX_DEFAULT
	releaseall
	end

Leader_EventScript_LeaveIt::
	msgbox Leader_Text_PhoneNo, MSGBOX_DEFAULT
	releaseall
	end

Leader_EventScript_Cell::
	lockall
	msgbox Leader_Text_Cell, MSGBOX_DEFAULT
	releaseall
	end

Leader_EventScript_Stander::
	lock
	msgbox Leader_Text_Stander, MSGBOX_DEFAULT
	release
	end

Leader_EventScript_Speaker::
	lockall
	msgbox Leader_Text_Clock, MSGBOX_DEFAULT
	msgbox Leader_Text_Speak, MSGBOX_DEFAULT
	releaseall
	end

Leader_EventScript_OtisTurns::
Leader_EventScript_Otis::
	lockall
	setvar VAR_TEMP_2, 0
	fadeoutbgm 1
	msgbox Leader_Text_Oguard, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_LEADER_OTIS, Common_Movement_FaceDown
	waitmovement 0
	delay 30
	msgbox Leader_Text_Oask, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	closemessage
	goto_if_eq VAR_RESULT, YES, Leader_EventScript_OtisFights
	goto Leader_EventScript_OtisFights

Leader_EventScript_OtisFights::
	msgbox Leader_Text_Ofight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_PATIENT_OTIS, Leader_Text_ODef
	lockall
	setflag FLAG_BEAT_OTIS
	delay 30
	msgbox Leader_Text_OWake, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEADER_OTIS, Leader_EventScript_M_RunsOut
	waitmovement 0
	removeobject LOCALID_LEADER_OTIS
	special HealPlayerParty
	releaseall
	end

Leader_EventScript_WendyTurns::
Leader_EventScript_Wendy::
	lockall
	setvar VAR_TEMP_3, 0
	fadeoutbgm 1
	msgbox Leader_Text_Wguard, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_LEADER_WENDY, Common_Movement_FaceDown
	waitmovement 0
	delay 30
	msgbox Leader_Text_Wfight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_PATIENT_WENDY, Leader_Text_WDef
	lockall
	setflag FLAG_BEAT_WENDY
	delay 30
	msgbox Leader_Text_WWake, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEADER_WENDY, Leader_EventScript_M_WalksOut
	waitmovement 0
	removeobject LOCALID_LEADER_WENDY
	special HealPlayerParty
	releaseall
	end

@ ------------------------------------------------------------------ the quiet room: do what he says and you start again
Leader_EventScript_IntoTheQuiet::
	lockall
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	goto_if_set FLAG_MET_STERN, Leader_EventScript_StraightToHim
	setvar VAR_QUIET_ROOM, 1
	warpsilent MAP_QUIET_ROOMS, 7, 19
	waitstate
	releaseall
	end

Leader_EventScript_StraightToHim::
	setvar VAR_QUIET_ROOM, 4
	warpsilent MAP_QUIET_ROOMS, 7, 9
	waitstate
	releaseall
	end

Leader_EventScript_Voice1::
	lockall
	setvar VAR_TEMP_4, 0
	delay 30
	goto_if_ge VAR_QUIET_OBEYED, 1, Leader_EventScript_Voice1Again
	msgbox Leader_Text_V1, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Leader_EventScript_Voice1Again::
	call_if_eq VAR_QUIET_OBEYED, 1, Leader_EventScript_SaySomebody
	call_if_ge VAR_QUIET_OBEYED, 3, Leader_EventScript_SayStay
	msgbox Leader_Text_V1b, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Leader_EventScript_SaySomebody::
	msgbox Leader_Text_Obey1, MSGBOX_DEFAULT
	return

Leader_EventScript_SayStay::
	msgbox Leader_Text_Obey3, MSGBOX_DEFAULT
	return

Leader_EventScript_Voice2::
	lockall
	setvar VAR_TEMP_4, 0
	delay 30
	msgbox Leader_Text_V2, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Leader_EventScript_Voice3::
	lockall
	setvar VAR_TEMP_4, 0
	delay 60
	msgbox Leader_Text_V3, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Leader_EventScript_DoorLeft::
	lockall
	playse SE_EXIT
	goto_if_ne VAR_QUIET_ROOM, 2, Leader_EventScript_Obeyed
	fadescreen FADE_TO_BLACK
	setvar VAR_QUIET_ROOM, 3
	warpsilent MAP_QUIET_ROOMS, 7, 18
	waitstate
	releaseall
	end

Leader_EventScript_DoorRight::
	lockall
	playse SE_EXIT
	goto_if_ne VAR_QUIET_ROOM, 1, Leader_EventScript_Obeyed
	fadescreen FADE_TO_BLACK
	setvar VAR_QUIET_ROOM, 2
	warpsilent MAP_QUIET_ROOMS, 7, 18
	waitstate
	releaseall
	end

Leader_EventScript_Obeyed::
	fadescreenspeed FADE_TO_WHITE, 2
	special HealPlayerParty
	setvar VAR_QUIET_ROOM, 1
	goto_if_ge VAR_QUIET_OBEYED, 3, Leader_EventScript_ObeyedALot
	addvar VAR_QUIET_OBEYED, 1
Leader_EventScript_ObeyedALot::
	delay 60
	msgbox Leader_Text_Obey, MSGBOX_DEFAULT
	closemessage
	delay 30
	warpsilent MAP_QUIET_ROOMS, 7, 18
	waitstate
	releaseall
	end

Leader_EventScript_DoorBack::
	lockall
	goto_if_eq VAR_QUIET_ROOM, 3, Leader_EventScript_YouTurnedAround
	msgbox Leader_Text_Leave, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	setvar VAR_QUIET_ROOM, 0
	setvar VAR_QUIET_OBEYED, 0
	warpsilent MAP_QUIET_ROOMS, 7, 25
	waitstate
	releaseall
	end

Leader_EventScript_YouTurnedAround::
	fadeoutbgm 1
	delay 30
	msgbox Leader_Text_Turned, MSGBOX_DEFAULT
	closemessage
	delay 40
	fadescreen FADE_TO_BLACK
	setvar VAR_QUIET_ROOM, 4
	setvar VAR_QUIET_OBEYED, 0
	warpsilent MAP_QUIET_ROOMS, 7, 9
	waitstate
	releaseall
	end

Leader_EventScript_OutOfHisRoom::
	lockall
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	setvar VAR_QUIET_ROOM, 0
	warpsilent MAP_QUIET_ROOMS, 7, 25
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ DR. STERN
Leader_EventScript_HisRoom::
	lockall
	setvar VAR_TEMP_4, 0
	goto_if_set FLAG_MET_STERN, Leader_EventScript_HisRoomAgain
	fadeoutbgm 1
	delay 40
	msgbox Leader_Text_S0, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_PLAYER, Leader_EventScript_M_NotYourLegs
	waitmovement 0
	delay 30
	msgbox Leader_Text_S1, MSGBOX_DEFAULT
	closemessage
	delay 40
	fadescreenspeed FADE_TO_BLACK, 2
	setvar VAR_0x8004, 22
	special ShowStillPicture
	playbgm MUS_RS_QUIET_ROOMS, FALSE
	fadescreenspeed FADE_FROM_BLACK, 3
	special SternWalksIn
	waitstate
	msgbox Leader_Text_P1, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Leader_Text_P2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Leader_Text_P3, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Leader_Text_P4, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Leader_Text_P5, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Leader_Text_P6, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreenspeed FADE_TO_BLACK, 2
	special HideStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	setflag FLAG_MET_STERN
	fadeoutbgm 1
	msgbox Leader_Text_Glass, MSGBOX_DEFAULT
	closemessage
	delay 50
	goto Leader_EventScript_FightHim

Leader_EventScript_HisRoomAgain::
	applymovement LOCALID_PLAYER, Leader_EventScript_M_NotYourLegs
	waitmovement 0
	msgbox Leader_Text_Back, MSGBOX_DEFAULT
	closemessage
Leader_EventScript_FightHim::
	msgbox Leader_Text_Fight, MSGBOX_DEFAULT
	closemessage
	setstartingstatus STARTING_STATUS_PSYCHIC_TERRAIN
	trainerbattle_no_intro TRAINER_DR_STERN, Leader_Text_SDef
	lockall
	fadeoutbgm 0
	delay 40
	msgbox Leader_Text_A1, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Leader_Text_A2, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Leader_Text_A3, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Leader_Text_A4, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_POKENAV_CALL
	delay 60
	msgbox Leader_Text_Ring, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Leader_Text_AB, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Leader_Text_Go, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THE_LEADER, 3
	setvar VAR_QUIET_ROOM, 0
	special HealPlayerParty
	fadescreen FADE_TO_BLACK
	warpsilent MAP_FORTREE_CITY, 9, 11
	waitstate
	releaseall
	end

Leader_EventScript_Glass::
	lockall
	goto_if_lt VAR_THE_LEADER, 4, Leader_EventScript_End
	goto_if_set FLAG_GOT_STERNS_REUNICLUS, Leader_EventScript_SternTalks
	msgbox Leader_Text_SAfter, MSGBOX_DEFAULT
	msgbox Leader_Text_SMon, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_REUNICLUS
	givemon SPECIES_REUNICLUS, 86, ITEM_LIFE_ORB, ball=BALL_LUXURY, nature=NATURE_QUIET, abilityNum=1, hpIv=31, atkIv=31, defIv=31, speedIv=0, spAtkIv=31, spDefIv=31, move1=MOVE_PSYSHOCK, move2=MOVE_FOCUS_BLAST, move3=MOVE_SHADOW_BALL, move4=MOVE_RECOVER
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Leader_EventScript_NoRoom
	setflag FLAG_GOT_STERNS_REUNICLUS
	call DinnerAtLast_EventScript_GotAPokemon
	msgbox Leader_Text_SScale, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HEARD_ABOUT_SCALES
	releaseall
	end

Leader_EventScript_NoRoom::
	msgbox Leader_Text_SFull, MSGBOX_DEFAULT
Leader_EventScript_End::
	releaseall
	end

Leader_EventScript_SternTalks::
	msgbox Leader_Text_STalk, MSGBOX_DEFAULT
	releaseall
	end

Leader_EventScript_Visitor::
	lock
	faceplayer
	msgbox Leader_Text_GAfter, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceUp
	waitmovement 0
	release
	end

@ ------------------------------------------------------------------ RED MACHOLK
Leader_EventScript_Red::
	lockall
	msgbox Leader_Text_Red0, MSGBOX_DEFAULT
	msgbox Leader_Text_RedAsk, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	closemessage
	goto_if_eq VAR_RESULT, YES, Leader_EventScript_RedCloser
	goto Leader_EventScript_End

Leader_EventScript_RedCloser::
	fadescreen FADE_TO_BLACK
	warpsilent MAP_FORTREE_CITY, 9, 11
	waitstate
	releaseall
	end

Leader_EventScript_RedScene::
	lockall
	setvar VAR_TEMP_8, 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	delay 40
	msgbox Leader_Text_Red1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MACHOLK, CRY_MODE_ROAR_1
	applymovement LOCALID_LEADER_RED, Leader_EventScript_M_Stamp
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitmoncry
	msgbox Leader_Text_Red2, MSGBOX_DEFAULT
	closemessage
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_MACHOLK_RED, 86, ITEM_SITRUS_BERRY
	createmon 1, 0, SPECIES_MACHOLK_RED, 86, item=ITEM_SITRUS_BERRY, abilityNum=0, hpIv=31, atkIv=20, defIv=20, speedIv=20, spAtkIv=20, spDefIv=20, hpEv=200, move1=MOVE_FIRE_PUNCH, move2=MOVE_BRICK_BREAK, move3=MOVE_ROCK_SLIDE, move4=MOVE_STOMPING_TANTRUM
	setvar VAR_0x8004, 4
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartSentinelBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	lockall
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Leader_EventScript_End
	delay 30
	msgbox Leader_Text_Won, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MACHOLK, CRY_MODE_ROAR_1
	applymovement LOCALID_LEADER_RED, Leader_EventScript_M_Stamp
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitmoncry
	clearflag FLAG_TEMP_17
	addobject LOCALID_LEADER_BRUSE
	msgbox Leader_Text_B1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEADER_BRUSE, Leader_EventScript_M_BruseComes
	waitmovement 0
	delay 20
	msgbox Leader_Text_B2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Leader_Text_B3, MSGBOX_DEFAULT
	msgbox Leader_Text_B4, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 2
	delay 60
	msgbox Leader_Text_C1, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Leader_Text_C2, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Leader_Text_C3, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Leader_Text_C4, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Leader_Text_C5, MSGBOX_DEFAULT
	closemessage
	delay 40
	playmoncry SPECIES_MACHOLK, CRY_MODE_WEAK
	waitmoncry
	msgbox Leader_Text_C6, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Leader_Text_C7, MSGBOX_DEFAULT
	closemessage
	delay 50
	fadescreenspeed FADE_TO_WHITE, 2
	removeobject LOCALID_LEADER_RED
	clearflag FLAG_TEMP_15
	addobject LOCALID_LEADER_GENERAL
	delay 30
	fadescreenspeed FADE_FROM_WHITE, 3
	delay 40
	msgbox Leader_Text_C8, MSGBOX_DEFAULT
	closemessage
	delay 50
	playbgm MUS_RS_HOMECOMING, FALSE
	msgbox Leader_Text_E1, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Leader_Text_E2, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Leader_Text_E3, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Leader_Text_E4, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Leader_Text_E5, MSGBOX_DEFAULT
	giveitem ITEM_CHOICE_BAND
	closemessage
	delay 30
	msgbox Leader_Text_E6, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THE_LEADER, 4
	savebgm MUS_DUMMY
	special HealPlayerParty
	fadeoutbgm 1
	fadescreenspeed FADE_TO_BLACK, 2
	warpsilent MAP_FORTREE_CITY, 9, 11
	waitstate
	releaseall
	end


Leader_EventScript_M_StepsAside:
	walk_right
	walk_in_place_faster_left
	step_end

Leader_EventScript_M_NotYourLegs:
	delay_16
	walk_slow_up
	delay_16
	walk_slow_up
	delay_16
	walk_slow_up
	step_end

Leader_EventScript_M_RunsOut:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Leader_EventScript_M_WalksOut:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Leader_EventScript_M_Stamp:
	walk_in_place_fast_down
	walk_in_place_fast_left
	walk_in_place_fast_right
	walk_in_place_fast_down
	step_end

Leader_EventScript_M_BruseComes:
	walk_fast_right
	walk_fast_right
	walk_right
	walk_down
	walk_right
	face_up
	step_end

Leader_Text_Call:
	.string "DR. BRUSE: {PLAYER}? It's BRUSE.\n"
	.string "This is going to sound odd.\p"
	.string "DR. BRUSE: Have you seen anybody\n"
	.string "with green hands?\p"
	.string "DR. BRUSE: Not paint. Not gloves. I'd\n"
	.string "know. It's MY kind of green.\p"
	.string "DR. BRUSE: There's one in nearly\n"
	.string "every town now. They all say that\l"
	.string "the phone rang.\p"
	.string "DR. BRUSE: Go and talk to them,\n"
	.string "would you? Somebody's doing this.\l"
	.string "One of them must know where he is.\p"
	.string "DR. BRUSE: I'd go, but… I'd rather\n"
	.string "not be cross in a crowd.$"

Leader_Text_Hung:
	.string "He's hung up.\p"
	.string "You're humming something. You stop.$"

Leader_Text_Green1:
	.string "Her right hand is green, all the way up\n"
	.string "to the elbow.\p"
	.string "WOMAN: I woke up with it on Tuesday.\n"
	.string "I've never grown a thing in my life.\p"
	.string "WOMAN: Now whatever I touch says\n"
	.string "“hello”. Quietly. In a man's voice.\p"
	.string "WOMAN: He's cold. That's all I know.\n"
	.string "Wherever he is, it's cold, and there's no\l"
	.string "window.$"

Leader_Text_GreenAgain1:
	.string "WOMAN: It's cold where he is. There's no\n"
	.string "window.\p"
	.string "{NARRATOR}Her hand says something. She puts it in\n"
	.string "her pocket.$"

Leader_Text_Green2:
	.string "She's built eleven sandcastles with one\n"
	.string "green hand. They're all the same.\p"
	.string "WOMAN: It's not a castle. It's a dark\n"
	.string "room, with two doors.\p"
	.string "WOMAN: I've never been there. My hand\n"
	.string "has.\p"
	.string "WOMAN: Don't do what he says in there.\n"
	.string "That's what I'd do, if it was up to me.$"

Leader_Text_GreenAgain2:
	.string "WOMAN: A dark room, with two doors.\n"
	.string "Don't do as you're told.\p"
	.string "{NARRATOR}Her hand has started on number twelve.$"

Leader_Text_Green3:
	.string "MAN: Would I take my hat off? I'd rather\n"
	.string "not.\p"
	.string "MAN: It isn't a hat.\p"
	.string "MAN: He's got ever such a big head. He\n"
	.string "says that it's full. He's giving some of\l"
	.string "it to US.$"

Leader_Text_GreenAgain3:
	.string "MAN: It isn't a hat.$"

Leader_Text_Green4:
	.string "She's waving at you with a green hand.\p"
	.string "WOMAN: I'm not doing that. It does it by\n"
	.string "itself. Could you wave back? It gets\l"
	.string "upset.\p"
	.string "{NARRATOR}You wave.\p"
	.string "WOMAN: Thank you. It says that it's\n"
	.string "sixteen years since anybody waved at\l"
	.string "him.$"

Leader_Text_GreenAgain4:
	.string "WOMAN: It's waving at somebody behind\n"
	.string "you.\p"
	.string "{NARRATOR}There's nobody behind you.$"

Leader_Text_Green5:
	.string "MAN: SHHH. If I stand near the hot\n"
	.string "water, it goes to sleep.\p"
	.string "{NARRATOR}Something under his green hat turns\n"
	.string "over.\p"
	.string "MAN: It dreams about stones. Green\n"
	.string "ones, in the dark. And a lake that\l"
	.string "you've got to swim across.$"

Leader_Text_GreenAgain5:
	.string "MAN: SHHH. Green stones, and a lake in\n"
	.string "the dark. It's dreaming about it again.$"

Leader_Text_Green6:
	.string "MAN: Somebody rang and asked how I'd\n"
	.string "slept. Nobody EVER asks me that.\p"
	.string "MAN: So I told him. And now my head\n"
	.string "writes to him every night. Look.\p"
	.string "{NARRATOR}He shows you the letter. It says\n"
	.string "“FINE” four hundred times.\p"
	.string "MAN: I can't see who's standing outside\n"
	.string "his door. It's an old man with medals.\l"
	.string "He's crying.$"

Leader_Text_GreenAgain6:
	.string "MAN: There's an old man with medals\n"
	.string "outside his door.\p"
	.string "MAN: How did you sleep?$"

Leader_Text_Tell1:
	.string "…\p"
	.string "The green goes pale, just for a second.\n"
	.string "Somebody frightened looks out at you.$"

Leader_Text_Tell2:
	.string "“LISTEN. He's let go. He won't have let\n"
	.string "go for long.\p"
	.string "“He's under SCORCHED SLAB, on ROUTE\n"
	.string "120. Swim across. It's right at the\l"
	.string "back.”$"

Leader_Text_Tell3:
	.string "“He calls himself the LEADER. Don't let\n"
	.string "him be NICE to y…”\p"
	.string "The green comes back. So does the\n"
	.string "smile.\p"
	.string "“I'm FINE. Are you FINE?”$"

Leader_Text_GreenWell:
	.string "There's only a little bit of green left,\n"
	.string "under one fingernail.\p"
	.string "“It's gone quiet in there. I slept in\n"
	.string "until NOON!”$"

Leader_Text_Enter:
	.string "It's very quiet in ALPENWALD.\p"
	.string "No. It isn't. Somebody's humming.\p"
	.string "…It's everybody.$"

Leader_Text_Hum0:
	.string "Hmm hm hm hmmm.\p"
	.string "I'm FINE. Are you FINE?$"

Leader_Text_Hum1:
	.string "Hm hm hmmm.\p"
	.string "It's a lovely day to do as you're told.$"

Leader_Text_Hum2:
	.string "…\p"
	.string "This one isn't humming. This one's lips\n"
	.string "are moving. No sound's coming out.$"

Leader_Text_Hum3:
	.string "Hmm hm hm hmmm.\p"
	.string "The phone rang. I said hello. I've been\n"
	.string "FINE ever since.$"

Leader_Text_Hum4:
	.string "Hm hm hmmm hm.\p"
	.string "We're all looking at ROUTE 120. Isn't it\n"
	.string "nice, over there? Under there?$"

Leader_Text_G1:
	.string "GENERAL: Halt! You're not humming.\n"
	.string "Stand up straight. NAME!\p"
	.string "{NARRATOR}You tell him your name.\p"
	.string "GENERAL: {PLAYER}. Good. A name's a good\n"
	.string "start. Most of them have forgotten\l"
	.string "theirs.$"

Leader_Text_G2:
	.string "GENERAL: I've been in front of this\n"
	.string "door for nine days. Nobody goes in.\l"
	.string "Nobody comes OUT.\p"
	.string "GENERAL: It's no good. He doesn't need\n"
	.string "the door. He's got a telephone.$"

Leader_Text_G3:
	.string "He takes a small green pill out of his\n"
	.string "pocket and swallows it.\p"
	.string "GENERAL: My heart. My doctor sends me\n"
	.string "them. Three a day.\p"
	.string "GENERAL: Then I was told four. Then six.\n"
	.string "He's very good to me.$"

Leader_Text_G4:
	.string "You ask him who his doctor is.\p"
	.string "The GENERAL looks at his shoes for a\n"
	.string "long time.\p"
	.string "GENERAL: DR. STERN. He's the cleverest\n"
	.string "man I ever met.\p"
	.string "GENERAL: He helped DR. BRUSE with that\n"
	.string "stone. It spat at both of them. BRUSE's\l"
	.string "arms grew.\p"
	.string "GENERAL: STERN's arms didn't.$"

Leader_Text_G5:
	.string "GENERAL: I couldn't lock BRUSE up. I had\n"
	.string "TANKS. I still couldn't. So I locked\l"
	.string "STERN up. Down here.\p"
	.string "GENERAL: I told him that it was for a\n"
	.string "week.\p"
	.string "GENERAL: …It's been sixteen years.$"

Leader_Text_G6:
	.string "GENERAL: Go in and ask him to stop. He\n"
	.string "won't talk to me. He only sends me the\l"
	.string "pills.\p"
	.string "{NARRATOR}He's gone very red in the face.$"

Leader_Text_G7:
	.string "GENERAL: Straight through that door.\n"
	.string "And {PLAYER}? If a telephone rings down\l"
	.string "there, let it ring.$"

Leader_Text_In:
	.string "Green stones are growing out of the\n"
	.string "floor. They're all pulsing at the same\l"
	.string "speed.\p"
	.string "It's the speed of the song.$"

Leader_Text_Phone:
	.string "The telephone's off the hook. It's\n"
	.string "humming to itself.$"

Leader_Text_PhoneAsk:
	.string "Listen to it?$"

Leader_Text_PhoneYes:
	.string "Hmm hm hm hmmm.\p"
	.string "“Hello, {PLAYER}. You're doing exactly\n"
	.string "what I thought you'd do.”$"

Leader_Text_PhoneNo:
	.string "You leave it. It hums a little louder.$"

Leader_Text_Cell:
	.string "There's somebody in there with their\n"
	.string "nose against the wall.\p"
	.string "There's a small wet patch on the wall,\n"
	.string "where they breathe.$"

Leader_Text_Oguard:
	.string "OTIS: I'm on guard.\p"
	.string "OTIS: I've been on guard since… What's\n"
	.string "the word? It's a kind of day.$"

Leader_Text_Oask:
	.string "He turns around, very slowly. He's\n"
	.string "smiling with only his mouth.\p"
	.string "OTIS: I'm FINE. Are you FINE?$"

Leader_Text_Ofight:
	.string "OTIS: That's the wrong answer. They're\n"
	.string "both the wrong answer.$"

Leader_Text_ODef:
	.string "OTIS: …Tuesday! It's TUESDAY!$"

Leader_Text_OWake:
	.string "The smile falls off his face.\p"
	.string "OTIS: Where's my dog? I've got a DOG. I\n"
	.string "only came to do one shift…\p"
	.string "OTIS: Don't listen when he's nice to\n"
	.string "you. He's worst when he's NICE.\p"
	.string "{NARRATOR}He runs. You hear him all the way up the\n"
	.string "cave.$"

Leader_Text_Wguard:
	.string "WENDY: He asked me how I'd slept.\n"
	.string "Nobody asks a nurse how she slept.$"

Leader_Text_Wfight:
	.string "WENDY: So I sat down. So I stayed. Would\n"
	.string "you like to sit down?$"

Leader_Text_WDef:
	.string "WENDY: I'd like to stand up now, please.$"

Leader_Text_WWake:
	.string "WENDY: I counted his pills for him. I\n"
	.string "thought that they were vitamins.\p"
	.string "WENDY: They're not for HIM. He doesn't\n"
	.string "take them. He SENDS them to somebody.\p"
	.string "WENDY: Go in through the quiet room.\n"
	.string "And whatever he tells you to do in\l"
	.string "there…\p"
	.string "{NARRATOR}She puts her hand over her mouth, as if\n"
	.string "somebody else might finish the\l"
	.string "sentence.\p"
	.string "{NARRATOR}She walks away. She's counting her own\n"
	.string "fingers.$"

Leader_Text_V1:
	.string "It's a quiet, dark room with two doors.\p"
	.string "VOICE: Good evening, {PLAYER}. Do come\n"
	.string "in.\p"
	.string "VOICE: It must be tiring, always\n"
	.string "deciding things. You needn't, in here.\p"
	.string "VOICE: Take the door on the LEFT.$"

Leader_Text_V1b:
	.string "VOICE: There you are. That was easy.\p"
	.string "VOICE: Again. Take the door on the\n"
	.string "LEFT.$"

Leader_Text_V2:
	.string "VOICE: Oh. You took the other one.\p"
	.string "VOICE: They nearly all do, once. It\n"
	.string "makes them feel big.\p"
	.string "VOICE: The door on the RIGHT, please.$"

Leader_Text_V3:
	.string "VOICE: I see. You only do the opposite.\p"
	.string "VOICE: That's still doing as you're told,\n"
	.string "{PLAYER}. You've just turned it upside\l"
	.string "down.\p"
	.string "VOICE: So here are two doors again.\n"
	.string "Take whichever one you like. I really\l"
	.string "don't mind.\p"
	.string "VOICE: Only don't turn around.$"

Leader_Text_Obey:
	.string "Good.\p"
	.string "It feels nice to have done the right\n"
	.string "thing.\p"
	.string "Somebody has tucked your shirt in. Your\n"
	.string "POKéMON have had a rest.\p"
	.string "You're in a quiet, dark room with two\n"
	.string "doors.$"

Leader_Text_Obey1:
	.string "There's somebody else in here now. They\n"
	.string "must have been here all along.$"

Leader_Text_Obey3:
	.string "VOICE: You're very good at this. You\n"
	.string "could stay. Everybody has.$"

Leader_Text_Speak:
	.string "The loudspeaker's warm, like a cheek.$"

Leader_Text_Clock:
	.string "It's a clock with no hands. It's still\n"
	.string "ticking.$"

Leader_Text_Stander:
	.string "…took the door. Well done. Took the\n"
	.string "door. Well done. Took the door…$"

Leader_Text_Leave:
	.string "You go back the way you came. Nobody\n"
	.string "stops you.\p"
	.string "“You'll be back,” says the wall.$"

Leader_Text_Turned:
	.string "You turn around.\p"
	.string "The humming stops.\p"
	.string "VOICE: …\p"
	.string "VOICE: Nobody's ever done that.$"

Leader_Text_S0:
	.string "This room's dark, and it's warm.\p"
	.string "You'd like to stop here, by the door.$"

Leader_Text_S1:
	.string "You're walking.\p"
	.string "You didn't tell your legs to do that.$"

Leader_Text_P1:
	.string "???: There. Now I can see you.$"

Leader_Text_P2:
	.string "STERN: You're shorter than your voice.\p"
	.string "STERN: Don't be sorry about staring. I\n"
	.string "stare too. I've got a very good\l"
	.string "reflection in here. It was company, for\l"
	.string "the first few years.$"

Leader_Text_P3:
	.string "STERN: BRUSE got the muscles.\n"
	.string "Everybody knows about BRUSE. He's got\l"
	.string "FRIENDS. He eats LUNCH.\p"
	.string "STERN: I got the rest. It never stopped\n"
	.string "growing. It's quite loud in there.$"

Leader_Text_P4:
	.string "STERN: The GENERAL told you that it was\n"
	.string "a week, didn't he? He always says it so\l"
	.string "sadly.\p"
	.string "STERN: He came every month with a list.\n"
	.string "A better tank. A better bomb. “And then\l"
	.string "you can go home, SAMUEL.”\p"
	.string "STERN: I made him all of it. I was so\n"
	.string "GOOD.$"

Leader_Text_P5:
	.string "STERN: Then he had a pain in his chest.\n"
	.string "He asked me, the man in the hole, to\l"
	.string "make it better.\p"
	.string "STERN: So I did.$"

Leader_Text_P6:
	.string "You tell him to let the town go.\p"
	.string "STERN: Let go of what? I only rang them\n"
	.string "up. I asked them how they were, and I\l"
	.string "told them that they were FINE.\p"
	.string "STERN: You'd be amazed how many people\n"
	.string "are only waiting to be told.$"

Leader_Text_Glass:
	.string "He puts his hand on the glass. The\n"
	.string "glass moves.\p"
	.string "It's a door. It isn't locked.\p"
	.string "STERN: It hasn't been locked since the\n"
	.string "second winter. The guard forgot. I\l"
	.string "didn't.\p"
	.string "STERN: Ask me why I stayed.$"

Leader_Text_Fight:
	.string "STERN: Because everyone I needed had a\n"
	.string "telephone.\p"
	.string "STERN: Show me your POKéMON. I've\n"
	.string "already written down who wins.$"

Leader_Text_SDef:
	.string "STERN: Yes. In the ninth minute. I had\n"
	.string "it written down as the ninth.$"

Leader_Text_A1:
	.string "He isn't upset. He straightens the pills\n"
	.string "on his shelf.\p"
	.string "There are five pills. There's a space\n"
	.string "for a sixth.$"

Leader_Text_A2:
	.string "STERN: You're wondering why I'd write\n"
	.string "down that I LOSE.\p"
	.string "STERN: I never needed to win. I needed\n"
	.string "you to be HERE.\p"
	.string "STERN: You're the only person for miles\n"
	.string "who could have stopped him. What time\l"
	.string "is it, {PLAYER}?$"

Leader_Text_A3:
	.string "STERN: He takes the last one with his\n"
	.string "supper.$"

Leader_Text_A4:
	.string "STERN: He spent his whole life hunting a\n"
	.string "monster with a red face and a green\l"
	.string "one.\p"
	.string "STERN: I thought that he should meet\n"
	.string "it.$"

Leader_Text_Ring:
	.string "Your phone rings.$"

Leader_Text_AB:
	.string "DR. BRUSE: {PLAYER}! Where ARE you?\n"
	.string "There's something in ALPENWALD!\p"
	.string "DR. BRUSE: It's like ME! But it's RED!$"

Leader_Text_Back:
	.string "STERN: You came back. It's on page four.\p"
	.string "STERN: Again, then.$"

Leader_Text_Go:
	.string "You run.$"

Leader_Text_Red0:
	.string "Something red is standing where the\n"
	.string "GENERAL was. There's a brass button\l"
	.string "stuck to its chest.$"

Leader_Text_RedAsk:
	.string "It's hot. The air's shaking. Go closer?$"

Leader_Text_Red1:
	.string "Somebody big is roaring in the middle of\n"
	.string "ALPENWALD.\p"
	.string "Nobody runs. Nobody even looks.\p"
	.string "They hum.$"

Leader_Text_Red2:
	.string "RED MACHOLK: {HUGE}STAND UP STRAIGHT!!$"

Leader_Text_Won:
	.string "It falls on one knee, and then it gets\n"
	.string "up again. It's hotter than before.\p"
	.string "Every telephone in the town turns the\n"
	.string "song up.$"

Leader_Text_B1:
	.string "DR. BRUSE: {PLAYER}! Stop! Don't hit him\n"
	.string "any more. It only makes it WORSE. I\l"
	.string "should know.$"

Leader_Text_B2:
	.string "DR. BRUSE sits down on the grass, right\n"
	.string "in front of it.\p"
	.string "He's shaking. He puts his glasses in his\n"
	.string "pocket.$"

Leader_Text_B3:
	.string "DR. BRUSE: Hello, GENERAL. It's me.\p"
	.string "RED MACHOLK: {HUGE}BRUSE!! MONSTER!!\p"
	.string "DR. BRUSE: Yes. I know. Me too.$"

Leader_Text_B4:
	.string "DR. BRUSE: {PLAYER}, he's listening to\n"
	.string "that song. They all are. Give me your\l"
	.string "phone. Ring everybody.\p"
	.string "{NARRATOR}You ring everybody.$"

Leader_Text_C1:
	.string "DR. BRUSE: Hello. This is BRUSE. I'm not\n"
	.string "going to tell you to do anything.\p"
	.string "DR. BRUSE: I'm just going to breathe,\n"
	.string "and I'm going to count. You can come\l"
	.string "too, if you like.$"

Leader_Text_C2:
	.string "DR. BRUSE: One.$"

Leader_Text_C3:
	.string "DR. BRUSE: Two.\p"
	.string "The OLD MAN: …Two.$"

Leader_Text_C4:
	.string "Thirty voices: Three.$"

Leader_Text_C5:
	.string "Thirty voices: Four.\p"
	.string "{NARRATOR}The humming's stopped.$"

Leader_Text_C6:
	.string "RED MACHOLK: …FIVE.$"

Leader_Text_C7:
	.string "Everybody in ALPENWALD: Six.\p"
	.string "Everybody in ALPENWALD: Seven. Eight.\n"
	.string "Nine.$"

Leader_Text_C8:
	.string "GENERAL: …Ten.$"

Leader_Text_E1:
	.string "He's very small. His uniform doesn't fit\n"
	.string "any more.\p"
	.string "DR. BRUSE has brought a spare shirt. He\n"
	.string "always brings a spare shirt.$"

Leader_Text_E2:
	.string "GENERAL: I heard it all. From the inside.\n"
	.string "I couldn't find the door.\p"
	.string "DR. BRUSE: No. You never can.\p"
	.string "GENERAL: You were like that for YEARS.\n"
	.string "And I sent TANKS.$"

Leader_Text_E3:
	.string "DR. BRUSE doesn't say that it's all\n"
	.string "right. He gives him half of a SHAWARMA.$"

Leader_Text_E4:
	.string "GENERAL: I'll go and see him. Myself. I'll\n"
	.string "knock.\p"
	.string "GENERAL: And I'll take that glass out.\n"
	.string "Then I'll sit there until he tells me to\l"
	.string "go away.\p"
	.string "GENERAL: It might be a week. It might be\n"
	.string "sixteen years. That seems fair.$"

Leader_Text_E5:
	.string "GENERAL: {PLAYER}. They gave me this\n"
	.string "for winning a war. I don't remember\l"
	.string "which one.\p"
	.string "GENERAL: Give it to somebody who hits\n"
	.string "hard and thinks first.$"

Leader_Text_E6:
	.string "Somebody up in the trees says, “What\n"
	.string "day is it?”\p"
	.string "Somebody else says, “Whose dog is\n"
	.string "this?”$"

Leader_Text_GAfter:
	.string "GENERAL: He hasn't told me to go away\n"
	.string "yet.\p"
	.string "GENERAL: I read him the newspaper. He\n"
	.string "tells me what's going to be in it\l"
	.string "tomorrow. He's usually right.$"

Leader_Text_SAfter:
	.string "The glass is gone. Somebody's put a\n"
	.string "lamp in here, and a second chair.\p"
	.string "STERN: You didn't turn around when I\n"
	.string "told you not to. No. You DID. I keep\l"
	.string "going over it.\p"
	.string "STERN: It wasn't on any of my pages,\n"
	.string "{PLAYER}. I've had to start a new book.$"

Leader_Text_SMon:
	.string "STERN: Take this one. It lived in the\n"
	.string "jar. It's the only one down here who\l"
	.string "never hummed.\p"
	.string "STERN: I asked it why. It said that it\n"
	.string "was thinking about something else.$"

Leader_Text_SFull:
	.string "STERN: Your boxes are full. I'll wait. I'm\n"
	.string "good at it.$"

Leader_Text_SScale:
	.string "STERN: One more thing. BRUSE thinks\n"
	.string "that the GAMMA STONES came out of the\l"
	.string "ground.\p"
	.string "STERN: They didn't. I've had sixteen\n"
	.string "years to look at them. They're not\l"
	.string "stones.\p"
	.string "STERN: They're SCALES.\p"
	.string "STERN: This isn't a cave, {PLAYER}. It's a\n"
	.string "BED. Something very long and very green\l"
	.string "used to sleep here.$"

Leader_Text_STalk:
	.string "STERN: It went UP, I think. They do,\n"
	.string "when there's no room left.\p"
	.string "STERN: The old people drew it. There's a\n"
	.string "piece of the drawing on your way out.\l"
	.string "You walked right past it.\p"
	.string "STERN: How did you sleep? …I'm only\n"
	.string "asking. Really.$"
