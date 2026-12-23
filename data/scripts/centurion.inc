@ Registones: post-game act 2, the CENTURION in MASTERS' hall. Made by scripts/post/centurion/install.py (words in words.py)
@ ------------------------------------------------------------------ the town: TEMP_11 MASTERS outside his own door, 12 the picnic by the fountain
Arena_EventScript_SetUpTown::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	call_if_eq VAR_POST_GAME_STATE, 21, Arena_EventScript_LockedOut
	call_if_ge VAR_POST_GAME_STATE, 22, Arena_EventScript_HavePicnic
	return

Arena_EventScript_LockedOut::
	clearflag FLAG_TEMP_11
	return

Arena_EventScript_HavePicnic::
	clearflag FLAG_TEMP_12
	return

Arena_EventScript_Outside::
	lock
	faceplayer
	goto_if_set FLAG_MASTERS_ASKED, Arena_EventScript_OutsideAgain
	msgbox Arena_Text_Town_Out, MSGBOX_DEFAULT
	msgbox Arena_Text_Town_OutTwo, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Arena_Text_Town_OutThree, MSGBOX_DEFAULT
	setflag FLAG_MASTERS_ASKED
	goto Arena_EventScript_OutsideAsk

Arena_EventScript_OutsideAgain::
	msgbox Arena_Text_Town_Again, MSGBOX_DEFAULT
Arena_EventScript_OutsideAsk::
	msgbox Arena_Text_Town_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Arena_EventScript_OutsideNo
	msgbox Arena_Text_Town_Yes, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	setdynamicwarp MAP_RUSTBORO_CITY, 27, 21
	warp MAP_CENTURIONS_ARENA, 9, 22
	waitstate
	release
	end

Arena_EventScript_OutsideNo::
	msgbox Arena_Text_Town_No, MSGBOX_DEFAULT
	release
	end

Arena_EventScript_PicnicCenturion::
	goto_if_ge VAR_POST_GAME_STATE, 25, Void_EventScript_PicnicAfter
	goto_if_eq VAR_POST_GAME_STATE, 24, Void_EventScript_PicnicCenturion
	msgbox Arena_Text_Town_Picnic, MSGBOX_NPC
	end

Arena_EventScript_PicnicFourth::
	goto_if_eq VAR_POST_GAME_STATE, 24, Void_EventScript_PicnicFourth
	msgbox Arena_Text_Town_PicnicFourth, MSGBOX_NPC
	end

Arena_EventScript_PicnicSilver::
	goto_if_eq VAR_POST_GAME_STATE, 24, Void_EventScript_PicnicSilver
	msgbox Arena_Text_Town_PicnicSilver, MSGBOX_NPC
	end

Arena_EventScript_MastersAfter::
	goto_if_not_defeated TRAINER_ROXANNE_1, RustboroCity_Gym_EventScript_RoxanneBefore
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Gym_EventScript_RoxanneBefore
	msgbox Arena_Text_MastersAfter, MSGBOX_NPC
	end

Arena_EventScript_Board::
	msgbox Arena_Text_Board, MSGBOX_SIGN
	end

Arena_Text_Town_Out:
	.string "MASTERS: Don't say anything. I've lost\n"
	.string "my hall.\p"
	.string "MASTERS: A kid in a red cape walked in\n"
	.string "and said, “I'll fight you for it.” I said\l"
	.string "fine. I beat him in four minutes.$"

Arena_Text_Town_OutTwo:
	.string "MASTERS: …Then there was a funny light,\n"
	.string "and he walked in and said, “I'll fight\l"
	.string "you for it.”\p"
	.string "MASTERS: He did that THIRTY-ONE TIMES.\n"
	.string "By the end he knew my moves better\l"
	.string "than I do. Do you know how that FEELS?$"

Arena_Text_Town_OutThree:
	.string "You think about your battle with\n"
	.string "MASTERS.\p"
	.string "MASTERS: …All right. Yes. I heard it as I\n"
	.string "said it.$"

Arena_Text_Town_Again:
	.string "MASTERS: He's still in there, on MY\n"
	.string "podium.$"

Arena_Text_Town_Ask:
	.string "MASTERS: He's put sand on my floor. He's\n"
	.string "put WIGS on my dummies. You go in, I'll\l"
	.string "hold the bucket. Deal?$"

Arena_Text_Town_No:
	.string "MASTERS: Take your time. He does.$"

