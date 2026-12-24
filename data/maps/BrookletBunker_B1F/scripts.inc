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
	setflag FLAG_TEMP_12 @ the CAPTAIN and JAMES
	setflag FLAG_TEMP_13 @ the shield in the locker
	call_if_lt VAR_POST_GAME_STATE, 5, BrookletBunker_B1F_EventScript_ItIsDark
	call_if_ge VAR_POST_GAME_STATE, 8, BrookletBunker_B1F_EventScript_HeadquartersNow
	call_if_ge VAR_POST_GAME_STATE, 13, Napkin_EventScript_SetUp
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
	map_script_2 VAR_TEMP_2, 1, Napkin_EventScript_Scene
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
	goto_if_ge VAR_POST_GAME_STATE, 16, Napkin_EventScript_GuideAfter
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
	goto_if_ge VAR_POST_GAME_STATE, 30, Victor_EventScript_Board
	goto_if_ge VAR_POST_GAME_STATE, 28, Conqueror_EventScript_Board
	goto_if_ge VAR_POST_GAME_STATE, 25, Void_EventScript_Board
	goto_if_ge VAR_POST_GAME_STATE, 23, Nate_EventScript_Board
	goto_if_ge VAR_POST_GAME_STATE, 22, Arena_EventScript_Board
	goto_if_ge VAR_POST_GAME_STATE, 21, Clock_EventScript_Board
	goto_if_ge VAR_POST_GAME_STATE, 20, Tomb_EventScript_Board
	goto_if_ge VAR_POST_GAME_STATE, 18, Wilson_EventScript_BoardAfter
	goto_if_set FLAG_GOT_LEADERS_CREST, Wilson_EventScript_BoardCity
	goto_if_ge VAR_POST_GAME_STATE, 16, Napkin_EventScript_BoardAfter
	goto_if_ge VAR_POST_GAME_STATE, 13, Napkin_EventScript_BoardParty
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
	goto_if_ge VAR_POST_GAME_STATE, 16, Napkin_EventScript_PhotoAfter
	msgbox BrookletBunker_B1F_Text_Photo, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_Locker::
	goto_if_ge VAR_POST_GAME_STATE, 16, Napkin_EventScript_LockerAfter
	msgbox BrookletBunker_B1F_Text_Locker, MSGBOX_SIGN
	end

BrookletBunker_B1F_EventScript_OpenLocker::
	goto_if_ge VAR_POST_GAME_STATE, 16, Napkin_EventScript_OpenLockerAfter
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

@ ==== THE CAPTAIN: everything from here on is written by scripts/post/part4/install.py
Napkin_EventScript_SetUp::
	setflag FLAG_TEMP_15
	call_if_ge VAR_POST_GAME_STATE, 16, Abyss_EventScript_Bunker_PipIsHere
	call_if_lt VAR_POST_GAME_STATE, 16, Napkin_EventScript_GuideIsBusy
	goto_if_ne VAR_POST_GAME_STATE, 14, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_12
	call_if_set FLAG_CAPTAIN_SHOWED_HIS_FACE, Napkin_EventScript_ShieldInTheLocker
	call_if_set FLAG_FACING_THE_CAPTAIN, Napkin_EventScript_SceneFirst
	goto_if_set FLAG_TEMP_14, Common_EventScript_NopReturn
	setobjectmovementtype LOCALID_BUNKER_CAPTAIN, MOVEMENT_TYPE_FACE_DOWN
	return

Napkin_EventScript_GuideIsBusy::
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_TEMP_11
	return

Napkin_EventScript_ShieldInTheLocker::
	clearflag FLAG_TEMP_13
	return

Napkin_EventScript_SceneFirst::
	clearflag FLAG_FACING_THE_CAPTAIN
	setvar VAR_TEMP_2, 1
	setflag FLAG_TEMP_14
	savebgm MUS_NONE
	return

