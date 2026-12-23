@ Registones: DR. PIMM's lab in FRISCO SPRINGS. Written by scripts/missions/pimm/rooms_install.py
FriscoSprings_PimmLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FriscoSprings_PimmLab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FriscoSprings_PimmLab_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FriscoSprings_PimmLab_OnWarp
	.byte 0

FriscoSprings_PimmLab_OnTransition:
	setflag FLAG_TEMP_2
	call_if_set FLAG_HEATMOR_GONE, FriscoSprings_PimmLab_EventScript_PlaceAnton
	end

FriscoSprings_PimmLab_EventScript_PlaceAnton::
	goto_if_set FLAG_ANTON_JOINED, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_2
	return

FriscoSprings_PimmLab_OnWarp:
	map_script_2 VAR_TEMP_0, 0, FriscoSprings_PimmLab_EventScript_LookUp
	.2byte 0

FriscoSprings_PimmLab_EventScript_LookUp::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_eq VAR_0x8009, 4, FriscoSprings_PimmLab_EventScript_LookDown
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

FriscoSprings_PimmLab_EventScript_LookDown::
	turnobject LOCALID_PLAYER, DIR_SOUTH
	return

FriscoSprings_PimmLab_OnFrame:
	map_script_2 VAR_TEMP_0, 0, FriscoSprings_PimmLab_EventScript_ComeIn
	.2byte 0

FriscoSprings_PimmLab_EventScript_ComeIn::
	lockall
	setvar VAR_TEMP_0, 1
	checkitem ITEM_PYM_PARTICLES
	goto_if_eq VAR_RESULT, FALSE, FriscoSprings_PimmLab_EventScript_Meet
	goto_if_set FLAG_ANTON_JOINED, FriscoSprings_PimmLab_EventScript_Ready
	goto_if_set FLAG_HEATMOR_GONE, FriscoSprings_PimmLab_EventScript_Carried
FriscoSprings_PimmLab_EventScript_Ready::
	releaseall
	end

FriscoSprings_PimmLab_EventScript_Meet::
	applymovement LOCALID_PLAYER, FriscoSprings_PimmLab_Movement_ComeIn
	waitmovement 0
	delay 20
	msgbox FriscoSprings_PimmLab_Text_Hello, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PIMM, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox FriscoSprings_PimmLab_Text_Trouble, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PIMM, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox FriscoSprings_PimmLab_Text_Take, MSGBOX_DEFAULT
	giveitem ITEM_PYM_PARTICLES
	msgbox FriscoSprings_PimmLab_Text_Hint, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_PimmLab_EventScript_Carried::
	delay 20
	applymovement LOCALID_PIMM, Common_Movement_QuestionMark
	waitmovement 0
	msgbox FriscoSprings_PimmLab_Text_Carried, MSGBOX_DEFAULT
	msgbox FriscoSprings_PimmLab_Text_Heat, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ANTON, CRY_MODE_NORMAL
	applymovement LOCALID_ANTON, FriscoSprings_PimmLab_Movement_Hop
	waitmovement 0
	waitmoncry
	goto FriscoSprings_PimmLab_EventScript_GiveAnton

FriscoSprings_PimmLab_EventScript_AntonObject::
	lock
	faceplayer
	playmoncry SPECIES_ANTON, CRY_MODE_NORMAL
	waitmoncry
FriscoSprings_PimmLab_EventScript_GiveAnton::
	msgbox FriscoSprings_PimmLab_Text_Anton, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ANTON
	givemon SPECIES_ANTON, 33, ITEM_SILVER_POWDER
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, FriscoSprings_PimmLab_EventScript_NoRoom
	setflag FLAG_ANTON_JOINED
	copyvar VAR_TEMP_5, VAR_RESULT
	removeobject LOCALID_ANTON
	playfanfare MUS_OBTAIN_ITEM
	message FriscoSprings_PimmLab_Text_GotAnton
	bufferspeciesname STR_VAR_1, SPECIES_ANTON
	waitmessage
	waitfanfare
	copyvar VAR_RESULT, VAR_TEMP_5
	call_if_eq VAR_TEMP_5, MON_GIVEN_TO_PARTY, FriscoSprings_PimmLab_EventScript_NameParty
	call_if_ne VAR_TEMP_5, MON_GIVEN_TO_PARTY, FriscoSprings_PimmLab_EventScript_NamePC
	msgbox FriscoSprings_PimmLab_Text_Bye, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_PimmLab_EventScript_NameParty::
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NopReturn
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

FriscoSprings_PimmLab_EventScript_NamePC::
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FriscoSprings_PimmLab_EventScript_SentToPC
	call Common_EventScript_NameReceivedBoxMon
FriscoSprings_PimmLab_EventScript_SentToPC::
	call Common_EventScript_TransferredToPC
	return

FriscoSprings_PimmLab_EventScript_NoRoom::
	msgbox FriscoSprings_PimmLab_Text_Full, MSGBOX_DEFAULT
	releaseall
	end

