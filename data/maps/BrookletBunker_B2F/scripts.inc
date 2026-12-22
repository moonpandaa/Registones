@ Registones: the bunker under DR. RICHARDS's lab, middle floor. Made by scripts/post/bunker/story2.py
BrookletBunker_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BrookletBunker_B2F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, BrookletBunker_B2F_OnTransition
	.byte 0

BrookletBunker_B2F_OnLoad:
	call_if_ge VAR_POST_GAME_STATE, 6, BrookletBunker_B2F_EventScript_ChairIsBroken
	end

BrookletBunker_B2F_EventScript_ChairIsBroken::
	setvar VAR_0x8004, BUNKER_BLOCKS_BROKEN_CHAIR
	special SetBunkerBlocks
	return

BrookletBunker_B2F_OnTransition:
	call_if_ge VAR_POST_GAME_STATE, 7, BrookletBunker_B2F_EventScript_EverybodyLeft
	call_if_defeated TRAINER_LERNA_AGENT_3, BrookletBunker_B2F_EventScript_TheyStepAside
	end

BrookletBunker_B2F_EventScript_EverybodyLeft::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setvar VAR_TEMP_2, 1
	return

BrookletBunker_B2F_EventScript_TheyStepAside::
	setvar VAR_TEMP_2, 1
	setobjectxyperm LOCALID_BUNKER_AGENT_3, 14, 15
	setobjectxyperm LOCALID_BUNKER_AGENT_4, 14, 18
	setobjectmovementtype LOCALID_BUNKER_AGENT_3, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_BUNKER_AGENT_4, MOVEMENT_TYPE_FACE_UP
	return

BrookletBunker_B2F_EventScript_Agent1::
	trainerbattle_single TRAINER_LERNA_AGENT_1, BrookletBunker_B2F_Text_Agent1Intro, BrookletBunker_B2F_Text_Agent1Defeat
	msgbox BrookletBunker_B2F_Text_Agent1After, MSGBOX_AUTOCLOSE
	end

BrookletBunker_B2F_EventScript_Agent2::
	trainerbattle_single TRAINER_LERNA_AGENT_2, BrookletBunker_B2F_Text_Agent2Intro, BrookletBunker_B2F_Text_Agent2Defeat
	msgbox BrookletBunker_B2F_Text_Agent2After, MSGBOX_AUTOCLOSE
	end

BrookletBunker_B2F_EventScript_Agent3::
	msgbox BrookletBunker_B2F_Text_Agent3After, MSGBOX_NPC
	end

BrookletBunker_B2F_EventScript_Agent4::
	msgbox BrookletBunker_B2F_Text_Agent4After, MSGBOX_NPC
	end

@ ---- the two at the door
BrookletBunker_B2F_EventScript_QuietRoom::
	lockall
	playse SE_PIN
	applymovement LOCALID_BUNKER_AGENT_3, Common_Movement_ExclamationMark
	applymovement LOCALID_BUNKER_AGENT_4, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BUNKER_AGENT_3, BrookletBunker_B2F_Movement_AgentSteps
	applymovement LOCALID_BUNKER_AGENT_4, BrookletBunker_B2F_Movement_AgentSteps
	waitmovement 0
	msgbox BrookletBunker_B2F_Text_QuietRoom, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, BrookletBunker_B2F_EventScript_TwoAgents0
	case 1, BrookletBunker_B2F_EventScript_TwoAgents1
	case 2, BrookletBunker_B2F_EventScript_TwoAgents2
	end

BrookletBunker_B2F_EventScript_TwoAgents0::
	multi_2_vs_2 TRAINER_LERNA_AGENT_3, BrookletBunker_B2F_Text_Agent3Defeat, TRAINER_LERNA_AGENT_4, BrookletBunker_B2F_Text_Agent4Defeat, PARTNER_JAMES_BUNKER_ARMAROUGE
	goto BrookletBunker_B2F_EventScript_AfterTheDoor
	end

