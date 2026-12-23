@ Registones: post-game act 2, the PHARAOH in FLINT's hideout. Made by scripts/post/pharaoh/install.py (words in words.py)
@ ------------------------------------------------------------------ the two tombs
@ THEN: TEMP_11 the PHARAOH, 12 the heap, 13 FLINT, 14 him without the crown. VAR_TEMP_1-3 the servants who haven't fought yet
Tomb_EventScript_SetUpThen::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	call_if_unset FLAG_BEAT_TOMB_SCRIBE, Tomb_EventScript_ScribeWaits
	call_if_unset FLAG_BEAT_TOMB_PRIEST, Tomb_EventScript_PriestWaits
	call_if_unset FLAG_BEAT_TOMB_GUARD, Tomb_EventScript_GuardWaits
	goto_if_ne VAR_TOMB_SCENE, 5, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	savebgm MUS_NONE
	end

Tomb_EventScript_ScribeWaits::
	setvar VAR_TEMP_1, 1
	return

Tomb_EventScript_PriestWaits::
	setvar VAR_TEMP_2, 1
	return

Tomb_EventScript_GuardWaits::
	setvar VAR_TEMP_3, 1
	return

Tomb_EventScript_SetUpNow::
	goto_if_set FLAG_FLINT_IN_THE_TOMB, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	end

Tomb_EventScript_Facing::
	map_script_2 VAR_TOMB_SCENE, 5, Tomb_EventScript_TurnNORTH
	map_script_2 VAR_TOMB_SCENE, 11, Tomb_EventScript_TurnSOUTH
	map_script_2 VAR_TOMB_SCENE, 12, Tomb_EventScript_TurnNORTH
	map_script_2 VAR_TOMB_SCENE, 13, Tomb_EventScript_TurnWEST
	map_script_2 VAR_TOMB_SCENE, 14, Tomb_EventScript_TurnEAST
	.2byte 0

Tomb_EventScript_TurnSOUTH::
	turnobject LOCALID_PLAYER, DIR_SOUTH
	end

Tomb_EventScript_TurnNORTH::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

Tomb_EventScript_TurnWEST::
	turnobject LOCALID_PLAYER, DIR_WEST
	end

Tomb_EventScript_TurnEAST::
	turnobject LOCALID_PLAYER, DIR_EAST
	end

Tomb_EventScript_OnFrameThen::
	map_script_2 VAR_TOMB_SCENE, 5, Tomb_EventScript_Royal
	map_script_2 VAR_TOMB_SCENE, 11, Tomb_EventScript_LandedThen
	map_script_2 VAR_TOMB_SCENE, 12, Tomb_EventScript_LandedThen
	map_script_2 VAR_TOMB_SCENE, 13, Tomb_EventScript_LandedThen
	map_script_2 VAR_TOMB_SCENE, 14, Tomb_EventScript_LandedThen
	.2byte 0

Tomb_EventScript_OnFrameNow::
	map_script_2 VAR_TOMB_SCENE, 11, Tomb_EventScript_LandedNow
	map_script_2 VAR_TOMB_SCENE, 12, Tomb_EventScript_LandedNow
	map_script_2 VAR_TOMB_SCENE, 13, Tomb_EventScript_LandedNow
	map_script_2 VAR_TOMB_SCENE, 14, Tomb_EventScript_LandedNow
	.2byte 0

Tomb_EventScript_LandedThen::
	lockall
	setvar VAR_TOMB_SCENE, 0
	goto_if_set FLAG_SAW_THE_TOMB_THEN, Tomb_EventScript_End
	setflag FLAG_SAW_THE_TOMB_THEN
	delay 40
	msgbox Tomb_Text_Arrive_Then, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PIN
	applymovement LOCALID_TOMB_SERVANT, Common_Movement_ExclamationMark
	waitmovement LOCALID_TOMB_SERVANT
	applymovement LOCALID_TOMB_SERVANT, Tomb_EventScript_M_RunsUp
	waitmovement LOCALID_TOMB_SERVANT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	msgbox Tomb_Text_Late, MSGBOX_DEFAULT
	msgbox Tomb_Text_LateTwo, MSGBOX_DEFAULT
	msgbox Tomb_Text_LateThree, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TOMB_SERVANT, Tomb_EventScript_M_GoesBack
	waitmovement LOCALID_TOMB_SERVANT
	releaseall
	end

Tomb_EventScript_LandedNow::
	lockall
	setvar VAR_TOMB_SCENE, 0
	goto_if_set FLAG_SAW_THE_TOMB_NOW, Tomb_EventScript_End
	setflag FLAG_SAW_THE_TOMB_NOW
	delay 40
	msgbox Tomb_Text_Arrive_Now, MSGBOX_DEFAULT
Tomb_EventScript_End::
	releaseall
	end

