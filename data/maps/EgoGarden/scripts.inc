@ Registones: EGO's garden. Written by scripts/missions/quill/planet.py. FLAG_TEMP_5 to 10: the glass eggs you have looked at
EgoGarden_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EgoGarden_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EgoGarden_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EgoGarden_OnWarp
	.byte 0

EgoGarden_OnTransition:
	call_if_set FLAG_EGO_MET, EgoGarden_EventScript_TheyAreInside
	end

EgoGarden_EventScript_TheyAreInside::
	setflag FLAG_TEMP_2
	return

EgoGarden_OnWarp:
	map_script_2 VAR_TEMP_0, 0, EgoGarden_EventScript_Look
	.2byte 0

EgoGarden_EventScript_Look::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_lt VAR_0x8009, 10, EgoGarden_EventScript_LookDown
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

EgoGarden_EventScript_LookDown::
	turnobject LOCALID_PLAYER, DIR_SOUTH
	return

EgoGarden_OnFrame:
	map_script_2 VAR_TEMP_0, 0, EgoGarden_EventScript_Arrive
	.2byte 0

EgoGarden_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_0, 1
	goto_if_unset FLAG_EGO_MET, EgoGarden_EventScript_Meet
	releaseall
	end

EgoGarden_EventScript_Meet::
	delay 30
	applymovement LOCALID_PLAYER, EgoGarden_Movement_Up2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_GARDEN_QUILL, EgoGarden_Movement_Up2Left
	waitmovement 0
	msgbox EgoGarden_Text_Wow, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox EgoGarden_Text_Hello, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_GARDEN_QUILL, EgoGarden_Movement_Startle
	waitmovement 0
	applymovement LOCALID_GARDEN_EGO, EgoGarden_Movement_Down2
	waitmovement 0
	delay 16
	msgbox EgoGarden_Text_Hello2, MSGBOX_DEFAULT
	closemessage
	delay 16
	msgbox EgoGarden_Text_Hello3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GARDEN_QUILL, Common_Movement_WalkUp
	waitmovement 0
	msgbox EgoGarden_Text_Hello4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GARDEN_EGO, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EgoGarden_Text_Hello5, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GARDEN_QUILL, EgoGarden_Movement_Excited
	waitmovement 0
	msgbox EgoGarden_Text_Going, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GARDEN_EGO, EgoGarden_Movement_WalkOff
	applymovement LOCALID_GARDEN_QUILL, EgoGarden_Movement_WalkOffToo
	waitmovement 0
	removeobject LOCALID_GARDEN_EGO
	removeobject LOCALID_GARDEN_QUILL
	setflag FLAG_EGO_MET
	releaseall
	end

EgoGarden_EventScript_Egg0::
	lockall
	msgbox EgoGarden_Text_E0, MSGBOX_DEFAULT
	setflag FLAG_TEMP_5
	goto EgoGarden_EventScript_CountEggs

EgoGarden_EventScript_Egg1::
	lockall
	msgbox EgoGarden_Text_E1, MSGBOX_DEFAULT
	setflag FLAG_TEMP_6
	goto EgoGarden_EventScript_CountEggs

EgoGarden_EventScript_Egg2::
	lockall
	msgbox EgoGarden_Text_E2, MSGBOX_DEFAULT
	setflag FLAG_TEMP_7
	goto EgoGarden_EventScript_CountEggs

EgoGarden_EventScript_Egg3::
	lockall
	msgbox EgoGarden_Text_E3, MSGBOX_DEFAULT
	setflag FLAG_TEMP_8
	goto EgoGarden_EventScript_CountEggs

EgoGarden_EventScript_Egg4::
	lockall
	msgbox EgoGarden_Text_E4, MSGBOX_DEFAULT
	setflag FLAG_TEMP_9
	goto EgoGarden_EventScript_CountEggs

EgoGarden_EventScript_Egg5::
	lockall
	msgbox EgoGarden_Text_E5, MSGBOX_DEFAULT
	setflag FLAG_TEMP_10
	goto EgoGarden_EventScript_CountEggs

