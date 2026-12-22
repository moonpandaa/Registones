@ Registones: MAGNUS (Magneto). The floor is steel plates that he holds up. Each one holds you one time.
SootopolisCity_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SootopolisCity_Gym_1F_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_Gym_1F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, SootopolisCity_Gym_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_Gym_1F_OnTransition
	.byte 0

SootopolisCity_Gym_1F_OnTransition:
	setvar VAR_ICE_STEP_COUNT, 1
	call_if_set FLAG_BADGE08_GET, EisenCity_Gym_EventScript_AllStairsUp
	end

@ After you win, MAGNUS holds the floor and the stairs for you
EisenCity_Gym_EventScript_AllStairsUp::
	setvar VAR_ICE_STEP_COUNT, 68
	return

SootopolisCity_Gym_1F_OnResume:
	goto_if_set FLAG_BADGE08_GET, EisenCity_Gym_EventScript_FloorHolds
	setstepcallback STEP_CB_SOOTOPOLIS_ICE
	end

EisenCity_Gym_EventScript_FloorHolds::
	end

SootopolisCity_Gym_1F_OnLoad:
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special SetSootopolisGymCrackedIceMetatiles
	end

SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles::
	goto_if_lt VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_StopCheckingStairs  @ All stairs ice
	goto_if_lt VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_OpenFirstStairs
	goto_if_lt VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs
	setmetatile 8, 4, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 5, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstAndSecondStairs::
	setmetatile 8, 10, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 11, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_OpenFirstStairs::
	setmetatile 8, 15, METATILE_SootopolisGym_Stairs, FALSE
	setmetatile 8, 16, METATILE_SootopolisGym_Stairs, FALSE
SootopolisCity_Gym_1F_EventScript_StopCheckingStairs::
	return

SootopolisCity_Gym_1F_OnFrame:
	map_script_2 VAR_ICE_STEP_COUNT, 8, SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs
	map_script_2 VAR_ICE_STEP_COUNT, 28, SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs
	map_script_2 VAR_ICE_STEP_COUNT, 67, SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs
	map_script_2 VAR_ICE_STEP_COUNT, 0, SootopolisCity_Gym_1F_EventScript_FallThroughIce
	.2byte 0

SootopolisCity_Gym_1F_EventScript_UnlockFirstStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_UNLOCK
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockSecondStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_UNLOCK
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_UnlockThirdStairs::
	addvar VAR_ICE_STEP_COUNT, 1
	delay 40
	playse SE_UNLOCK
	call SootopolisCity_Gym_1F_EventScript_CheckSetStairMetatiles
	special DrawWholeMapView
	end

SootopolisCity_Gym_1F_EventScript_FallThroughIce::
	lockall
	delay 20
	applymovement LOCALID_PLAYER, SootopolisCity_Gym_1F_Movement_FallThroughIce
	waitmovement 0
	playse SE_FALL
	delay 60
	warphole MAP_SOOTOPOLIS_CITY_GYM_B1F
	waitstate
	end

SootopolisCity_Gym_1F_Movement_FallThroughIce:
	set_invisible
	step_end