@ An hourglass: the same place, in the other time
Tomb_EventScript_HourglassThen::
	lockall
	call Tomb_EventScript_Turn
	warpwhitefade MAP_PHARAOHS_TOMB_NOW, VAR_0x8004, VAR_0x8005
	waitstate
	releaseall
	end

Tomb_EventScript_HourglassNow::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8005, 10, Tomb_EventScript_IntoHisRoom
	call Tomb_EventScript_Turn
	warpwhitefade MAP_PHARAOHS_TOMB_THEN, VAR_0x8004, VAR_0x8005
	waitstate
	releaseall
	end

Tomb_EventScript_IntoHisRoom::
	call Tomb_EventScript_Turn
	setvar VAR_TOMB_SCENE, 5
	warpwhitefade MAP_PHARAOHS_TOMB_THEN, 8, 8
	waitstate
	releaseall
	end

Tomb_EventScript_Turn::
	playse SE_M_MORNING_SUN
	getplayerxy VAR_0x8004, VAR_0x8005
	setvar VAR_TOMB_SCENE, 11
	call_if_eq VAR_FACING, DIR_NORTH, Tomb_EventScript_Turn12
	call_if_eq VAR_FACING, DIR_WEST, Tomb_EventScript_Turn13
	call_if_eq VAR_FACING, DIR_EAST, Tomb_EventScript_Turn14
	return

Tomb_EventScript_Turn12::
	setvar VAR_TOMB_SCENE, 12
	return

Tomb_EventScript_Turn13::
	setvar VAR_TOMB_SCENE, 13
	return

Tomb_EventScript_Turn14::
	setvar VAR_TOMB_SCENE, 14
	return

Tomb_EventScript_GoHome::
	lockall
	msgbox Tomb_Text_Home, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Tomb_EventScript_End
	closemessage
Tomb_EventScript_HomeNow::
	playse SE_M_MORNING_SUN
	warpwhitefade MAP_MAUVILLE_CITY_GYM, 5, 4
	waitstate
	releaseall
	end

Tomb_EventScript_Servant::
	lock
	faceplayer
	msgbox Tomb_Text_Servant, MSGBOX_DEFAULT
	release
	end

Tomb_EventScript_Nefer::
	lock
	faceplayer
	msgbox Tomb_Text_Nefer, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Tomb_Text_NeferTwo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TOMB_NEFER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	release
	end

Tomb_EventScript_ScribeSees::
	lockall
	playse SE_PIN
	applymovement LOCALID_TOMB_SCRIBE, Common_Movement_ExclamationMark
	waitmovement LOCALID_TOMB_SCRIBE
	applymovement LOCALID_TOMB_SCRIBE, Common_Movement_Delay48
	waitmovement LOCALID_TOMB_SCRIBE
	applymovement LOCALID_TOMB_SCRIBE, Common_Movement_FacePlayer
	waitmovement LOCALID_TOMB_SCRIBE
	msgbox Tomb_Text_Scribe, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_1, 0
	trainerbattle_no_intro TRAINER_TOMB_SCRIBE, Tomb_Text_ScribeDefeat
	lockall
	setflag FLAG_BEAT_TOMB_SCRIBE
	msgbox Tomb_Text_ScribeAfter, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Tomb_EventScript_Scribe::
	lock
	faceplayer
	goto_if_unset FLAG_BEAT_TOMB_SCRIBE, Tomb_EventScript_ScribeSees
	msgbox Tomb_Text_ScribeAfter, MSGBOX_DEFAULT
	release
	end

Tomb_EventScript_PriestSees::
	lockall
	playse SE_PIN
	applymovement LOCALID_TOMB_PRIEST, Common_Movement_ExclamationMark
	waitmovement LOCALID_TOMB_PRIEST
	applymovement LOCALID_TOMB_PRIEST, Common_Movement_Delay48
	waitmovement LOCALID_TOMB_PRIEST
	applymovement LOCALID_TOMB_PRIEST, Common_Movement_FacePlayer
	waitmovement LOCALID_TOMB_PRIEST
	msgbox Tomb_Text_Priest, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_2, 0
	trainerbattle_no_intro TRAINER_TOMB_PRIEST, Tomb_Text_PriestDefeat
	lockall
	setflag FLAG_BEAT_TOMB_PRIEST
	msgbox Tomb_Text_PriestAfter, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Tomb_EventScript_Priest::
	lock
	faceplayer
	goto_if_unset FLAG_BEAT_TOMB_PRIEST, Tomb_EventScript_PriestSees
	msgbox Tomb_Text_PriestAfter, MSGBOX_DEFAULT
	release
	end