FriscoSprings_PimmLab_EventScript_Pimm::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, FriscoSprings_PimmLab_EventScript_PimmRobot
	goto_if_set FLAG_ANTON_JOINED, FriscoSprings_PimmLab_EventScript_PimmAfter
	goto_if_set FLAG_HEATMOR_GONE, FriscoSprings_PimmLab_EventScript_GiveAnton
	goto_if_set FLAG_DURANT_FED, FriscoSprings_PimmLab_EventScript_PimmHurry
	msgbox FriscoSprings_PimmLab_Text_Hint, MSGBOX_DEFAULT
	release
	end

FriscoSprings_PimmLab_EventScript_PimmHurry::
	msgbox FriscoSprings_PimmLab_Text_Hint2, MSGBOX_DEFAULT
	release
	end

FriscoSprings_PimmLab_EventScript_PimmRobot::
	goto_if_unset FLAG_ANTON_JOINED, FriscoSprings_PimmLab_EventScript_PimmBeforeRobot
	msgbox FriscoSprings_PimmLab_Text_AfterRobot, MSGBOX_DEFAULT
	release
	end

FriscoSprings_PimmLab_EventScript_PimmBeforeRobot::
	goto_if_set FLAG_HEATMOR_GONE, FriscoSprings_PimmLab_EventScript_GiveAnton
	msgbox FriscoSprings_PimmLab_Text_Hint, MSGBOX_DEFAULT
	release
	end

FriscoSprings_PimmLab_EventScript_PimmAfter::
	msgbox FriscoSprings_PimmLab_Text_After, MSGBOX_DEFAULT
	release
	end

FriscoSprings_PimmLab_EventScript_Farm::
	goto_if_set FLAG_HEATMOR_GONE, FriscoSprings_PimmLab_EventScript_FarmHappy
	msgbox FriscoSprings_PimmLab_Text_Farm, MSGBOX_SIGN
	end

FriscoSprings_PimmLab_EventScript_FarmHappy::
	msgbox FriscoSprings_PimmLab_Text_FarmHappy, MSGBOX_SIGN
	end

FriscoSprings_PimmLab_EventScript_Door::
	lockall
	msgbox FriscoSprings_PimmLab_Text_Door, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FriscoSprings_PimmLab_EventScript_StayHere
	closemessage
	playse SE_DOOR
	warpsilent MAP_FRISCO_SPRINGS_ANT_HILL, 5, 19
	waitstate
FriscoSprings_PimmLab_EventScript_StayHere::
	closemessage
	releaseall
	end

FriscoSprings_PimmLab_EventScript_Exit::
	lockall
	playse SE_EXIT
	warpsilent MAP_LAVARIDGE_TOWN, 17, 8
	waitstate
	releaseall
	end

FriscoSprings_PimmLab_Movement_Hop:
	jump_in_place_down
	jump_in_place_down
	face_player
	step_end

FriscoSprings_PimmLab_Movement_ComeIn:
	walk_up
	step_end

FriscoSprings_PimmLab_EventScript_Jars::
	msgbox FriscoSprings_PimmLab_Text_Jars, MSGBOX_SIGN
	end

FriscoSprings_PimmLab_EventScript_Photo::
	msgbox FriscoSprings_PimmLab_Text_Photo, MSGBOX_SIGN
	end

FriscoSprings_PimmLab_EventScript_Pencil::
	msgbox FriscoSprings_PimmLab_Text_Pencil, MSGBOX_SIGN
	end

FriscoSprings_PimmLab_EventScript_Desk::
	msgbox FriscoSprings_PimmLab_Text_Desk, MSGBOX_SIGN
	end

FriscoSprings_PimmLab_EventScript_Berry::
	msgbox FriscoSprings_PimmLab_Text_Berry, MSGBOX_SIGN
	end

FriscoSprings_PimmLab_Text_Hello:
	.string "DR. PIMM: Don't touch anything.\n"
	.string "Everything in this room is the wrong\l"
	.string "size, except for you and me.\p"
	.string "I'm DR. PIMM. The red PIMM PARTICLES\n"
	.string "make things small. The blue ones make\l"
	.string "them big again.\p"
	.string "Forty years of work, and I've told\n"
	.string "nobody. A man in a very expensive suit\l"
	.string "once came to ask. I told him to go and\l"
	.string "build something of his own.\p"
	.string "I hear he did.$"

FriscoSprings_PimmLab_Text_Trouble:
	.string "DR. PIMM: But that's not why I let you\n"
	.string "in.\p"
	.string "That little door goes to the ant hill. My\n"
	.string "DURANT live there. Every morning they\l"
	.string "carry in my sugar, one cube at a time.\p"
	.string "Three days ago they stopped.\p"
	.string "The cubes are lying in the tunnels, and\n"
	.string "nobody comes out. I put my ear to the\l"
	.string "door last night. Something in there is\l"
	.string "breathing.$"

