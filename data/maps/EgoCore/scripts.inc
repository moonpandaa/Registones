@ Registones: under EGO's garden. Written by scripts/missions/quill/planet.py
@ FLAG_TEMP_11 to 13: a BOMB is ticking there. VAR_TEMP_3: how many. Once FLAG_EGO_GONE is set this map only shows how everybody gets out
EgoCore_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EgoCore_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EgoCore_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EgoCore_OnWarp
	.byte 0

EgoCore_OnTransition:
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_5
	setflag FLAG_TEMP_6
	setvar VAR_TEMP_3, 0
	goto_if_set FLAG_EGO_GONE, EgoCore_EventScript_SetUpEscape
	goto_if_set FLAG_EGO_SHOWED, EgoCore_EventScript_SetUpAgain
	end

EgoCore_EventScript_SetUpAgain::
	setflag FLAG_TEMP_3
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_5
	setobjectxyperm LOCALID_CORE_QUILL, 10, 6
	setvar VAR_TEMP_7, 1
	end

EgoCore_EventScript_SetUpEscape::
	setflag FLAG_TEMP_3
	clearflag FLAG_TEMP_5
	setobjectxyperm LOCALID_CORE_QUILL, 9, 15
	setobjectxyperm LOCALID_CORE_ROCKO, 7, 15
	setobjectxyperm LOCALID_CORE_ARTHUR, 10, 14
	setobjectxyperm LOCALID_CORE_TRUNK, 8, 13
	setvar VAR_TEMP_7, 1
	end

EgoCore_OnWarp:
	map_script_2 VAR_TEMP_0, 0, EgoCore_EventScript_Look
	.2byte 0

EgoCore_EventScript_Look::
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

EgoCore_OnFrame:
	map_script_2 VAR_TEMP_0, 0, EgoCore_EventScript_Arrive
	.2byte 0

EgoCore_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_EGO_GONE, EgoCore_EventScript_Escape
	goto_if_set FLAG_EGO_SHOWED, EgoCore_EventScript_Ready
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	playse SE_M_BONEMERANG
	delay 20
	msgbox EgoCore_Text_Crunch, MSGBOX_DEFAULT
	closemessage
EgoCore_EventScript_Ready::
	releaseall
	end

EgoCore_EventScript_Bones::
	msgbox EgoCore_Text_Bones, MSGBOX_SIGN
	end

EgoCore_EventScript_Scene::
	lockall
	setvar VAR_TEMP_7, 1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_CORE_EGO, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EgoCore_Text_There, MSGBOX_DEFAULT
	msgbox EgoCore_Text_Eyes, MSGBOX_DEFAULT
	msgbox EgoCore_Text_Plan, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CORE_QUILL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox EgoCore_Text_Mom, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 2
	delay 30
	msgbox EgoCore_Text_Tape, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox EgoCore_Text_What, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox EgoCore_Text_Sick, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_CORE_QUILL, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox EgoCore_Text_Fire, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HYPER_BEAM2
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	playse SE_M_HYPER_BEAM2
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox EgoCore_Text_Light, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	removeobject LOCALID_CORE_EGO
	applymovement LOCALID_CORE_QUILL, EgoCore_Movement_Dragged
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, EgoCore_Movement_CameraUp
	waitmovement 0
	delay 20
	playbgm MUS_ENCOUNTER_MAGMA, TRUE
	addobject LOCALID_CORE_FACE
	playmoncry SPECIES_SOLROCK, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitmoncry
	msgbox EgoCore_Text_Face, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EgoCore_Movement_CameraDown
	waitmovement 0
	special RemoveCameraObject
	setflag FLAG_EGO_SHOWED
	playse SE_FALL
	msgbox EgoCore_Text_Crew, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_CORE_ROCKO
	addobject LOCALID_CORE_TRUNK
	addobject LOCALID_CORE_ARTHUR
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	msgbox EgoCore_Text_Bombs, MSGBOX_DEFAULT
	msgbox EgoCore_Text_Button, MSGBOX_DEFAULT
	msgbox EgoCore_Text_ArthurPlan, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

EgoCore_EventScript_Rocko::
	lock
	faceplayer
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	setvar VAR_0x8004, 3
	subvar VAR_0x8004, VAR_TEMP_3
	buffernumberstring STR_VAR_1, VAR_0x8004
	msgbox EgoCore_Text_RockoHint, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EgoCore_EventScript_Trunk::
	lock
	faceplayer
	playmoncry SPECIES_SUDOWOODO, CRY_MODE_NORMAL
	msgbox EgoCore_Text_TrunkHint, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EgoCore_EventScript_Arthur::
	msgbox EgoCore_Text_ArthurHint, MSGBOX_SIGN
	end