Tomb_EventScript_GuardSees::
	lockall
	playse SE_PIN
	applymovement LOCALID_TOMB_GUARD, Common_Movement_ExclamationMark
	waitmovement LOCALID_TOMB_GUARD
	applymovement LOCALID_TOMB_GUARD, Common_Movement_Delay48
	waitmovement LOCALID_TOMB_GUARD
	applymovement LOCALID_TOMB_GUARD, Common_Movement_FacePlayer
	waitmovement LOCALID_TOMB_GUARD
	msgbox Tomb_Text_Guard, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_3, 0
	trainerbattle_no_intro TRAINER_TOMB_GUARD, Tomb_Text_GuardDefeat
	lockall
	setflag FLAG_BEAT_TOMB_GUARD
	msgbox Tomb_Text_GuardAfter, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Tomb_EventScript_Guard::
	lock
	faceplayer
	goto_if_unset FLAG_BEAT_TOMB_GUARD, Tomb_EventScript_GuardSees
	msgbox Tomb_Text_GuardAfter, MSGBOX_DEFAULT
	release
	end

Tomb_EventScript_MuralThen::
	msgbox Tomb_Text_Mural_Then, MSGBOX_SIGN
	end

Tomb_EventScript_MuralNow::
	msgbox Tomb_Text_Mural_Now, MSGBOX_SIGN
	end

Tomb_EventScript_AltarThen::
	msgbox Tomb_Text_Altar_Then, MSGBOX_SIGN
	end

Tomb_EventScript_AltarNow::
	msgbox Tomb_Text_Altar_Now, MSGBOX_SIGN
	end

Tomb_EventScript_Gate::
	msgbox Tomb_Text_Gate, MSGBOX_SIGN
	end

Tomb_EventScript_Coffin::
	msgbox Tomb_Text_Coffin, MSGBOX_SIGN
	end

Tomb_EventScript_Pillar::
	msgbox Tomb_Text_Pillar, MSGBOX_SIGN
	end

Tomb_EventScript_Sand::
	msgbox Tomb_Text_Sand, MSGBOX_SIGN
	end

Tomb_EventScript_HeapCalls::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_FLINT_IN_THE_TOMB
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	msgbox Tomb_Text_Heap, MSGBOX_DEFAULT
	releaseall
	end

Tomb_EventScript_Heap::
	msgbox Tomb_Text_Heap, MSGBOX_SIGN
	setflag FLAG_FLINT_IN_THE_TOMB
	setvar VAR_TEMP_1, 0
	end

Tomb_EventScript_Sands::
	msgbox Tomb_Text_Sands, MSGBOX_SIGN
	end

Tomb_EventScript_Short::
	lockall
	msgbox Tomb_Text_Short, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox Tomb_Text_ShortTwo, MSGBOX_DEFAULT
	msgbox Tomb_Text_ShortAsk, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, YES, Tomb_EventScript_HomeNow
	msgbox Tomb_Text_ShortNo, MSGBOX_DEFAULT
	releaseall
	end

@ ------------------------------------------------------------------ the PHARAOH
Tomb_EventScript_Royal::
	lockall
	setvar VAR_TOMB_SCENE, 0
	delay 40
	goto_if_set FLAG_MET_THE_PHARAOH, Tomb_EventScript_Again
	msgbox Tomb_Text_Shut, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_PIN
	applymovement LOCALID_TOMB_TUT, Common_Movement_ExclamationMark
	waitmovement LOCALID_TOMB_TUT
	applymovement LOCALID_TOMB_TUT, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_TOMB_TUT
	delay 30
	msgbox Tomb_Text_How, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RS_TOMB, FALSE
	delay 40
	msgbox Tomb_Text_Face, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_TOMB_TUT, Tomb_EventScript_M_Down
	waitmovement LOCALID_TOMB_TUT
	msgbox Tomb_Text_Toaster, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Tomb_Text_Hat, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Tomb_Text_Older, MSGBOX_DEFAULT
	closemessage
	msgbox Tomb_Text_Who, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TOMB_TUT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_TOMB_TUT
	msgbox Tomb_Text_God, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Tomb_Text_Page, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TOMB_TUT, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_TOMB_TUT
	delay 30
	msgbox Tomb_Text_Room, MSGBOX_DEFAULT
	msgbox Tomb_Text_Vee, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Tomb_Text_Looked, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox Tomb_Text_Nothing, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Tomb_Text_Child, MSGBOX_DEFAULT
	closemessage
	delay 40
	setflag FLAG_MET_THE_PHARAOH
	msgbox Tomb_Text_Fight, MSGBOX_DEFAULT
	goto Tomb_EventScript_Battle

Tomb_EventScript_Again::
	applymovement LOCALID_TOMB_TUT, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_TOMB_TUT
	applymovement LOCALID_TOMB_TUT, Tomb_EventScript_M_Down
	waitmovement LOCALID_TOMB_TUT
	msgbox Tomb_Text_Again, MSGBOX_DEFAULT
	call BossMemory_EventScript_TutCounts
