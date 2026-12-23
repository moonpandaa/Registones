@ Registones: the entrance hall of DR. ODD's sanctum. Written by scripts/missions/cape/hunt.py
CapeTown_SanctumHall_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CapeTown_SanctumHall_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CapeTown_SanctumHall_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CapeTown_SanctumHall_OnWarp
	.byte 0

@ the relics are in their cases until the cape takes them, and again once you have found them
CapeTown_SanctumHall_OnTransition:
	goto_if_unset FLAG_MET_DR_ODD, CapeTown_SanctumHall_EventScript_Before
	setflag FLAG_TEMP_3
	call_if_unset FLAG_RELIC_EYE, CapeTown_SanctumHall_EventScript_NoEye
	call_if_unset FLAG_RELIC_BELL, CapeTown_SanctumHall_EventScript_NoBell
	call_if_unset FLAG_RELIC_WAND, CapeTown_SanctumHall_EventScript_NoWand
	goto_if_set FLAG_CAPE_CHOSE_YOU, CapeTown_SanctumHall_EventScript_Before
	goto_if_unset FLAG_RELIC_EYE, CapeTown_SanctumHall_EventScript_Before
	goto_if_unset FLAG_RELIC_BELL, CapeTown_SanctumHall_EventScript_Before
	goto_if_unset FLAG_RELIC_WAND, CapeTown_SanctumHall_EventScript_Before
	setvar VAR_TEMP_1, 1
CapeTown_SanctumHall_EventScript_Before::
	end

CapeTown_SanctumHall_EventScript_NoEye::
	setflag FLAG_TEMP_5
	return

CapeTown_SanctumHall_EventScript_NoBell::
	setflag FLAG_TEMP_6
	return

CapeTown_SanctumHall_EventScript_NoWand::
	setflag FLAG_TEMP_7
	return

CapeTown_SanctumHall_OnWarp:
	map_script_2 VAR_TEMP_0, 0, CapeTown_SanctumHall_EventScript_Turn
	.2byte 0

CapeTown_SanctumHall_EventScript_Turn::
	getplayerxy VAR_0x8008, VAR_0x8009
	turnobject LOCALID_PLAYER, DIR_NORTH
	goto_if_gt VAR_0x8009, 8, CapeTown_SanctumHall_EventScript_Turned
	turnobject LOCALID_PLAYER, DIR_SOUTH
CapeTown_SanctumHall_EventScript_Turned::
	end

CapeTown_SanctumHall_OnFrame:
	map_script_2 VAR_TEMP_0, 0, CapeTown_SanctumHall_EventScript_Start
	.2byte 0

CapeTown_SanctumHall_EventScript_Start::
	lockall
	setvar VAR_TEMP_0, 1
	goto_if_unset FLAG_MET_DR_ODD, CapeTown_SanctumHall_EventScript_Theft
	releaseall
	end

CapeTown_SanctumHall_EventScript_Theft::
	delay 40
	applymovement LOCALID_HALL_ODD, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox CapeTown_SanctumHall_Text_Hello, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CapeTown_SanctumHall_Movement_ComeIn
	waitmovement 0
	msgbox CapeTown_SanctumHall_Text_Intro, MSGBOX_DEFAULT
	msgbox CapeTown_SanctumHall_Text_What, MSGBOX_DEFAULT
	closemessage
	playse SE_M_GUST
	applymovement LOCALID_HALL_CAPE, CapeTown_SanctumHall_Movement_ToBell
	waitmovement 0
	playse SE_CLICK
	removeobject LOCALID_HALL_BELL
	applymovement LOCALID_HALL_CAPE, CapeTown_SanctumHall_Movement_ToEye
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_HALL_CAPE
	playse SE_CLICK
	removeobject LOCALID_HALL_EYE
	playse SE_M_GUST
	applymovement LOCALID_HALL_CAPE, CapeTown_SanctumHall_Movement_ToWand
	waitmovement LOCALID_HALL_CAPE
	playse SE_CLICK
	removeobject LOCALID_HALL_WAND
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_HALL_ODD, CapeTown_SanctumHall_Movement_Grab
	waitmovement 0
	playse SE_M_GUST
	applymovement LOCALID_HALL_CAPE, CapeTown_SanctumHall_Movement_Away
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_HALL_CAPE
	playse SE_EXIT
	removeobject LOCALID_HALL_CAPE
	setflag FLAG_TEMP_3
	delay 30
	applymovement LOCALID_HALL_ODD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CapeTown_SanctumHall_Text_Cape, MSGBOX_DEFAULT
	msgbox CapeTown_SanctumHall_Text_Hunt, MSGBOX_DEFAULT
	setflag FLAG_MET_DR_ODD
	releaseall
	end

