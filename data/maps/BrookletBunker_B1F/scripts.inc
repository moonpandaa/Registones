@ Registones: the bunker under DR. RICHARDS's lab, upper floor. The states of VAR_POST_GAME_STATE are in src/post_game.c.
@ Made by scripts/post/bunker/story2.py
BrookletBunker_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BrookletBunker_B1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, BrookletBunker_B1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BrookletBunker_B1F_OnFrame
	.byte 0

BrookletBunker_B1F_OnLoad:
	call_if_lt VAR_POST_GAME_STATE, 5, BrookletBunker_B1F_EventScript_LightsAreOff
	call_if_ge VAR_POST_GAME_STATE, 8, BrookletBunker_B1F_EventScript_HangTheBoard
	end

BrookletBunker_B1F_EventScript_LightsAreOff::
	setvar VAR_0x8004, BUNKER_BLOCKS_LIGHTS_OFF
	special SetBunkerBlocks
	return

BrookletBunker_B1F_EventScript_HangTheBoard::
	setvar VAR_0x8004, BUNKER_BLOCKS_MISSION_BOARD
	special SetBunkerBlocks
	return

BrookletBunker_B1F_OnTransition:
	setflag FLAG_TEMP_11 @ the gym guide
	call_if_lt VAR_POST_GAME_STATE, 5, BrookletBunker_B1F_EventScript_ItIsDark
	call_if_ge VAR_POST_GAME_STATE, 8, BrookletBunker_B1F_EventScript_HeadquartersNow
	end

BrookletBunker_B1F_EventScript_ItIsDark::
	setflashlevel 4
	return

BrookletBunker_B1F_EventScript_HeadquartersNow::
	clearflag FLAG_TEMP_11
	savebgm MUS_BIRCH_LAB
	return

BrookletBunker_B1F_OnFrame:
	map_script_2 VAR_TEMP_1, 0, BrookletBunker_B1F_EventScript_JamesClimbsDown
	.2byte 0

@ JAMES comes along from the hatch to the last room
BrookletBunker_B1F_EventScript_JamesClimbsDown::
	setvar VAR_TEMP_1, 1
	goto_if_ge VAR_POST_GAME_STATE, 7, BrookletBunker_B1F_EventScript_NobodyFollows
	checkfollowernpc
	goto_if_eq VAR_RESULT, TRUE, BrookletBunker_B1F_EventScript_NobodyFollows
	lockall
	switch VAR_STARTER_MON
	case 0, BrookletBunker_B1F_EventScript_Create0
	case 1, BrookletBunker_B1F_EventScript_Create1
	case 2, BrookletBunker_B1F_EventScript_Create2
	releaseall
	end

BrookletBunker_B1F_EventScript_NobodyFollows::
	end

BrookletBunker_B1F_EventScript_Create0::
	createfollowernpc OBJ_EVENT_GFX_JAMES, FNPC_WHITE_OUT, 0, PARTNER_JAMES_BUNKER_ARMAROUGE
	goto BrookletBunker_B1F_EventScript_RightBehindYou
	end

BrookletBunker_B1F_EventScript_Create1::
	createfollowernpc OBJ_EVENT_GFX_JAMES, FNPC_WHITE_OUT, 0, PARTNER_JAMES_BUNKER_EMPOLEON
	goto BrookletBunker_B1F_EventScript_RightBehindYou
	end

BrookletBunker_B1F_EventScript_Create2::
	createfollowernpc OBJ_EVENT_GFX_JAMES, FNPC_WHITE_OUT, 0, PARTNER_JAMES_BUNKER_CHESNAUGHT
	goto BrookletBunker_B1F_EventScript_RightBehindYou
	end

BrookletBunker_B1F_EventScript_RightBehindYou::
	playse SE_EXIT
	delay 20
	call_if_eq VAR_POST_GAME_STATE, 4, BrookletBunker_B1F_EventScript_WhyIsItDark
	call_if_ge VAR_POST_GAME_STATE, 5, BrookletBunker_B1F_EventScript_BackAgain
	releaseall
	end

BrookletBunker_B1F_EventScript_WhyIsItDark::
	msgbox BrookletBunker_B1F_Text_WhyIsItDark, MSGBOX_DEFAULT
	return

BrookletBunker_B1F_EventScript_BackAgain::
	msgbox BrookletBunker_B1F_Text_BackAgain, MSGBOX_DEFAULT
	return

