@ Registones: the round room behind the steel vault. Made by scripts/post/part3/install.py (words in words.py)
StrikesRoundRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, StrikesRoundRoom_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, StrikesRoundRoom_OnTransition
	.byte 0

StrikesRoundRoom_OnLoad:
	call_if_ge VAR_POST_GAME_STATE, 12, StrikesRoundRoom_EventScript_Dark
	end

StrikesRoundRoom_EventScript_Dark::
	setvar VAR_0x8004, SCHOOL_BLOCKS_MACHINE_OFF
	special SetSchoolBlocks
	return

@ TEMP_11 STRIKE, 12 CHARLES, 13 WADE on the floor, 14 the light, 15 LOGAN, 16 a shield, 17 the CAPTAIN
StrikesRoundRoom_OnTransition:
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setvar VAR_TEMP_2, 1
	goto_if_lt VAR_POST_GAME_STATE, 12, Common_EventScript_NopReturn
	setvar VAR_TEMP_2, 0
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	savebgm MUS_ABANDONED_SHIP
	end

StrikesRoundRoom_EventScript_Enter9::
	lockall
	setvar VAR_TEMP_2, 0
	applymovement LOCALID_PLAYER, StrikesRoundRoom_EventScript_M_In9
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, StrikesRoundRoom_EventScript_M_In9
	waitmovement LOCALID_PLAYER
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	goto StrikesRoundRoom_EventScript_Strike

StrikesRoundRoom_EventScript_Enter10::
	lockall
	setvar VAR_TEMP_2, 0
	applymovement LOCALID_PLAYER, StrikesRoundRoom_EventScript_M_In10
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, StrikesRoundRoom_EventScript_M_In10
	waitmovement LOCALID_PLAYER
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	goto StrikesRoundRoom_EventScript_Strike

StrikesRoundRoom_EventScript_Enter11::
	lockall
	setvar VAR_TEMP_2, 0
	applymovement LOCALID_PLAYER, StrikesRoundRoom_EventScript_M_In11
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, StrikesRoundRoom_EventScript_M_In11
	waitmovement LOCALID_PLAYER
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	goto StrikesRoundRoom_EventScript_Strike

StrikesRoundRoom_EventScript_Strike::
	goto_if_set FLAG_MET_COLONEL_STRIKE, StrikesRoundRoom_EventScript_StrikeAgain
	delay 40
	msgbox StrikesRoundRoom_Text_CloseTheDoor, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_ROUND_STRIKE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_ROUND_STRIKE
	msgbox StrikesRoundRoom_Text_Hoped, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_CharlesHello, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox StrikesRoundRoom_Text_Lights, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_LightsWho, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox StrikesRoundRoom_Text_Map, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_CharlesMap, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, StrikesRoundRoom_EventScript_M_Hop
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	msgbox StrikesRoundRoom_Text_WadeHi, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadeoutbgm 1
	msgbox StrikesRoundRoom_Text_Sit, MSGBOX_DEFAULT
	closemessage
	call StrikesRoundRoom_EventScript_WadeSits
	msgbox StrikesRoundRoom_Text_NotFair, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox StrikesRoundRoom_Text_GoodSoldier, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_YouNext, MSGBOX_DEFAULT
	setflag FLAG_MET_COLONEL_STRIKE
	goto StrikesRoundRoom_EventScript_Fight

StrikesRoundRoom_EventScript_StrikeAgain::
	applymovement LOCALID_ROUND_STRIKE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_ROUND_STRIKE
	msgbox StrikesRoundRoom_Text_StrikeAgain, MSGBOX_DEFAULT
	closemessage
	call StrikesRoundRoom_EventScript_WadeSits
	msgbox StrikesRoundRoom_Text_Ready, MSGBOX_DEFAULT
