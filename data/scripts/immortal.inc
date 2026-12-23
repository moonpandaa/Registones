@ Registones: post-game act 2, the IMMORTAL in ERIK's STRONGHOLD. Made by scripts/post/immortal/install.py (words in words.py)
@ ------------------------------------------------------------------ the town: TEMP_11 the old man made of ice at the door, 12 the same man, fishing
Clock_EventScript_SetUpTown::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	call_if_eq VAR_POST_GAME_STATE, 20, Clock_EventScript_AtTheDoor
	call_if_ge VAR_POST_GAME_STATE, 21, Clock_EventScript_GoneFishing
	return

Clock_EventScript_AtTheDoor::
	clearflag FLAG_TEMP_11
	return

Clock_EventScript_GoneFishing::
	clearflag FLAG_TEMP_12
	return

Clock_EventScript_OldMan::
	lockall
	msgbox Clock_Text_Town_Old, MSGBOX_DEFAULT
	msgbox Clock_Text_Town_OldTwo, MSGBOX_DEFAULT
	msgbox Clock_Text_Town_Squeeze, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Clock_EventScript_LeaveHim
	closemessage
	playse SE_DOOR
	setdynamicwarp MAP_DEWFORD_TOWN, 7, 18
	warp MAP_STRONGHOLD_STOPPED, 5, 26
	waitstate
	releaseall
	end

Clock_EventScript_LeaveHim::
	msgbox Clock_Text_Town_No, MSGBOX_DEFAULT
	releaseall
	end

Clock_EventScript_Fishing::
	lock
	faceplayer
	msgbox Clock_Text_Town_Fishing, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Clock_Text_Town_FishingTwo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CLOCK_FISHING, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	release
	end

Clock_EventScript_ErikAfter::
	goto_if_not_defeated TRAINER_BRAWLY_1, DewfordTown_Gym_EventScript_BrawlyBefore
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_Gym_EventScript_BrawlyBefore
	msgbox Clock_Text_ErikAfter, MSGBOX_NPC
	end

Clock_EventScript_Board::
	msgbox Clock_Text_Board, MSGBOX_SIGN
	end

Clock_Text_Town_Old:
	.string "An old man in a straw hat is standing at\n"
	.string "the door, with his hand up. He's about\l"
	.string "to knock.\p"
	.string "He isn't moving. There's a wasp in front\n"
	.string "of his nose. That isn't moving either.$"

Clock_Text_Town_OldTwo:
	.string "He's made of ice. He's got a fish under\n"
	.string "his arm. So is the fish.\p"
	.string "You're sure that you've seen that face\n"
	.string "somewhere.$"

Clock_Text_Town_Squeeze:
	.string "The door's open a crack behind him, and\n"
	.string "there's a cold wind coming out.\p"
	.string "Squeeze past?$"

Clock_Text_Town_No:
	.string "You leave him to it. He's been knocking\n"
	.string "for a while.$"

Clock_Text_Town_Fishing:
	.string "TUT: Hello, kid! They don't bite for me,\n"
	.string "either.\p"
	.string "TUT: I've been sitting here since\n"
	.string "Tuesday. It's been LOVELY. I've no idea\l"
	.string "what's going to happen.$"

Clock_Text_Town_FishingTwo:
	.string "TUT: HE's coming down on Sunday. He's\n"
	.string "bringing the soup.\p"
	.string "TUT: Go on. Two of us left. And mind HIM.$"

Clock_Text_Board:
	.string "MISSIONS. Two of the four strings have\n"
	.string "been cut. There's soup on the second\l"
	.string "one, and a note in very old handwriting.\p"
	.string "“LET IT RUN.”\p"
	.string "The next string goes to a drawing of a\n"
	.string "fist. Somebody has written “WINNER”\l"
	.string "under it, and underlined it until the\l"
	.string "paper tore.$"

Clock_Text_ErikAfter:
	.string "ERIK: They come back every Sunday. I\n"
	.string "didn't INVITE them.\p"
	.string "ERIK: …It's good soup.$"