Tomb_EventScript_Battle::
	closemessage
	trainerbattle_no_intro TRAINER_PHARAOH, Tomb_Text_Defeat
	lockall
	fadeoutbgm 1
	delay 50
	msgbox Tomb_Text_Knees, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Tomb_Text_Light, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Tomb_Text_Last, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_M_SAND_ATTACK
	msgbox Tomb_Text_Tight, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SAND_ATTACK
	clearflag FLAG_TEMP_12
	addobject LOCALID_TOMB_HEAP
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_TOMB_TUT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_TOMB_TUT
	msgbox Tomb_Text_Talks, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DETECT
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_TOMB_HEAP
	setflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	addobject LOCALID_TOMB_FLINT
	fadescreen FADE_FROM_WHITE
	applymovement LOCALID_TOMB_FLINT, Tomb_EventScript_M_FlintUp
	waitmovement LOCALID_TOMB_FLINT
	playbgm MUS_RS_TOMB_OLD, FALSE
	msgbox Tomb_Text_Mine, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Tomb_Text_Grain, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Tomb_Text_Palace, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Tomb_Text_Softer, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Tomb_Text_Crook, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_PIN
	applymovement LOCALID_TOMB_TUT, Tomb_EventScript_M_Laughs
	waitmovement LOCALID_TOMB_TUT
	msgbox Tomb_Text_Laugh, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Tomb_Text_Empty, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Tomb_Text_What, MSGBOX_DEFAULT
	closemessage
	msgbox Tomb_Text_Sandwich, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Tomb_Text_Toast, MSGBOX_DEFAULT
	closemessage
	msgbox Tomb_Text_Bread, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_TOMB_TUT, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_TOMB_TUT
	waitmovement LOCALID_PLAYER
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_TOMB_TUT
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_14
	addobject LOCALID_TOMB_TUT_BARE
	delay 30
	playse SE_M_STRENGTH
	fadescreen FADE_FROM_BLACK
	msgbox Tomb_Text_Crown, MSGBOX_DEFAULT
	giveitem ITEM_RELIC_CROWN
	call_if_eq VAR_RESULT, FALSE, Tomb_EventScript_BagFull
	msgbox Tomb_Text_Four, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Tomb_Text_Old, MSGBOX_DEFAULT
	msgbox Tomb_Text_Two, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Tomb_Text_Him, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Tomb_Text_Bye, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 20
	setvar VAR_TOMB_SCENE, 6
	playse SE_M_MORNING_SUN
	warpwhitefade MAP_MAUVILLE_CITY_GYM, 5, 4
	waitstate
	releaseall
	end

Tomb_EventScript_BagFull::
	addpcitem ITEM_RELIC_CROWN
	msgbox Tomb_Text_BagFull, MSGBOX_DEFAULT
	return

Tomb_EventScript_M_RunsUp:
	walk_fast_right
	walk_fast_right
	step_end

Tomb_EventScript_M_GoesBack:
	walk_left
	walk_left
	walk_in_place_faster_right
	step_end

Tomb_EventScript_M_Down:
	walk_down
	step_end

Tomb_EventScript_M_FlintUp:
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

Tomb_EventScript_M_Laughs:
	jump_in_place_left
	jump_in_place_left
	jump_in_place_left
	step_end

Tomb_Text_Arrive_Then:
	.string "It's hot. It smells of flowers, and wet\n"
	.string "paint.\p"
	.string "It's the same floor. It's four thousand\n"
	.string "years ago.$"

Tomb_Text_Late:
	.string "SERVANT: You're LATE!\p"
	.string "SERVANT: …You ARE here about the BREAD\n"
	.string "OF THE SUN?$"

Tomb_Text_LateTwo:
	.string "SERVANT: The PHARAOH's holy box! You\n"
	.string "put bread in. It goes DOWN. It comes up\l"
	.string "BROWN.\p"
	.string "SERVANT: And now it doesn't. He's been\n"
	.string "in his room for a month.\p"
	.string "SERVANT: He said that somebody would\n"
	.string "come from far away, in very strange\l"
	.string "shoes. …Those are very strange shoes.$"

Tomb_Text_LateThree:
	.string "SERVANT: The gates only open when he's\n"
	.string "happy. You'll have to find another way\l"
	.string "round.\p"
	.string "SERVANT: And don't touch the\n"
	.string "hourglasses! I turned one once.\l"
	.string "Everything was OLD. I saw my own\l"
	.string "sandals in a glass box.$"

Tomb_Text_Servant:
	.string "SERVANT: Don't touch the hourglasses.\p"
	.string "SERVANT: You've touched one, haven't\n"
	.string "you?$"

Tomb_Text_Nefer:
	.string "NEFER: Don't lean on that! It's WET.\p"
	.string "NEFER: I paint what's going to happen.\n"
	.string "He tells me, and I paint it. Floods.\l"
	.string "Eclipses. Who wins at boats. He's always\l"
	.string "RIGHT.\p"
	.string "NEFER: But he never told me to paint\n"
	.string "this one. One morning my hand just did\l"
	.string "it.$"