Arena_Text_Town_Yes:
	.string "MASTERS: Stay off the sand till you're\n"
	.string "ready. And don't let him talk to you\l"
	.string "about winning. He hasn't got any other\l"
	.string "subject.$"

Arena_Text_Town_Picnic:
	.string "CENTURION: {PLAYER}! I lost the sack\n"
	.string "race!\p"
	.string "CENTURION: I fell over a DOG! Nobody\n"
	.string "has ever fallen over a dog like that!\l"
	.string "I'd like to do it again, but I think I'll\l"
	.string "do it NEXT week.$"

Arena_Text_Town_PicnicFourth:
	.string "FOURTH: It's joint fourth now. I've had\n"
	.string "to cut the medal in half.\p"
	.string "FOURTH: …It's quite nice, actually. It\n"
	.string "was only cardboard.$"

Arena_Text_Town_PicnicSilver:
	.string "SILVER: Do you know what I like about\n"
	.string "second place? You get to watch.$"

Arena_Text_Board:
	.string "MISSIONS. Three of the four strings\n"
	.string "have been cut. Someone has pinned half\l"
	.string "a cardboard medal on the third one.\p"
	.string "The last string goes all the way around\n"
	.string "the board, twice, and stops at a photo\l"
	.string "of YOU.\p"
	.string "Under it, somebody has written “I KNOW\n"
	.string "WHERE YOU LIVE. SORRY. THAT SOUNDED\l"
	.string "WRONG.”$"

Arena_Text_MastersAfter:
	.string "MASTERS: I got my hall back. I've kept\n"
	.string "the podium. I've turned it round, so it's\l"
	.string "a bench.\p"
	.string "MASTERS: I kept the wigs as well. Don't\n"
	.string "tell anyone.$"

@ ------------------------------------------------------------------ the arena. TEMP_1 the red spot is live, TEMP_4 1 the first visit, 2 he has turned it back
Arena_EventScript_SetUp::
	setdynamicwarp MAP_RUSTBORO_CITY, 27, 21
	setvar VAR_TEMP_1, 1
	call_if_unset FLAG_SAW_THE_ARENA, Arena_EventScript_First
	call_if_set FLAG_THE_GAMES_REWOUND, Arena_EventScript_Second
	end

Arena_EventScript_First::
	setvar VAR_TEMP_4, 1
	return

Arena_EventScript_Second::
	setvar VAR_TEMP_1, 0
	setvar VAR_TEMP_4, 2
	return

Arena_EventScript_Facing::
	map_script_2 VAR_TEMP_5, 0, Arena_EventScript_FaceUp
	.2byte 0

Arena_EventScript_FaceUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

Arena_EventScript_OnFrame::
	map_script_2 VAR_TEMP_4, 1, Arena_EventScript_Arrive
	map_script_2 VAR_TEMP_4, 2, Arena_EventScript_Rewound
	.2byte 0

Arena_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_4, 0
	setflag FLAG_SAW_THE_ARENA
	delay 30
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Arena_EventScript_M_LookUp
	waitmovement LOCALID_CAMERA
	delay 20
	playse SE_CLICK
	delay 20
	msgbox Arena_Text_Hello, MSGBOX_DEFAULT
	closemessage
	playse SE_APPLAUSE
	delay 60
	msgbox Arena_Text_Crowd, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Arena_EventScript_M_LookDown
	waitmovement LOCALID_CAMERA
	special RemoveCameraObject
	msgbox Arena_Text_Corner, MSGBOX_DEFAULT
	releaseall
	end

Arena_EventScript_Masters::
	lock
	faceplayer
	msgbox Arena_Text_Bucket, MSGBOX_DEFAULT
	playse SE_M_WHIRLPOOL
	special HealPlayerParty
	goto_if_unset FLAG_BEAT_FOURTH, Arena_EventScript_NextFourth
	goto_if_unset FLAG_BEAT_BRONZE, Arena_EventScript_NextBronze
	goto_if_unset FLAG_BEAT_SILVER, Arena_EventScript_NextSilver
	goto Arena_EventScript_NextHim

Arena_EventScript_Bell::
	msgbox Arena_Text_Bell, MSGBOX_DEFAULT
	playse SE_M_WHIRLPOOL
	special HealPlayerParty
	goto_if_unset FLAG_BEAT_BRONZE, Arena_EventScript_NextBronze
	goto_if_unset FLAG_BEAT_SILVER, Arena_EventScript_NextSilver
	goto Arena_EventScript_NextHim

