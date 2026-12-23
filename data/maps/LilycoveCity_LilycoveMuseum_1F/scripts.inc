@ Registones: the school on the hill in SALEM CITY. Made by scripts/post/school/story1.py. The states of VAR_POST_GAME_STATE are in src/post_game.c
LilycoveCity_LilycoveMuseum_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SalemSchool_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SalemSchool_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SalemSchool_OnFrame
	.byte 0

SalemSchool_OnLoad:
	goto_if_lt VAR_POST_GAME_STATE, 9, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 12, Common_EventScript_NopReturn
	setvar VAR_0x8004, SCHOOL_BLOCKS_EMPTY_SCHOOL
	special SetSchoolBlocks
	end

@ TEMP_11 KITTY, 12 BOBBY, 13 JEAN, 14 the headmaster, 15 the art teacher (in front of the stairs until you have been up), 16 the classroom,
@ 17 the two from STRIKE's cages, 18 LOGAN, 19 WADE, 1A a sneaker. VAR_TEMP_1: 1 = everybody came home just now
SalemSchool_OnTransition:
	special LeaveCompanionBehind
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
	call_if_unset FLAG_HIDE_LILYCOVE_MUSEUM_CURATOR, SalemSchool_EventScript_ArtTeacherWaits
	call_if_lt VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_PlaceTheThree
	call_if_ge VAR_STRIKES_LAB_STATE, 1, SalemSchool_EventScript_TwoNewFriends
	goto_if_ge VAR_POST_GAME_STATE, 13, SalemSchool_EventScript_TwoGuests
	goto_if_eq VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_EverybodyInTheHall
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_NobodyIsHere
	end

SalemSchool_EventScript_ArtTeacherWaits::
	clearflag FLAG_TEMP_15
	return

SalemSchool_EventScript_TwoNewFriends::
	clearflag FLAG_TEMP_17
	return

SalemSchool_EventScript_TwoGuests::
	clearflag FLAG_TEMP_18
	clearflag FLAG_TEMP_19
	end

SalemSchool_EventScript_NobodyIsHere::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	savebgm MUS_SEALED_CHAMBER
	goto_if_ge VAR_POST_GAME_STATE, 10, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1A
	end

@ Home again
SalemSchool_EventScript_EverybodyInTheHall::
	setvar VAR_TEMP_1, 1
	setflag FLAG_TEMP_17
	clearflag FLAG_TEMP_18
	clearflag FLAG_TEMP_19
	setobjectxyperm LOCALID_SCHOOL_HEADMASTER, 17, 15
	setobjectmovementtype LOCALID_SCHOOL_HEADMASTER, MOVEMENT_TYPE_FACE_DOWN
	setobjectxyperm LOCALID_SCHOOL_KITTY, 16, 17
	setobjectmovementtype LOCALID_SCHOOL_KITTY, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_SCHOOL_JEAN, 19, 16
	setobjectmovementtype LOCALID_SCHOOL_JEAN, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_SCHOOL_BOBBY, 19, 18
	setobjectmovementtype LOCALID_SCHOOL_BOBBY, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_SCHOOL_WADE, 15, 18
	setobjectmovementtype LOCALID_SCHOOL_WADE, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_SCHOOL_LOGAN, 21, 17
	setobjectmovementtype LOCALID_SCHOOL_LOGAN, MOVEMENT_TYPE_FACE_LEFT
	end

SalemSchool_OnFrame:
	map_script_2 VAR_TEMP_1, 1, SalemSchool_EventScript_Home
	.2byte 0

SalemSchool_EventScript_Home::
	lockall
	setvar VAR_TEMP_1, 0
	delay 40
	msgbox SalemSchool_Text_ShoesOff, MSGBOX_DEFAULT
	applymovement LOCALID_SCHOOL_BOBBY, LilycoveCity_LilycoveMuseum_1F_Movement_Hop
	waitmovement 0
	msgbox SalemSchool_Text_BobbyToast, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_JeanToast, MSGBOX_DEFAULT
	applymovement LOCALID_SCHOOL_LOGAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SalemSchool_Text_LoganWall, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_WadeCredits, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_SCHOOL_HEADMASTER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SalemSchool_Text_HeadmasterThanks, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_HeadmasterQuiet, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_HeadmasterOffer, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_POST_GAME_STATE, 13
	fadedefaultbgm
	delay 40
	warpsilent MAP_LILYCOVE_CITY_LILYCOVE_MUSEUM_1F, 17, 18
	waitstate
	end

@ ---- the three
SalemSchool_EventScript_Kitty::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 13, SalemSchool_EventScript_KittyAfter
	goto_if_set FLAG_SCHOOL_GIFT_USED, SalemSchool_EventScript_KittyLunch
	goto_if_set FLAG_KITTY_FOUND, SalemSchool_EventScript_KittyFound
	msgbox SalemSchool_Text_Kitty, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_KittyAfter::
	msgbox SalemSchool_Text_KittyAfter, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_Bobby::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 13, SalemSchool_EventScript_BobbyAfter
	goto_if_set FLAG_SCHOOL_GIFT_USED, SalemSchool_EventScript_BobbyLunch
	goto_if_set FLAG_BOBBY_LET_IT_OUT, SalemSchool_EventScript_BobbyDone
	goto_if_set FLAG_SCHOOL_DAY, SalemSchool_EventScript_BobbyDay
	msgbox SalemSchool_Text_Bobby, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_BobbyAfter::
	msgbox SalemSchool_Text_BobbyAfter, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_Jean::
	lock
	faceplayer
	bufferleadmonspeciesname STR_VAR_1
	goto_if_ge VAR_POST_GAME_STATE, 13, SalemSchool_EventScript_JeanAfter
	goto_if_set FLAG_SCHOOL_GIFT_USED, SalemSchool_EventScript_JeanLunch
	goto_if_set FLAG_JEAN_IS_QUIET, SalemSchool_EventScript_JeanDone
	goto_if_set FLAG_SCHOOL_DAY, SalemSchool_EventScript_JeanDay
	msgbox SalemSchool_Text_Jean, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_JeanAfter::
	msgbox SalemSchool_Text_JeanAfter, MSGBOX_DEFAULT
	release
	end

@ ---- the headmaster. He can bring out what a POKeMON hides
SalemSchool_EventScript_Headmaster::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 13, SalemSchool_EventScript_HiddenGifts
	goto_if_set FLAG_SCHOOL_GIFT_USED, SalemSchool_EventScript_CharlesAfter
	goto_if_set FLAG_SCHOOL_DAY, SalemSchool_EventScript_HowIsTuesday
	goto_if_set FLAG_MET_HEADMASTER, SalemSchool_EventScript_TuesdayAsk
	setflag FLAG_MET_HEADMASTER
	msgbox SalemSchool_Text_HeadmasterHello, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_HardTuesday, MSGBOX_YESNO
	goto SalemSchool_EventScript_TuesdayYesNo
	end