EgoCore_EventScript_Quill::
	msgbox EgoCore_Text_QuillHeld, MSGBOX_SIGN
	end

EgoCore_EventScript_Face::
	goto_if_unset FLAG_EGO_SHOWED, EgoCore_EventScript_Nothing
	msgbox EgoCore_Text_FaceIdle, MSGBOX_SIGN
EgoCore_EventScript_Nothing::
	end

EgoCore_EventScript_Node1::
	lockall
	goto_if_unset FLAG_EGO_SHOWED, EgoCore_EventScript_NodeEarly
	goto_if_set FLAG_TEMP_11, EgoCore_EventScript_Ticking
	goto_if_eq VAR_TEMP_3, 2, EgoCore_EventScript_LastOne
	call EgoCore_EventScript_PlaceBomb
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, EgoCore_EventScript_Close
	setflag FLAG_TEMP_11
	addvar VAR_TEMP_3, 1
	goto EgoCore_EventScript_Close

EgoCore_EventScript_Node2::
	lockall
	goto_if_unset FLAG_EGO_SHOWED, EgoCore_EventScript_NodeEarly
	goto_if_set FLAG_TEMP_12, EgoCore_EventScript_Ticking
	goto_if_eq VAR_TEMP_3, 2, EgoCore_EventScript_LastOne
	call EgoCore_EventScript_PlaceBomb
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, EgoCore_EventScript_Close
	setflag FLAG_TEMP_12
	addvar VAR_TEMP_3, 1
	goto EgoCore_EventScript_Close

EgoCore_EventScript_Node3::
	lockall
	goto_if_unset FLAG_EGO_SHOWED, EgoCore_EventScript_NodeEarly
	goto_if_set FLAG_TEMP_13, EgoCore_EventScript_Ticking
	goto_if_eq VAR_TEMP_3, 2, EgoCore_EventScript_LastOne
	call EgoCore_EventScript_PlaceBomb
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, EgoCore_EventScript_Close
	setflag FLAG_TEMP_13
	addvar VAR_TEMP_3, 1
	goto EgoCore_EventScript_Close

EgoCore_EventScript_NodeEarly::
	msgbox EgoCore_Text_Node, MSGBOX_DEFAULT
EgoCore_EventScript_Close::
	closemessage
	releaseall
	end

EgoCore_EventScript_Ticking::
	msgbox EgoCore_Text_Ticking, MSGBOX_DEFAULT
	goto EgoCore_EventScript_Close

EgoCore_EventScript_PlaceBomb::
	playse SE_CLICK
	msgbox EgoCore_Text_Place, MSGBOX_DEFAULT
	msgbox EgoCore_Text_Guard, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_TEMP_3, 1, EgoCore_EventScript_SecondGuard
	playmoncry SPECIES_LUNATONE, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_LUNATONE, 35
	createmon 1, 0, SPECIES_LUNATONE, 35, hpIv=24, atkIv=24, defIv=24, speedIv=24, spAtkIv=24, spDefIv=24, move1=MOVE_PSYCHIC, move2=MOVE_ANCIENT_POWER, move3=MOVE_COSMIC_POWER, move4=MOVE_MOONBLAST
	dowildbattle
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	return

EgoCore_EventScript_SecondGuard::
	playmoncry SPECIES_SOLROCK, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_SOLROCK, 35
	createmon 1, 0, SPECIES_SOLROCK, 35, hpIv=24, atkIv=24, defIv=24, speedIv=24, spAtkIv=24, spDefIv=24, move1=MOVE_ZEN_HEADBUTT, move2=MOVE_ROCK_SLIDE, move3=MOVE_FIRE_SPIN, move4=MOVE_EXPLOSION
	dowildbattle
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	return

EgoCore_EventScript_LastOne::
	msgbox EgoCore_Text_Last, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EgoCore_EventScript_Close
	closemessage
	playse SE_CLICK
	delay 20
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox EgoCore_Text_Special, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox EgoCore_Text_SoBad, MSGBOX_DEFAULT
	closemessage
	delay 20
	playmoncry SPECIES_SOLROCK, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_EGO, 38
	createmon 1, 0, SPECIES_EGO, 38, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_PSYCHIC, move2=MOVE_POWER_GEM, move3=MOVE_EARTH_POWER, move4=MOVE_DAZZLING_GLEAM
	settotemboost B_POSITION_OPPONENT_LEFT, 0, 1, 0, 1, 1
	dowildbattle
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EgoCore_EventScript_Won
	msgbox EgoCore_Text_Stay, MSGBOX_DEFAULT
	goto EgoCore_EventScript_Close