@ ---- talk to JAMES while he walks with you, on any floor. See GetFollowerNPCScriptPointer
BrookletBunker_EventScript_JamesFollows::
	lock
	facefollowernpc
	switch VAR_POST_GAME_STATE
	case 4, BrookletBunker_B1F_EventScript_JamesInTheDark
	case 5, BrookletBunker_B1F_EventScript_JamesArmHums
	msgbox BrookletBunker_B1F_Text_JamesIsOkay, MSGBOX_YESNO
	goto BrookletBunker_B1F_EventScript_Breather
	end

BrookletBunker_B1F_EventScript_JamesInTheDark::
	msgbox BrookletBunker_B1F_Text_JamesInTheDark, MSGBOX_YESNO
	goto BrookletBunker_B1F_EventScript_Breather
	end

BrookletBunker_B1F_EventScript_JamesArmHums::
	msgbox BrookletBunker_B1F_Text_JamesArmHums, MSGBOX_YESNO
	goto BrookletBunker_B1F_EventScript_Breather
	end

BrookletBunker_B1F_EventScript_Breather::
	goto_if_eq VAR_RESULT, NO, BrookletBunker_B1F_EventScript_NoBreather
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox BrookletBunker_B1F_Text_AllBetter, MSGBOX_DEFAULT
	release
	end

BrookletBunker_B1F_EventScript_NoBreather::
	msgbox BrookletBunker_B1F_Text_ToughGuy, MSGBOX_DEFAULT
	release
	end

@ ---- the lights
BrookletBunker_B1F_EventScript_Electrode::
	lockall
	msgbox BrookletBunker_B1F_Text_PluggedIn, MSGBOX_DEFAULT
	msgbox BrookletBunker_B1F_Text_YoursNotMine, MSGBOX_DEFAULT
	msgbox BrookletBunker_B1F_Text_Unplug, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BrookletBunker_B1F_EventScript_LetItSleep
	closemessage
	playse SE_SWITCH
	delay 20
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_BUNKER_ELECTRODE, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	waitmoncry
	setwildbattle SPECIES_ELECTRODE, 70
	@ No EXPLOSION in here. It has manners
	createmon 1, 0, SPECIES_ELECTRODE, 70, move1=MOVE_DISCHARGE, move2=MOVE_FOUL_PLAY, move3=MOVE_SWIFT, move4=MOVE_THUNDER_WAVE
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setflag FLAG_HIDE_BUNKER_ELECTRODE
	removeobject LOCALID_BUNKER_ELECTRODE
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, BrookletBunker_B1F_EventScript_ItRollsAway
	msgbox BrookletBunker_B1F_Text_PlugTheCableIn, MSGBOX_DEFAULT
	releaseall
	end

BrookletBunker_B1F_EventScript_ItRollsAway::
	msgbox BrookletBunker_B1F_Text_ItRollsAway, MSGBOX_DEFAULT
	return

BrookletBunker_B1F_EventScript_LetItSleep::
	msgbox BrookletBunker_B1F_Text_LetItSleep, MSGBOX_DEFAULT
	releaseall
	end

BrookletBunker_B1F_EventScript_Lever::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 5, BrookletBunker_B1F_EventScript_LeverIsUp
	goto_if_unset FLAG_HIDE_BUNKER_ELECTRODE, BrookletBunker_B1F_EventScript_LeverIsDead
	msgbox BrookletBunker_B1F_Text_PullTheLever, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BrookletBunker_B1F_EventScript_LeaveTheLever
	closemessage
	playse SE_CLICK
	delay 50
	setvar VAR_0x8004, BUNKER_BLOCKS_LIGHTS_ON
	special SetBunkerBlocks
	special DrawWholeMapView
	playse SE_PC_ON
	animateflash 0
	setflashlevel 0
	delay 40
	playse SE_TRUCK_DOOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox BrookletBunker_B1F_Text_AShutterRollsUp, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_PC_LOGIN
	delay 30
	msgbox BrookletBunker_B1F_Text_Ah, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox BrookletBunker_B1F_Text_ElectricityBill, MSGBOX_DEFAULT
	facefollowernpc
	msgbox BrookletBunker_B1F_Text_DidTheCeiling, MSGBOX_DEFAULT
	setvar VAR_POST_GAME_STATE, 5
	releaseall
	end

BrookletBunker_B1F_EventScript_LeverIsUp::
	msgbox BrookletBunker_B1F_Text_LeverIsUp, MSGBOX_DEFAULT
	releaseall
	end

BrookletBunker_B1F_EventScript_LeverIsDead::
	msgbox BrookletBunker_B1F_Text_LeverIsDead, MSGBOX_DEFAULT
	releaseall
	end

BrookletBunker_B1F_EventScript_LeaveTheLever::
	releaseall
	end