Napkin_EventScript_Scene::
	lockall
	setvar VAR_TEMP_2, 0
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	goto_if_set FLAG_CAPTAIN_SHOWED_HIS_FACE, Napkin_EventScript_SecondTime
	delay 50
	msgbox Napkin_Text_Smaller, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Napkin_Text_Before, MSGBOX_DEFAULT
	closemessage
	delay 40
	clearflag FLAG_TEMP_13
	playse SE_M_STRENGTH
	addobject LOCALID_BUNKER_SHIELD
	delay 30
	applymovement LOCALID_BUNKER_CAPTAIN, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BUNKER_CAPTAIN
	msgbox Napkin_Text_Shield, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	msgbox Napkin_Text_WhichOne, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	msgbox Napkin_Text_Arnim, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_BUNKER_JAMES, Common_Movement_ExclamationMark
	waitmovement LOCALID_BUNKER_JAMES
	msgbox Napkin_Text_JamesArnim, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Napkin_Text_Schmidt, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Napkin_Text_Napkin, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Napkin_Text_Orders, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_BUNKER_JAMES, Napkin_EventScript_M_Hop
	waitmovement LOCALID_BUNKER_JAMES
	msgbox Napkin_Text_JamesArm, MSGBOX_DEFAULT
	closemessage
	msgbox Napkin_Text_Soldier, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_BUNKER_JAMES, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BUNKER_JAMES
	msgbox Napkin_Text_Stops, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_BUNKER_CAPTAIN, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BUNKER_CAPTAIN
	setflag FLAG_CAPTAIN_SHOWED_HIS_FACE
	msgbox Napkin_Text_Offer, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Napkin_EventScript_SaidYes
	call_if_eq VAR_RESULT, NO, Napkin_EventScript_SaidNo
	msgbox Napkin_Text_Cereal, MSGBOX_DEFAULT
	goto Napkin_EventScript_Fight

Napkin_EventScript_SaidYes::
	msgbox Napkin_Text_SaidYes, MSGBOX_DEFAULT
	return

Napkin_EventScript_SaidNo::
	msgbox Napkin_Text_SaidNo, MSGBOX_DEFAULT
	return

Napkin_EventScript_SecondTime::
	applymovement LOCALID_BUNKER_CAPTAIN, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_BUNKER_JAMES, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_BUNKER_CAPTAIN
	waitmovement LOCALID_BUNKER_JAMES
	waitmovement LOCALID_PLAYER
	delay 20
Napkin_EventScript_Fight::
	closemessage
	trainerbattle_no_intro TRAINER_CAPTAIN_GRANT, Napkin_Text_Defeat
	lockall
	fadeoutbgm 1
	setflag FLAG_BEAT_THE_CAPTAIN
	delay 40
	msgbox Napkin_Text_Take, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_BUNKER_JAMES, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BUNKER_JAMES
	msgbox Napkin_Text_Dots, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Napkin_Text_SoldierTwo, MSGBOX_DEFAULT
	closemessage
	delay 80
	applymovement LOCALID_BUNKER_JAMES, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BUNKER_JAMES
	waitmovement LOCALID_PLAYER
	msgbox Napkin_Text_Poster, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Napkin_Text_NoSir, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BUNKER_JAMES, Napkin_EventScript_M_Step
	waitmovement LOCALID_BUNKER_JAMES
	msgbox Napkin_Text_TakesIt, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRENGTH
	removeobject LOCALID_BUNKER_SHIELD
	delay 40
	msgbox Napkin_Text_Tin, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Napkin_Text_Doesnt, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_PC_ON
	delay 40
	playse SE_PIN
	applymovement LOCALID_BUNKER_CAPTAIN, Common_Movement_ExclamationMark
	applymovement LOCALID_BUNKER_JAMES, Common_Movement_ExclamationMark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement LOCALID_BUNKER_CAPTAIN
	waitmovement LOCALID_BUNKER_JAMES
	waitmovement LOCALID_PLAYER
	msgbox Napkin_Text_Speaker, MSGBOX_DEFAULT
	closemessage
	delay 80
	applymovement LOCALID_BUNKER_CAPTAIN, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BUNKER_CAPTAIN
	msgbox Napkin_Text_Smiling, MSGBOX_DEFAULT
	closemessage
	delay 60
	fadescreen FADE_TO_BLACK
	setvar VAR_POST_GAME_STATE, 15
	delay 30
	playse SE_EXIT
	delay 40
	warpsilent MAP_LITTLEROOT_TOWN, 7, 17
	waitstate
	end

@ you lost, and you came back down the ladder by yourself
Napkin_EventScript_Again::
	lock
	faceplayer
	msgbox Napkin_Text_Wait, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Napkin_EventScript_NotYet
	closemessage
	setflag FLAG_FACING_THE_CAPTAIN
	fadescreen FADE_TO_BLACK
	warpsilent MAP_BROOKLET_BUNKER_B1F, 18, 5
	waitstate
	end