Tomb_Text_NeferTwo:
	.string "NEFER: He made us scrub the wall. Forty\n"
	.string "times. Every morning, it's back.\p"
	.string "NEFER: …That's your hat.$"

Tomb_Text_Mural_Then:
	.string "The paint is still wet. Somebody small,\n"
	.string "in a hat, is throwing a ball at a man with\l"
	.string "a crown.\p"
	.string "The man is on his knees.$"

Tomb_Text_Scribe:
	.string "SCRIBE: STOP! I write down everybody\n"
	.string "who goes past. Name? Reason?\p"
	.string "SCRIBE: How do you spell “BACKPACK”?\n"
	.string "Is it one bird, or two?$"

Tomb_Text_ScribeDefeat:
	.string "“Beaten. By a child.” There. It's in\n"
	.string "STONE now.$"

Tomb_Text_ScribeAfter:
	.string "SCRIBE: It takes me a week to carve one\n"
	.string "sentence. I'm still doing your HAT.$"

Tomb_Text_Priest:
	.string "PRIEST: Nobody goes near the BREAD OF\n"
	.string "THE SUN!\p"
	.string "PRIEST: You can MEND it? They all say\n"
	.string "that. Then where's the SOCKET? He says\l"
	.string "that it needs a SOCKET.\p"
	.string "PRIEST: We've been digging for six\n"
	.string "years. We don't know what one looks\l"
	.string "like.$"

Tomb_Text_PriestDefeat:
	.string "The bread isn't on my side.$"

Tomb_Text_PriestAfter:
	.string "PRIEST: If you see a SOCKET, tell us.\n"
	.string "We've got four hundred people digging.$"

Tomb_Text_Guard:
	.string "GUARD: The PHARAOH is NOT at home!\p"
	.string "GUARD: He told me to say that. He\n"
	.string "shouted it. From inside.$"

Tomb_Text_GuardDefeat:
	.string "He'll have heard that.$"

Tomb_Text_GuardAfter:
	.string "GUARD: He's afraid of a painting. Don't\n"
	.string "tell anybody. He's supposed to be the\l"
	.string "SUN.$"

Tomb_Text_Altar_Then:
	.string "It's a TOASTER. It stands on a gold\n"
	.string "altar, with flowers all round it.\p"
	.string "It isn't plugged in. There's nothing to\n"
	.string "plug it into for four thousand years.$"

Tomb_Text_Gate:
	.string "It's a gate of solid gold. It hasn't got\n"
	.string "a handle.\p"
	.string "It looks as if it will last for ever.$"

Tomb_Text_Home:
	.string "This one's bigger than the others. You\n"
	.string "can hear a train in it, very far away.\p"
	.string "Go back to FLINT's hideout?$"

Tomb_Text_Sands:
	.string "It's a heap of sand. It doesn't say\n"
	.string "anything. It's just sand.$"

Tomb_Text_Short:
	.string "FLINT: I went round the OUTSIDE of the\n"
	.string "wall. It's a lot quicker, if you're sand.\p"
	.string "FLINT: Sit down a minute. I brought\n"
	.string "sandwiches. …They've got sand in them.$"

Tomb_Text_ShortTwo:
	.string "FLINT: I can hear somebody, you know.\n"
	.string "When I put my ear to that hourglass.\l"
	.string "He's walking up and down.$"

Tomb_Text_ShortAsk:
	.string "FLINT: Do you want to go home first? I\n"
	.string "know a short way.$"

Tomb_Text_ShortNo:
	.string "FLINT: Up you go, then. I'll be right\n"
	.string "behind you. In your shoes, probably.$"

Tomb_Text_Arrive_Now:
	.string "The gold's gone. The gates have rotted\n"
	.string "away.\p"
	.string "Everything here is very old, and\n"
	.string "nobody's been in for a long time.$"

Tomb_Text_Heap:
	.string "FLINT: Psst. Down here. No, the heap on\n"
	.string "the LEFT.\p"
	.string "FLINT: I followed you in. Under the\n"
	.string "door. It took me ten minutes.\p"
	.string "FLINT: It's funny sand, this. It keeps\n"
	.string "getting in my mouth, and it tastes of\l"
	.string "PAINT.$"

Tomb_Text_Mural_Now:
	.string "An old, old painting. Somebody small, in\n"
	.string "a hat, is throwing a ball at a man with a\l"
	.string "crown.\p"
	.string "It's been scrubbed. Many, many times.$"

Tomb_Text_Altar_Now:
	.string "A lump of rust on a stone. There's\n"
	.string "something black in it.\p"
	.string "It's the oldest piece of TOAST in the\n"
	.string "world.$"

Tomb_Text_Sand:
	.string "The sand's up to the ceiling. Nobody\n"
	.string "has got through here for a thousand\l"
	.string "years.$"

Tomb_Text_Pillar:
	.string "A pillar came down here, once. It must\n"
	.string "have made a terrible noise. Nobody\l"
	.string "heard it.$"