CapeTown_SanctumHall_Movement_ComeIn:
	walk_up
	walk_up
	step_end

CapeTown_SanctumHall_Movement_ToBell:
	jump_in_place_down
	slide_down
	slide_down
	slide_down
	slide_down
	slide_left
	slide_left
	slide_left
	step_end

CapeTown_SanctumHall_Movement_ToEye:
	slide_left
	slide_left
	slide_left
	step_end

CapeTown_SanctumHall_Movement_ToWand:
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	slide_right
	step_end

CapeTown_SanctumHall_Movement_Away:
	jump_in_place_down
	slide_left
	slide_left
	slide_left
	slide_left
	slide_up
	slide_up
	slide_up
	slide_up
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_up
	slide_up
	step_end

CapeTown_SanctumHall_Movement_Grab:
	face_up
	emote_exclamation_mark
	jump_in_place_up
	step_end

CapeTown_SanctumHall_EventScript_Odd::
	lock
	faceplayer
	goto_if_set FLAG_CAPE_CHOSE_YOU, CapeTown_SanctumHall_EventScript_OddAfter
	goto_if_eq VAR_TEMP_1, 1, CapeTown_SanctumHall_EventScript_OddReady
	goto_if_set FLAG_RELIC_BELL, CapeTown_SanctumHall_EventScript_OddNotBell
	goto_if_set FLAG_RELIC_WAND, CapeTown_SanctumHall_EventScript_HintBell
	goto_if_set FLAG_RELIC_EYE, CapeTown_SanctumHall_EventScript_HintBell
	msgbox CapeTown_SanctumHall_Text_AllMissing, MSGBOX_DEFAULT
	release
	end

CapeTown_SanctumHall_EventScript_OddNotBell::
	goto_if_unset FLAG_RELIC_WAND, CapeTown_SanctumHall_EventScript_HintWand
	msgbox CapeTown_SanctumHall_Text_HintEye, MSGBOX_DEFAULT
	release
	end

CapeTown_SanctumHall_EventScript_HintBell::
	msgbox CapeTown_SanctumHall_Text_HintBell, MSGBOX_DEFAULT
	release
	end

CapeTown_SanctumHall_EventScript_HintWand::
	msgbox CapeTown_SanctumHall_Text_HintWand, MSGBOX_DEFAULT
	release
	end

CapeTown_SanctumHall_EventScript_OddReady::
	msgbox CapeTown_SanctumHall_Text_Ready, MSGBOX_DEFAULT
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_HALL_ODD
	fadescreen FADE_FROM_WHITE
	release
	end

CapeTown_SanctumHall_EventScript_OddAfter::
	goto_if_set FLAG_BADGE07_GET, CapeTown_SanctumHall_EventScript_OddWestville
	msgbox CapeTown_SanctumHall_Text_After, MSGBOX_DEFAULT
	release
	end

CapeTown_SanctumHall_EventScript_OddWestville::
	msgbox CapeTown_SanctumHall_Text_AfterWestville, MSGBOX_DEFAULT
	release
	end

CapeTown_SanctumHall_EventScript_ToDoors::
	lockall
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_CAPE_TOWN_SANCTUM_DOORS, 8, 10
	waitstate
	releaseall
	end

