@ Registones: save PIPER. Made by scripts/missions/piper/install.py (words in words.py)
Piper_EventScript_Ring::
	goto_if_ge VAR_SAVE_PIPER, 2, Common_EventScript_NopReturn
	call_if_eq VAR_SAVE_PIPER, 1, Piper_EventScript_RingNow
	setvar VAR_SAVE_PIPER, 1
	return

Piper_EventScript_RingNow::
	setvar VAR_TEMP_5, 5
	return

Piper_EventScript_Call::
	lockall
	setvar VAR_TEMP_5, 0
	setvar VAR_SAVE_PIPER, 2
	delay 40
	pokenavcall Piper_Text_Call
	waitmessage
	delay 30
	msgbox Piper_Text_Hung, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Piper_EventScript_SetUpHarbour::
	setflag FLAG_TEMP_1C
	goto_if_lt VAR_SAVE_PIPER, 2, Common_EventScript_NopReturn
	goto_if_ge VAR_SAVE_PIPER, 4, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1C
	return

Piper_EventScript_Door::
	lockall
	faceplayer
	goto_if_eq VAR_SAVE_PIPER, 3, Piper_EventScript_DoorAgain
	goto_if_set FLAG_TEMP_1D, Piper_EventScript_DoorAsk
	setflag FLAG_TEMP_1D
	msgbox Piper_Text_DHi, MSGBOX_DEFAULT
	closemessage
	delay 50
	playse SE_FALL
	delay 40
	playse SE_BANG
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	delay 20
	msgbox Piper_Text_DBoot, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Piper_Text_DOne, MSGBOX_DEFAULT
	msgbox Piper_Text_DWho, MSGBOX_DEFAULT
Piper_EventScript_DoorAsk::
	msgbox Piper_Text_DAsk, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, Piper_EventScript_DoorNo
Piper_EventScript_DoorGo::
	closemessage
	setvar VAR_SAVE_PIPER, 3
	fadescreen FADE_TO_BLACK
	playse SE_BALL_TRAY_BALL
	delay 24
	playse SE_WALL_HIT
	delay 24
	playse SE_BALL_TRAY_BALL
	delay 24
	msgbox Piper_Text_DGo, MSGBOX_DEFAULT
	closemessage
	warpsilent MAP_SHIPYARD_NIGHT, 7, 30
	waitstate
	releaseall
	end

Piper_EventScript_DoorAgain::
	msgbox Piper_Text_DAgain, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, YES, Piper_EventScript_DoorGo
Piper_EventScript_DoorNo::
	msgbox Piper_Text_DNo, MSGBOX_DEFAULT
	releaseall
	end

@ ------------------------------------------------------------------ the dry dock: TEMP_11 MR. TONY, 12 PIPER, 13 PIPER with the light on. VAR_TEMP_1 RON, 2 ELLEN, 3 the top deck, 4 coming in
Piper_EventScript_SetUpYard::
	setflag FLAG_TEMP_HIDE_FOLLOWER
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_13
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_2, 1
	setvar VAR_TEMP_3, 1
	setvar VAR_TEMP_4, 1
	call_if_set FLAG_BEAT_RON, Piper_EventScript_RonSits
	call_if_set FLAG_BEAT_ELLEN, Piper_EventScript_EllenSits
	call_if_set FLAG_HEARD_ALDRICH, Piper_EventScript_StillGlowing
	end

Piper_EventScript_StillGlowing::
	setflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	return

Piper_EventScript_RonSits::
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_4, 0
	setobjectxyperm LOCALID_PIPER_RON, 4, 28
	return

Piper_EventScript_EllenSits::
	setvar VAR_TEMP_2, 0
	setobjectxyperm LOCALID_PIPER_ELLEN, 5, 18
	return

Piper_EventScript_YardFrame::
	map_script_2 VAR_TEMP_4, 1, Piper_EventScript_ComesIn
	.2byte 0