Tomb_Text_Coffin:
	.string "It's a coffin, with a gold face on it.\n"
	.string "The lid's been open for a long time.\p"
	.string "It's EMPTY. There isn't even any dust in\n"
	.string "it. Nobody has ever been in this.$"

Tomb_Text_Shut:
	.string "???: I said I'm not at HOME! And that\n"
	.string "door's shut! It weighs four TONS!$"

Tomb_Text_How:
	.string "???: …How did you get in here?$"

Tomb_Text_Face:
	.string "He's got a gold beard, and a crown like a\n"
	.string "snake. But you know that face.\p"
	.string "It's NATHANIEL's. It's thirty years\n"
	.string "younger, and it hasn't slept.$"

Tomb_Text_Toaster:
	.string "PHARAOH: Please tell me that you're the\n"
	.string "toaster man.$"

Tomb_Text_Hat:
	.string "PHARAOH: …No. It's the hat. It's THAT\n"
	.string "hat.$"

Tomb_Text_Older:
	.string "PHARAOH: You've met me before, haven't\n"
	.string "you? An older one. Was he smug? People\l"
	.string "tell me that I get smug.$"

Tomb_Text_Who:
	.string "PHARAOH: I'm PHARAOH TUT. It's got\n"
	.string "nineteen more names in it. I made them\l"
	.string "up in the bath.\p"
	.string "PHARAOH: I'm from the end of time. It's\n"
	.string "very clean there, and nothing ever\l"
	.string "happens. So I stole a ship, and I came\l"
	.string "HERE.$"

Tomb_Text_God:
	.string "PHARAOH: I told them when the river\n"
	.string "would rise. I'd read it in a BOOK. I was a\l"
	.string "god by Thursday.$"

Tomb_Text_Page:
	.string "PHARAOH: Do you know what's wrong with\n"
	.string "knowing everything that happens next?\p"
	.string "PHARAOH: You get to the last page.$"

Tomb_Text_Room:
	.string "PHARAOH: They built me this lovely room.\n"
	.string "It's a TOMB, {PLAYER}. They came in and\l"
	.string "measured me for the box.$"

Tomb_Text_Vee:
	.string "PHARAOH: Then I got a letter from YOUR\n"
	.string "time. It was signed “V.”. He'd rented me\l"
	.string "my own tomb, four thousand years on. He\l"
	.string "said, “Nobody can bury you there.\l"
	.string "They've already dug it up.”$"

Tomb_Text_Looked:
	.string "PHARAOH: So I went and looked in my own\n"
	.string "coffin. Did you look?$"

Tomb_Text_Nothing:
	.string "PHARAOH: There's NOBODY IN IT!\p"
	.string "PHARAOH: So I got away. I got AWAY! And\n"
	.string "I don't know HOW. I've been sitting here\l"
	.string "for a year, waiting to find out.$"

Tomb_Text_Child:
	.string "PHARAOH: And every morning, that child\n"
	.string "paints YOU.$"

Tomb_Text_Fight:
	.string "PHARAOH: I've read this book. I don't\n"
	.string "lose. Let's scrub that wall one more\l"
	.string "time.$"

Tomb_Text_Again:
	.string "PHARAOH: Again? It was on the wall\n"
	.string "again this MORNING! Will you please\l"
	.string "stop being on my wall!$"

Tomb_Text_Defeat:
	.string "…Forty-one times.$"

Tomb_Text_Knees:
	.string "He's on his knees. It's exactly like the\n"
	.string "painting.$"

Tomb_Text_Light:
	.string "PHARAOH: She even got the light right.$"

Tomb_Text_Last:
	.string "PHARAOH: That's it, then. The last page.\n"
	.string "There's nothing on the wall after this.$"

Tomb_Text_Tight:
	.string "???: 'Scuse me. Coming through. It's\n"
	.string "TIGHT in here.$"

Tomb_Text_Talks:
	.string "PHARAOH: …The hourglass is TALKING.$"

Tomb_Text_Mine:
	.string "FLINT: That's my sand you've been\n"
	.string "using, pal.\p"
	.string "FLINT: Well. No. It's YOURS. That's what\n"
	.string "I came to say.$"

Tomb_Text_Grain:
	.string "FLINT: I've slept on that floor for ten\n"
	.string "years. I know every grain. And tonight I\l"
	.string "had a proper look. It's got gold in it.\l"
	.string "And blue paint.$"

Tomb_Text_Palace:
	.string "FLINT: It's this ROOM. It's your whole\n"
	.string "palace. It's all still there.\p"
	.string "FLINT: It's just softer.$"

Tomb_Text_Softer:
	.string "PHARAOH: …Softer.$"

Tomb_Text_Crook:
	.string "FLINT: I was a crook, once. Then I fell\n"
	.string "in some sand, and I thought, that's it.\l"
	.string "That's the last page.\p"
	.string "FLINT: It isn't, though. Nobody STOPS.\n"
	.string "You just get smaller, and you get into\l"
	.string "everybody's shoes.$"