@ ------------------------------------------------------------------ the hall with the clocks stopped
@ TEMP_11-13 the butlers with their hands, 14-16 without
Clock_EventScript_SetUpStopped::
	setdynamicwarp MAP_DEWFORD_TOWN, 7, 18
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	clearflag FLAG_TEMP_15
	clearflag FLAG_TEMP_16
	call_if_unset FLAG_BEAT_BUTLER_SECOND, Clock_EventScript_SecondWaits
	call_if_unset FLAG_BEAT_BUTLER_MINUTE, Clock_EventScript_MinuteWaits
	call_if_unset FLAG_BEAT_BUTLER_HOUR, Clock_EventScript_HourWaits
	setobjectxyperm LOCALID_CLOCK_HOUR_BLANK, 5, 6
	call_if_unset FLAG_SAW_THE_STOPPED_HALL, Clock_EventScript_FirstTime
	end

Clock_EventScript_FirstTime::
	setvar VAR_TEMP_4, 1
	return

Clock_EventScript_SecondWaits::
	setvar VAR_TEMP_1, 1
	clearflag FLAG_TEMP_11
	setflag FLAG_TEMP_14
	return

Clock_EventScript_MinuteWaits::
	setvar VAR_TEMP_2, 1
	clearflag FLAG_TEMP_12
	setflag FLAG_TEMP_15
	return

Clock_EventScript_HourWaits::
	setvar VAR_TEMP_3, 1
	clearflag FLAG_TEMP_13
	setflag FLAG_TEMP_16
	return

Clock_EventScript_FacingStopped::
	map_script_2 VAR_TEMP_5, 0, Clock_EventScript_FaceUp
	.2byte 0

Clock_EventScript_FaceUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

Clock_EventScript_OnFrameStopped::
	map_script_2 VAR_TEMP_4, 1, Clock_EventScript_Arrive
	.2byte 0

Clock_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_4, 0
	setflag FLAG_SAW_THE_STOPPED_HALL
	delay 60
	msgbox Clock_Text_Stop_Arrive, MSGBOX_DEFAULT
	releaseall
	end

Clock_EventScript_SecondSees::
	lockall
	setvar VAR_TEMP_1, 0
	playse SE_PIN
	applymovement LOCALID_CLOCK_SECOND, Clock_EventScript_M_Zoom
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_CLOCK_SECOND
	waitmovement LOCALID_PLAYER
Clock_EventScript_SecondFight::
	msgbox Clock_Text_Stop_Second, MSGBOX_DEFAULT
	msgbox Clock_Text_Stop_SecondTwo, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BUTLER_SECOND, Clock_Text_Stop_SecondDefeat
	lockall
	setflag FLAG_BEAT_BUTLER_SECOND
	msgbox Clock_Text_Stop_SecondAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_CLOCK_SECOND
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_14
	addobject LOCALID_CLOCK_SECOND_BLANK
	fadescreen FADE_FROM_WHITE
	playfanfare MUS_OBTAIN_ITEM
	msgbox Clock_Text_Stop_Got, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	goto Clock_EventScript_CountHands

Clock_EventScript_Second::
	lockall
	setvar VAR_TEMP_1, 0
	faceplayer
	goto Clock_EventScript_SecondFight

Clock_EventScript_MinuteSees::
	lockall
	setvar VAR_TEMP_2, 0
	playse SE_PIN
	applymovement LOCALID_CLOCK_MINUTE, Common_Movement_FacePlayer
	waitmovement LOCALID_CLOCK_MINUTE
Clock_EventScript_MinuteFight::
	msgbox Clock_Text_Stop_Minute, MSGBOX_DEFAULT
	msgbox Clock_Text_Stop_MinuteTwo, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BUTLER_MINUTE, Clock_Text_Stop_MinuteDefeat
	lockall
	setflag FLAG_BEAT_BUTLER_MINUTE
	msgbox Clock_Text_Stop_MinuteAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_CLOCK_MINUTE
	setflag FLAG_TEMP_12
	clearflag FLAG_TEMP_15
	addobject LOCALID_CLOCK_MINUTE_BLANK
	fadescreen FADE_FROM_WHITE
	playfanfare MUS_OBTAIN_ITEM
	msgbox Clock_Text_Stop_Got, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	goto Clock_EventScript_CountHands

Clock_EventScript_Minute::
	lockall
	setvar VAR_TEMP_2, 0
	faceplayer
	goto Clock_EventScript_MinuteFight