StrikesRoundRoom_EventScript_Fight::
	closemessage
	trainerbattle_no_intro TRAINER_COLONEL_STRIKE, StrikesRoundRoom_Text_StrikeDefeat
	lockall
	fadeoutbgm 1
	delay 30
	msgbox StrikesRoundRoom_Text_VeryGood, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PIN
	msgbox StrikesRoundRoom_Text_StandStill, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox StrikesRoundRoom_Text_YourLegs, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox StrikesRoundRoom_Text_OneMore, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DETECT
	clearflag FLAG_TEMP_14
	addobject LOCALID_ROUND_FOUND
	setvar VAR_0x8005, LOCALID_ROUND_FOUND
	special KeepMoving
	delay 60
	msgbox StrikesRoundRoom_Text_LightWade, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DETECT
	applymovement LOCALID_ROUND_FOUND, Common_Movement_WalkUp
	waitmovement LOCALID_ROUND_FOUND
	setvar VAR_0x8005, LOCALID_ROUND_FOUND
	special KeepMoving
	delay 50
	msgbox StrikesRoundRoom_Text_LightYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUND_FOUND, StrikesRoundRoom_EventScript_M_Light
	waitmovement LOCALID_ROUND_FOUND
	setvar VAR_0x8005, LOCALID_ROUND_FOUND
	special KeepMoving
	playse SE_M_LOCK_ON
	delay 90
	msgbox StrikesRoundRoom_Text_Broken, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox StrikesRoundRoom_Text_CharlesNever, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox StrikesRoundRoom_Text_EverSaidNo, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox StrikesRoundRoom_Text_TurnItOff, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox StrikesRoundRoom_Text_TURNITOFF, MSGBOX_DEFAULT
	closemessage
	playse SE_THUNDER
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_ROUND_FOUND
	setvar VAR_0x8004, SCHOOL_BLOCKS_MACHINE_OFF
	special SetSchoolBlocks
	special DrawWholeMapView
	delay 20
	fadescreen FADE_FROM_WHITE
	delay 50
	msgbox StrikesRoundRoom_Text_EverybodyDid, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_ThankYou, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_ROUND_STRIKE, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_ROUND_STRIKE
	msgbox StrikesRoundRoom_Text_CharlesHush, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox StrikesRoundRoom_Text_NoVoice, MSGBOX_DEFAULT
	closemessage
	playse SE_M_RAZOR_WIND2
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_BREAKABLE_DOOR
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_ROUND_STRIKE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_ROUND_STRIKE
	clearflag FLAG_TEMP_15
	addobject LOCALID_ROUND_LOGAN
	applymovement LOCALID_ROUND_LOGAN, StrikesRoundRoom_EventScript_M_LoganComes
	waitmovement LOCALID_ROUND_LOGAN
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	msgbox StrikesRoundRoom_Text_LoganWall, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUND_LOGAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_ROUND_LOGAN
	msgbox StrikesRoundRoom_Text_LoganKids, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox StrikesRoundRoom_Text_LoganWhat, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_ROUND_STRIKE, Common_Movement_ExclamationMark
	waitmovement LOCALID_ROUND_STRIKE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_ROUND_STRIKE, StrikesRoundRoom_EventScript_M_StrikeRuns
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_ROUND_STRIKE
	clearflag FLAG_TEMP_16
	addobject LOCALID_ROUND_SHIELD
	playse SE_M_VITAL_THROW2
	applymovement LOCALID_ROUND_SHIELD, StrikesRoundRoom_EventScript_M_Shield
	waitmovement LOCALID_ROUND_SHIELD
	playse SE_M_COMET_PUNCH
	removeobject LOCALID_ROUND_SHIELD
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	applymovement LOCALID_ROUND_STRIKE, StrikesRoundRoom_EventScript_M_StrikeHit
	waitmovement LOCALID_ROUND_STRIKE
	delay 40
	clearflag FLAG_TEMP_17
	addobject LOCALID_ROUND_CAPTAIN
	applymovement LOCALID_ROUND_CAPTAIN, StrikesRoundRoom_EventScript_M_CaptainComes
	waitmovement LOCALID_ROUND_CAPTAIN
	msgbox StrikesRoundRoom_Text_Captain1, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_ROUND_LOGAN, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_ROUND_LOGAN
	msgbox StrikesRoundRoom_Text_Cereal, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_Captain2, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_LoganKnew, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_ROUND_STRIKE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_ROUND_STRIKE
	delay 60
	msgbox StrikesRoundRoom_Text_StrikeLooks, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox StrikesRoundRoom_Text_Captain3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROUND_CAPTAIN, StrikesRoundRoom_EventScript_M_Leave
	applymovement LOCALID_ROUND_STRIKE, StrikesRoundRoom_EventScript_M_Leave
	waitmovement LOCALID_ROUND_STRIKE
	waitmovement 0
	removeobject LOCALID_ROUND_CAPTAIN
	removeobject LOCALID_ROUND_STRIKE
	delay 60
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	msgbox StrikesRoundRoom_Text_CharlesQuiet, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_LoganHome, MSGBOX_DEFAULT
	msgbox StrikesRoundRoom_Text_WadeUp, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_POST_GAME_STATE, 12
	delay 40
	warpsilent MAP_LILYCOVE_CITY_LILYCOVE_MUSEUM_1F, 17, 18
	waitstate
	end