EgoCore_EventScript_Won::
	setflag FLAG_EGO_GONE
	clearflag FLAG_SHIP_AT_EGO
	fadeoutbgm 2
	msgbox EgoCore_Text_Beaten, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PIN
	msgbox EgoCore_Text_Beeps, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	fadescreen FADE_TO_WHITE
	delay 30
	warpsilent MAP_EGO_CORE, 8, 15
	waitstate
	releaseall
	end

EgoCore_EventScript_Escape::
	playbgm MUS_RS_HEROES, TRUE
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	applymovement LOCALID_CORE_QUILL, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox EgoCore_Text_Run, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_CORE_YONDER
	playse SE_FALL
	applymovement LOCALID_CORE_YONDER, EgoCore_Movement_YonderComes
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_CORE_QUILL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EgoCore_Text_Yonder, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox EgoCore_Text_Yonder2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_CORE_QUILL, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_CORE_TRUNK, Common_Movement_WalkInPlaceDown
	waitmovement 0
	delay 30
	msgbox EgoCore_Text_Trunk, MSGBOX_DEFAULT
	closemessage
	playse SE_M_PETAL_DANCE
	applymovement LOCALID_CORE_TRUNK, EgoCore_Movement_Grow
	waitmovement 0
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 0
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 40
	msgbox EgoCore_Text_Grow, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox EgoCore_Text_No, MSGBOX_DEFAULT
	closemessage
	delay 60
	playmoncry SPECIES_SUDOWOODO, CRY_MODE_NORMAL
	waitmoncry
	msgbox EgoCore_Text_We, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_M_EXPLOSION
	fadescreenspeed FADE_TO_WHITE, 4
	special HideStillPicture
	delay 120
	warpsilent MAP_QUILL_SHIP, 7, 7
	waitstate
	releaseall
	end

EgoCore_EventScript_Exit::
	lockall
	playse SE_EXIT
	warpsilent MAP_EGO_GARDEN, 9, 7
	waitstate
	releaseall
	end

EgoCore_Movement_CameraUp:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EgoCore_Movement_CameraDown:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

EgoCore_Movement_Dragged:
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_down
	step_end

EgoCore_Movement_YonderComes:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

EgoCore_Movement_Grow:
	jump_in_place_down
	delay_16
	walk_in_place_slow_down
	step_end

EgoCore_Text_Crunch:
	.string "Something crunches under your feet.\p"
	.string "You look down, and then you wish you\n"
	.string "hadn't.$"

EgoCore_Text_Bones:
	.string "They're bones. There are hundreds of\n"
	.string "them, and they're all small.\p"
	.string "Every one of these was somebody he\n"
	.string "called his hope.$"

EgoCore_Text_Node:
	.string "Blue light comes up out of the stone.\n"
	.string "It's warm.\p"
	.string "It's beating.$"

EgoCore_Text_There:
	.string "EGO: And there's your friend! We were\n"
	.string "just talking about forever.$"

EgoCore_Text_Eyes:
	.string "QUILL doesn't turn around. His eyes are\n"
	.string "full of stars.\p"
	.string "QUILL: {PLAYER}… I can see it. I can see\n"
	.string "all of it, all at once.$"

EgoCore_Text_Plan:
	.string "EGO: Thousands of worlds, and a seed in\n"
	.string "every one. When they open, everything\l"
	.string "will be me. Nobody will ever be alone\l"
	.string "again, because there won't be anybody\l"
	.string "else.\p"
	.string "But it takes two to wake them. And not\n"
	.string "one of my children ever had the light.\p"
	.string "Until him.$"

EgoCore_Text_Mom:
	.string "QUILL: You said you loved her. My mom.\p"
	.string "EGO: I did! That was the trouble. One\n"
	.string "more visit, and I'd have stayed, and all\l"
	.string "of this would have ended by a river,\l"
	.string "with a radio.\p"
	.string "So I made sure there'd be nothing to go\n"
	.string "back to.$"

EgoCore_Text_Tape:
	.string "In QUILL's pocket, the music stops.$"

EgoCore_Text_What:
	.string "QUILL: …What did you do?$"

EgoCore_Text_Sick:
	.string "EGO: She got sick, son. I'm the one who\n"
	.string "made her sick.\p"
	.string "It hurt me very much.$"

EgoCore_Text_Fire:
	.string "The stars go out of QUILL's eyes.$"

EgoCore_Text_Light:
	.string "He fires, and he fires, and he doesn't\n"
	.string "stop.\p"
	.string "When the light fades, half of EGO's\n"
	.string "face is gone. The other half is still\l"
	.string "smiling.\p"
	.string "EGO: You need to GROW UP.$"

EgoCore_Text_Face:
	.string "EGO: I tried to be nice. I built a FACE\n"
	.string "for you! I learned what CATCH is!\p"
	.string "If you won't be my son, you can be my\n"
	.string "BATTERY.$"