Clock_EventScript_HourSees::
Clock_EventScript_Hour::
	lockall
	setvar VAR_TEMP_3, 0
	msgbox Clock_Text_Stop_Hour, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox Clock_Text_Stop_HourWait, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Stop_HourTwo, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox Clock_Text_Stop_HourWaitTwo, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Stop_HourThree, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Stop_HourFour, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Stop_HourFive, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BUTLER_HOUR, Clock_Text_Stop_HourDefeat
	lockall
	setflag FLAG_BEAT_BUTLER_HOUR
	msgbox Clock_Text_Stop_HourAfter, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_CLOCK_HOUR
	setflag FLAG_TEMP_13
	clearflag FLAG_TEMP_16
	setobjectxyperm LOCALID_CLOCK_HOUR_BLANK, 6, 5
	addobject LOCALID_CLOCK_HOUR_BLANK
	fadescreen FADE_FROM_WHITE
	playfanfare MUS_OBTAIN_ITEM
	msgbox Clock_Text_Stop_Got, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	applymovement LOCALID_CLOCK_HOUR_BLANK, Clock_EventScript_M_HourMoves
	waitmovement LOCALID_CLOCK_HOUR_BLANK
	msgbox Clock_Text_Stop_HourMove, MSGBOX_DEFAULT
	closemessage
	copyobjectxytoperm LOCALID_CLOCK_HOUR_BLANK
	goto Clock_EventScript_CountHands

Clock_EventScript_CountHands::
	goto_if_unset FLAG_BEAT_BUTLER_SECOND, Clock_EventScript_End
	goto_if_unset FLAG_BEAT_BUTLER_MINUTE, Clock_EventScript_End
	goto_if_unset FLAG_BEAT_BUTLER_HOUR, Clock_EventScript_End
	msgbox Clock_Text_Stop_GotAll, MSGBOX_DEFAULT
Clock_EventScript_End::
	releaseall
	end

Clock_EventScript_SecondGone::
	msgbox Clock_Text_Stop_SecondGone, MSGBOX_NPC
	end

Clock_EventScript_MinuteGone::
	msgbox Clock_Text_Stop_MinuteGone, MSGBOX_NPC
	end

Clock_EventScript_HourGone::
	msgbox Clock_Text_Stop_HourGone, MSGBOX_NPC
	end

Clock_EventScript_Guard::
	msgbox Clock_Text_Stop_Guard, MSGBOX_SIGN
	end

Clock_EventScript_Point::
	msgbox Clock_Text_Stop_Point, MSGBOX_SIGN
	end

Clock_EventScript_Sailor::
	msgbox Clock_Text_Stop_Sailor, MSGBOX_SIGN
	end

Clock_EventScript_Erik::
	msgbox Clock_Text_Stop_Erik, MSGBOX_SIGN
	end

Clock_EventScript_Chair::
	msgbox Clock_Text_Stop_Chair, MSGBOX_SIGN
	end

Clock_EventScript_Table::
	msgbox Clock_Text_Stop_Table, MSGBOX_SIGN
	end

Clock_EventScript_Girl::
	goto_if_set FLAG_CAUGHT_THE_GLASS, Clock_EventScript_GirlDone
	lockall
	msgbox Clock_Text_Stop_Girl, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Clock_EventScript_End
	setflag FLAG_CAUGHT_THE_GLASS
	msgbox Clock_Text_Stop_GirlYes, MSGBOX_DEFAULT
	releaseall
	end

Clock_EventScript_GirlDone::
	msgbox Clock_Text_Stop_GirlDone, MSGBOX_SIGN
	end

Clock_EventScript_Old::
	lockall
	msgbox Clock_Text_Stop_Old, MSGBOX_DEFAULT
	msgbox Clock_Text_Stop_OldTwo, MSGBOX_DEFAULT
	releaseall
	end

Clock_EventScript_TheClock::
	lockall
	goto_if_set FLAG_MET_THE_IMMORTAL, Clock_EventScript_ClockAgain
	msgbox Clock_Text_Stop_Clock, MSGBOX_DEFAULT
	goto_if_unset FLAG_BEAT_BUTLER_SECOND, Clock_EventScript_ClockSome
	goto_if_unset FLAG_BEAT_BUTLER_MINUTE, Clock_EventScript_ClockSome
	goto_if_unset FLAG_BEAT_BUTLER_HOUR, Clock_EventScript_ClockSome
	msgbox Clock_Text_Stop_ClockAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Clock_EventScript_ClockNo
	msgbox Clock_Text_Stop_ClockSet, MSGBOX_DEFAULT
	closemessage
	goto Clock_EventScript_StartTheClock

Clock_EventScript_ClockSome::
	msgbox Clock_Text_Stop_ClockSome, MSGBOX_DEFAULT
	releaseall
	end