Arena_EventScript_NextFourth::
	msgbox Arena_Text_NextFourth, MSGBOX_DEFAULT
Arena_EventScript_End::
	applymovement LOCALID_ARENA_MASTERS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	releaseall
	end

Arena_EventScript_NextBronze::
	msgbox Arena_Text_NextBronze, MSGBOX_DEFAULT
	applymovement LOCALID_ARENA_MASTERS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	releaseall
	end

Arena_EventScript_NextSilver::
	msgbox Arena_Text_NextSilver, MSGBOX_DEFAULT
	applymovement LOCALID_ARENA_MASTERS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	releaseall
	end

Arena_EventScript_NextHim::
	msgbox Arena_Text_NextHim, MSGBOX_DEFAULT
	applymovement LOCALID_ARENA_MASTERS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	releaseall
	end

Arena_EventScript_Stool::
	msgbox Arena_Text_Stool, MSGBOX_SIGN
	end

Arena_EventScript_Podium::
	msgbox Arena_Text_Podium, MSGBOX_SIGN
	end

Arena_EventScript_Centurion::
	msgbox Arena_Text_Centurion, MSGBOX_SIGN
	end

Arena_EventScript_Fourth::
	goto_if_set FLAG_BEAT_FOURTH, Arena_EventScript_FourthDone
	msgbox Arena_Text_Fourth, MSGBOX_SIGN
	end

Arena_EventScript_FourthDone::
	msgbox Arena_Text_FourthDone, MSGBOX_SIGN
	end

Arena_EventScript_Bronze::
	goto_if_set FLAG_BEAT_BRONZE, Arena_EventScript_BronzeDone
	msgbox Arena_Text_Bronze, MSGBOX_SIGN
	end

Arena_EventScript_BronzeDone::
	msgbox Arena_Text_BronzeDone, MSGBOX_SIGN
	end

Arena_EventScript_Silver::
	goto_if_set FLAG_BEAT_SILVER, Arena_EventScript_SilverDone
	msgbox Arena_Text_Silver, MSGBOX_SIGN
	end

Arena_EventScript_SilverDone::
	msgbox Arena_Text_SilverDone, MSGBOX_SIGN
	end

Arena_EventScript_Spot::
	lockall
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto_if_unset FLAG_BEAT_FOURTH, Arena_EventScript_RoundFourth
	goto_if_unset FLAG_BEAT_BRONZE, Arena_EventScript_RoundBronze
	goto_if_unset FLAG_BEAT_SILVER, Arena_EventScript_RoundSilver
	goto Arena_EventScript_RoundHim

Arena_EventScript_RoundFourth::
	applymovement LOCALID_ARENA_FOURTH, Arena_EventScript_M_FourthComes
	waitmovement LOCALID_ARENA_FOURTH
	msgbox Arena_Text_FourthFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_FOURTH, Arena_Text_FourthDefeat
	lockall
	setflag FLAG_BEAT_FOURTH
	msgbox Arena_Text_FourthAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ARENA_FOURTH, Arena_EventScript_M_FourthGoes
	waitmovement LOCALID_ARENA_FOURTH
	goto Arena_EventScript_Bell

Arena_EventScript_RoundBronze::
	applymovement LOCALID_ARENA_BRONZE, Arena_EventScript_M_BronzeComes
	waitmovement LOCALID_ARENA_BRONZE
	msgbox Arena_Text_BronzeFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BRONZE, Arena_Text_BronzeDefeat
	lockall
	setflag FLAG_BEAT_BRONZE
	msgbox Arena_Text_BronzeAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ARENA_BRONZE, Arena_EventScript_M_BronzeGoes
	waitmovement LOCALID_ARENA_BRONZE
	goto Arena_EventScript_Bell

Arena_EventScript_RoundSilver::
	applymovement LOCALID_ARENA_SILVER, Arena_EventScript_M_SilverComes
	waitmovement LOCALID_ARENA_SILVER
	msgbox Arena_Text_SilverFight, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SILVER, Arena_Text_SilverDefeat
	lockall
	setflag FLAG_BEAT_SILVER
	msgbox Arena_Text_SilverAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ARENA_SILVER, Arena_EventScript_M_SilverGoes
	waitmovement LOCALID_ARENA_SILVER
	goto Arena_EventScript_Bell