Piper_EventScript_ComesIn::
	lockall
	setvar VAR_TEMP_4, 0
	delay 40
	msgbox Piper_Text_In, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Piper_EventScript_RonStops::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	msgbox Piper_Text_RHi, MSGBOX_DEFAULT
	msgbox Piper_Text_RBack, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EMBER
	delay 20
	msgbox Piper_Text_RLook, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BETTER_RON, Piper_Text_RDef
	lockall
	setflag FLAG_BEAT_RON
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PIPER_RON
	setobjectxyperm LOCALID_PIPER_RON, 4, 28
	addobject LOCALID_PIPER_RON
	fadescreen FADE_FROM_BLACK
	msgbox Piper_Text_RAfter, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Piper_Text_TGlove, MSGBOX_DEFAULT
	closemessage
	playse SE_BANG
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	setobjectxyperm LOCALID_PIPER_TONY, 7, 31
	clearflag FLAG_TEMP_11
	addobject LOCALID_PIPER_TONY
	applymovement LOCALID_PIPER_TONY, Piper_EventScript_M_Clank
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	msgbox Piper_Text_TGlove2, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Piper_Text_TRon, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	releaseall
	end

Piper_EventScript_Ron::
	lock
	faceplayer
	msgbox Piper_Text_RTalk, MSGBOX_DEFAULT
	release
	end

Piper_EventScript_EllenStops::
	lockall
	setvar VAR_TEMP_2, 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	msgbox Piper_Text_EHi, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EMBER
	delay 20
	msgbox Piper_Text_ENow, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BETTER_ELLEN, Piper_Text_EDef
	lockall
	setflag FLAG_BEAT_ELLEN
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PIPER_ELLEN
	setobjectxyperm LOCALID_PIPER_ELLEN, 5, 18
	addobject LOCALID_PIPER_ELLEN
	removeobject LOCALID_PIPER_TONY
	setflag FLAG_TEMP_11
	fadescreen FADE_FROM_BLACK
	msgbox Piper_Text_EAfter, MSGBOX_DEFAULT
	closemessage
	delay 30
	setobjectxyperm LOCALID_PIPER_TONY, 7, 22
	clearflag FLAG_TEMP_11
	addobject LOCALID_PIPER_TONY
	applymovement LOCALID_PIPER_TONY, Piper_EventScript_M_Clank
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	msgbox Piper_Text_TEllen, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Piper_Text_TEllen2, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	releaseall
	end

Piper_EventScript_Ellen::
	lock
	faceplayer
	msgbox Piper_Text_ETalk, MSGBOX_DEFAULT
	release
	end

Piper_EventScript_Tony::
	lock
	faceplayer
	msgbox Piper_Text_TEllen2, MSGBOX_DEFAULT
	release
	end

Piper_EventScript_Seven::
	lockall
	setvar VAR_TEMP_3, 0
	call VictorsCastle_EventScript_WalkToMiddle
	waitmovement 0
	applymovement LOCALID_PLAYER, Piper_EventScript_M_Up2
	waitmovement 0
	removeobject LOCALID_PIPER_TONY
	setobjectxyperm LOCALID_PIPER_TONY, 8, 15
	clearflag FLAG_TEMP_11
	addobject LOCALID_PIPER_TONY
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Piper_EventScript_M_CamUp
	waitmovement 0
	goto_if_set FLAG_HEARD_ALDRICH, Piper_EventScript_Again
	fadeoutbgm 1
	msgbox Piper_Text_Seven, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Piper_Text_AOn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PIPER_TONY, Piper_EventScript_M_Clank
	waitmovement 0
	msgbox Piper_Text_ATony, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Piper_Text_AWho, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Piper_Text_APip, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_PIPER_TONY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PIPER_TONY
	msgbox Piper_Text_AAsk, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	closemessage
	call_if_eq VAR_RESULT, YES, Piper_EventScript_YouTell
	call_if_eq VAR_RESULT, NO, Piper_EventScript_HeTells
	delay 60
	applymovement LOCALID_PIPER_TONY, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PIPER_TONY
	msgbox Piper_Text_ARoof, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Piper_Text_ARain, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Piper_Text_ASoup, MSGBOX_DEFAULT
	closemessage
	delay 30
	playbgm MUS_RS_SEVEN_OCLOCK, FALSE
	msgbox Piper_Text_AGift, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Piper_Text_AChad, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HYPER_BEAM
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	fadescreenspeed FADE_TO_WHITE, 1
	removeobject LOCALID_PIPER_PIPER
	setflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	addobject LOCALID_PIPER_HOT
	fadescreenspeed FADE_FROM_WHITE, 1
	delay 20
	msgbox Piper_Text_AHot, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Piper_Text_AKid, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Piper_Text_AFight, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HEARD_ALDRICH
	goto Piper_EventScript_LastFight