Clock_EventScript_ClockNo::
	msgbox Clock_Text_Stop_ClockNo, MSGBOX_DEFAULT
	releaseall
	end

Clock_EventScript_ClockAgain::
	msgbox Clock_Text_Stop_ClockAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Clock_EventScript_ClockNo
	closemessage
Clock_EventScript_StartTheClock::
	fadeoutbgm 1
	delay 40
	msgbox Clock_Text_Stop_Tick, MSGBOX_DEFAULT
	closemessage
	delay 80
	playse SE_CLICK
	msgbox Clock_Text_Stop_TickTwo, MSGBOX_DEFAULT
	closemessage
	delay 50
	playse SE_CLICK
	delay 40
	playse SE_CLICK
	delay 30
	playse SE_M_DETECT
	warpwhitefade MAP_STRONGHOLD_RUNNING, 5, 4
	waitstate
	releaseall
	end

Clock_EventScript_M_Zoom:
	walk_fast_down
	walk_fast_up
	emote_exclamation_mark
	walk_in_place_faster_right
	step_end

Clock_EventScript_M_HourMoves:
	delay_16
	walk_slow_left
	delay_16
	delay_16
	walk_slow_down
	delay_16
	walk_in_place_faster_up
	step_end

Clock_Text_Stop_Arrive:
	.string "It's freezing. The water has stopped\n"
	.string "halfway down the walls.\p"
	.string "There isn't a sound. You can't even hear\n"
	.string "your own feet.$"

Clock_Text_Stop_Guard:
	.string "He's made of ice. His eyes are shut, and\n"
	.string "his mouth's open. He's about to sneeze.\p"
	.string "He's been about to sneeze for three\n"
	.string "weeks.$"

Clock_Text_Stop_Girl:
	.string "She's made of ice. She's dropped a\n"
	.string "glass, and it's stopped a hand above\l"
	.string "the floor.\p"
	.string "Put it back in her hand?$"

Clock_Text_Stop_GirlYes:
	.string "You put it back in her hand, and close\n"
	.string "her fingers round it.$"

Clock_Text_Stop_GirlDone:
	.string "She's made of ice. She's got the glass.\n"
	.string "She still looks surprised.$"

Clock_Text_Stop_Point:
	.string "She's made of ice. She's pointing at the\n"
	.string "throne. You can see from her mouth\l"
	.string "what she's saying.\p"
	.string "It's “WHO'S THAT?”$"

Clock_Text_Stop_Sailor:
	.string "He isn't made of ice. He's just asleep.\p"
	.string "…ZZZ. He's missed the whole thing.$"

Clock_Text_Stop_Erik:
	.string "It's ERIK, made of ice. He's got one\n"
	.string "finger up, and he's halfway through a\l"
	.string "word.\p"
	.string "It's “GET”. There's going to be more of\n"
	.string "it.$"

Clock_Text_Stop_Second:
	.string "SECOND: Goodmorning goodafternoon\n"
	.string "goodNIGHT! Coat? Hat? Too late! You're\l"
	.string "late! You're EARLY! You've GONE!\p"
	.string "SECOND: No you're still here. I'm the\n"
	.string "SECOND hand! He took us off the clock\l"
	.string "and he gave us SHOES!$"

Clock_Text_Stop_SecondTwo:
	.string "SECOND: You can't have me you can't\n"
	.string "catch me are we DONE yet?$"

Clock_Text_Stop_SecondDefeat:
	.string "That took AGES!$"

Clock_Text_Stop_SecondAfter:
	.string "SECOND: Take it take it take it! I've\n"
	.string "counted every tick that he's missed.\l"
	.string "It's thirty billion! He never asks!$"

Clock_Text_Stop_SecondGone:
	.string "SECOND: I haven't got anywhere to BE!\n"
	.string "It's HORRIBLE! It's quite nice! Is it\l"
	.string "still NOW?$"

Clock_Text_Stop_Minute:
	.string "MINUTE: Good evening. Dinner is in one\n"
	.string "minute.\p"
	.string "MINUTE: Dinner has been in one minute\n"
	.string "for a thousand years. I've laid the\l"
	.string "table four million times. The soup's\l"
	.string "still hot.$"