Arena_EventScript_RoundHim::
	goto_if_set FLAG_MET_THE_CENTURION, Arena_EventScript_HimAgain
	msgbox Arena_Text_Him, MSGBOX_DEFAULT
	closemessage
	playse SE_APPLAUSE
	applymovement LOCALID_ARENA_CENTURION, Arena_EventScript_M_LeapsDown
	waitmovement LOCALID_ARENA_CENTURION
	msgbox Arena_Text_Come, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Arena_Text_Face, MSGBOX_DEFAULT
	closemessage
	msgbox Arena_Text_Me, MSGBOX_DEFAULT
	msgbox Arena_Text_Never, MSGBOX_DEFAULT
	msgbox Arena_Text_Vee, MSGBOX_DEFAULT
	closemessage
	delay 20
	setflag FLAG_MET_THE_CENTURION
	msgbox Arena_Text_Fight, MSGBOX_DEFAULT
	closemessage
	goto Arena_EventScript_Battle

Arena_EventScript_HimAgain::
	applymovement LOCALID_ARENA_CENTURION, Arena_EventScript_M_LeapsDown
	waitmovement LOCALID_ARENA_CENTURION
	msgbox Arena_Text_Again, MSGBOX_DEFAULT
	call BossMemory_EventScript_NathanielCounts
	msgbox Arena_Text_Fight, MSGBOX_DEFAULT
	closemessage
Arena_EventScript_Battle::
	trainerbattle_no_intro TRAINER_CENTURION, Arena_Text_Defeat
	lockall
	fadeoutbgm 0
	delay 50
	msgbox Arena_Text_NoNo, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Arena_Text_Hand, MSGBOX_DEFAULT
	closemessage
	delay 30
	setflag FLAG_THE_GAMES_REWOUND
	special HealPlayerParty
	playse SE_M_DETECT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox Arena_Text_ReadyBack, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DETECT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox Arena_Text_ReadyBackTwo, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DETECT
	warpwhitefade MAP_CENTURIONS_ARENA, 9, 10
	waitstate
	releaseall
	end

@ ------------------------------------------------------------------ he has turned it back
Arena_EventScript_Rewound::
	lockall
	setvar VAR_TEMP_4, 0
	setvar VAR_TEMP_6, 0
	clearflag FLAG_THE_GAMES_REWOUND
	delay 30
	playse SE_CLICK
	delay 20
	msgbox Arena_Text_Hello2, MSGBOX_DEFAULT
	closemessage
	playse SE_APPLAUSE
	applymovement LOCALID_ARENA_CENTURION, Arena_EventScript_M_LeapsDown
	waitmovement LOCALID_ARENA_CENTURION
	msgbox Arena_Text_Come2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Arena_Text_Sweat, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ARENA_MASTERS, Arena_EventScript_M_MastersComes
	waitmovement LOCALID_ARENA_MASTERS
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	msgbox Arena_Text_Psst, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
Arena_EventScript_AskAgain::
	msgbox Arena_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Arena_EventScript_SitDown
	closemessage
	playse SE_M_DETECT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	addvar VAR_TEMP_6, 1
	goto_if_eq VAR_TEMP_6, 1, Arena_EventScript_LoopOne
	goto_if_eq VAR_TEMP_6, 2, Arena_EventScript_LoopTwo
	msgbox Arena_Text_Loop3, MSGBOX_DEFAULT
	closemessage
	goto Arena_EventScript_AskAgain

Arena_EventScript_LoopOne::
	msgbox Arena_Text_Loop1, MSGBOX_DEFAULT
	closemessage
	goto Arena_EventScript_AskAgain

Arena_EventScript_LoopTwo::
	msgbox Arena_Text_Loop2, MSGBOX_DEFAULT
	closemessage
	goto Arena_EventScript_AskAgain