Piper_EventScript_YouTell::
	msgbox Piper_Text_AYes, MSGBOX_DEFAULT
	closemessage
	return

Piper_EventScript_HeTells::
	msgbox Piper_Text_ANo, MSGBOX_DEFAULT
	closemessage
	return

Piper_EventScript_Again::
	removeobject LOCALID_PIPER_PIPER
	setflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	addobject LOCALID_PIPER_HOT
	applymovement LOCALID_PIPER_TONY, Piper_EventScript_M_Clank
	waitmovement 0
	msgbox Piper_Text_Retry, MSGBOX_DEFAULT
	closemessage
Piper_EventScript_LastFight::
	applymovement LOCALID_CAMERA, Piper_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	multi_2_vs_2 TRAINER_BETTER_ALDRICH, Piper_Text_KDef, TRAINER_BETTER_CHAD, Piper_Text_CDef, PARTNER_TONY
	switch VAR_RESULT
	case B_OUTCOME_WON, Piper_EventScript_Won
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

Piper_EventScript_Won::
	lockall
	fadeoutbgm 0
	delay 30
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Piper_EventScript_M_CamUp
	waitmovement 0
	msgbox Piper_Text_KHot, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox Piper_Text_KTank, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Piper_Text_PWalk, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PIPER_HOT, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PIPER_CHAD, Piper_EventScript_M_Runs
	applymovement LOCALID_PIPER_ALDRICH, Piper_EventScript_M_Runs
	waitmovement LOCALID_PIPER_HOT
	waitmovement LOCALID_PIPER_CHAD
	waitmovement LOCALID_PIPER_ALDRICH
	delay 50
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox Piper_Text_PLift, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Piper_Text_PSea, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SELF_DESTRUCT
	fadescreenspeed FADE_TO_WHITE, 0
	applymovement LOCALID_CAMERA, Piper_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 50
	playse SE_M_SURF
	applymovement LOCALID_PIPER_HOT, Common_Movement_FaceDown
	waitmovement 0
	fadescreenspeed FADE_FROM_WHITE, 2
	delay 40
	msgbox Piper_Text_PQuiet, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_FALL
	delay 40
	playse SE_BANG
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	msgbox Piper_Text_Helmet, MSGBOX_DEFAULT
	closemessage
	delay 30
	playbgm MUS_RS_HOMECOMING, FALSE
	msgbox Piper_Text_PGlow, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_PIPER_HOT, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PIPER_ALDRICH, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PIPER_HOT
	waitmovement LOCALID_PIPER_ALDRICH
	msgbox Piper_Text_PYou, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_PIPER_HOT, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PIPER_HOT
	msgbox Piper_Text_PTony, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Piper_Text_PSay, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Piper_Text_PPlan, MSGBOX_DEFAULT
	closemessage
	delay 30
	setvar VAR_SAVE_PIPER, 4
	special HealPlayerParty
	fadeoutbgm 1
	fadescreenspeed FADE_TO_BLACK, 2
	setvar VAR_0x8004, 14
	special ShowStillPicture
	playbgm MUS_RS_OLD_KITCHEN, FALSE
	fadescreenspeed FADE_FROM_BLACK, 2
	delay 100
	msgbox Piper_Text_R1, MSGBOX_DEFAULT
	closemessage
	delay 100
	msgbox Piper_Text_R2, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox Piper_Text_R3, MSGBOX_DEFAULT
	closemessage
	delay 100
	msgbox Piper_Text_R4, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Piper_Text_R5, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Piper_Text_R6, MSGBOX_DEFAULT
	closemessage
	delay 120
	fadescreenspeed FADE_TO_BLACK, 2
	special HideStillPicture
	delay 40
	warpsilent MAP_RUSTBORO_CITY, 12, 17
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ EXPO CITY, ten o'clock, and the office
Piper_EventScript_SetUpExpo::
	setflag FLAG_TEMP_1C
	goto_if_lt VAR_SAVE_PIPER, 4, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1C
	goto_if_ne VAR_SAVE_PIPER, 4, Common_EventScript_NopReturn
	goto_if_set FLAG_TEMP_1D, Common_EventScript_NopReturn
	setvar VAR_TEMP_7, 1
	return