Clock_Text_Stop_MinuteTwo:
	.string "MINUTE: He's waiting for a guest, you\n"
	.string "see. He was so afraid that the guest\l"
	.string "wouldn't come that he stopped the\l"
	.string "clocks.\p"
	.string "MINUTE: So the guest CAN'T come. I did\n"
	.string "try to say. …We'd better fight. It's\l"
	.string "what one does.$"

Clock_Text_Stop_MinuteDefeat:
	.string "A minute well spent.$"

Clock_Text_Stop_MinuteAfter:
	.string "MINUTE: Take my hand. …That sounded\n"
	.string "better in my head.$"

Clock_Text_Stop_MinuteGone:
	.string "MINUTE: I've got the spoons ready. One\n"
	.string "lives in hope.$"

Clock_Text_Stop_Hour:
	.string "HOUR: ……Good……$"

Clock_Text_Stop_HourWait:
	.string "You wait.$"

Clock_Text_Stop_HourTwo:
	.string "HOUR: ……eve……$"

Clock_Text_Stop_HourWaitTwo:
	.string "You could have gone and made a\n"
	.string "sandwich.$"

Clock_Text_Stop_HourThree:
	.string "HOUR: ……ning.$"

Clock_Text_Stop_HourFour:
	.string "HOUR: ……I……am……$"

Clock_Text_Stop_HourFive:
	.string "He's HOUR. You can see that he's HOUR.\n"
	.string "You don't like to interrupt.$"

Clock_Text_Stop_HourDefeat:
	.string "……Ow.$"

Clock_Text_Stop_HourAfter:
	.string "He's holding out his hand to you. He\n"
	.string "started doing it before the fight.\p"
	.string "HOUR: ……Take……$"

Clock_Text_Stop_HourMove:
	.string "He gets out of the way. It takes him a\n"
	.string "while.$"

Clock_Text_Stop_HourGone:
	.string "HOUR: ……it.$"

Clock_Text_Stop_Got:
	.string "You got a hand off the clock!$"

Clock_Text_Stop_GotAll:
	.string "You've got all three hands. They're very\n"
	.string "cold, and one of them is twitching.$"

Clock_Text_Stop_Clock:
	.string "It's a clock as big as a cartwheel. It\n"
	.string "hasn't got any hands.\p"
	.string "There are three little holes in the\n"
	.string "middle.$"

Clock_Text_Stop_ClockSome:
	.string "It hasn't got any hands. You haven't\n"
	.string "got all three of them yet.$"

Clock_Text_Stop_ClockAsk:
	.string "Put the hands back on the clock?$"

Clock_Text_Stop_ClockAgain:
	.string "He's pulled them off again. They're on\n"
	.string "the floor, under the clock.\p"
	.string "Put them back?$"

Clock_Text_Stop_ClockNo:
	.string "Not yet. It's very quiet.$"

Clock_Text_Stop_ClockSet:
	.string "The marks of the old hands are still\n"
	.string "there, in the dust. A quarter past\l"
	.string "seven.\p"
	.string "You put them back.$"

Clock_Text_Stop_Tick:
	.string "…$"

Clock_Text_Stop_TickTwo:
	.string "…tick.$"

Clock_Text_Stop_Old:
	.string "IMMORTAL: You aren't the guest.$"

Clock_Text_Stop_OldTwo:
	.string "An old, old man in a tall hat. His soup's\n"
	.string "steaming. The steam isn't moving.\p"
	.string "IMMORTAL: It's a quarter past seven.\n"
	.string "It's always a quarter past seven. I've\l"
	.string "made SURE.$"

Clock_Text_Stop_Chair:
	.string "IMMORTAL: Don't sit THERE!\p"
	.string "IMMORTAL: Somebody's coming.$"

Clock_Text_Stop_Table:
	.string "Soup for two. It's been hot for a\n"
	.string "thousand years.$"

@ ------------------------------------------------------------------ the clocks are going again. TEMP_11 the guest, 12 MINUTE with a spoon
Clock_EventScript_SetUpRunning::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setdynamicwarp MAP_DEWFORD_TOWN, 7, 18
	end

Clock_EventScript_FacingRunning::
	map_script_2 VAR_TEMP_5, 0, Clock_EventScript_FaceLeft
	.2byte 0

Clock_EventScript_FaceLeft::
	turnobject LOCALID_PLAYER, DIR_WEST
	end

Clock_EventScript_OnFrameRunning::
	map_script_2 VAR_TEMP_4, 0, Clock_EventScript_Dinner
	.2byte 0