Arena_EventScript_SitDown::
	closemessage
	fadeoutbgm 1
	delay 30
	msgbox Arena_Text_Sit, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Arena_Text_What, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Arena_Text_You, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ARENA_CENTURION, Common_Movement_QuestionMark
	waitmovement LOCALID_ARENA_CENTURION
	msgbox Arena_Text_Cant, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	delay 20
	msgbox Arena_Text_Speaker, MSGBOX_DEFAULT
	closemessage
	playse SE_APPLAUSE
	delay 90
	playse SE_CLICK
	msgbox Arena_Text_Tape, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox Arena_Text_Quiet, MSGBOX_DEFAULT
	closemessage
	delay 90
	msgbox Arena_Text_Now, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Arena_Text_That, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Arena_Text_Stay, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_ARENA_CENTURION, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_ARENA_CENTURION
	msgbox Arena_Text_Many, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Arena_Text_Count, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Arena_Text_Good, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Arena_Text_Ninth, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Arena_Text_Tried, MSGBOX_DEFAULT
	closemessage
	delay 50
	playbgm MUS_RS_DINNER, FALSE
	applymovement LOCALID_ARENA_FOURTH, Arena_EventScript_M_FourthAsks
	waitmovement LOCALID_ARENA_FOURTH
	applymovement LOCALID_ARENA_CENTURION, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_ARENA_CENTURION
	waitmovement LOCALID_PLAYER
	msgbox Arena_Text_Cake, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Arena_Text_Biggest, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Arena_Text_Nobody, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Arena_Text_Joint, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_ARENA_CENTURION, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_ARENA_CENTURION
	msgbox Arena_Text_Belt, MSGBOX_DEFAULT
	giveitem ITEM_CHOICE_BAND
	call_if_eq VAR_RESULT, FALSE, Arena_EventScript_BagFull
	closemessage
	delay 30
	msgbox Arena_Text_Self, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Arena_Text_SelfTwo, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	delay 30
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox Arena_Text_Boom, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ARENA_CENTURION, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_ARENA_FOURTH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_ARENA_MASTERS, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_ARENA_BRONZE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_ARENA_SILVER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_ARENA_CENTURION
	waitmovement LOCALID_ARENA_FOURTH
	waitmovement LOCALID_ARENA_MASTERS
	waitmovement LOCALID_ARENA_BRONZE
	waitmovement LOCALID_ARENA_SILVER
	msgbox Arena_Text_Dust, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Arena_Text_Roof, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Arena_Text_Wont, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox Arena_Text_Gone, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_ARENA_MASTERS, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_ARENA_CENTURION, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_ARENA_MASTERS
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_ARENA_CENTURION
	msgbox Arena_Text_Bye, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 22
	fadescreen FADE_TO_BLACK
	warp MAP_RUSTBORO_CITY, 27, 20
	waitstate
	releaseall
	end

Arena_EventScript_BagFull::
	addpcitem ITEM_CHOICE_BAND
	msgbox Arena_Text_BagFull, MSGBOX_DEFAULT
	return

Arena_EventScript_M_FourthComes:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

Arena_EventScript_M_FourthGoes:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_in_place_faster_down
	step_end

Arena_EventScript_M_BronzeComes:
	walk_right
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

Arena_EventScript_M_BronzeGoes:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_left
	walk_in_place_faster_down
	step_end

Arena_EventScript_M_SilverComes:
	walk_left
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	step_end

Arena_EventScript_M_SilverGoes:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_down
	step_end

Arena_EventScript_M_LookUp:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Arena_EventScript_M_LookDown:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

Arena_EventScript_M_LeapsDown:
	delay_16
	jump_2_down
	jump_2_down
	step_end

Arena_EventScript_M_MastersComes:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

Arena_EventScript_M_FourthAsks:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

Arena_Text_Hello:
	.string "…CLICK.\p"
	.string "SPEAKER: LADIES AND GENTLEMEN! AND\n"
	.string "LADIES! AND GENTLEMEN!\p"
	.string "SPEAKER: THREE THOUSAND AND ELEVEN\n"
	.string "FIGHTS! THREE THOUSAND AND ELEVEN\l"
	.string "WINS! …CLICK.$"

Arena_Text_Crowd:
	.string "The crowd goes wild. The crowd is made\n"
	.string "of wood.$"

Arena_Text_Corner:
	.string "MASTERS: Right. I'm in your corner.\n"
	.string "There's three of them before you get\l"
	.string "to him.\p"
	.string "MASTERS: Stand on the red spot when\n"
	.string "you want a fight. Come and see ME when\l"
	.string "you want the bucket.$"

Arena_Text_Bucket:
	.string "MASTERS: Hold still.\p"
	.string "{NARRATOR}He empties the bucket over your team.\n"
	.string "They all feel much better.$"

Arena_Text_NextFourth:
	.string "MASTERS: First up is the one with the\n"
	.string "box on his head. Don't laugh. He's\l"
	.string "sensitive.$"