CapeTown_SanctumHall_EventScript_ToWindow::
	lockall
	goto_if_set FLAG_CAPE_CHOSE_YOU, CapeTown_SanctumHall_EventScript_ToWindowGo
	goto_if_eq VAR_TEMP_1, 1, CapeTown_SanctumHall_EventScript_ToWindowGo
	msgbox CapeTown_SanctumHall_Text_Leaning, MSGBOX_DEFAULT
	goto CapeTown_SanctumHall_EventScript_StepDown

CapeTown_SanctumHall_EventScript_ToWindowGo::
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_CAPE_TOWN_SANCTUM, 7, 10
	waitstate
	releaseall
	end

CapeTown_SanctumHall_EventScript_Ring::
	lockall
	msgbox CapeTown_SanctumHall_Text_Leave, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CapeTown_SanctumHall_EventScript_StepUp
	closemessage
	playse SE_WARP_OUT
	fadescreen FADE_TO_WHITE
	warpsilent MAP_VERDANTURF_TOWN_HOUSE, 7, 4
	waitstate
	releaseall
	end

CapeTown_SanctumHall_EventScript_StepUp::
	closemessage
	applymovement LOCALID_PLAYER, CapeTown_SanctumHall_Movement_StepUp
	waitmovement 0
	releaseall
	end

CapeTown_SanctumHall_Movement_StepUp:
	walk_up
	step_end

CapeTown_SanctumHall_EventScript_StepDown::
	closemessage
	applymovement LOCALID_PLAYER, CapeTown_SanctumHall_Movement_StepDown
	waitmovement 0
	releaseall
	end

CapeTown_SanctumHall_Movement_StepDown:
	walk_down
	step_end

CapeTown_SanctumHall_EventScript_Ball::
	msgbox CapeTown_SanctumHall_Text_Ball, MSGBOX_SIGN
	end

CapeTown_SanctumHall_EventScript_Window::
	msgbox CapeTown_SanctumHall_Text_Window, MSGBOX_SIGN
	end

CapeTown_SanctumHall_EventScript_Eye::
	goto_if_set FLAG_TEMP_5, CapeTown_SanctumHall_EventScript_Empty
	msgbox CapeTown_SanctumHall_Text_Eye, MSGBOX_SIGN
	end

CapeTown_SanctumHall_EventScript_Bell::
	goto_if_set FLAG_TEMP_6, CapeTown_SanctumHall_EventScript_Empty
	msgbox CapeTown_SanctumHall_Text_Bell, MSGBOX_SIGN
	end

CapeTown_SanctumHall_EventScript_Wand::
	goto_if_set FLAG_TEMP_7, CapeTown_SanctumHall_EventScript_Empty
	msgbox CapeTown_SanctumHall_Text_Wand, MSGBOX_SIGN
	end

CapeTown_SanctumHall_EventScript_Empty::
	msgbox CapeTown_SanctumHall_Text_Empty, MSGBOX_SIGN
	end

CapeTown_SanctumHall_Text_Hello:
	.string "Most people use the door.\p"
	.string "…\p"
	.string "Ah. No. I got rid of the door.$"

CapeTown_SanctumHall_Text_Intro:
	.string "DR. ODD: DR. ODD. I used to be a surgeon.\n"
	.string "The best one. I'd tell you so while I was\l"
	.string "operating.\p"
	.string "Then I broke my hands. I went looking\n"
	.string "for someone to fix them, and I found all\l"
	.string "of THIS instead.$"

CapeTown_SanctumHall_Text_What:
	.string "DR. ODD: Would you excuse me? I think my\n"
	.string "cape is…$"

CapeTown_SanctumHall_Text_Cape:
	.string "DR. ODD: …Stealing.\p"
	.string "That was my cape. It's older than\n"
	.string "TITAN, and it picks who wears it. This\l"
	.string "morning it stopped picking me.$"