SalemSchool_EventScript_HeadmasterAgain::
	goto_if_set FLAG_BADGE08_GET, SalemSchool_EventScript_HeadmasterMagnus
	msgbox SalemSchool_Text_HeadmasterAgain, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_HeadmasterMagnus::
	msgbox SalemSchool_Text_HeadmasterMagnus, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_HiddenGifts::
	goto_if_set FLAG_ASKED_ABOUT_HIDDEN_GIFTS, SalemSchool_EventScript_WhoToday
	setflag FLAG_ASKED_ABOUT_HIDDEN_GIFTS
	msgbox SalemSchool_Text_HiddenGiftsExplain, MSGBOX_DEFAULT
SalemSchool_EventScript_WhoToday::
	msgbox SalemSchool_Text_WhoToday, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SalemSchool_EventScript_NobodyToday
	closemessage
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, SalemSchool_EventScript_NobodyToday
	specialvar VAR_RESULT, BringOutHiddenGift
	switch VAR_RESULT
	case HIDDEN_GIFT_NONE, SalemSchool_EventScript_NoHiddenGift
	case HIDDEN_GIFT_ALREADY, SalemSchool_EventScript_KnownGift
	case HIDDEN_GIFT_EGG, SalemSchool_EventScript_EggGift
	msgbox SalemSchool_Text_HeListens, MSGBOX_DEFAULT
	closemessage
	playse SE_M_COSMIC_POWER
	delay 60
	playfanfare MUS_LEVEL_UP
	message SalemSchool_Text_GiftFound
	waitmessage
	waitfanfare
	waitbuttonpress
	setflag FLAG_SCHOOL_GIFT_USED
	msgbox SalemSchool_Text_GiftFoundAfter, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_NobodyToday::
	msgbox SalemSchool_Text_NobodyToday, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_NoHiddenGift::
	msgbox SalemSchool_Text_NoHiddenGift, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_KnownGift::
	msgbox SalemSchool_Text_KnownGift, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_EggGift::
	msgbox SalemSchool_Text_EggGift, MSGBOX_DEFAULT
	release
	end

@ ---- upstairs are the paintings from the contests. The art teacher shows you up the first time
SalemSchool_EventScript_ArtTeacher::
	lock
	faceplayer
	msgbox SalemSchool_Text_ArtTeacher, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SalemSchool_EventScript_NotToday
	msgbox SalemSchool_Text_ComeUp, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_LILYCOVE_MUSEUM_CURATOR
	applymovement LOCALID_SCHOOL_ART_TEACHER, LilycoveCity_LilycoveMuseum_1F_Movement_UpTheStairs
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_SCHOOL_ART_TEACHER
	warp MAP_LILYCOVE_CITY_LILYCOVE_MUSEUM_2F, 11, 8
	waitstate
	end

SalemSchool_EventScript_NotToday::
	msgbox SalemSchool_Text_NotToday, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_Teacher::
	msgbox SalemSchool_Text_Teacher, MSGBOX_NPC
	end

SalemSchool_EventScript_Slim::
	msgbox SalemSchool_Text_Slim, MSGBOX_NPC
	end

SalemSchool_EventScript_Penny::
	msgbox SalemSchool_Text_Penny, MSGBOX_NPC
	end

SalemSchool_EventScript_Riolu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RIOLU, CRY_MODE_NORMAL
	msgbox SalemSchool_Text_Riolu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SalemSchool_EventScript_Kirlia::
	lock
	waitse
	playmoncry SPECIES_KIRLIA, CRY_MODE_NORMAL
	msgbox SalemSchool_Text_Kirlia, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SalemSchool_EventScript_Logan::
	msgbox SalemSchool_Text_Logan, MSGBOX_NPC
	end

@ ---- WADE fights you whenever you like
SalemSchool_EventScript_Wade::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_WADE_LEFTOVERS, SalemSchool_EventScript_WadeAgain
	msgbox SalemSchool_Text_WadeFight, MSGBOX_YESNO
	goto SalemSchool_EventScript_WadeYesNo
	end

SalemSchool_EventScript_WadeAgain::
	msgbox SalemSchool_Text_WadeFightAgain, MSGBOX_YESNO
	goto SalemSchool_EventScript_WadeYesNo
	end

SalemSchool_EventScript_WadeYesNo::
	goto_if_eq VAR_RESULT, NO, SalemSchool_EventScript_WadeNo
	msgbox SalemSchool_Text_WadeYes, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_WADE_IN_SALEM
	trainerbattle_earlyrival TRAINER_WADE_IN_SALEM, RIVAL_BATTLE_HEAL_AFTER, SalemSchool_Text_WadeDefeat, SalemSchool_Text_WadeWins
	goto_if_eq VAR_RESULT, TRUE, SalemSchool_EventScript_WadeWon
	goto_if_set FLAG_RECEIVED_WADE_LEFTOVERS, SalemSchool_EventScript_WadeDone
	msgbox SalemSchool_Text_WadeTaco, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_WADE_LEFTOVERS
	msgbox SalemSchool_Text_WadeTheGameSays, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_WadeWon::
	msgbox SalemSchool_Text_WadeWon, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_WadeDone::
	msgbox SalemSchool_Text_WadeDone, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_WadeNo::
	msgbox SalemSchool_Text_WadeNo, MSGBOX_DEFAULT
	release
	end

@ ---- a sneaker is sticking out of the wall
SalemSchool_EventScript_Sneaker::
	lockall
	msgbox SalemSchool_Text_Sneaker, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_SCHOOL_SNEAKER, LilycoveCity_LilycoveMuseum_1F_Movement_FootShakes
	waitmovement 0
	msgbox SalemSchool_Text_AreYouABadGuy, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, SalemSchool_EventScript_BadGuyYes
	call_if_eq VAR_RESULT, NO, SalemSchool_EventScript_BadGuyNo
	closemessage
	delay 30
	applymovement LOCALID_PLAYER, LilycoveCity_LilycoveMuseum_1F_Movement_StepBack
	waitmovement 0
	playse SE_M_TELEPORT
	removeobject LOCALID_SCHOOL_SNEAKER
	setobjectxyperm LOCALID_SCHOOL_KITTY, 12, 5
	setobjectmovementtype LOCALID_SCHOOL_KITTY, MOVEMENT_TYPE_FACE_DOWN
	clearflag FLAG_TEMP_11
	addobject LOCALID_SCHOOL_KITTY
	delay 20
	applymovement LOCALID_SCHOOL_KITTY, Common_Movement_WalkDown
	waitmovement 0
	msgbox SalemSchool_Text_ImKitty, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_CountToAHundred, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SalemSchool_Text_ElevenTimes, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox SalemSchool_Text_TheVoice, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_InALine, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_FingersInMyEars, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox SalemSchool_Text_NewWall, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_HoldMyHand, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SCHOOL_KITTY, LilycoveCity_LilycoveMuseum_1F_Movement_KittyLeaves
	waitmovement 0
	playse SE_M_TELEPORT
	removeobject LOCALID_SCHOOL_KITTY
	setvar VAR_POST_GAME_STATE, 10
	delay 30
	msgbox SalemSchool_Text_SheMeansTheLab, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_BadGuyYes::
	msgbox SalemSchool_Text_BadGuyYes, MSGBOX_DEFAULT
	return

SalemSchool_EventScript_BadGuyNo::
	msgbox SalemSchool_Text_BadGuyNo, MSGBOX_DEFAULT
	return