Arena_Text_NextBronze:
	.string "MASTERS: BRONZE next. It's all fire.\n"
	.string "Don't stand close.$"

Arena_Text_NextSilver:
	.string "MASTERS: SILVER next. He used to be\n"
	.string "the best there was. He had it for an\l"
	.string "afternoon.$"

Arena_Text_NextHim:
	.string "MASTERS: That's all three. Only HIM now.\p"
	.string "MASTERS: Kid… watch him when he loses.\n"
	.string "I can't tell you what I mean. I just\l"
	.string "KNOW I've seen it.$"

Arena_Text_Stool:
	.string "There's a stool, a towel and a bucket.\n"
	.string "The bucket says “MASTERS” on it. So\l"
	.string "does the stool. So does the towel.$"

Arena_Text_Podium:
	.string "Someone has polished the top step\n"
	.string "until you can see your face in it.\p"
	.string "There's a small worn patch where he\n"
	.string "stands. Nobody has ever stood\l"
	.string "anywhere else.$"

Arena_Text_Fourth:
	.string "FOURTH: There isn't a step for fourth. I\n"
	.string "asked.$"

Arena_Text_FourthDone:
	.string "FOURTH: I lost to you AND to him. Am I\n"
	.string "fifth now? Is there a fifth?$"

Arena_Text_Bronze:
	.string "BRONZE: Third best in all of history. My\n"
	.string "mum's got it on the fridge.$"

Arena_Text_BronzeDone:
	.string "BRONZE: Good fight! You go home if you\n"
	.string "like. He won't let US go. He says that he\l"
	.string "needs somebody to be better than.$"

Arena_Text_Silver:
	.string "SILVER: So close. That's what they'll\n"
	.string "put on my grave. “So close.”$"

Arena_Text_SilverDone:
	.string "SILVER: Oh, I NEEDED that. I haven't\n"
	.string "lost to anyone new in years.$"

Arena_Text_Centurion:
	.string "CENTURION: Not yet, challenger. You\n"
	.string "climb the steps ONE at a time.$"

Arena_Text_FourthFight:
	.string "SPEAKER: IN THE RED CORNER… NO, HE\n"
	.string "ISN'T ALLOWED A CORNER! IT'S FOURTH!\p"
	.string "FOURTH: Hello! I made the helmet myself.\p"
	.string "FOURTH: I'm a champion as well, you\n"
	.string "know. I came fourth in the whole ROMAN\l"
	.string "EMPIRE. It was quite big.$"

Arena_Text_FourthDefeat:
	.string "That's fair.$"

Arena_Text_FourthAfter:
	.string "FOURTH: Well done! You fight like\n"
	.string "someone who's got somewhere to be.\p"
	.string "FOURTH: We have a picnic on Sundays,\n"
	.string "the three of us, behind the stands.\l"
	.string "There's cake. HE'S never come. He says,\l"
	.string "“What does the winner get?”$"

Arena_Text_BronzeFight:
	.string "SPEAKER: HE'S HOT! HE'S HEAVY! HE'S\n"
	.string "THIRD! IT'S BRONZE!\p"
	.string "BRONZE: I beat an emperor, two kings\n"
	.string "and a volcano! And then I met a boy\l"
	.string "who'd already seen it!$"

Arena_Text_BronzeDefeat:
	.string "Straight to the fridge.$"

Arena_Text_BronzeAfter:
	.string "BRONZE: You know what's funny? The\n"
	.string "first time I fought him, I'd swear I WON.\p"
	.string "BRONZE: I've got this feeling in my\n"
	.string "arms. Like they remember something\l"
	.string "that I don't.$"

Arena_Text_SilverFight:
	.string "SPEAKER: HE ALMOST DID IT! ALMOST! IT'S\n"
	.string "SILVER!\p"
	.string "SILVER: He was good, the boy. He was\n"
	.string "REALLY good. He tried things. Then one\l"
	.string "day he stopped trying things, and he's\l"
	.string "never lost since.$"

Arena_Text_SilverDefeat:
	.string "So close.$"

Arena_Text_SilverAfter:
	.string "SILVER: He's never thrown a punch that\n"
	.string "he wasn't sure of. Not in three\l"
	.string "thousand fights.\p"
	.string "SILVER: I'd rather be second.$"