CapeTown_SanctumHall_Text_Hunt:
	.string "DR. ODD: It's got my EYE, my BELL and my\n"
	.string "WAND, and it's gone out through my\l"
	.string "doors.\p"
	.string "Up the stairs, on the left. Every window\n"
	.string "in there is a door, and every door goes\l"
	.string "somewhere real.\p"
	.string "I'd go myself, but somebody has to\n"
	.string "watch the stairs. The left one tends to\l"
	.string "wander.\p"
	.string "Bring all three home and I think it'll\n"
	.string "come home too.$"

CapeTown_SanctumHall_Text_AllMissing:
	.string "DR. ODD: Three doors, three relics.\n"
	.string "Upstairs, on the left.\p"
	.string "The fourth door is shut. Leave it shut.$"

CapeTown_SanctumHall_Text_HintBell:
	.string "DR. ODD: The BELL is still out. It rings\n"
	.string "when somebody isn't telling the truth.\p"
	.string "It likes trees. They hardly ever lie.$"

CapeTown_SanctumHall_Text_HintWand:
	.string "DR. ODD: The WAND is still out. It's a\n"
	.string "plain bit of wood, so whoever found it\l"
	.string "thinks it's a stick.\p"
	.string "Try the beach. There's always somebody\n"
	.string "at the beach who likes a good stick.$"

CapeTown_SanctumHall_Text_HintEye:
	.string "DR. ODD: The EYE is still out. The cape\n"
	.string "would never let that one out of its\l"
	.string "sight.\p"
	.string "Find the EYE and you'll find the cape.\n"
	.string "It thinks it's very good at hiding.$"

CapeTown_SanctumHall_Text_Ready:
	.string "DR. ODD: All three, back in their cases. I\n"
	.string "didn't even see them come in.\p"
	.string "There's somebody waiting for you\n"
	.string "upstairs, on the right. I'll go ahead.$"

CapeTown_SanctumHall_Text_After:
	.string "DR. ODD: It's very quiet here now. I talk\n"
	.string "to the globe.\p"
	.string "If the cape asks about me, say I'm\n"
	.string "doing well.\p"
	.string "Use my doors whenever you like. They\n"
	.string "like the company.$"

CapeTown_SanctumHall_Text_AfterWestville:
	.string "DR. ODD: The girl in WESTVILLE, SCARLET.\n"
	.string "I felt that from here. I should have\l"
	.string "gone.\p"
	.string "I told myself someone else would. Then\n"
	.string "someone else did. Thank you.$"

CapeTown_SanctumHall_Text_Eye:
	.string "A golden eye, shut tight.\p"
	.string "The label says, “DO NOT WIND BACK. YOU\n"
	.string "HAVE ALREADY DONE THIS TWICE.”$"

CapeTown_SanctumHall_Text_Bell:
	.string "A small red bell.\p"
	.string "The label says, “Rings when someone is\n"
	.string "lying.”\p"
	.string "Underneath, in other handwriting: “No\n"
	.string "it doesn't. LOKI.” It's still trembling a\l"
	.string "little.$"

CapeTown_SanctumHall_Text_Wand:
	.string "A plain wand.\p"
	.string "The label says, “Works on everyone\n"
	.string "except cats.”$"

CapeTown_SanctumHall_Text_Ball:
	.string "There's somebody tiny inside the purple\n"
	.string "ball, waving.\p"
	.string "The label says, “He knows what he did.”$"

CapeTown_SanctumHall_Text_Empty:
	.string "The case is empty. There's a bit of red\n"
	.string "thread caught in the lock.$"

CapeTown_SanctumHall_Text_Leaning:
	.string "It won't open. Something is leaning on\n"
	.string "the other side.\p"
	.string "You can hear it trying not to laugh.$"

CapeTown_SanctumHall_Text_Leave:
	.string "Step back through the ring?$"

CapeTown_SanctumHall_Text_Window:
	.string "The sun is going down behind the round\n"
	.string "window. It was going down when you came\l"
	.string "in, too.$"