BrookletBunker_B2F_EventScript_TwoAgents1::
	multi_2_vs_2 TRAINER_LERNA_AGENT_3, BrookletBunker_B2F_Text_Agent3Defeat, TRAINER_LERNA_AGENT_4, BrookletBunker_B2F_Text_Agent4Defeat, PARTNER_JAMES_BUNKER_EMPOLEON
	goto BrookletBunker_B2F_EventScript_AfterTheDoor
	end

BrookletBunker_B2F_EventScript_TwoAgents2::
	multi_2_vs_2 TRAINER_LERNA_AGENT_3, BrookletBunker_B2F_Text_Agent3Defeat, TRAINER_LERNA_AGENT_4, BrookletBunker_B2F_Text_Agent4Defeat, PARTNER_JAMES_BUNKER_CHESNAUGHT
	goto BrookletBunker_B2F_EventScript_AfterTheDoor
	end

BrookletBunker_B2F_EventScript_AfterTheDoor::
	switch VAR_RESULT
	case B_OUTCOME_WON, BrookletBunker_B2F_EventScript_TheDoorIsFree
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

BrookletBunker_B2F_EventScript_TheDoorIsFree::
	lockall
	settrainerflag TRAINER_LERNA_AGENT_3
	settrainerflag TRAINER_LERNA_AGENT_4
	setvar VAR_TEMP_2, 1
	msgbox BrookletBunker_B2F_Text_TheDoorIsFree, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BUNKER_AGENT_3, BrookletBunker_B2F_Movement_AsideUp
	applymovement LOCALID_BUNKER_AGENT_4, BrookletBunker_B2F_Movement_AsideDown
	waitmovement 0
	copyobjectxytoperm LOCALID_BUNKER_AGENT_3
	copyobjectxytoperm LOCALID_BUNKER_AGENT_4
	releaseall
	end

@ ---- JAMES and the chair. He is right behind you, one tile to the right
BrookletBunker_B2F_EventScript_JamesStops14::
	lockall
	msgbox BrookletBunker_B2F_Text_Wait, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesToChair14
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	call BrookletBunker_B2F_EventScript_TheChair
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesFromChair14
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	releaseall
	end

BrookletBunker_B2F_EventScript_JamesStops15::
	lockall
	msgbox BrookletBunker_B2F_Text_Wait, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesToChair15
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	call BrookletBunker_B2F_EventScript_TheChair
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesFromChair15
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	releaseall
	end

BrookletBunker_B2F_EventScript_JamesStops16::
	lockall
	msgbox BrookletBunker_B2F_Text_Wait, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesToChair16
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	call BrookletBunker_B2F_EventScript_TheChair
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesFromChair16
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	releaseall
	end

BrookletBunker_B2F_EventScript_JamesStops17::
	lockall
	msgbox BrookletBunker_B2F_Text_Wait, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesToChair17
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	call BrookletBunker_B2F_EventScript_TheChair
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesFromChair17
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	releaseall
	end

BrookletBunker_B2F_EventScript_JamesStops18::
	lockall
	msgbox BrookletBunker_B2F_Text_Wait, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesToChair18
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	call BrookletBunker_B2F_EventScript_TheChair
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesFromChair18
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	releaseall
	end

BrookletBunker_B2F_EventScript_JamesStops19::
	lockall
	msgbox BrookletBunker_B2F_Text_Wait, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesToChair19
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	call BrookletBunker_B2F_EventScript_TheChair
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_JamesFromChair19
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	releaseall
	end

BrookletBunker_B2F_EventScript_TheChair::
	delay 60
	msgbox BrookletBunker_B2F_Text_IKnowThisChair, MSGBOX_DEFAULT
	msgbox BrookletBunker_B2F_Text_ThreeHousesAway, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox BrookletBunker_B2F_Text_JustAChair, MSGBOX_DEFAULT
	closemessage
	delay 120
	msgbox BrookletBunker_B2F_Text_YouStayRightThere, MSGBOX_DEFAULT
	closemessage
	delay 70
	msgbox BrookletBunker_B2F_Text_NotOkay, MSGBOX_DEFAULT
	closemessage
	delay 20
	call BrookletBunker_B2F_EventScript_Kick
	call BrookletBunker_B2F_EventScript_Kick
	setvar VAR_0x8004, BUNKER_BLOCKS_BROKEN_CHAIR
	special SetBunkerBlocks
	special DrawWholeMapView
	call BrookletBunker_B2F_EventScript_Kick
	delay 60
	msgbox BrookletBunker_B2F_Text_NowImOkay, MSGBOX_DEFAULT
	msgbox BrookletBunker_B2F_Text_SixStands, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 6
	return