Clock_EventScript_Dinner::
	lockall
	setvar VAR_TEMP_4, 1
	delay 30
	goto_if_set FLAG_MET_THE_IMMORTAL, Clock_EventScript_Again
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_CLOCK_ERIK, Clock_EventScript_M_ErikShouts
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_CLOCK_ERIK
	msgbox Clock_Text_Run_Erik, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PIN
	applymovement LOCALID_CLOCK_IMMORTAL, Common_Movement_ExclamationMark
	waitmovement LOCALID_CLOCK_IMMORTAL
	msgbox Clock_Text_Run_Who, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_CLOCK_IMMORTAL, Clock_EventScript_M_GetsUp
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_CLOCK_IMMORTAL
	msgbox Clock_Text_Run_Done, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Clock_Text_Run_Face, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Clock_Text_Run_Me, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Clock_Text_Run_Doors, MSGBOX_DEFAULT
	closemessage
	msgbox Clock_Text_Run_Vee, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Clock_Text_Run_Letter, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Clock_Text_Run_Afraid, MSGBOX_DEFAULT
	closemessage
	delay 50
	setflag FLAG_MET_THE_IMMORTAL
	msgbox Clock_Text_Run_Fight, MSGBOX_DEFAULT
	goto Clock_EventScript_Battle

Clock_EventScript_Again::
	applymovement LOCALID_CLOCK_IMMORTAL, Clock_EventScript_M_GetsUp
	waitmovement LOCALID_CLOCK_IMMORTAL
	msgbox Clock_Text_Run_Again, MSGBOX_DEFAULT
	call BossMemory_EventScript_ImmortalCounts
Clock_EventScript_Battle::
	closemessage
	trainerbattle_no_intro TRAINER_IMMORTAL, Clock_Text_Run_Defeat
	lockall
	fadeoutbgm 1
	delay 50
	playse SE_CLICK
	delay 40
	playse SE_CLICK
	msgbox Clock_Text_Run_Tick, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Clock_Text_Run_Nobody, MSGBOX_DEFAULT
	closemessage
	delay 90
	playse SE_M_STRENGTH
	delay 24
	playse SE_M_STRENGTH
	delay 24
	playse SE_M_STRENGTH
	msgbox Clock_Text_Run_Knock, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Run_Quiet, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Clock_Text_Run_Door, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Clock_Text_Run_Open, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	delay 30
	clearflag FLAG_TEMP_11
	addobject LOCALID_CLOCK_TUT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_CLOCK_ERIK, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_CLOCK_ERIK
	playbgm MUS_RS_DINNER, FALSE
	applymovement LOCALID_CLOCK_TUT, Clock_EventScript_M_ComesIn
	waitmovement LOCALID_CLOCK_TUT
	applymovement LOCALID_CLOCK_ERIK, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_CLOCK_ERIK
	waitmovement LOCALID_PLAYER
	msgbox Clock_Text_Run_Sorry, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Clock_Text_Run_Him, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Clock_Text_Run_Hat, MSGBOX_DEFAULT
	closemessage
	msgbox Clock_Text_Run_Fish, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_CLOCK_TUT, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_CLOCK_ERIK, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_CLOCK_TUT
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_CLOCK_ERIK
	msgbox Clock_Text_Run_Old, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Clock_Text_Run_So, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Clock_Text_Run_On, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Run_Like, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Clock_Text_Run_Fast, MSGBOX_DEFAULT
	msgbox Clock_Text_Run_Shop, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Clock_Text_Run_Wonderful, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Clock_Text_Run_End, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Clock_Text_Run_Expect, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CLOCK_TUT, Clock_EventScript_M_SitsDown
	waitmovement LOCALID_CLOCK_TUT
	applymovement LOCALID_CLOCK_IMMORTAL, Clock_EventScript_M_SitsDownToo
	waitmovement LOCALID_CLOCK_IMMORTAL
	delay 50
	msgbox Clock_Text_Run_Hungry, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Run_Half, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Clock_Text_Run_Run, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Clock_Text_Run_ErikSit, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	clearflag FLAG_TEMP_12
	addobject LOCALID_CLOCK_MINUTE_BLANK_B
	applymovement LOCALID_CLOCK_ERIK, Clock_EventScript_M_ErikSits
	waitmovement LOCALID_CLOCK_ERIK
	msgbox Clock_Text_Run_ErikSat, MSGBOX_DEFAULT
	closemessage
	delay 30
	call_if_set FLAG_CAUGHT_THE_GLASS, Clock_EventScript_Glass
	call_if_unset FLAG_CAUGHT_THE_GLASS, Clock_EventScript_GlassNo
	delay 40
	msgbox Clock_Text_Run_Scarf, MSGBOX_DEFAULT
	giveitem ITEM_CHOICE_SCARF
	call_if_eq VAR_RESULT, FALSE, Clock_EventScript_BagFull
	msgbox Clock_Text_Run_Two, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Clock_Text_Run_Gold, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Clock_Text_Run_Sun, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Clock_Text_Run_Bye, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 21
	fadescreen FADE_TO_BLACK
	warp MAP_DEWFORD_TOWN, 8, 18
	waitstate
	releaseall
	end

