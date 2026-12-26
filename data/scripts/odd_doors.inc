@ Registones: the places behind DR. ODD's doors, and who has got the relics. Written by scripts/missions/cape/hunt.py
@ on every one of these maps FLAG_TEMP_16 hides the ring and FLAG_TEMP_17 whoever has the relic

OddDoors_EventScript_SetWoods::
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	goto_if_unset FLAG_MET_DR_ODD, OddDoors_EventScript_SetDone
	goto_if_unset FLAG_CAME_THROUGH_ODD_DOOR, OddDoors_EventScript_SetDone @ the ring is only there for whoever stepped out of it
	clearflag FLAG_TEMP_16
	goto_if_set FLAG_RELIC_BELL, OddDoors_EventScript_SetDone
	clearflag FLAG_TEMP_17
	return

OddDoors_EventScript_SetBeach::
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	goto_if_unset FLAG_MET_DR_ODD, OddDoors_EventScript_SetDone
	goto_if_unset FLAG_CAME_THROUGH_ODD_DOOR, OddDoors_EventScript_SetDone @ the ring is only there for whoever stepped out of it
	clearflag FLAG_TEMP_16
	goto_if_set FLAG_RELIC_WAND, OddDoors_EventScript_SetDone
	clearflag FLAG_TEMP_17
	return

OddDoors_EventScript_SetAsh::
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	goto_if_unset FLAG_MET_DR_ODD, OddDoors_EventScript_SetDone
	goto_if_unset FLAG_CAME_THROUGH_ODD_DOOR, OddDoors_EventScript_SetDone @ the ring is only there for whoever stepped out of it
	clearflag FLAG_TEMP_16
	goto_if_set FLAG_RELIC_EYE, OddDoors_EventScript_SetDone
	clearflag FLAG_TEMP_17
	return

OddDoors_EventScript_SetDone::
	return

OddDoors_EventScript_RingWoods::
	lockall
	msgbox OddDoors_Text_Back, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OddDoors_EventScript_Stay
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	warpsilent MAP_CAPE_TOWN_SANCTUM_DOORS, 2, 5
	waitstate
	releaseall
	end

OddDoors_EventScript_RingBeach::
	lockall
	msgbox OddDoors_Text_Back, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OddDoors_EventScript_Stay
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	warpsilent MAP_CAPE_TOWN_SANCTUM_DOORS, 6, 5
	waitstate
	releaseall
	end

OddDoors_EventScript_RingAsh::
	lockall
	msgbox OddDoors_Text_Back, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OddDoors_EventScript_Stay
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	warpsilent MAP_CAPE_TOWN_SANCTUM_DOORS, 11, 5
	waitstate
	releaseall
	end

OddDoors_EventScript_Stay::
	releaseall
	end

OddDoors_EventScript_Honest::
	lock
	faceplayer
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	msgbox OddDoors_Text_Ask, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, OddDoors_Movement_Shake
	waitmovement 0
	msgbox OddDoors_Text_Shake, MSGBOX_DEFAULT
	release
	end

OddDoors_EventScript_Liar::
	lock
	faceplayer
	playmoncry SPECIES_SHROOMISH, CRY_MODE_NORMAL
	goto_if_set FLAG_RELIC_BELL, OddDoors_EventScript_LiarLater
	msgbox OddDoors_Text_Ask, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, OddDoors_Movement_Shake
	waitmovement 0
	msgbox OddDoors_Text_Lie, MSGBOX_DEFAULT
	playse SE_M_HEAL_BELL
	msgbox OddDoors_Text_Ding, MSGBOX_DEFAULT
	msgbox OddDoors_Text_Caught, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	msgbox OddDoors_Text_BellHome, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_RELIC_BELL
	release
	end

OddDoors_EventScript_LiarLater::
	msgbox OddDoors_Text_Later, MSGBOX_DEFAULT
	release
	end

OddDoors_Movement_Shake:
	face_left
	delay_8
	face_right
	delay_8
	face_left
	delay_8
	face_right
	delay_8
	face_player
	step_end