@ ---- things to look at. Nobody is home from 8 to 12
SalemSchool_EventScript_Phone::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_PhoneFull
	goto_if_ge VAR_POST_GAME_STATE, 10, SalemSchool_EventScript_PhoneLab
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_PhoneEmpty
SalemSchool_EventScript_PhoneFull::
	msgbox SalemSchool_Text_Phone, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_PhoneEmpty::
	msgbox SalemSchool_Text_PhoneEmpty, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox SalemSchool_Text_PhoneBruse, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_PhoneLab::
	msgbox SalemSchool_Text_PhoneLab, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Fridge::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 13, SalemSchool_EventScript_FridgeAfter
	msgbox SalemSchool_Text_Fridge, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_FridgeAfter::
	msgbox SalemSchool_Text_FridgeAfter, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Chess::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 13, SalemSchool_EventScript_ChessAfter
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_ChessEmpty
	msgbox SalemSchool_Text_Chess, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_ChessAfter::
	msgbox SalemSchool_Text_ChessAfter, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_ChessEmpty::
	msgbox SalemSchool_Text_ChessEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Clock::
	lockall
	goto_if_set FLAG_SCHOOL_DAY, SalemSchool_EventScript_IsKittyInTheClock
SalemSchool_EventScript_JustAClock::
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_ClockFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_ClockEmpty
SalemSchool_EventScript_ClockFull::
	msgbox SalemSchool_Text_Clock, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_ClockEmpty::
	msgbox SalemSchool_Text_ClockEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_TeachersDesk::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_TeachersDeskFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_TeachersDeskEmpty
SalemSchool_EventScript_TeachersDeskFull::
	msgbox SalemSchool_Text_TeachersDesk, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_TeachersDeskEmpty::
	msgbox SalemSchool_Text_TeachersDeskEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Table::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_TableFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_TableEmpty
SalemSchool_EventScript_TableFull::
	msgbox SalemSchool_Text_Table, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_TableEmpty::
	msgbox SalemSchool_Text_TableEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Bed::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_BedFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_BedEmpty
SalemSchool_EventScript_BedFull::
	msgbox SalemSchool_Text_Bed, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_BedEmpty::
	msgbox SalemSchool_Text_BedEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Fire::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_FireFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_FireEmpty
SalemSchool_EventScript_FireFull::
	msgbox SalemSchool_Text_Fire, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_FireEmpty::
	msgbox SalemSchool_Text_FireEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Seat::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_SeatFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_SeatEmpty
SalemSchool_EventScript_SeatFull::
	msgbox SalemSchool_Text_Seat, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_SeatEmpty::
	msgbox SalemSchool_Text_SeatEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Desk::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_DeskFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_DeskEmpty
SalemSchool_EventScript_DeskFull::
	msgbox SalemSchool_Text_Desk, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_DeskEmpty::
	msgbox SalemSchool_Text_DeskEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Flakes::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 12, SalemSchool_EventScript_FlakesFull
	goto_if_ge VAR_POST_GAME_STATE, 9, SalemSchool_EventScript_FlakesEmpty
SalemSchool_EventScript_FlakesFull::
	msgbox SalemSchool_Text_Flakes, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_FlakesEmpty::
	msgbox SalemSchool_Text_FlakesEmpty, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_NoSmoking::
	msgbox SalemSchool_Text_NoSmoking, MSGBOX_SIGN
	end

SalemSchool_EventScript_Coats::
	msgbox SalemSchool_Text_Coats, MSGBOX_SIGN
	end

SalemSchool_EventScript_Founders::
	msgbox SalemSchool_Text_Founders, MSGBOX_SIGN
	end

SalemSchool_EventScript_Trophies::
	msgbox SalemSchool_Text_Trophies, MSGBOX_SIGN
	end

SalemSchool_EventScript_Blackboard::
	msgbox SalemSchool_Text_Blackboard, MSGBOX_SIGN
	end

SalemSchool_EventScript_StarDrawing::
	msgbox SalemSchool_Text_StarDrawing, MSGBOX_SIGN
	end

SalemSchool_EventScript_Stove::
	lockall
	goto_if_set FLAG_SCHOOL_DAY, SalemSchool_EventScript_IsKittyInTheStove
SalemSchool_EventScript_JustStove::
	msgbox SalemSchool_Text_Stove, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Sink::
	msgbox SalemSchool_Text_Sink, MSGBOX_SIGN
	end

SalemSchool_EventScript_PigDrawing::
	msgbox SalemSchool_Text_PigDrawing, MSGBOX_SIGN
	end

SalemSchool_EventScript_Toys::
	msgbox SalemSchool_Text_Toys, MSGBOX_SIGN
	end

SalemSchool_EventScript_Bear::
	lockall
	goto_if_set FLAG_SCHOOL_DAY, SalemSchool_EventScript_IsKittyInTheBear
SalemSchool_EventScript_JustBear::
	msgbox SalemSchool_Text_Bear, MSGBOX_DEFAULT
	releaseall
	end

SalemSchool_EventScript_Books::
	msgbox SalemSchool_Text_Books, MSGBOX_SIGN
	end

SalemSchool_EventScript_Books2::
	msgbox SalemSchool_Text_Books2, MSGBOX_SIGN
	end

SalemSchool_EventScript_Window::
	msgbox SalemSchool_Text_Window, MSGBOX_SIGN
	end

LilycoveCity_LilycoveMuseum_1F_Movement_Hop:
	jump_in_place_left
	delay_8
	jump_in_place_left
	step_end

LilycoveCity_LilycoveMuseum_1F_Movement_UpTheStairs:
	walk_in_place_faster_up
	walk_up
	step_end

LilycoveCity_LilycoveMuseum_1F_Movement_FootShakes:
	walk_in_place_fast_down
	walk_in_place_fast_down
	delay_16
	walk_in_place_fast_down
	walk_in_place_fast_down
	step_end

LilycoveCity_LilycoveMuseum_1F_Movement_StepBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

LilycoveCity_LilycoveMuseum_1F_Movement_KittyLeaves:
	walk_up
	step_end

SalemSchool_Text_NoSmoking:
	.string "A list of house rules. Number one is “No\n"
	.string "running in the hall.”\l"
	.string "Somebody has added “or in the walls.”$"


SalemSchool_Text_Coats:
	.string "Eleven small coats and one very big\n"
	.string "one. It says LOGAN on the hook. It's\l"
	.string "dusty.$"


SalemSchool_Text_Founders:
	.string "“THE FOUNDERS.” Two young men in front\n"
	.string "of this house, laughing.\p"
	.string "One of them is wearing a very silly\n"
	.string "helmet.$"


SalemSchool_Text_Trophies:
	.string "“Best Snowman.” “Most Improved\n"
	.string "Listener.” “Went a Whole Week Without\l"
	.string "Breaking Anything.”$"


SalemSchool_Text_Blackboard:
	.string "“FRACTIONS: if BOBBY freezes half of\n"
	.string "the pond and then half of what's left,\l"
	.string "who has to fall in before he stops?”\p"
	.string "Under it, in small letters: “MISS\n"
	.string "MONROE”$"


SalemSchool_Text_StarDrawing:
	.string "A drawing of a man with a star on his\n"
	.string "chest and a round shield. It's signed\l"
	.string "BOBBY, very big.$"