Piper_EventScript_Morning::
	lockall
	setvar VAR_TEMP_7, 0
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	msgbox Piper_Text_PEnd, MSGBOX_DEFAULT
	msgbox Piper_Text_PThank, MSGBOX_DEFAULT
	closemessage
	delay 20
	goto Piper_EventScript_GiveHim

Piper_EventScript_GiveHim::
	msgbox Piper_Text_PMon, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_MAGMORTAR
	givemon SPECIES_MAGMORTAR, 95, ITEM_LIFE_ORB, ball=BALL_LUXURY, nature=NATURE_MODEST, abilityNum=2, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_FLAMETHROWER, move2=MOVE_THUNDERBOLT, move3=MOVE_FOCUS_BLAST, move4=MOVE_PROTECT
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Piper_EventScript_NoRoom
	setvar VAR_SAVE_PIPER, 5
	call DinnerAtLast_EventScript_GotAPokemon
	closemessage
	releaseall
	end

Piper_EventScript_NoRoom::
	msgbox Piper_Text_PFull, MSGBOX_DEFAULT
	releaseall
	end

Piper_EventScript_Expo::
	lockall
	faceplayer
	goto_if_eq VAR_SAVE_PIPER, 4, Piper_EventScript_GiveHim
	msgbox Piper_Text_PAfter, MSGBOX_DEFAULT
	releaseall
	end

Piper_EventScript_SetUpOffice::
	setflag FLAG_TEMP_11
	goto_if_lt VAR_SAVE_PIPER, 4, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

Piper_EventScript_OfficeTony::
	msgbox Piper_Text_TAfter, MSGBOX_DEFAULT
	release
	end

Piper_EventScript_Office::
	lock
	faceplayer
	msgbox Piper_Text_YAfter, MSGBOX_DEFAULT
	release
	end


Piper_EventScript_M_CamUp:
	walk_slow_up
	walk_slow_up
	step_end

Piper_EventScript_M_CamDown:
	walk_down
	walk_down
	step_end

Piper_EventScript_M_Runs:
	walk_fast_down
	walk_in_place_faster_up
	step_end

Piper_EventScript_M_Up2:
	walk_up
	walk_up
	step_end

Piper_EventScript_M_Clank:
	walk_slow_up
	delay_16
	walk_slow_up
	step_end

Piper_Text_Call:
	.string "MR. TONY: It's me. Don't talk.\p"
	.string "MR. TONY: PIPER isn't answering her\n"
	.string "phone.\p"
	.string "MR. TONY: She ALWAYS answers. She\n"
	.string "answers before it RINGS.\p"
	.string "MR. TONY: I got a card instead.\n"
	.string "“HARBOURTON SHIPYARD. SEVEN\l"
	.string "O'CLOCK. I'LL BE RIGHT UP.”\p"
	.string "MR. TONY: I don't know who it's from.\p"
	.string "MR. TONY: Meet me there. …Please.$"

Piper_Text_Hung:
	.string "He's hung up.\p"
	.string "You've never heard him say “please”\n"
	.string "before.$"

Piper_Text_DHi:
	.string "MR. TONY: You came. Good. I've got a\n"
	.string "plan.\p"
	.string "MR. TONY: My suit's flying over from\n"
	.string "EXPO CITY, all on its own. It'll be here\l"
	.string "in three… two…$"

Piper_Text_DBoot:
	.string "Something small and red falls out of\n"
	.string "the sky, and it lands on MR. TONY's foot.$"

Piper_Text_DOne:
	.string "MR. TONY: …That's a boot.\p"
	.string "MR. TONY: That's ONE boot.$"