Tomb_Text_Laugh:
	.string "The PHARAOH starts to laugh. He laughs\n"
	.string "until his beard falls off.$"

Tomb_Text_Empty:
	.string "PHARAOH: I didn't get AWAY. Did I? The\n"
	.string "box is empty because I never went and\l"
	.string "lay down in it.\p"
	.string "PHARAOH: I just went OUT.$"

Tomb_Text_What:
	.string "PHARAOH: What do people do? When they\n"
	.string "aren't a god?$"

Tomb_Text_Sandwich:
	.string "FLINT: I like a sandwich.$"

Tomb_Text_Toast:
	.string "PHARAOH: I can't even make TOAST.$"

Tomb_Text_Bread:
	.string "FLINT: You don't have to toast it.$"

Tomb_Text_Crown:
	.string "He takes off his crown. It must weigh\n"
	.string "as much as a car. He looks about\l"
	.string "nineteen.\p"
	.string "PHARAOH: Have it. It hurts my neck.$"

Tomb_Text_BagFull:
	.string "Your BAG's full, so FLINT carries it.\n"
	.string "It'll be in your PC.$"

Tomb_Text_Four:
	.string "PHARAOH: You'll want the others. “V.”\n"
	.string "wrote to four of us. They're all ME. We\l"
	.string "don't get on.$"

Tomb_Text_Old:
	.string "PHARAOH: One of us got old, and went on\n"
	.string "getting old, and never stopped. He took\l"
	.string "the big dark house with the throne in\l"
	.string "it. All the clocks near him have\l"
	.string "stopped. Take a coat.$"

Tomb_Text_Two:
	.string "PHARAOH: One of us only likes winning.\n"
	.string "And one of us is sixteen, and he's\l"
	.string "furious with the rest of us.\p"
	.string "PHARAOH: …I think he's got a point.$"

Tomb_Text_Him:
	.string "PHARAOH: And behind us, there's HIM.\n"
	.string "The one who said yes to everything.\p"
	.string "PHARAOH: Don't go looking for him,\n"
	.string "{PLAYER}. He's read about you, too.$"

Tomb_Text_Bye:
	.string "PHARAOH: Go on. Home. I've got to go and\n"
	.string "tell four hundred people to stop\l"
	.string "digging.$"

Tomb_Text_Back:
	.string "FLINT: That's my chair! That's my CHAIR!$"

Tomb_Text_Coin:
	.string "The gold coin in your pocket isn't warm\n"
	.string "any more.\p"
	.string "The face on it has changed. It's an old,\n"
	.string "old man, in a straw hat. He's holding up\l"
	.string "a fish.$"

Tomb_Text_Good:
	.string "FLINT: Huh. Good for him.\p"
	.string "FLINT: …I've still got no milk.$"

@ ------------------------------------------------------------------ QUEEN CITY and FLINT's hideout
Tomb_EventScript_SetUpCity::
	setflag FLAG_TEMP_C
	goto_if_lt VAR_POST_GAME_STATE, 18, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 20, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_C
	setobjectxyperm LOCALID_QUEEN_CITY_FLINT, 90, 90
	goto_if_eq VAR_POST_GAME_STATE, 18, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_TOMB_FLINT_OUT, 9, 6
	return

Tomb_EventScript_FlintOut::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 19, Tomb_EventScript_FlintOutAgain
	msgbox Tomb_Text_Flint, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Tomb_Text_FlintTwo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 19
	applymovement LOCALID_TOMB_FLINT_OUT, Tomb_EventScript_M_Aside
	waitmovement LOCALID_TOMB_FLINT_OUT
	copyobjectxytoperm LOCALID_TOMB_FLINT_OUT
	release
	end

Tomb_EventScript_FlintOutAgain::
	msgbox Tomb_Text_FlintGo, MSGBOX_DEFAULT
	release
	end

@ TEMP_11 the great hourglass, 12 FLINT after it has gone
Tomb_EventScript_SetUpHideout::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_lt VAR_POST_GAME_STATE, 18, Common_EventScript_NopReturn
	call_if_eq VAR_TOMB_SCENE, 6, Tomb_EventScript_HeIsHome
	goto_if_ge VAR_POST_GAME_STATE, 20, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	setobjectxyperm LOCALID_QUEEN_GYM_FLINT, 90, 90
	end

Tomb_EventScript_HeIsHome::
	clearflag FLAG_TEMP_12
	setobjectxyperm LOCALID_QUEEN_GYM_FLINT, 90, 90
	return

Tomb_EventScript_HideoutFacing::
	map_script_2 VAR_TOMB_SCENE, 6, Tomb_EventScript_TurnNORTH
	.2byte 0