SalemSchool_Text_Stove:
	.string "The soup smells like tomatoes.$"


SalemSchool_Text_Sink:
	.string "Somebody has frozen the tap. Again.$"


SalemSchool_Text_PigDrawing:
	.string "A drawing of a pink LECHONK. Its ears\n"
	.string "aren't the same size. It's perfect.$"


SalemSchool_Text_Toys:
	.string "A box of toys. The robot says “DESTROY\n"
	.string "ALL GIFTED” when you press it.\l"
	.string "Somebody has drawn a smile on it.$"


SalemSchool_Text_Bear:
	.string "A TEDDIURSA doll. It has been hugged\n"
	.string "until it went flat.$"


SalemSchool_Text_Books:
	.string "“Raising a Child Who Can Fly.” “So\n"
	.string "You've Set Fire to the Curtains.”\l"
	.string "“Listening.”$"


SalemSchool_Text_Books2:
	.string "“A Short History of People Being\n"
	.string "Afraid.” It's a very long book.$"


SalemSchool_Text_Window:
	.string "You can see all of SALEM CITY from\n"
	.string "here. And the sea.$"


SalemSchool_Text_Phone:
	.string "A red telephone. A note says: “If it\n"
	.string "rings, it's for JEAN. She'll already\l"
	.string "know.”$"


SalemSchool_Text_PhoneEmpty:
	.string "The receiver is hanging off the hook.\p"
	.string "…There's a very small voice coming out\n"
	.string "of it.$"


SalemSchool_Text_PhoneBruse:
	.string "VOICE: …please pick up. Please pick up.\n"
	.string "Please pi- HELLO?\p"
	.string "VOICE: {PLAYER}? It's BRUSE! What do\n"
	.string "you mean, everybody's GONE?\p"
	.string "DR. BRUSE: …I'm calm. I'm so calm. Look\n"
	.string "everywhere. PLEASE.$"


SalemSchool_Text_PhoneLab:
	.string "DR. BRUSE: She went into a wall in the\n"
	.string "cave by the sea? That's STRIKE's old\l"
	.string "lab!\p"
	.string "DR. BRUSE: Take somebody who can swim.\n"
	.string "And don't be late for me. I've run out of\l"
	.string "calm.$"


SalemSchool_Text_Fridge:
	.string "Soup. Milk. A tub that says DO NOT EAT,\n"
	.string "THIS IS SCIENCE.$"


SalemSchool_Text_FridgeAfter:
	.string "Soup. Milk. Forty-one tacos.$"


SalemSchool_Text_Clock:
	.string "The clock is right. Next to it hangs a\n"
	.string "list of who's allowed to say that it's\l"
	.string "wrong.$"


SalemSchool_Text_ClockEmpty:
	.string "The clock stopped at ten past eight.$"


SalemSchool_Text_TeachersDesk:
	.string "An apple, a globe, and a jar that says\n"
	.string "SWEAR JAR. The biggest coin in it has\l"
	.string "claw marks.$"


SalemSchool_Text_TeachersDeskEmpty:
	.string "The register. Somebody called out\n"
	.string "every name this morning, and everybody\l"
	.string "said yes.$"


SalemSchool_Text_Table:
	.string "Lunch for twelve. Somebody has put out\n"
	.string "a bowl for a RIOLU.$"


SalemSchool_Text_TableEmpty:
	.string "Twelve bowls. The cornflakes have gone\n"
	.string "soft. Nobody finished.$"


SalemSchool_Text_Bed:
	.string "A bed. There's a torch and a comic book\n"
	.string "under the pillow. “CAPTAIN of the TITAN\l"
	.string "Army, No. 1.”$"


SalemSchool_Text_BedEmpty:
	.string "The bed is made. That can't be right.\n"
	.string "Children don't make their beds all at\l"
	.string "once.$"


SalemSchool_Text_Fire:
	.string "The fire is warm. On top of it stands a\n"
	.string "photo of LOGAN. He isn't smiling, but\l"
	.string "he's trying.$"


SalemSchool_Text_FireEmpty:
	.string "The fire is out. The ash is still warm.$"


SalemSchool_Text_Seat:
	.string "“I GOT IT RIGHT” is carved into the\n"
	.string "desk. The date is today's.$"


SalemSchool_Text_SeatEmpty:
	.string "The pencil stops in the middle of a\n"
	.string "word.$"


SalemSchool_Text_Desk:
	.string "A letter from MAGNUS. It only says “I\n"
	.string "am thinking. Do not rush me.”\l"
	.string "It's from eleven years ago.$"


SalemSchool_Text_DeskEmpty:
	.string "A card with a phone number on it. “In\n"
	.string "case of emergency: LOGAN.”\p"
	.string "Under that: “In case LOGAN is the\n"
	.string "emergency: also LOGAN.”$"


SalemSchool_Text_Flakes:
	.string "A box of HERO FLAKES. There's a smiling\n"
	.string "man with a star and a round shield on it.\p"
	.string "“Be brave! Be kind! Eat breakfast!”$"


SalemSchool_Text_FlakesEmpty:
	.string "A box of HERO FLAKES. The man with the\n"
	.string "star is smiling at an empty room.\p"
	.string "“Be brave!”$"


SalemSchool_Text_Chess:
	.string "A game of chess, half played. White has\n"
	.string "only moved once.\p"
	.string "There's dust on the white pieces.\n"
	.string "There's none on the black ones.$"


SalemSchool_Text_ChessEmpty:
	.string "The black king is lying on its side.\p"
	.string "Mr. CHARLES wouldn't do that. He'd never\n"
	.string "give up on this game.$"


SalemSchool_Text_ChessAfter:
	.string "White has moved! There's a postcard\n"
	.string "next to the board.\p"
	.string "“Your king fell over. I stood it up\n"
	.string "again. YOUR MOVE, old friend. - M.”$"


SalemSchool_Text_Kitty:
	.string "KITTY: I'm KITTY! I'm eight! I can walk\n"
	.string "through doors!\p"
	.string "KITTY: I'm not allowed to run in the\n"
	.string "hall. But nobody EVER said anything\l"
	.string "about running in the walls.$"


SalemSchool_Text_KittyAfter:
	.string "KITTY: MR. CHARLES says I was very\n"
	.string "brave. I got to pick dinner.\p"
	.string "KITTY: And I counted again. All the way\n"
	.string "to a hundred. Everybody was still here.$"


SalemSchool_Text_Bobby:
	.string "BOBBY: Careful, the floor's a bit\n"
	.string "slippery. That was me. It's always me.\p"
	.string "BOBBY: I'm gonna be like the man on HERO\n"
	.string "FLAKES when I grow up! He never lets go\l"
	.string "of his shield. Not even in the BATH!$"


SalemSchool_Text_BobbyAfter:
	.string "BOBBY: He was HERE! In real LIFE! I\n"
	.string "touched the SHIELD!\p"
	.string "BOBBY: It's cold. I LOVE cold.$"


SalemSchool_Text_Jean:
	.string "JEAN: It's soup today. It's not on the\n"
	.string "board yet. I just know.\p"
	.string "JEAN: …You're thinking about\n"
	.string "{STR_VAR_1}.\p"
	.string "JEAN: It's okay. {STR_VAR_1} is thinking\n"
	.string "about you, too.$"