StrikesRoundRoom_EventScript_WadeSits::
	delay 20
	special LeaveCompanionBehind
	removeobject OBJ_EVENT_ID_NPC_FOLLOWER
	clearflag FLAG_TEMP_13
	addobject LOCALID_ROUND_WADE
	playse SE_M_STRENGTH
	delay 40
	return

StrikesRoundRoom_EventScript_Charles::
	end

StrikesRoundRoom_EventScript_Machine::
	goto_if_lt VAR_POST_GAME_STATE, 12, WadesDoor_EventScript_End
	msgbox StrikesRoundRoom_Text_Machine, MSGBOX_SIGN
	end

StrikesRoundRoom_EventScript_M_In9:
	walk_right
	walk_up
	step_end

StrikesRoundRoom_EventScript_M_In10:
	walk_up
	step_end

StrikesRoundRoom_EventScript_M_In11:
	walk_left
	walk_up
	step_end

StrikesRoundRoom_EventScript_M_Hop:
	jump_in_place_up
	step_end

StrikesRoundRoom_EventScript_M_Light:
	walk_slow_up
	walk_slow_up
	step_end

StrikesRoundRoom_EventScript_M_LoganComes:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

StrikesRoundRoom_EventScript_M_StrikeRuns:
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

StrikesRoundRoom_EventScript_M_Shield:
	walk_fast_up
	walk_fast_up
	step_end

StrikesRoundRoom_EventScript_M_StrikeHit:
	lock_facing_direction
	jump_in_place_down
	unlock_facing_direction
	step_end

StrikesRoundRoom_EventScript_M_CaptainComes:
	walk_up
	walk_up
	walk_up
	step_end

StrikesRoundRoom_EventScript_M_Leave:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

StrikesRoundRoom_Text_CloseTheDoor:
	.string "STRIKE: Leave the door. It closes on\n"
	.string "its own. I like things that do as\l"
	.string "they're told.$"

StrikesRoundRoom_Text_Hoped:
	.string "STRIKE: {PLAYER}. I'd hoped that it\n"
	.string "would be LOGAN.$"

StrikesRoundRoom_Text_CharlesHello:
	.string "CHARLES: Hello, {PLAYER}. I'm so sorry\n"
	.string "about the mess.\p"
	.string "CHARLES: Don't look at the lights for\n"
	.string "too long. Each one of them is somebody.$"

StrikesRoundRoom_Text_Lights:
	.string "STRIKE: You've seen the wall? Go on.\n"
	.string "Look at it.$"