@ ---- headquarters
BrookletBunker_B1F_EventScript_GymGuide::
	lock
	faceplayer
	msgbox BrookletBunker_B1F_Text_GymGuide, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BrookletBunker_B1F_EventScript_GuideWaves
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox BrookletBunker_B1F_Text_GuideHealed, MSGBOX_DEFAULT
	release
	end

BrookletBunker_B1F_EventScript_GuideWaves::
	msgbox BrookletBunker_B1F_Text_GuideWaves, MSGBOX_DEFAULT
	release
	end

BrookletBunker_B1F_EventScript_NorthWall::
	goto_if_ge VAR_POST_GAME_STATE, 8, BrookletBunker_B1F_EventScript_Board
	msgbox BrookletBunker_B1F_Text_LaprasPoster, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_BoardOnly::
	goto_if_ge VAR_POST_GAME_STATE, 8, BrookletBunker_B1F_EventScript_Board
	end

BrookletBunker_B1F_EventScript_Board::
	goto_if_ge VAR_POST_GAME_STATE, 13, BrookletBunker_B1F_EventScript_BoardAfterSalem
	msgbox BrookletBunker_B1F_Text_Board, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_Computer::
	goto_if_ge VAR_POST_GAME_STATE, 7, BrookletBunker_B1F_EventScript_ComputerSleeps
	goto_if_ge VAR_POST_GAME_STATE, 5, BrookletBunker_B1F_EventScript_ComputerListens
BrookletBunker_B1F_EventScript_ComputerSleeps::
	msgbox BrookletBunker_B1F_Text_Computer, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_ComputerListens::
	msgbox BrookletBunker_B1F_Text_ComputerListens, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_Photo::
	msgbox BrookletBunker_B1F_Text_Photo, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_Locker::
	msgbox BrookletBunker_B1F_Text_Locker, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_OpenLocker::
	msgbox BrookletBunker_B1F_Text_OpenLocker, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_Bed::
	msgbox BrookletBunker_B1F_Text_Bed, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_MessyBed::
	msgbox BrookletBunker_B1F_Text_MessyBed, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_LernaPoster::
	msgbox BrookletBunker_B1F_Text_LernaPoster, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_Socket::
	msgbox BrookletBunker_B1F_Text_Socket, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_Map::
	msgbox BrookletBunker_B1F_Text_Map, MSGBOX_SIGN
	end

BrookletBunker_B1F_Text_Photo:
	.string "An old photo of soldiers, all grinning.\n"
	.string "“BROOKLET TOWN's finest.”\p"
	.string "The smallest one, in the middle, is\n"
	.string "holding something round. Somebody\l"
	.string "scratched out his face.$"


BrookletBunker_B1F_Text_Locker:
	.string "A big, empty locker. Something heavy\n"
	.string "and ROUND used to lean in here. It left\l"
	.string "a mark in the paint.$"


BrookletBunker_B1F_Text_OpenLocker:
	.string "The name on the locker is scratched\n"
	.string "off. All that's left is “CAPT”.$"


BrookletBunker_B1F_Text_Bed:
	.string "The bed is made. The blanket's so tight\n"
	.string "that you could bounce a coin on it.$"


BrookletBunker_B1F_Text_MessyBed:
	.string "Somebody got up in a hurry. By the look\n"
	.string "of the dust, it was a very long time ago.$"


BrookletBunker_B1F_Text_LernaPoster:
	.string "There's a DODUO on it. “KNOCK ONE HEAD\n"
	.string "DOWN, AND TWO MORE COME BACK. ABYSS.”\p"
	.string "It's glued over something older.$"


BrookletBunker_B1F_Text_Socket:
	.string "The cable's back in the wall, where it\n"
	.string "belongs.$"


BrookletBunker_B1F_Text_Map:
	.string "A map of TITAN, with eight pins in it.\n"
	.string "HIDEOUTS, LAIRS, STRONGHOLDS. The\l"
	.string "whole BLACKLIST.\p"
	.string "Every pin has a tiny flag, and every\n"
	.string "flag says “TWO”.$"


BrookletBunker_B1F_Text_WhyIsItDark:
	.string "JAMES: Right behind you! …It's dark. Why\n"
	.string "is it always DARK?$"


BrookletBunker_B1F_Text_BackAgain:
	.string "JAMES: Right behind you!$"


BrookletBunker_B1F_Text_JamesInTheDark:
	.string "JAMES: I can't see a THING. Is that\n"
	.string "you? Say something. …Say something\l"
	.string "ELSE.\p"
	.string "JAMES: Need a breather?$"


BrookletBunker_B1F_Text_JamesArmHums:
	.string "JAMES: My arm's humming. It never hums.\p"
	.string "JAMES: Need a breather?$"