Clock_EventScript_Glass::
	msgbox Clock_Text_Run_Glass, MSGBOX_DEFAULT
	closemessage
	return

Clock_EventScript_GlassNo::
	msgbox Clock_Text_Run_GlassNo, MSGBOX_DEFAULT
	closemessage
	return

Clock_EventScript_BagFull::
	addpcitem ITEM_CHOICE_SCARF
	msgbox Clock_Text_Run_BagFull, MSGBOX_DEFAULT
	return

Clock_EventScript_M_ErikShouts:
	jump_in_place_left
	emote_exclamation_mark
	step_end

Clock_EventScript_M_GetsUp:
	walk_up
	walk_right
	walk_right
	walk_right
	step_end

Clock_EventScript_M_ComesIn:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

Clock_EventScript_M_SitsDown:
	walk_left
	step_end

Clock_EventScript_M_SitsDownToo:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_right
	step_end

Clock_EventScript_M_ErikSits:
	walk_in_place_faster_down
	step_end

Clock_Text_Run_Erik:
	.string "ERIK: …OUT OF MY CHAIR!\p"
	.string "ERIK: …Why's it COLD? Why are my socks\n"
	.string "wet? Who put a TABLE there?$"

Clock_Text_Run_Who:
	.string "IMMORTAL: Who did THAT?$"

Clock_Text_Run_Done:
	.string "IMMORTAL: Do you know what you've\n"
	.string "DONE? It's going to be SIXTEEN minutes\l"
	.string "past!\p"
	.string "IMMORTAL: And then it'll be half past.\n"
	.string "And then it'll be night, and it'll be\l"
	.string "OVER, and nobody will have come!$"

Clock_Text_Run_Face:
	.string "It's the same face again. It's\n"
	.string "NATHANIEL's, and it's older than\l"
	.string "anything you've ever seen.$"

Clock_Text_Run_Me:
	.string "IMMORTAL: The boy with the crown went\n"
	.string "out to play. I got old. That's all I did,\l"
	.string "{PLAYER}. I got old, and then I didn't\l"
	.string "stop.$"

Clock_Text_Run_Doors:
	.string "IMMORTAL: Everybody I ever knew went\n"
	.string "out of a door. I stayed in. Somebody\l"
	.string "has to look after the house.$"

Clock_Text_Run_Vee:
	.string "IMMORTAL: “V.” found me this one. It's\n"
	.string "got good thick walls.$"

Clock_Text_Run_Letter:
	.string "IMMORTAL: And I wrote a letter. To the\n"
	.string "one of us who got AWAY. I asked him to\l"
	.string "dinner. I only want to ask him what it's\l"
	.string "like.$"

Clock_Text_Run_Afraid:
	.string "IMMORTAL: Then it was a quarter past\n"
	.string "seven, and he wasn't here. So I took off\l"
	.string "the hands.\p"
	.string "IMMORTAL: He can't be LATE, you see.\n"
	.string "Not if it's never half past.$"

Clock_Text_Run_Fight:
	.string "IMMORTAL: I've been to the funerals of\n"
	.string "STARS, child. Give me back my minute.$"

Clock_Text_Run_Again:
	.string "ERIK: …OUT OF MY… Oh, not AGAIN.\p"
	.string "IMMORTAL: Stop MENDING it!$"

Clock_Text_Run_Defeat:
	.string "…It's sixteen minutes past.$"

Clock_Text_Run_Tick:
	.string "tick… tock… tick…$"

Clock_Text_Run_Nobody:
	.string "IMMORTAL: There. You hear that? It's\n"
	.string "just going on.\p"
	.string "IMMORTAL: He isn't coming. I knew that\n"
	.string "he wasn't. That's why I stopped it.$"