EgoGarden_EventScript_CountEggs::
	goto_if_set FLAG_EGO_STORY_SEEN, EgoGarden_EventScript_EggDone
	goto_if_unset FLAG_TEMP_5, EgoGarden_EventScript_EggDone
	goto_if_unset FLAG_TEMP_6, EgoGarden_EventScript_EggDone
	goto_if_unset FLAG_TEMP_7, EgoGarden_EventScript_EggDone
	goto_if_unset FLAG_TEMP_8, EgoGarden_EventScript_EggDone
	goto_if_unset FLAG_TEMP_9, EgoGarden_EventScript_EggDone
	goto_if_unset FLAG_TEMP_10, EgoGarden_EventScript_EggDone
	closemessage
	setflag FLAG_EGO_STORY_SEEN
	delay 20
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox EgoGarden_Text_Arthur, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_DOOR
	msgbox EgoGarden_Text_Open, MSGBOX_DEFAULT
	closemessage
EgoGarden_EventScript_EggDone::
	closemessage
	releaseall
	end

EgoGarden_EventScript_Arthur::
	goto_if_set FLAG_EGO_STORY_SEEN, EgoGarden_EventScript_ArthurGo
	msgbox EgoGarden_Text_ArthurIdle, MSGBOX_SIGN
	end

EgoGarden_EventScript_ArthurGo::
	msgbox EgoGarden_Text_ArthurGo, MSGBOX_SIGN
	end

EgoGarden_EventScript_Trunk::
	lock
	faceplayer
	playmoncry SPECIES_SUDOWOODO, CRY_MODE_WEAK
	msgbox EgoGarden_Text_TrunkWarn, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EgoGarden_EventScript_Door::
	lockall
	goto_if_set FLAG_EGO_STORY_SEEN, EgoGarden_EventScript_GoDown
	msgbox EgoGarden_Text_NotYet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, EgoGarden_Movement_StepBack
	waitmovement 0
	releaseall
	end

EgoGarden_EventScript_GoDown::
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_EGO_CORE, 8, 20
	waitstate
	releaseall
	end

EgoGarden_EventScript_Fountain::
	lockall
	msgbox EgoGarden_Text_Fountain, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	releaseall
	end

EgoGarden_EventScript_Ship::
	lockall
	msgbox EgoGarden_Text_Ship, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EgoGarden_EventScript_EggDone
	closemessage
	playse SE_EXIT
	warpsilent MAP_QUILL_SHIP, 7, 9
	waitstate
	releaseall
	end

EgoGarden_Movement_Up2:
	walk_up
	walk_up
	step_end

EgoGarden_Movement_Up2Left:
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

EgoGarden_Movement_Startle:
	emote_exclamation_mark
	walk_in_place_faster_up
	delay_16
	step_end

EgoGarden_Movement_Down2:
	walk_slow_down
	walk_slow_down
	step_end

EgoGarden_Movement_Excited:
	walk_in_place_faster_down
	jump_in_place_down
	jump_in_place_down
	step_end

EgoGarden_Movement_WalkOff:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EgoGarden_Movement_WalkOffToo:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EgoGarden_Movement_StepBack:
	walk_down
	step_end

EgoGarden_Text_Wow:
	.string "QUILL: Whoa.\p"
	.string "{NARRATOR}TRUNK sniffs a flower and sneezes.\n"
	.string "Then he grows a second one next to it,\l"
	.string "so it won't be lonely.$"

EgoGarden_Text_Hello:
	.string "???: You have her eyes.$"

EgoGarden_Text_Hello2:
	.string "EGO: I knew it the moment you came\n"
	.string "through the clouds. My son!\p"
	.string "I'm EGO. Welcome home.$"

EgoGarden_Text_Hello3:
	.string "QUILL: You're… I thought you'd be a\n"
	.string "planet.\p"
	.string "EGO: I am. All of this is me. The hills,\n"
	.string "the river, the flowers. I just thought\l"
	.string "you'd like a face to talk to.\p"
	.string "EGO: And you brought friends!\n"
	.string "Wonderful. Friends. Yes.$"