BrookletBunker_B1F_Text_JamesIsOkay:
	.string "JAMES: I'm okay. Really. Let's go and\n"
	.string "switch somebody off.\p"
	.string "JAMES: Need a breather first?$"


BrookletBunker_B1F_Text_AllBetter:
	.string "JAMES: There. I've got about forty more\n"
	.string "of those.$"


BrookletBunker_B1F_Text_ToughGuy:
	.string "JAMES: Okay, tough guy.$"


BrookletBunker_B1F_Text_PluggedIn:
	.string "There's an ELECTRODE plugged into the\n"
	.string "wall. It's fast asleep.\p"
	.string "A cable runs from it to the big lever.\n"
	.string "Somebody was using it as a BATTERY.$"


BrookletBunker_B1F_Text_YoursNotMine:
	.string "JAMES: That's mean! …This one's yours,\n"
	.string "though. My arm's METAL.$"


BrookletBunker_B1F_Text_Unplug:
	.string "Pull the plug out?$"


BrookletBunker_B1F_Text_LetItSleep:
	.string "It mumbles, and a little spark goes up\n"
	.string "its nose.$"


BrookletBunker_B1F_Text_ItRollsAway:
	.string "The ELECTRODE looks around, and rolls\n"
	.string "off up the ladder, all by itself. You\l"
	.string "didn't know that they could do that.$"


BrookletBunker_B1F_Text_PlugTheCableIn:
	.string "You put the cable back in the wall.\p"
	.string "JAMES: Try the lever now!$"


BrookletBunker_B1F_Text_LeverIsDead:
	.string "It's a big lever. You pull it, and nothing\n"
	.string "happens. It isn't getting any power.$"


BrookletBunker_B1F_Text_PullTheLever:
	.string "The cable's in the wall. Pull the big\n"
	.string "lever?$"


BrookletBunker_B1F_Text_AShutterRollsUp:
	.string "The lights come on, one by one. Far off\n"
	.string "to the east, a shutter rolls up.$"


BrookletBunker_B1F_Text_Ah:
	.string "…Ah.$"


BrookletBunker_B1F_Text_ElectricityBill:
	.string "SPEAKER: Somebody paid the electricity\n"
	.string "bill. How kind.\p"
	.string "SPEAKER: Do come down. Wipe your feet.$"


BrookletBunker_B1F_Text_DidTheCeiling:
	.string "JAMES: …Did the CEILING just talk?$"


BrookletBunker_B1F_Text_LeverIsUp:
	.string "The lever's up. It's humming. It sounds\n"
	.string "pleased.$"


BrookletBunker_B1F_Text_GymGuide:
	.string "GUIDE: Yo! How's it going, CHAMPION\n"
	.string "{PLAYER}?\p"
	.string "GUIDE: Welcome to headquarters! The\n"
	.string "beds are free. Want to put your feet\l"
	.string "up?$"


BrookletBunker_B1F_Text_GuideHealed:
	.string "GUIDE: You look like a winner! I've said\n"
	.string "that to a lot of people. This time I\l"
	.string "mean it.$"


BrookletBunker_B1F_Text_GuideWaves:
	.string "GUIDE: Then keep an eye on the board!\n"
	.string "It's my best work.$"


BrookletBunker_B1F_Text_Board:
	.string "MISSIONS. One card is pinned to the\n"
	.string "board.\p"
	.string "“SALEM CITY. The school isn't answering\n"
	.string "its phone.”\p"
	.string "Under it, in different handwriting:\n"
	.string "“PLEASE HURRY. - BRUSE”$"


BrookletBunker_B1F_Text_LaprasPoster:
	.string "“LOOSE LIPS SINK LAPRAS.” There's a\n"
	.string "LAPRAS on it. It looks worried.$"


BrookletBunker_B1F_Text_Computer:
	.string "It's a computer. It's the size of a\n"
	.string "wardrobe. The tape isn't moving.$"


BrookletBunker_B1F_Text_ComputerListens:
	.string "The tape's turning, all by itself. It\n"
	.string "stops when you stop talking.$"

BrookletBunker_B1F_EventScript_BoardAfterSalem::
	msgbox BrookletBunker_B1F_Text_BoardAfterSalem, MSGBOX_SIGN
	end

BrookletBunker_B1F_Text_BoardAfterSalem:
	.string "MISSIONS. The card about SALEM CITY\n"
	.string "has a big green tick on it.\p"
	.string "Under it is a child's drawing of you,\n"
	.string "holding hands with a wall.\p"
	.string "There's no new card yet.$"