BrookletBunker_B2F_EventScript_Kick::
	applymovement OBJ_EVENT_ID_NPC_FOLLOWER, BrookletBunker_B2F_Movement_Kick
	waitmovement OBJ_EVENT_ID_NPC_FOLLOWER
	playse SE_BREAKABLE_DOOR
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	delay 8
	return

BrookletBunker_B2F_EventScript_Chair::
	goto_if_ge VAR_POST_GAME_STATE, 6, BrookletBunker_B2F_EventScript_WasAChair
	msgbox BrookletBunker_B2F_Text_Chair, MSGBOX_SIGN
	end

BrookletBunker_B2F_EventScript_WasAChair::
	msgbox BrookletBunker_B2F_Text_WasAChair, MSGBOX_SIGN
	end

BrookletBunker_B2F_EventScript_Stand::
	msgbox BrookletBunker_B2F_Text_Stand, MSGBOX_SIGN
	end

BrookletBunker_B2F_EventScript_Invoice::
	msgbox BrookletBunker_B2F_Text_Invoice, MSGBOX_SIGN
	end

BrookletBunker_B2F_EventScript_Tape::
	msgbox BrookletBunker_B2F_Text_Tape, MSGBOX_SIGN
	end

BrookletBunker_B2F_EventScript_LernaPoster::
	msgbox BrookletBunker_B2F_Text_LernaPoster, MSGBOX_SIGN
	end

BrookletBunker_B2F_EventScript_Banner::
	msgbox BrookletBunker_B2F_Text_Banner, MSGBOX_SIGN
	end

BrookletBunker_B2F_Movement_JamesToChair14:
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

BrookletBunker_B2F_Movement_JamesFromChair14:
	walk_right
	walk_right
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

BrookletBunker_B2F_Movement_JamesToChair15:
	walk_down
	walk_left
	walk_left
	step_end

BrookletBunker_B2F_Movement_JamesFromChair15:
	walk_right
	walk_right
	walk_up
	walk_in_place_faster_left
	step_end

BrookletBunker_B2F_Movement_JamesToChair16:
	walk_up
	walk_left
	walk_left
	step_end

BrookletBunker_B2F_Movement_JamesFromChair16:
	walk_right
	walk_right
	walk_down
	walk_in_place_faster_left
	step_end

BrookletBunker_B2F_Movement_JamesToChair17:
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

BrookletBunker_B2F_Movement_JamesFromChair17:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

BrookletBunker_B2F_Movement_JamesToChair18:
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

BrookletBunker_B2F_Movement_JamesFromChair18:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

BrookletBunker_B2F_Movement_JamesToChair19:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	step_end

BrookletBunker_B2F_Movement_JamesFromChair19:
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

BrookletBunker_B2F_Movement_AgentSteps:
	walk_right
	step_end

BrookletBunker_B2F_Movement_AsideUp:
	walk_up
	walk_in_place_faster_down
	step_end

BrookletBunker_B2F_Movement_AsideDown:
	walk_down
	walk_in_place_faster_up
	step_end

BrookletBunker_B2F_Movement_Kick:
	walk_in_place_fast_left
	step_end

BrookletBunker_B2F_Text_Stand:
	.string "A stand for a mask. There are six in a\n"
	.string "row, and all six are empty.$"


BrookletBunker_B2F_Text_Invoice:
	.string "“INVOICE No. 1. One mask, metal. For\n"
	.string "IVORY.” It's stamped: PAID.\p"
	.string "“INVOICE No. 2. Five masks, metal. For\n"
	.string "V.” It's stamped: PAID IN GOLD.$"