Arena_Text_Bell:
	.string "MASTERS throws you a wet towel, and\n"
	.string "then the bucket. Your team feels much\l"
	.string "better.$"

Arena_Text_Him:
	.string "SPEAKER: AND NOW! UNBEATEN!\n"
	.string "UNEQUALLED! UNDER THE HAT! THE\l"
	.string "CENTURION!$"

Arena_Text_Come:
	.string "CENTURION: At last. Somebody NEW.$"

Arena_Text_Face:
	.string "He's about twenty. It's NATHANIEL's\n"
	.string "face, with a helmet on.$"

Arena_Text_Me:
	.string "CENTURION: The boy with the crown went\n"
	.string "out to play. The old man lets his clocks\l"
	.string "run. They both LOST, {PLAYER}. I heard\l"
	.string "all about it.$"

Arena_Text_Never:
	.string "CENTURION: I never have. I've fought\n"
	.string "gods, and I've fought a bear. Three\l"
	.string "thousand and eleven, and nought. Ask\l"
	.string "me how!$"

Arena_Text_Vee:
	.string "CENTURION: “V.” sent me a list of\n"
	.string "everyone alive who was worth beating.\l"
	.string "It had one name on it, and it wasn't his.$"

Arena_Text_Fight:
	.string "CENTURION: Three thousand and TWELVE!$"

Arena_Text_Again:
	.string "CENTURION: Back again? I don't\n"
	.string "remember saying that you could be FUN.$"

Arena_Text_Defeat:
	.string "…No.$"

Arena_Text_NoNo:
	.string "CENTURION: No. No, no, no. That isn't how\n"
	.string "it goes.$"

Arena_Text_Hand:
	.string "He puts his hand on his belt. It's\n"
	.string "shaking. There's a little dial on it.$"

Arena_Text_ReadyBack:
	.string "!EVLEWT DNA DNASUOHT EERHT$"

Arena_Text_ReadyBackTwo:
	.string "!NEMELTNEG DNA SEIDAL$"

Arena_Text_Hello2:
	.string "…CLICK.\p"
	.string "SPEAKER: LADIES AND GENTLEMEN! AND\n"
	.string "LADIES! AND GENTLEMEN!\p"
	.string "SPEAKER: THREE THOUSAND AND ELEVEN\n"
	.string "FIGHTS! THREE THOUSAND AND ELEVEN\l"
	.string "WINS! …CLICK.$"

Arena_Text_Come2:
	.string "CENTURION: At last. Somebody… NEW.$"

Arena_Text_Sweat:
	.string "His hand's still shaking. He's looking at\n"
	.string "your POKéMON as though he's seen them\l"
	.string "before.$"

Arena_Text_Psst:
	.string "MASTERS: Psst. Kid. You just BEAT him. I\n"
	.string "never forget a fight. He's turned it\l"
	.string "back.\p"
	.string "MASTERS: That's how he does it! He isn't\n"
	.string "unbeaten! He just doesn't STOP until he\l"
	.string "wins!$"

Arena_Text_Ask:
	.string "CENTURION: Three thousand and TWELVE!\p"
	.string "{NARRATOR}Fight him again?$"

Arena_Text_Loop1:
	.string "You fight him. You win.\p"
	.string "He turns it back.\p"
	.string "CENTURION: At last. Somebody new.\n"
	.string "…Hello, {PLAYER}.$"

Arena_Text_Loop2:
	.string "You fight him. You win. You fight him.\n"
	.string "You win. You fight him. You win.\p"
	.string "He turns it back.\p"
	.string "MASTERS: That's nineteen. That last one\n"
	.string "was over in two moves.$"

Arena_Text_Loop3:
	.string "You fight him. You win.\p"
	.string "He turns it back.\p"
	.string "MASTERS: That's forty-one. You can't\n"
	.string "beat him, kid. He's very good at being\l"
	.string "beaten. What does he do when somebody\l"
	.string "just… DOESN'T?$"

Arena_Text_Sit:
	.string "You sit down on the sand.$"

Arena_Text_What:
	.string "CENTURION: What are you doing? Get up.\n"
	.string "I haven't won yet.$"

Arena_Text_You:
	.string "You tell him that he has. He wins. Well\n"
	.string "done.$"

Arena_Text_Cant:
	.string "CENTURION: You can't just… We haven't…\p"
	.string "MASTERS: Counts as a win. I'm the\n"
	.string "referee.\p"
	.string "CENTURION: Since WHEN?\p"
	.string "MASTERS: Since it's my hall.$"

