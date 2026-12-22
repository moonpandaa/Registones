VictoryRoad_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VictoryRoad_1F_OnTransition
	.byte 0

VictoryRoad_1F_OnTransition:
	call_if_set FLAG_BEAT_JAMES_VICTORY_ROAD, VictoryRoad_1F_EventScript_JamesIsGone
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 1, VictoryRoad_1F_EventScript_SetEntranceWallyPos1
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 2, VictoryRoad_1F_EventScript_SetEntranceWallyPos2
	end

VictoryRoad_1F_EventScript_SetEntranceWallyPos1::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 2, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_SetEntranceWallyPos2::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 3, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_JamesIsGone::
	setvar VAR_TEMP_1, 1
	return

@ ------------------------------------------------------------------ JAMES waits at the way out
VictoryRoad_1F_EventScript_JamesTrigger1::
	lockall
	applymovement LOCALID_PLAYER, VictoryRoad_1F_Movement_StepDownToJames
	goto VictoryRoad_1F_EventScript_James

VictoryRoad_1F_EventScript_JamesTrigger2::
	lockall
	applymovement LOCALID_PLAYER, VictoryRoad_1F_Movement_FaceJames
	goto VictoryRoad_1F_EventScript_James

VictoryRoad_1F_EventScript_JamesTrigger3::
	lockall
	applymovement LOCALID_PLAYER, VictoryRoad_1F_Movement_StepUpToJames
	goto VictoryRoad_1F_EventScript_James

VictoryRoad_1F_EventScript_James::
	applymovement LOCALID_VICTORY_ROAD_JAMES, VictoryRoad_1F_Movement_JamesSeesYou
	waitmovement 0
	msgbox VictoryRoad_1F_Text_JamesRace, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VICTORY_ROAD_JAMES, VictoryRoad_1F_Movement_JamesLooksAway
	waitmovement 0
	msgbox VictoryRoad_1F_Text_JamesLineInTheDirt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VICTORY_ROAD_JAMES, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox VictoryRoad_1F_Text_JamesBecauseIWantTo, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox VictoryRoad_1F_Text_JamesNoExcuses, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, VictoryRoad_1F_EventScript_JamesVsTreecko
	case 1, VictoryRoad_1F_EventScript_JamesVsTorchic
	case 2, VictoryRoad_1F_EventScript_JamesVsMudkip
	end

VictoryRoad_1F_EventScript_JamesVsTreecko::
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_11, VictoryRoad_1F_Text_JamesDefeat
	goto VictoryRoad_1F_EventScript_JamesAfter

VictoryRoad_1F_EventScript_JamesVsTorchic::
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_12, VictoryRoad_1F_Text_JamesDefeat
	goto VictoryRoad_1F_EventScript_JamesAfter

VictoryRoad_1F_EventScript_JamesVsMudkip::
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_13, VictoryRoad_1F_Text_JamesDefeat
	goto VictoryRoad_1F_EventScript_JamesAfter

VictoryRoad_1F_EventScript_JamesAfter::
	msgbox VictoryRoad_1F_Text_JamesRememberAllOfIt, MSGBOX_DEFAULT
	giveitem ITEM_FOCUS_BAND
	msgbox VictoryRoad_1F_Text_JamesFocusBand, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_VICTORY_ROAD_JAMES, VictoryRoad_1F_Movement_JamesLeaves1
	waitmovement 0
	msgbox VictoryRoad_1F_Text_JamesEndOfTheLine, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VICTORY_ROAD_JAMES, VictoryRoad_1F_Movement_JamesLeaves2
	waitmovement 0
	playse SE_EXIT
	setflag FLAG_BEAT_JAMES_VICTORY_ROAD
	removeobject LOCALID_VICTORY_ROAD_JAMES
	releaseall
	end

VictoryRoad_1F_Movement_StepDownToJames:
	walk_down
	walk_in_place_faster_right
	step_end

VictoryRoad_1F_Movement_FaceJames:
	walk_in_place_faster_right
	step_end

VictoryRoad_1F_Movement_StepUpToJames:
	walk_up
	walk_in_place_faster_right
	step_end

VictoryRoad_1F_Movement_JamesSeesYou:
	delay_16
	emote_exclamation_mark
	delay_16
	delay_16
	walk_left
	walk_left
	step_end