Piper_Text_DWho:
	.string "MR. TONY: Somebody thinks that I KNOW\n"
	.string "them. I've been through everybody I\l"
	.string "ever fired. It took all night.\p"
	.string "MR. TONY: Nobody fits. Nobody's THIS\n"
	.string "angry and THIS polite.$"

Piper_Text_DAsk:
	.string "MR. TONY: You go first. I'll be right\n"
	.string "behind you. I've got to… walk it in.\p"
	.string "{NARRATOR}Go in?$"

Piper_Text_DNo:
	.string "MR. TONY: No, take your time. She's only\n"
	.string "the most important person in the\l"
	.string "WORLD.$"

Piper_Text_DGo:
	.string "Clank. Pad. Clank. Pad.$"

Piper_Text_DAgain:
	.string "MR. TONY: They threw us out? They threw\n"
	.string "US out?\p"
	.string "MR. TONY: Go again. The rest of my suit's\n"
	.string "nearly here. Shall we?$"

Piper_Text_In:
	.string "It's hot in here. The sea's steaming.$"

Piper_Text_RHi:
	.string "RON: Evening! Watch the rail, it's warm.\n"
	.string "That's me. I leaned on it.$"

Piper_Text_RBack:
	.string "RON: I used to have a BAD BACK. Six\n"
	.string "years in the same chair at TONY TECH.\p"
	.string "RON: Then ALDRICH asked me how I was.\n"
	.string "And he WAITED. He waited for the\l"
	.string "ANSWER!$"

Piper_Text_RLook:
	.string "RON: And now look at me!\p"
	.string "{NARRATOR}He lights up from the inside, like a\n"
	.string "lamp.\p"
	.string "RON: I'm not supposed to get excited.\n"
	.string "My lunch catches fire.$"

Piper_Text_RDef:
	.string "RON: Ooh. Ooh, that's… There it is.$"

Piper_Text_RAfter:
	.string "RON: Hello, back. I'd nearly missed you.\p"
	.string "RON: She's up at the top. She's fine.\n"
	.string "She's been correcting his spelling.$"

Piper_Text_RTalk:
	.string "RON: It's just above the belt. No, left a\n"
	.string "bit. …AH. Thank you.$"

Piper_Text_TGlove:
	.string "Clank. Pad. Clank. Pad.\p"
	.string "BONK.$"

Piper_Text_TGlove2:
	.string "MR. TONY: I've got a GLOVE!\p"
	.string "MR. TONY: That's a boot AND a glove.\n"
	.string "That's nearly a person.$"

Piper_Text_TRon:
	.string "MR. TONY: Who was that? He knew my\n"
	.string "name.\p"
	.string "{NARRATOR}You tell him that it's RON, and that RON\n"
	.string "worked for him for six years.\p"
	.string "MR. TONY: …Huh.$"

Piper_Text_EHi:
	.string "ELLEN: I used to be quiet.\p"
	.string "ELLEN: I'd say something in a meeting.\n"
	.string "Ten minutes later, a man would say it\l"
	.string "again, but louder. And they'd all say\l"
	.string "“good idea, KEITH”.$"

Piper_Text_ENow:
	.string "ELLEN: Nobody talks over me now.\p"
	.string "ELLEN: It might be because I melt the\n"
	.string "table.$"

Piper_Text_EDef:
	.string "ELLEN: …Oh. It's gone quiet.$"

Piper_Text_EAfter:
	.string "ELLEN: I'd forgotten quiet. It's rather\n"
	.string "nice when you've picked it yourself.\p"
	.string "ELLEN: He isn't a bad man, you know. He\n"
	.string "remembered my BIRTHDAY.$"

Piper_Text_ETalk:
	.string "ELLEN: I had an idea just now. A good\n"
	.string "one.\p"
	.string "ELLEN: I'm going to tell KEITH that it\n"
	.string "was his, and that it's due on Monday.$"

Piper_Text_TEllen:
	.string "MR. TONY: ELLEN. I KNOW an ELLEN. She\n"
	.string "sent me a letter. She said that the\l"
	.string "elevator was going to fall down.\p"
	.string "{NARRATOR}You ask him if it did.\p"
	.string "MR. TONY: Twice.$"