Arena_Text_Speaker:
	.string "SPEAKER: THREE THOUSAND AND TWELVE!\n"
	.string "THE WINNER! THE WINNER! THE WINNER!\l"
	.string "…CLICK.$"

Arena_Text_Tape:
	.string "The tape's run out.$"

Arena_Text_Quiet:
	.string "Nobody claps. They can't. They're made\n"
	.string "of wood.$"

Arena_Text_Now:
	.string "CENTURION: …What happens now?$"

Arena_Text_That:
	.string "MASTERS: That's it, son. That's all there\n"
	.string "is after it. Then you sweep up.$"

Arena_Text_Stay:
	.string "CENTURION: I never stayed to look.\n"
	.string "There was always another one.$"

Arena_Text_Many:
	.string "CENTURION: MASTERS. You never forget a\n"
	.string "fight. …How many did I lose? Really?$"

Arena_Text_Count:
	.string "MASTERS: Today? Forty-two.\p"
	.string "MASTERS: Before that I stopped at nine\n"
	.string "thousand. I ran out of fingers.$"

Arena_Text_Good:
	.string "CENTURION: Was I any GOOD?$"

Arena_Text_Ninth:
	.string "MASTERS: The ninth one today was\n"
	.string "beautiful. You tried something. I'd\l"
	.string "never seen it before, and I've seen\l"
	.string "everything.\p"
	.string "MASTERS: You lost by a mile. It was the\n"
	.string "best fight I ever saw in this hall.$"

Arena_Text_Tried:
	.string "CENTURION: I tried something.\p"
	.string "CENTURION: I haven't tried anything\n"
	.string "since I was a boy. You can't, if you have\l"
	.string "to win.$"

Arena_Text_Cake:
	.string "FOURTH: Excuse me. It's Sunday.\p"
	.string "FOURTH: There's cake.$"

Arena_Text_Biggest:
	.string "CENTURION: What does the winner get?$"

Arena_Text_Nobody:
	.string "FOURTH: Nobody wins it. It's a CAKE.$"

Arena_Text_Joint:
	.string "CENTURION: …Could I be fourth?\p"
	.string "FOURTH: That's MY… Oh, go on. Joint\n"
	.string "fourth.$"

Arena_Text_Belt:
	.string "He takes off his belt and gives it to\n"
	.string "you. Without the dial, it's only a belt.\p"
	.string "CENTURION: Have it. If I keep it, I'll\n"
	.string "want this back tomorrow. This one. I\l"
	.string "don't want to get it RIGHT.$"

Arena_Text_BagFull:
	.string "Your BAG's full. SILVER offers to run it\n"
	.string "to your PC. He almost makes it. BRONZE\l"
	.string "goes.$"

Arena_Text_Self:
	.string "CENTURION: There was one that I never\n"
	.string "beat. HIM. He came here with a blue\l"
	.string "face, and he didn't bring a crowd.\p"
	.string "CENTURION: I turned it back, and he was\n"
	.string "still there. I turned it back again, and\l"
	.string "he'd ALREADY WON.$"

Arena_Text_SelfTwo:
	.string "CENTURION: He was the loneliest man\n"
	.string "I've ever seen. He's what you get if\l"
	.string "nobody ever sits down.$"

Arena_Text_Boom:
	.string "THUMP.$"

Arena_Text_Dust:
	.string "Something has landed on the roof. Dust\n"
	.string "comes down on the sand, and it's\l"
	.string "shining.$"

Arena_Text_Roof:
	.string "MASTERS: …That's been up there since\n"
	.string "the second round.\p"
	.string "SILVER: What is it?\p"
	.string "MASTERS: It's gold. It's a man. He isn't\n"
	.string "clapping.$"

Arena_Text_Wont:
	.string "CENTURION: I've fought gods. I won't\n"
	.string "fight that.\p"
	.string "CENTURION: It was looking at me the way\n"
	.string "that I look at a list.$"

Arena_Text_Gone:
	.string "THUMP. It's gone.$"

Arena_Text_Bye:
	.string "MASTERS: One more of them, isn't there?\n"
	.string "The young one.\p"
	.string "MASTERS: You won't find him. Boys like\n"
	.string "that find YOU. Mind the sand on your\l"
	.string "way out.$"