Napkin_EventScript_NotYet::
	msgbox Napkin_Text_WaitNo, MSGBOX_DEFAULT
	release
	end

Napkin_EventScript_JamesStuck::
	msgbox Napkin_Text_JamesStuck, MSGBOX_SIGN
	end

Napkin_EventScript_PhotoAfter::
	msgbox Napkin_Text_PhotoAfter, MSGBOX_SIGN
	end

Napkin_EventScript_LockerAfter::
	msgbox Napkin_Text_LockerAfter, MSGBOX_SIGN
	end

Napkin_EventScript_OpenLockerAfter::
	msgbox Napkin_Text_OpenLockerAfter, MSGBOX_SIGN
	end

Napkin_EventScript_BoardParty::
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Abyss_EventScript_Bunker_Board
	msgbox Napkin_Text_BoardParty, MSGBOX_SIGN
	end

Napkin_EventScript_BoardAfter::
	msgbox Napkin_Text_BoardAfter, MSGBOX_SIGN
	end

Napkin_EventScript_GuideAfter::
	lock
	faceplayer
	msgbox Napkin_Text_GuideAfter, MSGBOX_DEFAULT
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox BrookletBunker_B1F_Text_GuideHealed, MSGBOX_DEFAULT
	release
	end

Napkin_EventScript_M_Hop:
	jump_in_place_right
	step_end

Napkin_EventScript_M_Step:
	walk_right
	step_end

Napkin_Text_Smaller:
	.string "CAPTAIN: Huh. It's smaller than I\n"
	.string "remember.$"

Napkin_Text_Before:
	.string "JAMES: You've been down here BEFORE?$"

Napkin_Text_Shield:
	.string "He takes the shield off his back, and\n"
	.string "leans it in the big locker.\p"
	.string "It fits the mark in the paint. It fits it\n"
	.string "exactly.$"

Napkin_Text_WhichOne:
	.string "JAMES: …{PLAYER}. How did he know which\n"
	.string "one?\p"
	.string "JAMES: On the phone. You said…$"

Napkin_Text_Arnim:
	.string "CAPTAIN: And ARNIM kept my bed made.\n"
	.string "Fifty-one years! He always was a\l"
	.string "softie.\p"
	.string "CAPTAIN: You left a puddle on that\n"
	.string "ship, {PLAYER}. ASP mopped right round\l"
	.string "it. I do like a person who thinks.$"

Napkin_Text_JamesArnim:
	.string "JAMES: …ARNIM?$"

Napkin_Text_Schmidt:
	.string "CAPTAIN: You met SCHMIDT, didn't you?\n"
	.string "Do you know what was wrong with\l"
	.string "SCHMIDT? He had a face for SCARING\l"
	.string "people.\p"
	.string "CAPTAIN: Scare them, and they hide.\n"
	.string "Then you've got to go and look for\l"
	.string "them. It's so much WORK.\p"
	.string "CAPTAIN: Me? I've got a face for cereal\n"
	.string "boxes.$"

Napkin_Text_Napkin:
	.string "CAPTAIN: There never was a war hero,\n"
	.string "{PLAYER}. There was a photographer, and\l"
	.string "a very good tailor. ABYSS drew me on a\l"
	.string "NAPKIN.\p"
	.string "CAPTAIN: And BROOKLET TOWN baked me a\n"
	.string "cake.$"

Napkin_Text_Orders:
	.string "CAPTAIN: Poor STRIKE had to SAY it.\n"
	.string "SIT. STAND STILL. I've never given an\l"
	.string "order in my life. I smile, and people\l"
	.string "hand me their keys.$"

Napkin_Text_JamesArm:
	.string "JAMES: The chair. My ARM. That was YOU!\n"
	.string "You're the one who…$"

Napkin_Text_Soldier:
	.string "CAPTAIN: Easy, soldier.$"

Napkin_Text_Stops:
	.string "JAMES's arm stops humming. So does\n"
	.string "JAMES.$"

Napkin_Text_Offer:
	.string "CAPTAIN: So here's my idea. You've got\n"
	.string "six stones, and a whole country that\l"
	.string "trusts you. I've got the smile. Nobody\l"
	.string "would ever have to be scared again.\l"
	.string "They wouldn't even NOTICE.\p"
	.string "CAPTAIN: What do you say?$"