Piper_Text_TEllen2:
	.string "MR. TONY: They're all MINE, aren't they?\n"
	.string "I've walked past every single one of\l"
	.string "them.\p"
	.string "MR. TONY: Go on up. I'll… I'm coming.$"

Piper_Text_Seven:
	.string "Somewhere outside, a clock strikes\n"
	.string "seven.$"

Piper_Text_AOn:
	.string "ALDRICH: Seven o'clock. Exactly.\p"
	.string "ALDRICH: You see, TONY? It isn't\n"
	.string "difficult.$"

Piper_Text_ATony:
	.string "MR. TONY: Let her go. Whoever you are.$"

Piper_Text_AWho:
	.string "ALDRICH: …Whoever I am.\p"
	.string "ALDRICH: Go on. Have a guess. I'll wait.\n"
	.string "I'm very good at it.$"

Piper_Text_APip:
	.string "PIPER: TONY. Think. It matters.\p"
	.string "MR. TONY: I'm THINKING!$"

Piper_Text_AAsk:
	.string "MR. TONY: Kid. Do YOU know him?$"

Piper_Text_AYes:
	.string "You tell him about a man at a party,\n"
	.string "with big glasses and a folder. He'd come\l"
	.string "down for his coat.$"

Piper_Text_ANo:
	.string "ALDRICH takes a piece of paper out of\n"
	.string "his pocket. It's been folded so many\l"
	.string "times that it's gone soft, like cloth.\p"
	.string "“For MR. TONY. Seven o'clock. The ROOF.”$"

Piper_Text_ARoof:
	.string "MR. TONY: The roof.\p"
	.string "MR. TONY: …I said that I'd be right up.$"

Piper_Text_ARain:
	.string "ALDRICH: It rained. I'd put my good\n"
	.string "coat on.\p"
	.string "ALDRICH: I stayed until four in the\n"
	.string "morning. I kept thinking that I must've\l"
	.string "got the wrong ROOF.$"

Piper_Text_ASoup:
	.string "ALDRICH: One person came. At ten\n"
	.string "o'clock, with an umbrella and some soup.\l"
	.string "She didn't know who I was, either. She\l"
	.string "just came UP.\p"
	.string "PIPER: It was leek.\p"
	.string "ALDRICH: It was very good soup.$"

Piper_Text_AGift:
	.string "ALDRICH: So I've got a present for her.\n"
	.string "She'll never be tired again. She'll never\l"
	.string "have to tidy up after YOU again.\p"
	.string "PIPER: I've said no, ALDRICH. I've said\n"
	.string "it four times. It's in the MINUTES.$"

Piper_Text_AChad:
	.string "CHAD: She doesn't know that she wants\n"
	.string "it yet! I didn't! I used to be a SIX!\p"
	.string "ALDRICH: Turn it on, CHAD.$"

Piper_Text_AHot:
	.string "PIPER: Oh, you absolute…$"

Piper_Text_AKid:
	.string "MR. TONY: PIPER! …Kid. I've got one boot,\n"
	.string "one glove, and three POKéMON.\p"
	.string "MR. TONY: I've never been so glad to see\n"
	.string "anybody whose name I can REMEMBER.$"

Piper_Text_AFight:
	.string "ALDRICH: You'd like five minutes, TONY?\n"
	.string "You can have five minutes.$"

Piper_Text_Retry:
	.string "ALDRICH: You came back! People don't,\n"
	.string "as a rule.\p"
	.string "MR. TONY: One boot, one glove. Ready\n"
	.string "when you are, kid.$"

Piper_Text_CDef:
	.string "CHAD: I'm going back to a six…$"

Piper_Text_KDef:
	.string "ALDRICH: I only wanted FIVE MINUTES!$"

Piper_Text_KHot:
	.string "ALDRICH: I can't turn it down. TONY, I\n"
	.string "can't turn it DOWN. It goes up when I'm\l"
	.string "angry, and I've been angry since SEVEN\l"
	.string "O'CLOCK.$"

Piper_Text_KTank:
	.string "The big orange tank behind him starts\n"
	.string "to whistle, like a kettle.\p"
	.string "MR. TONY: Everybody out. OUT!$"