Tomb_EventScript_HideoutOnFrame::
	map_script_2 VAR_TOMB_SCENE, 6, Tomb_EventScript_HomeAgain
	.2byte 0

Tomb_EventScript_HomeAgain::
	lockall
	setvar VAR_TOMB_SCENE, 0
	setflag FLAG_HEARD_ABOUT_THE_SANDAL
	delay 40
	applymovement LOCALID_TOMB_FLINT_HOME, Tomb_EventScript_M_Hop
	waitmovement LOCALID_TOMB_FLINT_HOME
	msgbox Tomb_Text_Back, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_PIN
	msgbox Tomb_Text_Coin, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Tomb_Text_Good, MSGBOX_DEFAULT
	clearflag FLAG_HEARD_ABOUT_THE_SANDAL
	releaseall
	end

Tomb_EventScript_GreatGlass::
	lockall
	goto_if_set FLAG_MET_THE_PHARAOH, Tomb_EventScript_GreatGlassAgain
	msgbox Tomb_Text_Glass, MSGBOX_DEFAULT
	msgbox Tomb_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Tomb_EventScript_LeaveIt
	closemessage
	setvar VAR_TOMB_SCENE, 12
	playse SE_M_MORNING_SUN
	warpwhitefade MAP_PHARAOHS_TOMB_THEN, 8, 40
	waitstate
	releaseall
	end

Tomb_EventScript_GreatGlassAgain::
	msgbox Tomb_Text_AskAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Tomb_EventScript_LeaveIt
	closemessage
	setvar VAR_TOMB_SCENE, 12
	playse SE_M_MORNING_SUN
	warpwhitefade MAP_PHARAOHS_TOMB_NOW, 8, 9
	waitstate
	releaseall
	end

Tomb_EventScript_LeaveIt::
	msgbox Tomb_Text_No, MSGBOX_DEFAULT
	releaseall
	end

Tomb_EventScript_FlintHome::
	lock
	faceplayer
	msgbox Tomb_Text_Good, MSGBOX_DEFAULT
	release
	end

Tomb_EventScript_Sandal::
	goto_if_set FLAG_HEARD_ABOUT_THE_SANDAL, Common_EventScript_NopReturn
	setflag FLAG_HEARD_ABOUT_THE_SANDAL
	lock
	faceplayer
	msgbox Tomb_Text_FlintAfter, MSGBOX_DEFAULT
	closemessage
	return

Tomb_EventScript_Board::
	msgbox Tomb_Text_Board, MSGBOX_SIGN
	end

Tomb_EventScript_M_Aside:
	walk_right
	walk_in_place_faster_left
	step_end

Tomb_EventScript_M_Hop:
	jump_in_place_down
	jump_in_place_down
	step_end

Tomb_Text_Flint:
	.string "FLINT: Kid. Don't laugh. I'm locked out.\p"
	.string "FLINT: I went to get milk. I came back,\n"
	.string "and there was GOLD on my floor.\p"
	.string "FLINT: And where my chair was, there's\n"
	.string "an HOURGLASS. It's bigger than me.\p"
	.string "FLINT: I'm made of SAND, kid. I've never\n"
	.string "been scared of sand in my life. I didn't\l"
	.string "touch it.$"

Tomb_Text_FlintTwo:
	.string "FLINT: Somebody's been paying my rent,\n"
	.string "too. With one of these.\p"
	.string "{NARRATOR}He shows you a gold coin. It's got a\n"
	.string "long, thin beard on it, and a crown like\l"
	.string "a snake.\p"
	.string "FLINT: You go first. You're good at\n"
	.string "going first.$"

Tomb_Text_Glass:
	.string "There's an hourglass where FLINT's\n"
	.string "chair used to be. It's taller than you\l"
	.string "are.\p"
	.string "The sand in it is running UP.$"

Tomb_Text_Ask:
	.string "Turn it over?$"

Tomb_Text_AskAgain:
	.string "The sand knows you now. It wants to\n"
	.string "take you all the way.\p"
	.string "Turn it over?$"

Tomb_Text_No:
	.string "You leave it alone. It's humming.$"

Tomb_Text_Board:
	.string "MISSIONS. One of the four strings has\n"
	.string "been cut. There's a note in FLINT's\l"
	.string "handwriting, and sand all down the\l"
	.string "board.\p"
	.string "“HE MOVED OUT. NICE KID.”\p"
	.string "The next string goes to a drawing of a\n"
	.string "big, dark house. Its clock hasn't got\l"
	.string "any hands.$"

Tomb_Text_FlintAfter:
	.string "FLINT: I found his sandal in my train\n"
	.string "this morning. Left foot.\p"
	.string "FLINT: I'm keeping it. He's got my\n"
	.string "toaster manual.$"

Tomb_Text_FlintGo:
	.string "FLINT: You go first. You're good at\n"
	.string "going first.\p"
	.string "FLINT: If it asks you anything, I'm not\n"
	.string "in.$"