BrookletBunker_B2F_Text_Tape:
	.string "The tape's turning. If you put your ear\n"
	.string "to it, you can hear somebody in\l"
	.string "BROOKLET TOWN ordering soup.$"


BrookletBunker_B2F_Text_LernaPoster:
	.string "“TWO MORE! ABYSS needs YOU. Bring a\n"
	.string "friend. Bring two.”$"


BrookletBunker_B2F_Text_Banner:
	.string "It's the flag of ABYSS. There are a lot\n"
	.string "of necks on it.$"


BrookletBunker_B2F_Text_Agent1Intro:
	.string "AGENT: …Two more.\p"
	.string "JAMES: Two more WHAT?\p"
	.string "AGENT: …You're supposed to say it BACK.$"


BrookletBunker_B2F_Text_Agent1Defeat:
	.string "There are two more of me!$"


BrookletBunker_B2F_Text_Agent1After:
	.string "AGENT: There are, you know. One's down\n"
	.string "there with the crates, and then\l"
	.string "there's…\p"
	.string "AGENT: I shouldn't have told you that.$"


BrookletBunker_B2F_Text_Agent2Intro:
	.string "AGENT: This area is for packing! Are you\n"
	.string "here to PACK?$"


BrookletBunker_B2F_Text_Agent2Defeat:
	.string "Careful! I'm FRAGILE!$"


BrookletBunker_B2F_Text_Agent2After:
	.string "AGENT: We don't ask what's in the\n"
	.string "crates. We don't ask who “V” is.\p"
	.string "AGENT: I asked once. Now I pack crates.$"


BrookletBunker_B2F_Text_QuietRoom:
	.string "AGENT: Halt! Nobody goes into the quiet\n"
	.string "room!\p"
	.string "JAMES: Why's it called the quiet room?\p"
	.string "AGENT: Nobody talks about it.$"


BrookletBunker_B2F_Text_Agent3Defeat:
	.string "One head down!$"


BrookletBunker_B2F_Text_Agent4Defeat:
	.string "Two heads down!$"


BrookletBunker_B2F_Text_TheDoorIsFree:
	.string "AGENT: …Is anybody coming back? I\n"
	.string "thought that somebody came back.$"


BrookletBunker_B2F_Text_Agent3After:
	.string "AGENT: Don't sit in the chair.$"


BrookletBunker_B2F_Text_Agent4After:
	.string "AGENT: The face pays us in soup\n"
	.string "coupons. The soup place closed in the\l"
	.string "war.$"


BrookletBunker_B2F_Text_Wait:
	.string "JAMES: {PLAYER}. …Wait.$"


BrookletBunker_B2F_Text_IKnowThisChair:
	.string "JAMES: I know this chair.$"


BrookletBunker_B2F_Text_ThreeHousesAway:
	.string "JAMES: When IVORY took me, I woke up in\n"
	.string "it. I thought I was a thousand miles\l"
	.string "from home.\p"
	.string "JAMES: I was under the LAB. I was three\n"
	.string "houses away from my own BED.$"


BrookletBunker_B2F_Text_JustAChair:
	.string "JAMES: It's fine. I'm okay. It's just a\n"
	.string "chair.$"


BrookletBunker_B2F_Text_YouStayRightThere:
	.string "You don't say anything. You just stay\n"
	.string "right there.$"


BrookletBunker_B2F_Text_NotOkay:
	.string "JAMES: …You know what? I'm NOT okay.$"


BrookletBunker_B2F_Text_NowImOkay:
	.string "JAMES: NOW I'm okay.$"


BrookletBunker_B2F_Text_SixStands:
	.string "JAMES: There are six stands over there.\n"
	.string "One was for my mask.\p"
	.string "JAMES: So where are the other FIVE?$"


BrookletBunker_B2F_Text_Chair:
	.string "It's a chair with straps on it.$"


BrookletBunker_B2F_Text_WasAChair:
	.string "It used to be a chair.$"