StrikesRoundRoom_Text_LightsWho:
	.string "STRIKE: That one's a boy in OCTAVIA who\n"
	.string "dreams about tomorrow. That one's an\l"
	.string "old woman in ZANDAHR. She hasn't needed\l"
	.string "an umbrella in forty years, and she's\l"
	.string "never asked herself why.\p"
	.string "STRIKE: They're all GIFTED. Most of\n"
	.string "them have no idea.$"

StrikesRoundRoom_Text_Map:
	.string "STRIKE: But HE hears them. He can't\n"
	.string "help it. So I ask, and he looks, and a\l"
	.string "light goes on.\p"
	.string "STRIKE: Four hundred and six so far. My\n"
	.string "employer calls it a MAP.$"

StrikesRoundRoom_Text_CharlesMap:
	.string "CHARLES: He doesn't ask, {PLAYER}.\n"
	.string "That's rather the trouble.$"

StrikesRoundRoom_Text_WadeHi:
	.string "WADE: Hi, STRIKE! Remember me? You gave\n"
	.string "me this FACE! I've come to give you one\l"
	.string "BACK!$"

StrikesRoundRoom_Text_Sit:
	.string "STRIKE: WADE. Sit.$"

StrikesRoundRoom_Text_NotFair:
	.string "WADE: …Oh, that's not FAIR.\p"
	.string "WADE: I had a whole BIT.$"

StrikesRoundRoom_Text_GoodSoldier:
	.string "STRIKE: He was a good soldier. They all\n"
	.string "are, if you talk to them properly.$"

StrikesRoundRoom_Text_YouNext:
	.string "STRIKE: I could say it to you, too. One\n"
	.string "word. But then I'd never know how good\l"
	.string "you are, and I do like to know what I'm\l"
	.string "buying.\p"
	.string "STRIKE: So let's find out.$"

StrikesRoundRoom_Text_StrikeAgain:
	.string "STRIKE: Back again? Nobody even had to\n"
	.string "tell you to.\p"
	.string "STRIKE: WADE. Sit.\p"
	.string "WADE: I hadn't even STARTED!$"

StrikesRoundRoom_Text_Ready:
	.string "STRIKE: Let's see if you've learned\n"
	.string "anything. It is a school.$"

StrikesRoundRoom_Text_StrikeDefeat:
	.string "STRIKE: …Good. That's very good.$"

StrikesRoundRoom_Text_VeryGood:
	.string "STRIKE: He was right about you. You'd\n"
	.string "be worth ten of them.$"

StrikesRoundRoom_Text_StandStill:
	.string "STRIKE: STAND STILL.$"

StrikesRoundRoom_Text_YourLegs:
	.string "Your legs aren't listening to you.\n"
	.string "They're listening to him.\p"
	.string "Nobody in the room is moving.$"

StrikesRoundRoom_Text_OneMore:
	.string "STRIKE: CHARLES. One more, and then\n"
	.string "we're done for today. Look at this room.\p"
	.string "STRIKE: Tell me what {PLAYER} is.\p"
	.string "{NARRATOR}A light comes down out of the ceiling.$"

StrikesRoundRoom_Text_LightWade:
	.string "WADE: Yeah, yeah. FOUND me. I've got a\n"
	.string "card and everything.$"

StrikesRoundRoom_Text_LightYou:
	.string "It stops over you.\p"
	.string "It looks at you for a long time.\p"
	.string "… … …\p"
	.string "It goes on.$"

StrikesRoundRoom_Text_Broken:
	.string "STRIKE: …It's stuck.\p"
	.string "STRIKE: CHARLES. Your machine's broken.$"

StrikesRoundRoom_Text_CharlesNever:
	.string "CHARLES: It has been wrong about a\n"
	.string "great many things. It has never been\l"
	.string "wrong about that.$"