SalemSchool_Text_JeanAfter:
	.string "JEAN: {STR_VAR_1} says hi. …It says it\n"
	.string "wants the other bed tonight.\p"
	.string "JEAN: MR. CHARLES keeps thinking about\n"
	.string "the man with the star. He's trying to do\l"
	.string "it quietly.$"


SalemSchool_Text_HeadmasterHello:
	.string "HEADMASTER: Come in, {PLAYER}. …No, you\n"
	.string "didn't tell me your name. I'm sorry. I\l"
	.string "should knock first.\p"
	.string "CHARLES: My name is CHARLES.\n"
	.string "Everybody in this house can do\l"
	.string "something that once frightened\l"
	.string "somebody.\p"
	.string "CHARLES: Here, we just call it a\n"
	.string "TUESDAY.$"


SalemSchool_Text_HeadmasterAgain:
	.string "CHARLES: You're wondering about my\n"
	.string "chess board. That's all right. I wonder\l"
	.string "about it, too.\p"
	.string "CHARLES: I play with an old friend,\n"
	.string "by post. We started this house\l"
	.string "together. It has been his move for\l"
	.string "eleven years.$"


SalemSchool_Text_HeadmasterMagnus:
	.string "CHARLES: You've met MAGNUS. I can\n"
	.string "hear it. You rattle a little.\p"
	.string "CHARLES: How did he look? Is he\n"
	.string "eating? …Is he still wearing that\l"
	.string "HELMET?$"


SalemSchool_Text_HiddenGiftsExplain:
	.string "CHARLES: Every POKéMON can do one\n"
	.string "thing that it hasn't told anybody\l"
	.string "about. A hidden GIFT.\p"
	.string "CHARLES: STRIKE would have cut it\n"
	.string "open to find out what it is. I find that\l"
	.string "it helps to ask nicely.$"


SalemSchool_Text_WhoToday:
	.string "CHARLES: Is there somebody who\n"
	.string "you'd like me to listen to?$"


SalemSchool_Text_HeListens:
	.string "CHARLES: {STR_VAR_1}. …Yes. Yes, I\n"
	.string "hear you. You don't have to hide that\l"
	.string "here.$"


SalemSchool_Text_GiftFound:
	.string "{STR_VAR_1}'s hidden GIFT came out:\n"
	.string "{STR_VAR_2}!$"


SalemSchool_Text_GiftFoundAfter:
	.string "CHARLES: There. It was only waiting\n"
	.string "for somebody to ask.$"


SalemSchool_Text_NobodyToday:
	.string "CHARLES: Then have some soup. JEAN\n"
	.string "says it's very good today.$"


SalemSchool_Text_NoHiddenGift:
	.string "CHARLES: {STR_VAR_1} isn't hiding\n"
	.string "anything at all. How refreshing.$"


SalemSchool_Text_KnownGift:
	.string "CHARLES: {STR_VAR_1} already shows\n"
	.string "its GIFT to everybody.\p"
	.string "CHARLES: {STR_VAR_2}. And it's very\n"
	.string "proud of it.$"


SalemSchool_Text_EggGift:
	.string "CHARLES: It's asleep. It's dreaming\n"
	.string "about being warm.\p"
	.string "CHARLES: Let's not wake it.$"


SalemSchool_Text_ArtTeacher:
	.string "I teach art here. Half of my class can\n"
	.string "paint without touching the brush.\p"
	.string "The best room in the house is upstairs.\n"
	.string "Real paintings of real POKéMON! Would\l"
	.string "you like to see it?$"


SalemSchool_Text_ComeUp:
	.string "Come along! And don't lean on the walls.\n"
	.string "One of them is KITTY.$"


SalemSchool_Text_NotToday:
	.string "That's all right. The paint isn't going\n"
	.string "anywhere. …Usually.$"


SalemSchool_Text_Teacher:
	.string "MISS MONROE: Two of them do long\n"
	.string "division in their heads. One of them\l"
	.string "does it in MINE.\p"
	.string "MISS MONROE: The weather's lovely\n"
	.string "today, isn't it? You're welcome.$"


SalemSchool_Text_Slim:
	.string "They call me SLIM. I keep my eyes shut\n"
	.string "in class.\p"
	.string "The last time that I opened them, we\n"
	.string "needed a new roof.$"


SalemSchool_Text_Penny:
	.string "At my old school, they moved my chair\n"
	.string "away from everybody.\p"
	.string "Here, somebody moved theirs next to\n"
	.string "mine.$"


SalemSchool_Text_Riolu:
	.string "RIOLU is playing tag. It's winning.\p"
	.string "There's still a mark on its neck where\n"
	.string "the collar used to be.$"


SalemSchool_Text_Kirlia:
	.string "KIRLIA is holding hands with a RIOLU.$"


SalemSchool_Text_Logan:
	.string "LOGAN: CHARLES gave me my old room\n"
	.string "back. The kids drew claws on the door.\p"
	.string "LOGAN: …They're pretty good claws.$"


SalemSchool_Text_WadeFight:
	.string "WADE: I live here now! Nobody asked me\n"
	.string "to. I just started eating.\p"
	.string "WADE: Want to fight me? It's not for\n"
	.string "the plot. The game had one empty slot\l"
	.string "left, and I sat in it.$"


SalemSchool_Text_WadeFightAgain:
	.string "WADE: Again? AGAIN again? I've got\n"
	.string "nothing but time and organs. Shall we?$"


SalemSchool_Text_WadeYes:
	.string "WADE: Yes! Boss music! …Nobody? Fine.\n"
	.string "I'll hum.$"


SalemSchool_Text_WadeDefeat:
	.string "Ow. Ow. Ow. …Okay, that one's growing\n"
	.string "back.$"


SalemSchool_Text_WadeNo:
	.string "WADE: That's fine. I'll be standing here.\n"
	.string "Facing one of four directions.$"


SalemSchool_Text_WadeWins:
	.string "I won? I WON? Quick, somebody save the\n"
	.string "game!$"

SalemSchool_Text_WadeWon:
	.string "WADE: I patched everybody up. It doesn't\n"
	.string "count. I asked the narrator.\p"
	.string "It doesn't count.\p"
	.string "WADE: See?$"

SalemSchool_Text_WadeTaco:
	.string "WADE: You earned this. It's half a taco.\n"
	.string "I was saving it for the sequel.$"


SalemSchool_Text_WadeTheGameSays:
	.string "WADE: The game says that's LEFTOVERS.\p"
	.string "WADE: …For once, the game is RIGHT.$"


SalemSchool_Text_WadeDone:
	.string "WADE: You know that I let you win,\n"
	.string "right? Four of us did. The red one\l"
	.string "didn't know.$"


SalemSchool_Text_Sneaker:
	.string "There's a sneaker sticking out of the\n"
	.string "wall.\p"
	.string "…There's a foot in it.$"


SalemSchool_Text_AreYouABadGuy:
	.string "WALL: …Are you a bad guy?$"


SalemSchool_Text_BadGuyYes:
	.string "WALL: …Bad guys don't say YES.\p"
	.string "WALL: Okay. I'm coming out.$"