VictoryRoad_1F_Movement_JamesLooksAway:
	walk_in_place_faster_down
	delay_16
	step_end

VictoryRoad_1F_Movement_JamesLeaves1:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_left
	step_end

VictoryRoad_1F_Movement_JamesLeaves2:
	walk_right
	walk_right
	walk_down
	step_end

VictoryRoad_1F_EventScript_WallyBattleTrigger1::
	lockall
	setvar VAR_0x8008, 1
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applymovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer1
	waitmovement 0
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyBattleTrigger2::
	lockall
	setvar VAR_0x8008, 2
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applymovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer2
	waitmovement 0
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyEntranceBattle::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_VR_1, VictoryRoad_1F_Text_WallyEntranceDefeat
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY
	copyobjectxytoperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	setflag FLAG_DEFEATED_WALLY_VICTORY_ROAD
	copyvar VAR_VICTORY_ROAD_1F_STATE, VAR_0x8008
	releaseall
	end

VictoryRoad_1F_Movement_WallyApproachPlayer1:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

VictoryRoad_1F_Movement_WallyApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

@ This Wally appears near the entrance once his battle is triggered and remains there until the Hall of Fame is entered
VictoryRoad_1F_EventScript_EntranceWally::
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_NPC
	end

@ This Wally appears and remains at the exit after the Hall of Fame is entered
VictoryRoad_1F_EventScript_ExitWally::
	trainerbattle_single TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, VictoryRoad_1F_EventScript_RematchWally
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_RematchWally::
	trainerbattle_rematch TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Edgar::
	trainerbattle_single TRAINER_EDGAR, VictoryRoad_1F_Text_EdgarIntro, VictoryRoad_1F_Text_EdgarDefeat
	msgbox VictoryRoad_1F_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Albert::
	trainerbattle_single TRAINER_ALBERT, VictoryRoad_1F_Text_AlbertIntro, VictoryRoad_1F_Text_AlbertDefeat
	msgbox VictoryRoad_1F_Text_AlbertPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Hope::
	trainerbattle_single TRAINER_HOPE, VictoryRoad_1F_Text_HopeIntro, VictoryRoad_1F_Text_HopeDefeat
	msgbox VictoryRoad_1F_Text_HopePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Quincy::
	trainerbattle_single TRAINER_QUINCY, VictoryRoad_1F_Text_QuincyIntro, VictoryRoad_1F_Text_QuincyDefeat
	msgbox VictoryRoad_1F_Text_QuincyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Katelynn::
	trainerbattle_single TRAINER_KATELYNN, VictoryRoad_1F_Text_KatelynnIntro, VictoryRoad_1F_Text_KatelynnDefeat
	msgbox VictoryRoad_1F_Text_KatelynnPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_Text_JamesRace:
	.string "JAMES: There you are! I told you I'd\n"
	.string "race you.\p"
	.string "JAMES: I got here yesterday. I've been\n"
	.string "practicing what to say to you.\p"
	.string "JAMES: …I forgot all of it.$"

VictoryRoad_1F_Text_JamesLineInTheDirt:
	.string "JAMES: Remember when we were little? We\n"
	.string "drew a line in the dirt behind your\l"
	.string "house and said it was the POKéMON\l"
	.string "LEAGUE.\p"
	.string "JAMES: We raced to it every day. You\n"
	.string "always stepped over it first.\p"
	.string "JAMES: When somebody else was in my\n"
	.string "head, it was really loud in there. That\l"
	.string "line was the only quiet thing I had\l"
	.string "left.$"

VictoryRoad_1F_Text_JamesBecauseIWantTo:
	.string "JAMES: So battle me. Nobody's telling me\n"
	.string "to. I just want to.\p"
	.string "JAMES: Wait, let me heal your team first.\n"
	.string "No excuses!$"

VictoryRoad_1F_Text_JamesNoExcuses:
	.string "JAMES: Okay! Ready? GO!$"

VictoryRoad_1F_Text_JamesDefeat:
	.string "Ha! You stepped over it first. Again.$"

VictoryRoad_1F_Text_JamesRememberAllOfIt:
	.string "JAMES: That was the best battle of my\n"
	.string "whole life.\p"
	.string "JAMES: And I remember ALL of it.\p"
	.string "JAMES: Here. You gave me this when we\n"
	.string "were seven. It was in my pocket the\l"
	.string "whole time I was gone.$"