Piper_Text_PWalk:
	.string "Everybody runs one way. PIPER walks\n"
	.string "the other way. The floor goes soft\l"
	.string "under her shoes.$"

Piper_Text_PLift:
	.string "She picks up the machine.\p"
	.string "She picks up the WHOLE machine.$"

Piper_Text_PSea:
	.string "And she throws it into the sea.$"

Piper_Text_PQuiet:
	.string "It rains warm water for a while. A crab\n"
	.string "lands on CHAD.$"

Piper_Text_Helmet:
	.string "Then something small and red comes\n"
	.string "down out of the sky, and it lands on\l"
	.string "ALDRICH's head.\p"
	.string "BONK.\p"
	.string "MR. TONY: …That's the helmet.$"

Piper_Text_PGlow:
	.string "MR. TONY: PIPER. You're GLOWING.\p"
	.string "PIPER: I'm FURIOUS, TONY. It looks the\n"
	.string "same.$"

Piper_Text_PYou:
	.string "PIPER: You. ALDRICH. You don't put\n"
	.string "people in a machine because they were\l"
	.string "KIND to you. Sit down.$"

Piper_Text_PTony:
	.string "PIPER: And YOU left a man on a ROOF.\p"
	.string "MR. TONY: I forgot.\p"
	.string "PIPER: That's WORSE. If you'd done it on\n"
	.string "purpose, you'd at least have been\l"
	.string "THINKING about him.$"

Piper_Text_PSay:
	.string "CHAD: She's a ten.\p"
	.string "PIPER: Six is FINE, CHAD.$"

Piper_Text_PPlan:
	.string "PIPER: Tomorrow. Seven o'clock. The\n"
	.string "roof.\p"
	.string "PIPER: And TONY? You're going up FIRST.$"

Piper_Text_R1:
	.string "EXPO CITY. The roof of TONY TECH. Ten\n"
	.string "to five.\p"
	.string "MR. TONY has been here since four. He's\n"
	.string "brought two cups of coffee.$"

Piper_Text_R2:
	.string "Six o'clock. The coffee's cold. It's\n"
	.string "starting to rain.$"

Piper_Text_R3:
	.string "MR. TONY: He isn't coming.\p"
	.string "MR. TONY: …Is this what it's LIKE?$"

Piper_Text_R4:
	.string "Seven o'clock. Exactly.$"

Piper_Text_R5:
	.string "ALDRICH: Oh. I'm sorry. Is somebody\n"
	.string "using this roof?\p"
	.string "MR. TONY: I am. I'm waiting for you.$"

Piper_Text_R6:
	.string "MR. TONY: I've got until midnight. Start\n"
	.string "at page one.\p"
	.string "ALDRICH: It's a long folder.\p"
	.string "MR. TONY: Good.$"

Piper_Text_PEnd:
	.string "PIPER: They're still up there. It's\n"
	.string "nearly TEN. He's laughing. I didn't know\l"
	.string "that ALDRICH laughed.$"

Piper_Text_PThank:
	.string "PIPER: Thank you for coming to get me,\n"
	.string "{PLAYER}. I'd have been out by Thursday.\l"
	.string "But it was nicer with company.$"

Piper_Text_PMon:
	.string "PIPER: ALDRICH wants you to have this.\n"
	.string "He's a bit shy. He used to hide behind\l"
	.string "the folder.$"

Piper_Text_PFull:
	.string "PIPER: You haven't got any room for him,\n"
	.string "have you? He'll wait. He's had practice.\l"
	.string "Come and see me when you do.$"

Piper_Text_PAfter:
	.string "PIPER: It's wearing off. I can still do\n"
	.string "toast if I hold it and think about last\l"
	.string "year's accounts.$"

Piper_Text_TAfter:
	.string "MR. TONY: ALDRICH's got the office next\n"
	.string "to mine now. It's got a window. I\l"
	.string "measured it. It's bigger than MY window.\p"
	.string "MR. TONY: I put the meeting in my phone.\n"
	.string "It goes off every day at seven. I'm not\l"
	.string "turning it off.$"

Piper_Text_YAfter:
	.string "ALDRICH: He's read as far as page\n"
	.string "forty! He's written on it! He's got\l"
	.string "TERRIBLE handwriting!$"