FriscoSprings_PimmLab_Text_Take:
	.string "DR. PIMM: I'm too old. And they'd come\n"
	.string "running to me, and then it would have\l"
	.string "all of them.\p"
	.string "Take these. Keep the blue ones, too.\n"
	.string "You'll never be stuck behind a boulder\l"
	.string "again.$"

FriscoSprings_PimmLab_Text_Hint:
	.string "DR. PIMM: The DURANT won't move for you,\n"
	.string "not while they're frightened. But\l"
	.string "they've never said no to SUGAR.\p"
	.string "Push a cube to where they've been\n"
	.string "eating. If one gets stuck, come back\l"
	.string "out to me.\p"
	.string "They'll put everything back where it\n"
	.string "was. DURANT can't stand a mess.$"

FriscoSprings_PimmLab_Text_Hint2:
	.string "DR. PIMM: You got them to eat? Then\n"
	.string "they trust you. They'll let you through\l"
	.string "now.\p"
	.string "Please hurry.$"

FriscoSprings_PimmLab_Text_Carried:
	.string "DR. PIMM: …They carried you.\p"
	.string "They don't carry people. Eleven years\n"
	.string "I've lived here, and they've never\l"
	.string "carried ME.$"

FriscoSprings_PimmLab_Text_Heat:
	.string "DR. PIMM: A HEATMOR. It must have\n"
	.string "smelled them all the way from MT.\l"
	.string "MUSPEL. And you stood in front of it at\l"
	.string "THAT size?\p"
	.string "…\p"
	.string "I owe you something. I don't enjoy that\n"
	.string "feeling.$"

FriscoSprings_PimmLab_Text_Anton:
	.string "DR. PIMM: This is ANTON. The first one I\n"
	.string "ever made small. He weighs a hundredth\l"
	.string "of a kilo, and I once saw him pick up a\l"
	.string "truck.\p"
	.string "He's been standing by your foot since\n"
	.string "you came in. I didn't tell him to.\p"
	.string "It's not a gift. He's made up his mind.\n"
	.string "Take care of him.$"

FriscoSprings_PimmLab_Text_GotAnton:
	.string "{PLAYER} was picked by ANTON!$"

FriscoSprings_PimmLab_Text_Full:
	.string "DR. PIMM: You've got no room for him?\n"
	.string "He'll wait here. He's very patient. I'm\l"
	.string "not.$"

FriscoSprings_PimmLab_Text_Bye:
	.string "DR. PIMM: Grow when you're ready, ANTON.\n"
	.string "Not indoors.\p"
	.string "…It's a small house anyway. It'll be\n"
	.string "fine.$"

FriscoSprings_PimmLab_Text_After:
	.string "DR. PIMM: The sugar came this morning.\n"
	.string "Two cubes. I only take one.\p"
	.string "I think the other one was for you.$"

FriscoSprings_PimmLab_Text_AfterRobot:
	.string "DR. PIMM: You met him, then. At the\n"
	.string "LEAGUE. My robot.\p"
	.string "I made him to dust the shelves. I\n"
	.string "should have talked to him more.\p"
	.string "…Did he look well?$"

FriscoSprings_PimmLab_Text_Jars:
	.string "A house, an office, a tree and a bus, all\n"
	.string "in jam jars.\p"
	.string "The lights in the office are on.\n"
	.string "Somebody waves.$"

FriscoSprings_PimmLab_Text_Farm:
	.string "A window into the ant hill. The DURANT\n"
	.string "inside aren't moving.\p"
	.string "They're all looking the same way.$"

FriscoSprings_PimmLab_Text_FarmHappy:
	.string "A window into the ant hill. Everybody's\n"
	.string "busy.\p"
	.string "One DURANT stops and holds up a crumb\n"
	.string "of sugar for you to see.$"

FriscoSprings_PimmLab_Text_Photo:
	.string "A photo of a small robot with a feather\n"
	.string "duster. On the back it says:\p"
	.string "“Day 1. Dusted. Day 2. Read every book\n"
	.string "in the house. Day 3. Said people were\l"
	.string "untidy. Day 4. Gone.”$"

FriscoSprings_PimmLab_Text_Pencil:
	.string "An ordinary pencil. It's you that isn't.$"

FriscoSprings_PimmLab_Text_Desk:
	.string "His notes. “RED: small. BLUE: big. BOTH:\n"
	.string "do NOT do both.”\p"
	.string "There's a scorch mark in the shape of a\n"
	.string "chair.$"

FriscoSprings_PimmLab_Text_Berry:
	.string "A strawberry as big as a car. There's a\n"
	.string "bite out of the back.\p"
	.string "“For the weekend,” says the label.$"

FriscoSprings_PimmLab_Text_Door:
	.string "It's the DURANT's front door. It's just\n"
	.string "your size.\p"
	.string "Go into the ant hill?$"

FriscoSprings_PimmLab_Text_DoorShut:
	.string "It's a tiny red door. DR. PIMM is\n"
	.string "watching you. Better talk to him first.$"