EgoCore_Text_Crew:
	.string "Something comes sliding down the\n"
	.string "stairs behind you, very fast, with a\l"
	.string "very large bag.$"

EgoCore_Text_Bombs:
	.string "ROCKO drops three BOMBS at your feet.\n"
	.string "He points at the three blue lights,\l"
	.string "then at the BOMBS, then at you. Then he\l"
	.string "makes a noise with his cheeks.$"

EgoCore_Text_Button:
	.string "ROCKO shows TRUNK the last one.\n"
	.string "There's a green button and a red\l"
	.string "button.\p"
	.string "Green: five minutes. Red: right now, and\n"
	.string "everybody's dead. Which one does TRUNK\l"
	.string "press?\p"
	.string "TRUNK: I am SUDOWOODO.\p"
	.string "{NARRATOR}He's reaching for the red one. ROCKO\n"
	.string "takes the BOMB away, and gives it to\l"
	.string "you instead.$"

EgoCore_Text_ArthurPlan:
	.string "ARTHUR: I will stand here and be\n"
	.string "invisible. While he is not seeing me, he\l"
	.string "won't see you, either.\p"
	.string "It's a perfect plan.$"

EgoCore_Text_RockoHint:
	.string "ROCKO holds up {STR_VAR_1} fingers and\n"
	.string "points at the blue lights.$"

EgoCore_Text_TrunkHint:
	.string "TRUNK: I am SUDOWOODO!\p"
	.string "{NARRATOR}He's got a very small BOMB in his hands.\n"
	.string "Nobody knows where he got it.$"

EgoCore_Text_ArthurHint:
	.string "ARTHUR: Shh. You'll ruin it.$"

EgoCore_Text_QuillHeld:
	.string "Light pours out of QUILL and runs into\n"
	.string "the walls. He can't hear you.\p"
	.string "His hand is still holding the tape\n"
	.string "player.$"

EgoCore_Text_FaceIdle:
	.string "EGO: You want to talk? Good. I like\n"
	.string "talking. I've got forever.\p"
	.string "Your friend has about five minutes.$"

EgoCore_Text_Place:
	.string "You set the BOMB down in the light. It\n"
	.string "starts to tick.$"

EgoCore_Text_Guard:
	.string "The light twists, and grows a face of\n"
	.string "its own!$"

EgoCore_Text_Ticking:
	.string "Tick. Tick. Tick.$"

EgoCore_Text_Last:
	.string "This is the last one. The whole planet\n"
	.string "is staring at you.\p"
	.string "Put it down?$"

EgoCore_Text_Think:
	.string "Not yet.$"

EgoCore_Text_Special:
	.string "EGO: STOP! Listen to me! You don't know\n"
	.string "what you're throwing away!\p"
	.string "QUILL! You're MY SON! Your light will go\n"
	.string "out for good! You'll be nobody! You'll be\l"
	.string "just like everybody else!$"

EgoCore_Text_SoBad:
	.string "QUILL opens one eye.\p"
	.string "QUILL: What's so bad about that?$"

EgoCore_Text_Beaten:
	.string "EGO: No. No, wait. Wait! I don't want to\n"
	.string "be alone again! I don't…$"

EgoCore_Text_Beeps:
	.string "The three BOMBS all beep together,\n"
	.string "once.$"

EgoCore_Text_Stay:
	.string "EGO: Leaving? In the middle of our\n"
	.string "talk?$"

EgoCore_Text_Run:
	.string "QUILL: The stairs are gone! Where's the\n"
	.string "ship? WHERE'S THE SHIP?$"

EgoCore_Text_Yonder:
	.string "YONDER: BOY! Get your nose out of the\n"
	.string "scenery!\p"
	.string "QUILL: YONDER?! How did you get here?\p"
	.string "YONDER: I followed you. I been following\n"
	.string "you since you were eight. You never\l"
	.string "once looked back, you little idiot.$"

EgoCore_Text_Yonder2:
	.string "A piece of the ceiling as big as a house\n"
	.string "comes down where the garden used to\l"
	.string "be. There's no time to run anywhere.$"

EgoCore_Text_Trunk:
	.string "TRUNK looks at ROCKO. He looks at\n"
	.string "ARTHUR, and at QUILL.\p"
	.string "He looks at you.$"

EgoCore_Text_Grow:
	.string "Branches come out of his arms, and out\n"
	.string "of the branches, more branches, all the\l"
	.string "way around everybody. Small lights open\l"
	.string "up between the leaves.\p"
	.string "It's warm in here. You can't hear the\n"
	.string "planet anymore.$"

EgoCore_Text_No:
	.string "QUILL: No. TRUNK, no, you can't. You'll\n"
	.string "die.\p"
	.string "Why are you doing this?$"

EgoCore_Text_We:
	.string "TRUNK: WE are SUDOWOODO.$"