Clock_Text_Run_Knock:
	.string "KNOCK. KNOCK. KNOCK.$"

Clock_Text_Run_Quiet:
	.string "Nobody moves.$"

Clock_Text_Run_Door:
	.string "IMMORTAL: …Nobody's knocked on that\n"
	.string "door for a thousand years.$"

Clock_Text_Run_Open:
	.string "ERIK: It's MY door. …It's OPEN!$"

Clock_Text_Run_Sorry:
	.string "???: Sorry I'm late! There was a WASP.$"

Clock_Text_Run_Him:
	.string "It's the old man in the straw hat. He's\n"
	.string "seventy, and he's got a sunburn.\p"
	.string "It's the PHARAOH. The last time that\n"
	.string "you saw him, he was nineteen.$"

Clock_Text_Run_Hat:
	.string "TUT: It's YOU! Same hat! I haven't seen\n"
	.string "you for fifty years! How's your WEEK\l"
	.string "been?$"

Clock_Text_Run_Fish:
	.string "TUT: I brought a fish. I caught it. …My\n"
	.string "granddaughter caught it.$"

Clock_Text_Run_Old:
	.string "IMMORTAL: You got old.$"

Clock_Text_Run_So:
	.string "TUT: So did you!$"

Clock_Text_Run_On:
	.string "IMMORTAL: No. I only went on.$"

Clock_Text_Run_Like:
	.string "IMMORTAL: What's it LIKE? Out there?$"

Clock_Text_Run_Fast:
	.string "TUT: It goes much too fast. You'd hate\n"
	.string "it.$"

Clock_Text_Run_Shop:
	.string "TUT: I had a toaster shop. I was no good\n"
	.string "at it. I got married by a river that I\l"
	.string "couldn't predict. I've been wrong about\l"
	.string "nearly EVERYTHING.$"

Clock_Text_Run_Wonderful:
	.string "TUT: It was wonderful.$"

Clock_Text_Run_End:
	.string "IMMORTAL: And then it ends.$"

Clock_Text_Run_Expect:
	.string "TUT: I expect so! I haven't looked.\p"
	.string "TUT: Is that SOUP?$"

Clock_Text_Run_Hungry:
	.string "IMMORTAL: …I'm hungry.\p"
	.string "IMMORTAL: I haven't been hungry for a\n"
	.string "thousand years.$"

Clock_Text_Run_Half:
	.string "He looks at the clock. He lets it tick.$"

Clock_Text_Run_Run:
	.string "IMMORTAL: Let it run.$"

Clock_Text_Run_ErikSit:
	.string "ERIK: That's MY… Is there any left?\p"
	.string "TUT: Sit down, lad! There's a whole fish.$"

Clock_Text_Run_ErikSat:
	.string "ERIK sits down. He doesn't know why.\n"
	.string "MINUTE brings him a spoon.$"

Clock_Text_Run_Glass:
	.string "Somewhere downstairs, somebody says,\n"
	.string "“Oh! I CAUGHT it!”$"

Clock_Text_Run_GlassNo:
	.string "Somewhere downstairs, a glass breaks,\n"
	.string "and somebody sneezes.$"

Clock_Text_Run_Scarf:
	.string "IMMORTAL: Here. It's cold where you're\n"
	.string "going. I shan't need it. I'm having my\l"
	.string "dinner.$"

Clock_Text_Run_BagFull:
	.string "Your BAG's full. He tells HOUR to take it\n"
	.string "to your PC. You hope that he's started\l"
	.string "already.$"

Clock_Text_Run_Two:
	.string "TUT: That's two of us! The soldier's\n"
	.string "next. He only knows how to win, poor\l"
	.string "man. He's found himself a hall with a lot\l"
	.string "of fists on the wall.\p"
	.string "TUT: And the lad will find YOU. He's\n"
	.string "sixteen. They do.$"

Clock_Text_Run_Gold:
	.string "IMMORTAL: Child. One more thing.\p"
	.string "IMMORTAL: Just before I stopped the\n"
	.string "clocks, something GOLD went over the\l"
	.string "house. It was looking for us. All of us.$"

Clock_Text_Run_Sun:
	.string "IMMORTAL: I've seen every sun that\n"
	.string "there is. That wasn't one.$"

Clock_Text_Run_Bye:
	.string "TUT: Mind the wasp!$"