Napkin_Text_SaidYes:
	.string "CAPTAIN: …No. You're being polite. I can\n"
	.string "always tell. I've been polite for\l"
	.string "fifty-one years.$"

Napkin_Text_SaidNo:
	.string "CAPTAIN: No. Of course not. You're the\n"
	.string "real thing. I ought to know. I've played\l"
	.string "one for long enough.$"

Napkin_Text_Cereal:
	.string "CAPTAIN: You told them the truth, and\n"
	.string "they cut me another slice. Nobody up\l"
	.string "there will ever believe you.\p"
	.string "CAPTAIN: I'm on the CEREAL.$"

Napkin_Text_Wait:
	.string "He's still smiling.\p"
	.string "CAPTAIN: Back already? Good for you.\n"
	.string "That's just what I would have done, if I\l"
	.string "were me.\p"
	.string "CAPTAIN: Shall we?$"

Napkin_Text_WaitNo:
	.string "CAPTAIN: Take your time. They're\n"
	.string "keeping me some cake.$"

Napkin_Text_JamesStuck:
	.string "JAMES stands there with his arms at his\n"
	.string "sides. He isn't blinking.$"

Napkin_Text_Defeat:
	.string "CAPTAIN: Well, look at that. The real\n"
	.string "thing.$"

Napkin_Text_Take:
	.string "CAPTAIN: Soldier. Take those POKé\n"
	.string "BALLS away from {PLAYER}.$"

Napkin_Text_Dots:
	.string "JAMES: … … …$"

Napkin_Text_SoldierTwo:
	.string "CAPTAIN: Soldier.$"

Napkin_Text_Poster:
	.string "JAMES: I had your poster over my bed.\p"
	.string "JAMES: When it got really bad, I used to\n"
	.string "look at it. I used to think, what would\l"
	.string "HE do?\p"
	.string "JAMES: And then I'd go and do it.\p"
	.string "… … …\p"
	.string "JAMES: So all of that was ME. You\n"
	.string "weren't even THERE.$"

Napkin_Text_NoSir:
	.string "JAMES: So no. SIR.$"

Napkin_Text_TakesIt:
	.string "JAMES reaches past him, and takes the\n"
	.string "shield out of the locker.$"

Napkin_Text_Tin:
	.string "JAMES: …It doesn't weigh anything. It's\n"
	.string "TIN.$"

Napkin_Text_Doesnt:
	.string "CAPTAIN: It doesn't matter, son. I'll\n"
	.string "climb up that ladder, and I'll smile. And\l"
	.string "they'll all ask me what you two did to\l"
	.string "me.$"

Napkin_Text_Speaker:
	.string "SPEAKER: …Yo. {PLAYER}?\p"
	.string "SPEAKER: I was trying to put the MUSIC\n"
	.string "on. So I pressed the big red one.\p"
	.string "… … …\p"
	.string "SPEAKER: I think that the whole town\n"
	.string "just heard that. I think that they\l"
	.string "heard it all from the bit about the\l"
	.string "NAPKIN.$"

Napkin_Text_Smiling:
	.string "The CAPTAIN is still smiling. He has\n"
	.string "forgotten to stop.$"

Napkin_Text_PhotoAfter:
	.string "An old photo of soldiers, all grinning.\p"
	.string "Somebody has cleaned it. The smallest\n"
	.string "one, in the middle, is holding something\l"
	.string "round.\p"
	.string "It's a tray. There are teacups on it.$"

Napkin_Text_LockerAfter:
	.string "A big locker. A tin tray is leaning in it.\n"
	.string "There are crumbs on it.$"

Napkin_Text_OpenLockerAfter:
	.string "It still says “CAPT”. Somebody has\n"
	.string "crossed that out, and written “JAMES”\l"
	.string "in crayon.$"

Napkin_Text_BoardParty:
	.string "MISSIONS. There's a new card, with a\n"
	.string "balloon on it.\p"
	.string "“BROOKLET TOWN. PARTY! Outside! NOW!\n"
	.string "He's come HOME!”$"

Napkin_Text_BoardAfter:
	.string "MISSIONS. The card with the balloon has\n"
	.string "a green tick on it, and some icing.\p"
	.string "There's a new one. All it says is “V?”.$"

Napkin_Text_GuideAfter:
	.string "GUIDE: Yo! I found the button for the\n"
	.string "MUSIC! It's the little green one.\p"
	.string "GUIDE: I like the red one better.$"