StrikesRoundRoom_Text_EverSaidNo:
	.string "CHARLES: Think, STRIKE. All those men.\n"
	.string "All those orders. Did anybody ever say\l"
	.string "NO to you?\p"
	.string "CHARLES: Your teachers? Your mother?\p"
	.string "CHARLES: You thought that they were\n"
	.string "afraid of you. They weren't even that.\l"
	.string "They just… did it.\p"
	.string "CHARLES: You hunted them all your life.\n"
	.string "You could have come to me when you\l"
	.string "were nine.$"

StrikesRoundRoom_Text_TurnItOff:
	.string "STRIKE: Turn it off.$"

StrikesRoundRoom_Text_TURNITOFF:
	.string "STRIKE: {HUGE}TURN IT OFF!$"

StrikesRoundRoom_Text_EverybodyDid:
	.string "And everybody in the building does\n"
	.string "exactly as they're told.$"

StrikesRoundRoom_Text_ThankYou:
	.string "CHARLES: Thank you. I'd been hoping\n"
	.string "that you would say that.$"

StrikesRoundRoom_Text_CharlesHush:
	.string "CHARLES: And now, my boy… hush.$"

StrikesRoundRoom_Text_NoVoice:
	.string "STRIKE opens his mouth.\p"
	.string "… … …\p"
	.string "There's nothing in it.$"

StrikesRoundRoom_Text_LoganWall:
	.string "LOGAN: Sorry I'm late. There was a wall.$"

StrikesRoundRoom_Text_LoganKids:
	.string "LOGAN: STRIKE. You took my kids.$"

StrikesRoundRoom_Text_LoganWhat:
	.string "LOGAN: What's that? Speak up.$"

StrikesRoundRoom_Text_Captain1:
	.string "???: That'll do, son.$"

StrikesRoundRoom_Text_Cereal:
	.string "WADE: Is that… {PLAYER}. {PLAYER}!\n"
	.string "That's the man on the CEREAL!$"

StrikesRoundRoom_Text_Captain2:
	.string "CAPTAIN: Sorry about the noise.\n"
	.string "Somebody had left a hole in the wall, so\l"
	.string "I let myself in.\p"
	.string "CAPTAIN: I'm from BROOKLET TOWN, same\n"
	.string "as you. They've still got my picture up?\l"
	.string "I always hated that picture.$"

StrikesRoundRoom_Text_LoganKnew:
	.string "LOGAN: I knew you. That was a long, long\n"
	.string "time ago.\p"
	.string "LOGAN: You're supposed to be dead.\p"
	.string "CAPTAIN: I've heard that. I slept in.$"

StrikesRoundRoom_Text_StrikeLooks:
	.string "STRIKE looks at the CAPTAIN.\p"
	.string "All of the colour goes out of his face.\n"
	.string "He reaches for you. He's trying to say\l"
	.string "something.\p"
	.string "… … …\p"
	.string "There's nothing there.$"

StrikesRoundRoom_Text_Captain3:
	.string "CAPTAIN: Easy. Easy, now. I'll see to\n"
	.string "him. He'll tell us everything, once he's\l"
	.string "got his voice back.\p"
	.string "CAPTAIN: You did a good thing today,\n"
	.string "{PLAYER}. Take those kids home.$"

StrikesRoundRoom_Text_CharlesQuiet:
	.string "CHARLES: … … …\p"
	.string "CHARLES: How very odd.\p"
	.string "CHARLES: No. It's nothing. I'm tired.\n"
	.string "It'll keep until after breakfast.$"

StrikesRoundRoom_Text_LoganHome:
	.string "LOGAN: Come on, CHUCK. I brought the\n"
	.string "good wheels.$"

StrikesRoundRoom_Text_WadeUp:
	.string "WADE: Can somebody tell me to stand UP?$"

StrikesRoundRoom_Text_Machine:
	.string "The machine is dark. The lights are all\n"
	.string "still out there, somewhere. Nobody is\l"
	.string "counting them.$"