VictoryRoad_1F_Text_JamesFocusBand:
	.string "JAMES: I didn't know what it was. I just\n"
	.string "knew I wasn't supposed to lose it.$"

VictoryRoad_1F_Text_JamesEndOfTheLine:
	.string "JAMES: Go and win that thing. If HE\n"
	.string "shows up, HE has to get past two of us.\p"
	.string "JAMES: I'm with you till the end of the\n"
	.string "line.$"

VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore:
	.string "WALLY: Hi, {PLAYER}! I bet you didn't\n"
	.string "think you'd see ME up here!\p"
	.string "WALLY: I used to get tired walking to\n"
	.string "the mailbox. Yesterday I climbed a\l"
	.string "mountain!\p"
	.string "WALLY: You were there when I caught my\n"
	.string "first POKéMON. It's a lot bigger now.\p"
	.string "WALLY: Okay… Here I come!$"

VictoryRoad_1F_Text_WallyEntranceDefeat:
	.string "Wow!\n"
	.string "{PLAYER}, you are strong, after all!$"

VictoryRoad_1F_Text_WallyPostEntranceBattle:
	.string "WALLY: I lost, and I'm not even sad!\n"
	.string "Isn't that weird?\p"
	.string "WALLY: I'm going to stay here a while.\n"
	.string "Everybody on this road is so cool!$"

VictoryRoad_1F_Text_WallyIntro:
	.string "WALLY: Hi! {PLAYER}!\p"
	.string "I've gotten stronger since that last\n"
	.string "time! I wanted to show you, {PLAYER}!\p"
	.string "Okay… Here I come!$"

VictoryRoad_1F_Text_WallyDefeat:
	.string "Wow!\n"
	.string "{PLAYER}, you are strong, after all!$"

VictoryRoad_1F_Text_WallyPostBattle:
	.string "WALLY: I couldn't beat you this time,\n"
	.string "too… But one of these days, {PLAYER},\l"
	.string "I'm going to catch up to you…\p"
	.string "And challenge the POKéMON LEAGUE!$"

VictoryRoad_1F_Text_EdgarIntro:
	.string "I can do this all day.$"

VictoryRoad_1F_Text_EdgarDefeat:
	.string "…I can do this again tomorrow.$"

VictoryRoad_1F_Text_EdgarPostBattle:
	.string "Everybody who ever wanted to be a hero\n"
	.string "trains on this road.\p"
	.string "It's not about winning. It's about\n"
	.string "getting back up.$"

VictoryRoad_1F_Text_AlbertIntro:
	.string "Oh wow, it's you! Hi! I'm LANG. I'm going\n"
	.string "to go really small now.\p"
	.string "And then REALLY big.$"

VictoryRoad_1F_Text_AlbertDefeat:
	.string "That's usually where people get scared!$"

VictoryRoad_1F_Text_AlbertPostBattle:
	.string "I'm a huge fan. And sometimes a tiny\n"
	.string "one.$"

VictoryRoad_1F_Text_HopeIntro:
	.string "LANG told you we're partners, right?\p"
	.string "He didn't mention that I trained him.$"

VictoryRoad_1F_Text_HopeDefeat:
	.string "I should've worn the wings.$"

VictoryRoad_1F_Text_HopePostBattle:
	.string "His suit is louder. Mine has wings. I\n"
	.string "bring it up a lot.$"

VictoryRoad_1F_Text_QuincyIntro:
	.string "Look around. Everybody here has a\n"
	.string "dragon or a giant robot.\p"
	.string "I have a bird with a bow.$"

VictoryRoad_1F_Text_QuincyDefeat:
	.string "Okay. That looked bad.$"

VictoryRoad_1F_Text_QuincyPostBattle:
	.string "My knees hurt, I'm going deaf in one\n"
	.string "ear, and I still showed up.\p"
	.string "That's the whole job.$"

VictoryRoad_1F_Text_KatelynnIntro:
	.string "I'm KATE! The one behind you is CLINT.\n"
	.string "He says he's not my teacher.\p"
	.string "He's my teacher.$"

VictoryRoad_1F_Text_KatelynnDefeat:
	.string "My dog wants to say something about\n"
	.string "that.$"

VictoryRoad_1F_Text_KatelynnPostBattle:
	.string "Want half a pizza? The dog ate the\n"
	.string "other half.$"