EisenCity_Gym_EventScript_Magnus::
	lock
	faceplayer
	goto_if_set FLAG_BADGE08_GET, EisenCity_Gym_EventScript_MagnusPostBattle
	msgbox EisenCity_Gym_Text_MagnusFloor, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_HARDEN
	delay 30
	msgbox EisenCity_Gym_Text_MagnusCoin, MSGBOX_DEFAULT
	msgbox EisenCity_Gym_Text_MagnusSchmidt, MSGBOX_DEFAULT
	msgbox EisenCity_Gym_Text_MagnusNoRule, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JUAN_1, EisenCity_Gym_Text_MagnusDefeat
	fadeoutbgm 1
	msgbox EisenCity_Gym_Text_MagnusLost, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadeinbgm 1
	msgbox EisenCity_Gym_Text_MagnusTakesHelmetOff, MSGBOX_DEFAULT
	giveitem ITEM_MAGNUS_HELMET
	message EisenCity_Gym_Text_ReceivedHelmet
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_BADGE08_GET
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	setvar VAR_SOOTOPOLIS_CITY_STATE, 6
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setvar VAR_0x8008, 8
	call Common_EventScript_SetGymTrainers
	msgbox EisenCity_Gym_Text_ExplainHelmet, MSGBOX_DEFAULT
	msgbox EisenCity_Gym_Text_ElevenHelmets, MSGBOX_DEFAULT
	call EisenCity_Gym_EventScript_GiveFlashCannon
	msgbox EisenCity_Gym_Text_MagnusFloorWillHold, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	setstepcallback STEP_CB_DUMMY
	special MendMagnusFloor
	delay 40
	msgbox EisenCity_Gym_Text_MagnusTellSchmidt, MSGBOX_DEFAULT
	release
	end

EisenCity_Gym_EventScript_GiveFlashCannon::
	giveitem ITEM_TM_FLASH_CANNON
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox EisenCity_Gym_Text_ExplainFlashCannon, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_WATER_PULSE
	return

EisenCity_Gym_EventScript_MagnusPostBattle::
	call_if_unset FLAG_RECEIVED_TM_WATER_PULSE, EisenCity_Gym_EventScript_GiveFlashCannon
	msgbox EisenCity_Gym_Text_MagnusPostBattle, MSGBOX_DEFAULT
	release
	end

EisenCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SOOTOPOLIS_GYM, EisenCity_Gym_EventScript_GymGuidePostVictory
	msgbox EisenCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

EisenCity_Gym_EventScript_GymGuidePostVictory::
	msgbox EisenCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Gym_1F_EventScript_LeftGymStatue::
SootopolisCity_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE08_GET, EisenCity_Gym_EventScript_GymStatueCertified
	msgbox EisenCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Gym_EventScript_GymStatueCertified::
	msgbox EisenCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Gym_Text_GymGuideAdvice:
	.string "Yo! How's it going, CHAMPION-bound\n"
	.string "{PLAYER}? Hold on to your keys. And your\l"
	.string "belt.\p"
	.string "The LEADER, MAGNUS, uses STEEL-type\n"
	.string "POKéMON. Well, he uses everything\l"
	.string "that's steel.\p"
	.string "See those plates? There's nothing\n"
	.string "under them. He's holding them up from\l"
	.string "the back of the room!\p"
	.string "Each plate holds you ONE time. Use them\n"
	.string "all, and he makes you some stairs.\p"
	.string "Step on one twice, and… say hi to the\n"
	.string "people downstairs for me.\p"
	.string "FIRE, FIGHTING and GROUND moves are\n"
	.string "your best bet. Go get that last TROPHY!$"

EisenCity_Gym_Text_GymGuidePostVictory:
	.string "Yow! You beat MAGNUS!\p"
	.string "I knew it before you came back. For one\n"
	.string "second, every plate in the room said\l"
	.string "“hm.”\p"
	.string "That's all eight! The POKéMON LEAGUE\n"
	.string "has to let you in now!$"

EisenCity_Gym_Text_MagnusFloor:
	.string "MAGNUS: You walked across my floor.\p"
	.string "I felt every step. I was the one holding\n"
	.string "it up.\p"
	.string "Sit down, if you want to. You've had a\n"
	.string "long day. Someone tried to steal my sky.$"

EisenCity_Gym_Text_MagnusCoin:
	.string "A small silver coin floats up out of his\n"
	.string "pocket and turns in the air between\l"
	.string "you.\p"
	.string "MAGNUS: When I was a boy, a man put this\n"
	.string "coin on his desk. He told me to move it.\l"
	.string "Without touching it.\p"
	.string "When I couldn't, he took away something\n"
	.string "I loved. Then he asked me again.$"