EgoGarden_Text_Hello4:
	.string "QUILL: Did you… did you really love my\n"
	.string "mom?\p"
	.string "EGO: She knew every song there was. I\n"
	.string "came back to her three times. If I'd\l"
	.string "gone a fourth, I would never have left.\p"
	.string "Come inside, son. There is something in\n"
	.string "you that nobody else has. Let me show\l"
	.string "you what your hands can do.$"

EgoGarden_Text_Hello5:
	.string "EGO: And you, look around! Drink from\n"
	.string "the fountain! I've put my whole life out\l"
	.string "here, under glass.$"

EgoGarden_Text_Going:
	.string "QUILL: {PLAYER}. He's going to teach me\n"
	.string "to make a ball. Out of LIGHT.\p"
	.string "We're going to play CATCH.$"

EgoGarden_Text_E0:
	.string "A tiny brain floats in the glass, all\n"
	.string "alone.\p"
	.string "“I woke up, and there was nothing. No\n"
	.string "light, no sound. I called out, for longer\l"
	.string "than you have numbers for. Nobody\l"
	.string "answered.”$"

EgoGarden_Text_E1:
	.string "A small round world turns in the glass.\p"
	.string "“So I built myself. One grain of dust,\n"
	.string "and then another. It took me a million\l"
	.string "years to be round.”$"

EgoGarden_Text_E2:
	.string "A man and a woman stand by a river.\n"
	.string "She's holding a tape player.\p"
	.string "“I made a body, and I went looking for\n"
	.string "company. She was singing when I found\l"
	.string "her.\p"
	.string "I came back three times.”$"

EgoGarden_Text_E3:
	.string "Dozens of little worlds. There's a small\n"
	.string "blue light planted on every one of\l"
	.string "them.\p"
	.string "“I left a piece of me wherever I went.\n"
	.string "One day they'll all bloom, and there will\l"
	.string "be no strangers anywhere.”\p"
	.string "The lights are growing. They're growing\n"
	.string "over everything.$"

EgoGarden_Text_E4:
	.string "A child holds up both hands, and there's\n"
	.string "light in them.\p"
	.string "“I've had so many children. Each one of\n"
	.string "them was a hope.”\p"
	.string "There are names scratched into the\n"
	.string "stand. Hundreds of them. Somebody has\l"
	.string "tried to rub them out.$"

EgoGarden_Text_E5:
	.string "This one's empty. There's just enough\n"
	.string "room inside for one person, sitting\l"
	.string "down.\p"
	.string "“For my son.”$"

EgoGarden_Text_Arthur:
	.string "ARTHUR: Do not be alarmed. I have been\n"
	.string "standing next to you the whole time.\p"
	.string "There are no bugs on these flowers. Not\n"
	.string "one. Something that eats nothing and\l"
	.string "smells this good is a trap. My wife told\l"
	.string "me that.\p"
	.string "I put my ear to the grass. It has a\n"
	.string "heartbeat.\p"
	.string "It gets faster when it says QUILL's\n"
	.string "name.$"

EgoGarden_Text_Open:
	.string "Far away, the palace door swings open\n"
	.string "by itself.$"

EgoGarden_Text_ArthurIdle:
	.string "ARTHUR: I'm invisible. Please move\n"
	.string "along.$"

EgoGarden_Text_ArthurGo:
	.string "ARTHUR: You go first. You're small, and\n"
	.string "I'm invisible. We'll surround him.$"

EgoGarden_Text_TrunkWarn:
	.string "TRUNK is holding on to the ship's ramp\n"
	.string "with both hands. He shakes his head.\p"
	.string "TRUNK: I am SUDOWOODO.\p"
	.string "{NARRATOR}He has never said it that quietly\n"
	.string "before.$"

EgoGarden_Text_NotYet:
	.string "A voice comes up out of the ground,\n"
	.string "warm and friendly.\p"
	.string "“Not yet! We're having such a nice time.\n"
	.string "Look around. Look at ALL of it.”$"

EgoGarden_Text_Fountain:
	.string "The water in this fountain falls up.\p"
	.string "You drink a little, and so do your\n"
	.string "POKéMON. Everybody feels wonderful.\l"
	.string "It's very, very kind of it.$"

EgoGarden_Text_Ship:
	.string "The ramp is still down, and the engine is\n"
	.string "ticking as it cools. Go aboard?$"