SalemSchool_Text_BadGuyNo:
	.string "WALL: That's what a bad guy would say.\p"
	.string "WALL: …But a bad guy wouldn't have\n"
	.string "asked the wall. Okay. I'm coming out.$"


SalemSchool_Text_ImKitty:
	.string "KITTY: I'm KITTY. I'm eight. I go\n"
	.string "through things.\p"
	.string "KITTY: Sometimes I get stuck a bit.$"


SalemSchool_Text_CountToAHundred:
	.string "KITTY: Men came. With helmets. MR.\n"
	.string "CHARLES said hide and count to a\l"
	.string "hundred, and then it would all be over.\p"
	.string "KITTY: So I counted to a hundred.$"


SalemSchool_Text_ElevenTimes:
	.string "KITTY: …I counted to a hundred eleven\n"
	.string "times.$"


SalemSchool_Text_TheVoice:
	.string "KITTY: There was a man in the truck\n"
	.string "with a loudspeaker. He said “COME OUT.”\p"
	.string "KITTY: And everybody came out.$"


SalemSchool_Text_InALine:
	.string "KITTY: They walked to the truck in a\n"
	.string "LINE. BOBBY never walks in a line. BOBBY\l"
	.string "never even walks!\p"
	.string "KITTY: They didn't look scared. They\n"
	.string "looked like they'd just remembered\l"
	.string "something.$"


SalemSchool_Text_FingersInMyEars:
	.string "KITTY: I didn't hear the end. I had my\n"
	.string "fingers in my ears. You have to, when\l"
	.string "you go through a wall. It tickles.$"


SalemSchool_Text_NewWall:
	.string "KITTY: But I followed the truck! It\n"
	.string "went into the cave where the sea comes\l"
	.string "in.\p"
	.string "KITTY: There's a wall in there that's\n"
	.string "NEW. I looked through it, and…\p"
	.string "KITTY: …I don't want to say. You have\n"
	.string "to see it.$"


SalemSchool_Text_HoldMyHand:
	.string "KITTY: I'll wait there! I can take you\n"
	.string "through. You just have to hold my hand!$"


SalemSchool_Text_SheMeansTheLab:
	.string "The cave where the sea comes in. She\n"
	.string "means STRIKE's old lab, at the east end\l"
	.string "of the beach.\p"
	.string "You'll have to swim.$"


SalemSchool_Text_ShoesOff:
	.string "CHARLES: Welcome home, everybody.\n"
	.string "Shoes off, please. That's real carpet.$"


SalemSchool_Text_BobbyToast:
	.string "BOBBY: Can we have breakfast again? We\n"
	.string "never finished breakfast!$"


SalemSchool_Text_JeanToast:
	.string "JEAN: It's pancakes. He's already\n"
	.string "decided.$"


SalemSchool_Text_LoganWall:
	.string "LOGAN: I cut a door in the lab's wall on\n"
	.string "my way in. It'll stay open.\p"
	.string "LOGAN: Nobody's locking that place\n"
	.string "again.$"


SalemSchool_Text_WadeCredits:
	.string "WADE: And they all lived happily ever\n"
	.string "after! Roll the credits!\p"
	.string "WADE: …No? There's MORE? How long IS\n"
	.string "this game?$"


SalemSchool_Text_HeadmasterThanks:
	.string "CHARLES: {PLAYER}. You walked into\n"
	.string "that place for eleven children who you\l"
	.string "didn't know.\p"
	.string "CHARLES: I've read a great many\n"
	.string "minds. That's not as common as you'd\l"
	.string "think.$"


SalemSchool_Text_HeadmasterQuiet:
	.string "CHARLES: There's one thing that I\n"
	.string "can't let go of. The man with the shield.\p"
	.string "CHARLES: I hear everybody. I hear\n"
	.string "kind people most of all. They're\l"
	.string "terribly loud.\p"
	.string "CHARLES: That man smiled at the\n"
	.string "children, and it was like standing in an\l"
	.string "empty room. Just like the guards in\l"
	.string "their helmets.\p"
	.string "CHARLES: He wasn't wearing a helmet.\p"
	.string "He said that he was from BROOKLET\n"
	.string "TOWN. I'd go home and see, if I were you.$"


SalemSchool_Text_HeadmasterOffer:
	.string "CHARLES: …But today is a good day.\n"
	.string "Come and see me in my study.\p"
	.string "CHARLES: Bring your POKéMON. I'd\n"
	.string "like to do something for them, too.$"

@ ==== TUESDAY: everything from here on is written by scripts/missions/school/install.py
SalemSchool_EventScript_PlaceTheThree::
	goto_if_set FLAG_SCHOOL_GIFT_USED, SalemSchool_EventScript_EverybodyAtLunch
	goto_if_unset FLAG_SCHOOL_DAY, Common_EventScript_NopReturn
	goto_if_set FLAG_KITTY_FOUND, Common_EventScript_NopReturn
	setflag FLAG_TEMP_11 @ in the walls
	return

SalemSchool_EventScript_EverybodyAtLunch::
	setobjectxyperm LOCALID_SCHOOL_KITTY, 26, 20
	setobjectmovementtype LOCALID_SCHOOL_KITTY, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_SCHOOL_BOBBY, 30, 20
	setobjectmovementtype LOCALID_SCHOOL_BOBBY, MOVEMENT_TYPE_FACE_UP
	return

SalemSchool_EventScript_TuesdayAsk::
	msgbox SalemSchool_Text_TuesdayAsk, MSGBOX_YESNO
SalemSchool_EventScript_TuesdayYesNo::
	goto_if_eq VAR_RESULT, NO, SalemSchool_EventScript_TuesdayNo
	setflag FLAG_SCHOOL_DAY
	msgbox SalemSchool_Text_TuesdayYes, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_SCHOOL_KITTY
	release
	end

SalemSchool_EventScript_TuesdayNo::
	msgbox SalemSchool_Text_TuesdayNo, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_HowIsTuesday::
	goto_if_unset FLAG_KITTY_FOUND, SalemSchool_EventScript_StillKitty
	goto_if_unset FLAG_BOBBY_LET_IT_OUT, SalemSchool_EventScript_StillBobby
	goto_if_unset FLAG_JEAN_IS_QUIET, SalemSchool_EventScript_StillJean
	goto_if_set FLAG_ASKED_ABOUT_HIDDEN_GIFTS, SalemSchool_EventScript_WhoToday
	msgbox SalemSchool_Text_Listen, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_MenInSuits, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_LetMe, MSGBOX_DEFAULT
	setflag FLAG_ASKED_ABOUT_HIDDEN_GIFTS
	msgbox SalemSchool_Text_HiddenGiftsExplain, MSGBOX_DEFAULT
	msgbox SalemSchool_Text_OnePokemon, MSGBOX_DEFAULT
	goto SalemSchool_EventScript_WhoToday
	end

SalemSchool_EventScript_StillKitty::
	msgbox SalemSchool_Text_StillKitty, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_StillBobby::
	msgbox SalemSchool_Text_StillBobby, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_StillJean::
	msgbox SalemSchool_Text_StillJean, MSGBOX_DEFAULT
	release
	end

