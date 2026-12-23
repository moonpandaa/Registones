AquaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, AquaHideout_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_1F_OnTransition
	.byte 0

@ Registones: LOGAN cuts his own doors
AquaHideout_1F_OnLoad:
	call_if_ge VAR_POST_GAME_STATE, 12, AquaHideout_1F_EventScript_ClawMarks
	end

AquaHideout_1F_EventScript_ClawMarks::
	setmetatile 12, 0, METATILE_Facility_ClawMarks_Top, TRUE
	setmetatile 12, 1, METATILE_Facility_ClawMarks_Way, FALSE
	return

@ TEMP_11: KITTY waits in front of the new wall
AquaHideout_1F_OnTransition:
	special LeaveCompanionBehind
	setflag FLAG_TEMP_11
	goto_if_lt VAR_POST_GAME_STATE, 10, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 12, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	end

AquaHideout_1F_EventScript_Kitty::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 11, AquaHideout_1F_EventScript_KittyAgain
	msgbox AquaHideout_1F_Text_Kitty, MSGBOX_YESNO
	goto AquaHideout_1F_EventScript_ThroughTheWall
	end

AquaHideout_1F_EventScript_KittyAgain::
	msgbox AquaHideout_1F_Text_KittyAgain, MSGBOX_YESNO
	goto AquaHideout_1F_EventScript_ThroughTheWall
	end

AquaHideout_1F_EventScript_ThroughTheWall::
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_NotYet
	msgbox AquaHideout_1F_Text_HoldYourBreath, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAB_KITTY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	playse SE_M_TELEPORT
	fadescreen FADE_TO_BLACK
	delay 30
	warpsilent MAP_STRIKES_SCHOOL, 17, 17
	waitstate
	end

AquaHideout_1F_EventScript_NotYet::
	msgbox AquaHideout_1F_Text_NotYet, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_NewWall::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 9, AquaHideout_1F_EventScript_NewWallCold
	msgbox AquaHideout_1F_Text_OldWall, MSGBOX_DEFAULT
	releaseall
	end

AquaHideout_1F_EventScript_NewWallCold::
	msgbox AquaHideout_1F_Text_NewWall, MSGBOX_DEFAULT
	releaseall
	end

@ Registones: MAJOR STRIKE's lab. Two guards stand at the top of the steps, one of them fights
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lockall
	msgbox AquaHideout_1F_Text_DoorGuards, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	delay 20
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_1, AquaHideout_1F_Text_DoorGuardDefeat
	bufferleadmonspeciesname STR_VAR_1
	applymovement LOCALID_LAB_DOOR_GUARD_1, Common_Movement_FacePlayer
	waitmovement 0
	msgbox AquaHideout_1F_Text_OtherGuardGivesUp, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_LAB_DOOR_GUARD_1
	removeobject LOCALID_LAB_DOOR_GUARD_2
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_2_BLOCKING_ENTRANCE
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

AquaHideout_1F_EventScript_BreathingMachine::
	msgbox AquaHideout_1F_Text_BreathingMachine, MSGBOX_SIGN
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_DoorGuards:
	.string "GUARD: Stop right there. This is a\n"
	.string "private research building.\p"
	.string "OTHER GUARD: In a cave.\p"
	.string "GUARD: In a cave. Stop helping.\p"
	.string "GUARD: You didn't see us. You didn't see\n"
	.string "the truck. You didn't see any POKéMON.\p"
	.string "GUARD: …You look like somebody who\n"
	.string "remembers things.$"

AquaHideout_1F_Text_DoorGuardDefeat:
	.string "I had one job…$"

AquaHideout_1F_Text_OtherGuardGivesUp:
	.string "OTHER GUARD: No. No thank you.\p"
	.string "I stand next to a door for a living.\n"
	.string "That {STR_VAR_1} looked right at me.\p"
	.string "Go on in. If the MAJOR asks, I was very\n"
	.string "brave.$"

AquaHideout_1F_Text_BreathingMachine:
	.string "The machine is making a sound like\n"
	.string "somebody breathing.\p"
	.string "The sign says DO NOT UNPLUG. Under it,\n"
	.string "by hand: SERIOUSLY, GARY.$"

AquaHideout_1F_Text_Grunt1Intro:
	.string "Unknown person! Unknown person\n"
	.string "spotted!$"

AquaHideout_1F_Text_Grunt1Defeat:
	.string "Unknown person… still here!$"

AquaHideout_1F_Text_Grunt1PostBattle:
	.string "The MAJOR says anybody born special is\n"
	.string "a weapon nobody has picked up yet.\p"
	.string "I used to think that was a nice thing\n"
	.string "to say.$"

AquaHideout_1F_Text_Kitty:
	.string "KITTY: You came! This is the wall. It\n"
	.string "wasn't here before.\p"
	.string "KITTY: Everybody's on the other side.\n"
	.string "It goes on for AGES.\p"
	.string "KITTY: Do you want to hold my hand?$"


AquaHideout_1F_Text_KittyAgain:
	.string "KITTY: Do you want to go back in? I'm a\n"
	.string "good door.$"


AquaHideout_1F_Text_HoldYourBreath:
	.string "KITTY: Hold your breath. And don't stop\n"
	.string "in the middle.\p"
	.string "KITTY: NEVER stop in the middle.$"


AquaHideout_1F_Text_NotYet:
	.string "KITTY: That's okay. I'll count to a\n"
	.string "hundred.$"


AquaHideout_1F_Text_OldWall:
	.string "A steel wall.$"


AquaHideout_1F_Text_NewWall:
	.string "This wall is newer than the others. It's\n"
	.string "ice cold.$"