EisenCity_Gym_Text_MagnusSchmidt:
	.string "MAGNUS: You know the man. You've seen\n"
	.string "what's under his face.\p"
	.string "SCHMIDT.\p"
	.string "Everything I can do, I learned because\n"
	.string "I was angry at him. It took me a long\l"
	.string "time to find a better reason.\p"
	.string "I kept the coin. One day I'm going to\n"
	.string "give it back.$"

EisenCity_Gym_Text_MagnusNoRule:
	.string "MAGNUS: The other LEADERS made you\n"
	.string "leave some of your POKéMON outside,\l"
	.string "yes? To be fair.\p"
	.string "I won't. I'm bringing SIX. Bring\n"
	.string "everybody you have.\p"
	.string "Show me what you're made of.$"

EisenCity_Gym_Text_MagnusDefeat:
	.string "The floor is still up. I'm the one who\n"
	.string "fell.$"

EisenCity_Gym_Text_MagnusLost:
	.string "The coin drops. It hits the floor, and it\n"
	.string "rings for a long time.\p"
	.string "MAGNUS: … … …\p"
	.string "MAGNUS: Good. That's good.\p"
	.string "I spent years making sure nobody could\n"
	.string "ever take anything from me again. And\l"
	.string "you just walked in and won it.$"

EisenCity_Gym_Text_MagnusTakesHelmetOff:
	.string "MAGNUS puts both hands on his helmet,\n"
	.string "and lifts it off.\p"
	.string "MAGNUS: Here. You're going to need this\n"
	.string "more than I do.$"

EisenCity_Gym_Text_ReceivedHelmet:
	.string "{PLAYER} received the last TROPHY from\n"
	.string "MAGNUS!$"

EisenCity_Gym_Text_ExplainHelmet:
	.string "MAGNUS: Let a POKéMON hold it.\p"
	.string "The first TWO super-effective hits it\n"
	.string "takes in a battle will only do normal\l"
	.string "damage. After that, there are dents.\p"
	.string "It also keeps voices out of your head.\n"
	.string "Your friend could have used one.$"

EisenCity_Gym_Text_ElevenHelmets:
	.string "He opens a drawer, takes out another\n"
	.string "helmet, and puts it on.\p"
	.string "It's exactly the same.\p"
	.string "MAGNUS: What? I have eleven.$"

EisenCity_Gym_Text_ExplainFlashCannon:
	.string "MAGNUS: That's TM51, FLASH CANNON. All\n"
	.string "the light in the room, in one place, at\l"
	.string "one time.\p"
	.string "It may lower SP. DEF. It will certainly\n"
	.string "lower the mood.$"

EisenCity_Gym_Text_MagnusFloorWillHold:
	.string "MAGNUS: And the floor will hold you from\n"
	.string "now on. As many times as you like.$"

EisenCity_Gym_Text_MagnusTellSchmidt:
	.string "MAGNUS: Eight TROPHIES. The POKéMON\n"
	.string "LEAGUE has to open its door for you\l"
	.string "now.\p"
	.string "But first… do you hear that? Your BAG\n"
	.string "is humming. Five stones, and they're all\l"
	.string "singing the same note.\p"
	.string "I don't know what that means. DR. BRUSE\n"
	.string "might. He's still in my city, eating all\l"
	.string "my food.$"

EisenCity_Gym_Text_MagnusPostBattle:
	.string "MAGNUS: SCHMIDT is out there, looking\n"
	.string "for the last stone. He won't stop until\l"
	.string "he has it.\p"
	.string "If you get to him before I do, tell him\n"
	.string "something for me.\p"
	.string "Tell him I moved the coin.$"

EisenCity_Gym_Text_GymStatue:
	.string "EISEN CITY POKéMON GYM\p"
	.string "LEADER: MAGNUS$"

EisenCity_Gym_Text_GymStatueCertified:
	.string "EISEN CITY POKéMON GYM\p"
	.string "MAGNUS'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"