@ After THANATOS he teaches the abilities of the people you fought
SalemSchool_EventScript_CharlesAfter::
	goto_if_ge VAR_MT_VOR_STATE, 7, SignatureLessons_EventScript_Headmaster
	goto SalemSchool_EventScript_HeadmasterAgain
	end

@ ---- KITTY is in the walls
SalemSchool_EventScript_IsKittyInTheClock::
	goto_if_set FLAG_KITTY_LEFT_CLOCK, SalemSchool_EventScript_JustAClock
	goto_if_set FLAG_KITTY_FOUND, SalemSchool_EventScript_JustAClock
	setflag FLAG_KITTY_LEFT_CLOCK
	playse SE_CLICK
	msgbox SalemSchool_Text_ClockGiggles, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	releaseall
	end

SalemSchool_EventScript_IsKittyInTheStove::
	goto_if_unset FLAG_KITTY_LEFT_CLOCK, SalemSchool_EventScript_JustStove
	goto_if_set FLAG_KITTY_LEFT_SOUP, SalemSchool_EventScript_JustStove
	setflag FLAG_KITTY_LEFT_SOUP
	msgbox SalemSchool_Text_SoupGiggles, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	releaseall
	end

SalemSchool_EventScript_IsKittyInTheBear::
	goto_if_unset FLAG_KITTY_LEFT_SOUP, SalemSchool_EventScript_JustBear
	goto_if_set FLAG_KITTY_FOUND, SalemSchool_EventScript_JustBear
	msgbox SalemSchool_Text_BearGiggles, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_M_TELEPORT
	setobjectxyperm LOCALID_SCHOOL_KITTY, 9, 9
	setobjectmovementtype LOCALID_SCHOOL_KITTY, MOVEMENT_TYPE_FACE_LEFT
	clearflag FLAG_TEMP_11
	addobject LOCALID_SCHOOL_KITTY
	applymovement LOCALID_SCHOOL_KITTY, Common_Movement_FacePlayer
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	turnobject LOCALID_PLAYER, DIR_EAST
	delay 20
	msgbox SalemSchool_Text_KittyOut, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_SCHOOL_KITTY, LilycoveCity_LilycoveMuseum_1F_Movement_Hop
	waitmovement 0
	msgbox SalemSchool_Text_KittyThanks, MSGBOX_DEFAULT
	setflag FLAG_KITTY_FOUND
	releaseall
	end

SalemSchool_EventScript_KittyFound::
	msgbox SalemSchool_Text_KittyFound, MSGBOX_DEFAULT
	release
	end

@ ---- BOBBY has been keeping it in
SalemSchool_EventScript_BobbyDay::
	msgbox SalemSchool_Text_BobbyDay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SalemSchool_EventScript_BobbyNo
	msgbox SalemSchool_Text_BobbyYes, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BOBBY
	trainerbattle_earlyrival TRAINER_BOBBY, RIVAL_BATTLE_HEAL_AFTER, SalemSchool_Text_BobbyLost, SalemSchool_Text_BobbyWon
	goto_if_eq VAR_RESULT, TRUE, SalemSchool_EventScript_BobbyAgain
	setflag FLAG_BOBBY_LET_IT_OUT
	applymovement LOCALID_SCHOOL_BOBBY, LilycoveCity_LilycoveMuseum_1F_Movement_Hop
	waitmovement 0
	msgbox SalemSchool_Text_BobbyAfterFight, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_BobbyNo::
	msgbox SalemSchool_Text_BobbyNo, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_BobbyAgain::
	msgbox SalemSchool_Text_BobbyAgain, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_BobbyDone::
	msgbox SalemSchool_Text_BobbyDone, MSGBOX_DEFAULT
	release
	end

@ ---- JEAN hears everybody
SalemSchool_EventScript_JeanDay::
	msgbox SalemSchool_Text_JeanDay, MSGBOX_DEFAULT
SalemSchool_EventScript_JeanThink::
	closemessage
	bufferleadmonspeciesname STR_VAR_1
	dynmultichoice 1, 1, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, SalemSchool_Text_OptFight, SalemSchool_Text_OptSnow, SalemSchool_Text_OptSleep, SalemSchool_Text_OptWait
	switch VAR_RESULT
	case 0, SalemSchool_EventScript_JeanFight
	case 1, SalemSchool_EventScript_JeanSnow
	case 2, SalemSchool_EventScript_JeanSleep
	msgbox SalemSchool_Text_JeanWait, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_JeanFight::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	playse SE_M_ROCK_THROW
	special ShakeCamera
	waitstate
	msgbox SalemSchool_Text_JeanFight, MSGBOX_DEFAULT
	goto SalemSchool_EventScript_JeanThink
	end

SalemSchool_EventScript_JeanSnow::
	msgbox SalemSchool_Text_JeanSnow, MSGBOX_DEFAULT
	goto SalemSchool_EventScript_JeanBetter
	end

SalemSchool_EventScript_JeanSleep::
	msgbox SalemSchool_Text_JeanSleep, MSGBOX_DEFAULT
	goto SalemSchool_EventScript_JeanBetter
	end

SalemSchool_EventScript_JeanBetter::
	closemessage
	delay 60
	msgbox SalemSchool_Text_JeanBetter, MSGBOX_DEFAULT
	setflag FLAG_JEAN_IS_QUIET
	release
	end

SalemSchool_EventScript_JeanDone::
	msgbox SalemSchool_Text_JeanDone, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_KittyLunch::
	msgbox SalemSchool_Text_KittyLunch, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_BobbyLunch::
	msgbox SalemSchool_Text_BobbyLunch, MSGBOX_DEFAULT
	release
	end

SalemSchool_EventScript_JeanLunch::
	msgbox SalemSchool_Text_JeanLunch, MSGBOX_DEFAULT
	release
	end

SalemSchool_Text_HardTuesday:
	.string "CHARLES: And today's a hard one, I'm\n"
	.string "afraid.\p"
	.string "KITTY won't come out of the walls.\n"
	.string "BOBBY won't come out of the bedroom.\l"
	.string "And JEAN says that she's fine, which is\l"
	.string "how I know.\p"
	.string "I'd go myself. But with me they pretend,\n"
	.string "and then I hear them pretending, and\l"
	.string "then we're all very polite.\p"
	.string "Would you spend an hour with them?$"

SalemSchool_Text_TuesdayYes:
	.string "CHARLES: Thank you. Start with the big\n"
	.string "clock in the hall. It's been giggling\l"
	.string "since nine.$"

SalemSchool_Text_TuesdayNo:
	.string "CHARLES: Of course. It's a lot to ask of\n"
	.string "somebody who only came in to look at\l"
	.string "the house.$"

SalemSchool_Text_TuesdayAsk:
	.string "CHARLES: It's still TUESDAY. Would you\n"
	.string "spend an hour with my three?$"

SalemSchool_Text_StillKitty:
	.string "CHARLES: KITTY's still in the walls. You\n"
	.string "could try the clock. She likes the\l"
	.string "ticking.$"

SalemSchool_Text_StillBobby:
	.string "CHARLES: BOBBY's still in the bedroom.\n"
	.string "Mind the floor.$"