OddDoors_EventScript_Pelipper::
	lockall
	faceplayer
	playmoncry SPECIES_PELIPPER, CRY_MODE_ENCOUNTER
	msgbox OddDoors_Text_Stick, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setwildbattle SPECIES_PELIPPER, 27
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, OddDoors_EventScript_Won
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OddDoors_EventScript_Caught
	msgbox OddDoors_Text_Keep, MSGBOX_DEFAULT
	releaseall
	end

OddDoors_EventScript_Won::
	msgbox OddDoors_Text_Drop, MSGBOX_DEFAULT
OddDoors_EventScript_Caught::
	closemessage
	setflag FLAG_TEMP_17
	removeobject LOCALID_ODD_PELIPPER
	playfanfare MUS_OBTAIN_ITEM
	msgbox OddDoors_Text_WandHome, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_RELIC_WAND
	releaseall
	end

OddDoors_EventScript_Scarecrow::
	lockall
	msgbox OddDoors_Text_Scare, MSGBOX_DEFAULT
	msgbox OddDoors_Text_Still, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	msgbox OddDoors_Text_EyeHome, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_RELIC_EYE
	msgbox OddDoors_Text_Bye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ODD_SCARECROW, OddDoors_Movement_Clap
	waitmovement 0
	playse SE_M_GUST
	applymovement LOCALID_ODD_SCARECROW, OddDoors_Movement_Off
	waitmovement 0
	setflag FLAG_TEMP_17
	removeobject LOCALID_ODD_SCARECROW
	releaseall
	end

OddDoors_Movement_Clap:
	jump_in_place_down
	jump_in_place_down
	step_end

OddDoors_Movement_Off:
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	slide_left
	step_end

OddDoors_Text_Back:
	.string "The ring of sparks is still turning.\p"
	.string "Step back into DR. ODD's hall?$"

OddDoors_Text_Ask:
	.string "You ask the SHROOMISH if it has seen a\n"
	.string "little red bell.$"

OddDoors_Text_Shake:
	.string "It shakes its head.\p"
	.string "…\p"
	.string "Nothing rings. It's telling the truth.$"

OddDoors_Text_Lie:
	.string "It shakes its head.$"

OddDoors_Text_Ding:
	.string "{HUGE}Ding!$"

OddDoors_Text_Caught:
	.string "The SHROOMISH turns red.\p"
	.string "Very slowly, it takes the BELL out from\n"
	.string "under its cap.$"

OddDoors_Text_BellHome:
	.string "You've got the BELL back!\p"
	.string "It slips out of your hand and flies\n"
	.string "home through the ring by itself, ringing\l"
	.string "all the way.$"

OddDoors_Text_Later:
	.string "The SHROOMISH is trying very hard to\n"
	.string "look honest.$"

OddDoors_Text_Stick:
	.string "This PELIPPER has found a stick. It's\n"
	.string "the best stick it has ever had.\p"
	.string "It would like you to come and take it.$"

OddDoors_Text_Drop:
	.string "The PELIPPER laughs so hard that it\n"
	.string "drops the WAND.$"

OddDoors_Text_WandHome:
	.string "You've got the WAND back!\p"
	.string "It taps you on the nose, hops up and\n"
	.string "flies home through the ring by itself.$"

OddDoors_Text_Keep:
	.string "The PELIPPER does a little lap of the\n"
	.string "beach with its stick.$"

OddDoors_Text_Scare:
	.string "It's a scarecrow in a long red cape.\p"
	.string "…\p"
	.string "There's no scarecrow. It's only the\n"
	.string "cape.$"

OddDoors_Text_Still:
	.string "It stands very, very still.\p"
	.string "…\p"
	.string "Then one corner opens, just a little.\n"
	.string "The EYE is in there, looking up at you.$"

OddDoors_Text_EyeHome:
	.string "You've got the EYE back!\p"
	.string "It blinks once and flies home through\n"
	.string "the ring by itself.$"

OddDoors_Text_Bye:
	.string "The cape claps for you with both\n"
	.string "corners. Then it's off.$"

OddDoors_EventScript_TooFar::
	lockall
	playse SE_M_DETECT
	msgbox OddDoors_Text_TooFar, MSGBOX_DEFAULT
	releaseall
	end

OddDoors_Text_TooFar:
	.string "A thread of sparks tugs you back.\p"
	.string "The ring won't let you go any further\n"
	.string "from it. It's the only way home.$"