SalemSchool_Text_StillJean:
	.string "CHARLES: JEAN's still fine. She's being\n"
	.string "fine in the dining room.$"

SalemSchool_Text_ClockGiggles:
	.string "Tick. Tock. Tick. Giggle.\p"
	.string "… … …\p"
	.string "KITTY: I'm not in here! I'm a CLOCK!\p"
	.string "KITTY: Okay, I'm moving! I'm going where\n"
	.string "it smells like tomatoes!$"

SalemSchool_Text_SoupGiggles:
	.string "The soup smells like tomatoes. The pot\n"
	.string "is giggling.\p"
	.string "KITTY: You came! You came to the\n"
	.string "SECOND one!\p"
	.string "KITTY: Last one! It's the best one! I'm\n"
	.string "with somebody who gets hugged a LOT!$"

SalemSchool_Text_BearGiggles:
	.string "A TEDDIURSA doll. It has been hugged\n"
	.string "until it went flat.\p"
	.string "… … …\p"
	.string "It's holding its breath.$"

SalemSchool_Text_KittyOut:
	.string "KITTY: You found me.\p"
	.string "… … …\p"
	.string "KITTY: Nobody finds me. They look in\n"
	.string "two places, and then it's lunch.\p"
	.string "KITTY: And I'm in the wall and I'm\n"
	.string "counting, and I get to a hundred, and\l"
	.string "then I don't know what comes next.\p"
	.string "KITTY: So I giggle a bit. So that it's\n"
	.string "easier.$"

SalemSchool_Text_KittyThanks:
	.string "KITTY: You looked in THREE places! I'm\n"
	.string "telling my DAD!$"

SalemSchool_Text_KittyFound:
	.string "KITTY: A hundred and ONE. That's what\n"
	.string "comes next! JEAN told me.$"

SalemSchool_Text_BobbyDay:
	.string "BOBBY: Stop! Stop there! The floor's\n"
	.string "all… it does that when I'm sad.\p"
	.string "BOBBY: And when I'm happy. And when it's\n"
	.string "pudding.\p"
	.string "BOBBY: I'm not going down for lunch. I\n"
	.string "froze the soup. SLIM was HOLDING it.\p"
	.string "BOBBY: You're supposed to keep it in. So\n"
	.string "I'm keeping it in. My teeth are cold.\p"
	.string "{NARRATOR}Do you want to battle him?$"

SalemSchool_Text_BobbyNo:
	.string "BOBBY: That's okay. I'd say no, too.$"

SalemSchool_Text_BobbyYes:
	.string "BOBBY: A battle? With ALL of it? What if\n"
	.string "I can't stop?\p"
	.string "… … …\p"
	.string "BOBBY: …Okay. OKAY! Stand back! No,\n"
	.string "come here! No, stand BACK!$"

SalemSchool_Text_BobbyLost:
	.string "BOBBY: It's all OUT!$"

SalemSchool_Text_BobbyWon:
	.string "BOBBY: Oh no. Oh no, oh no. Are you okay?$"

SalemSchool_Text_BobbyAgain:
	.string "He's put his blanket round you. It's\n"
	.string "freezing.\p"
	.string "BOBBY: You want to do it AGAIN?$"

SalemSchool_Text_BobbyAfterFight:
	.string "BOBBY: I let out ALL of it! And you're\n"
	.string "still STANDING! There's an icicle on\l"
	.string "your NOSE!\p"
	.string "… … …\p"
	.string "BOBBY: My teeth aren't cold.\p"
	.string "BOBBY: I think it was just full.$"

SalemSchool_Text_BobbyDone:
	.string "BOBBY: I'm going down for lunch! In a\n"
	.string "minute! When my socks let go of the\l"
	.string "floor!$"

SalemSchool_Text_JeanDay:
	.string "JEAN: I'm fine.\p"
	.string "JEAN: …You don't believe me. You're\n"
	.string "being very nice about it, but you're\l"
	.string "being it very LOUDLY.\p"
	.string "JEAN: It's everybody. It's all of SALEM,\n"
	.string "all at once. The man at the harbour\l"
	.string "forgot his wife's birthday. Somebody's\l"
	.string "shoes are too small.\p"
	.string "JEAN: Can you think of something? Just\n"
	.string "one thing. Then I'll only listen to you.$"

SalemSchool_Text_OptSnow:
	.string "SNOW$"

SalemSchool_Text_OptFight:
	.string "A HUGE BATTLE$"

SalemSchool_Text_OptSleep:
	.string "{STR_VAR_1}, ASLEEP$"

SalemSchool_Text_OptWait:
	.string "NOT NOW$"

SalemSchool_Text_JeanWait:
	.string "JEAN: That's okay. I'm fine.$"

SalemSchool_Text_JeanFight:
	.string "All of the plates jump.\p"
	.string "JEAN: Not THAT! Not that one! They're\n"
	.string "all SHOUTING!$"

SalemSchool_Text_JeanSnow:
	.string "JEAN: Oh.\p"
	.string "JEAN: It's just falling. It isn't even\n"
	.string "going anywhere.\p"
	.string "JEAN: …And you're standing in it with\n"
	.string "your mouth open. You're trying to catch\l"
	.string "one.\p"
	.string "… … …$"

SalemSchool_Text_JeanSleep:
	.string "JEAN: Oh.\p"
	.string "JEAN: {STR_VAR_1} snores.\p"
	.string "JEAN: And you lie there and listen to it.\n"
	.string "Every night. You wait for the next one,\l"
	.string "to be sure that there is one.\p"
	.string "… … …$"

SalemSchool_Text_JeanBetter:
	.string "JEAN: It's quiet. I can hear the soup.\p"
	.string "JEAN: Can I keep that one? Just for\n"
	.string "tonight?$"

SalemSchool_Text_JeanDone:
	.string "JEAN: Shh. I've still got it.$"

SalemSchool_Text_Listen:
	.string "CHARLES: Listen to that.\p"
	.string "…Oh. No, you can't. I'm sorry.\p"
	.string "CHARLES: It's twelve children and one\n"
	.string "pot of soup, so it's a dreadful noise.\l"
	.string "But UNDERNEATH that, it's quiet.$"

SalemSchool_Text_MenInSuits:
	.string "CHARLES: Men in good suits come to that\n"
	.string "door. They all want to know what my\l"
	.string "students can DO.\p"
	.string "You're the first this year who asked\n"
	.string "how they ARE.$"

SalemSchool_Text_LetMe:
	.string "CHARLES: Let me do something for you,\n"
	.string "too.$"

SalemSchool_Text_OnePokemon:
	.string "CHARLES: I can only do it for one of\n"
	.string "them. It's tiring, listening that hard.$"

SalemSchool_Text_KittyLunch:
	.string "KITTY: I came in through the DOOR! It's\n"
	.string "slower, but people say hello.$"

SalemSchool_Text_BobbyLunch:
	.string "BOBBY: I only froze ONE spoon! ONE! And\n"
	.string "SLIM says that he likes it better!$"

SalemSchool_Text_JeanLunch:
	.string "JEAN: The man at the harbour has\n"
	.string "remembered. He's buying flowers. He's\l"
	.string "running.\p"
	.string "JEAN: …I'm thinking about snow. You can\n"
	.string "listen if you like.$"
