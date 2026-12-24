EverGrandeCity_ChampionsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_ChampionsRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_ChampionsRoom_OnFrame
	.byte 0

EverGrandeCity_ChampionsRoom_OnTransition:
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	end

EverGrandeCity_ChampionsRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_ChampionsRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

@ ------------------------------------------------------------------ NATHANIEL has been waiting for exactly you
EverGrandeCity_ChampionsRoom_EventScript_EnterRoom::
	lockall
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp4
	waitmovement 0
	delay 20
	@ a look at the window behind him, where all of time runs past
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, EverGrandeCity_ChampionsRoom_Movement_LookAtTime
	waitmovement 0
	delay 70
	msgbox EverGrandeCity_ChampionsRoom_Text_Late, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EverGrandeCity_ChampionsRoom_Movement_LookBack
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_ComeCloser
	waitmovement 0
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	call BossMemory_EventScript_NathanielCounts
	setvar VAR_0x8004, TRAINER_WALLACE
	trainerbattle_no_intro TRAINER_WALLACE, EverGrandeCity_ChampionsRoom_Text_Defeat
	@ he gets out of the chair
	playse SE_CLICK
	addobject LOCALID_CHAMPIONS_ROOM_CHAIR
	addobject LOCALID_CHAMPIONS_ROOM_NATHANIEL
	removeobject LOCALID_CHAMPIONS_ROOM_SEATED
	applymovement LOCALID_CHAMPIONS_ROOM_NATHANIEL, EverGrandeCity_ChampionsRoom_Movement_NathanielStandsUp
	waitmovement 0
	delay 20
	call BossMemory_EventScript_NathanielLostOnce
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 4
	delay 60
	msgbox EverGrandeCity_ChampionsRoom_Text_HisName, MSGBOX_DEFAULT
	closemessage
	delay 60
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playse SE_M_EARTHQUAKE
	delay 30
	msgbox EverGrandeCity_ChampionsRoom_Text_SixHoles, MSGBOX_DEFAULT
	closemessage
	@ JAMES
	playse SE_EXIT
	addobject LOCALID_CHAMPIONS_ROOM_JAMES
	applymovement LOCALID_CHAMPIONS_ROOM_JAMES, EverGrandeCity_ChampionsRoom_Movement_JamesRunsIn
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playbgm MUS_RS_JAMES, FALSE
	msgbox EverGrandeCity_ChampionsRoom_Text_JamesNote, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_NATHANIEL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_NoIdea, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_JAMES, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_JamesWhoIsThis, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_NATHANIEL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_Rewind, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_WHITE
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	msgbox EverGrandeCity_ChampionsRoom_Text_TheDoor, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_NATHANIEL, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_M_MORNING_SUN
	addobject LOCALID_CHAMPIONS_ROOM_TIME_DOOR
	turnobject LOCALID_CHAMPIONS_ROOM_TIME_DOOR, DIR_NORTH
	delay 14
	turnobject LOCALID_CHAMPIONS_ROOM_TIME_DOOR, DIR_EAST
	delay 6
	turnobject LOCALID_CHAMPIONS_ROOM_TIME_DOOR, DIR_WEST
	delay 6
	turnobject LOCALID_CHAMPIONS_ROOM_TIME_DOOR, DIR_SOUTH
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_CHAMPIONS_ROOM_JAMES, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox EverGrandeCity_ChampionsRoom_Text_GoodThing, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_NATHANIEL, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_SayHi, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_BEAT_NATHANIEL
	setvar VAR_ELITE_4_STATE, 0
	clearflag FLAG_DEFEATED_ELITE_4_SIDNEY
	clearflag FLAG_DEFEATED_ELITE_4_PHOEBE
	clearflag FLAG_DEFEATED_ELITE_4_GLACIA
	clearflag FLAG_DEFEATED_ELITE_4_DRAKE
	setvar VAR_MT_VOR_STATE, 1
	applymovement LOCALID_CHAMPIONS_ROOM_JAMES, EverGrandeCity_ChampionsRoom_Movement_JamesThroughDoor
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerThroughDoor
	applymovement LOCALID_CHAMPIONS_ROOM_NATHANIEL, EverGrandeCity_ChampionsRoom_Movement_NathanielWatches
	waitmovement 0
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	warpsilent MAP_ROUTE122, 24, 31
	waitstate
	releaseall
	end

EverGrandeCity_ChampionsRoom_Movement_LookAtTime:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_LookBack:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

EverGrandeCity_ChampionsRoom_Movement_ComeCloser:
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_NathanielStandsUp:
	jump_down
	delay_16
	step_end

EverGrandeCity_ChampionsRoom_Movement_JamesRunsIn:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_in_place_faster_right
	step_end

EverGrandeCity_ChampionsRoom_Movement_JamesThroughDoor:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_PlayerThroughDoor:
	delay_16
	delay_16
	delay_16
	delay_16
	walk_right
	walk_right
	walk_right
	walk_up
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_NathanielWatches:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

EverGrandeCity_ChampionsRoom_Text_Late:
	.string "???: You're eleven seconds late.\p"
	.string "???: You stopped to look at the stairs.\n"
	.string "Everybody stops to look at the stairs.$"

EverGrandeCity_ChampionsRoom_Text_IntroSpeech:
	.string "NATHANIEL: Don't sit down. There's only\n"
	.string "one chair.\p"
	.string "NATHANIEL: You know me. MR. TIMELY,\n"
	.string "with the postcards. I told you I'd be\l"
	.string "sitting down.\p"
	.string "NATHANIEL: My real name is NATHANIEL.\n"
	.string "I'm the CHAMPION. I've also seen how\l"
	.string "everything ends, but that's more of a\l"
	.string "hobby.\p"
	.string "NATHANIEL: You picked your partner in\n"
	.string "BROOKLET TOWN. You beat MASTERS, then\l"
	.string "ERIK, then FLINT. I could do the whole\l"
	.string "list. I HAVE done the whole list.\p"
	.string "NATHANIEL: I knew about every battle\n"
	.string "before you woke up that morning.\p"
	.string "NATHANIEL: But this one's my favorite.\n"
	.string "Do you know why?\p"
	.string "NATHANIEL: Because it's the LAST thing\n"
	.string "I know. After this battle, the page is\l"
	.string "blank.\p"
	.string "NATHANIEL: I don't know what happens\n"
	.string "next. I haven't been able to say that in\l"
	.string "a very, VERY long time.\p"
	.string "NATHANIEL: So come on, {PLAYER}.\n"
	.string "Surprise me.$"

EverGrandeCity_ChampionsRoom_Text_Defeat:
	.string "Ha. HA!\p"
	.string "I didn't see that! I didn't SEE that\n"
	.string "coming!$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech:
	.string "NATHANIEL: Look at that. I'm standing\n"
	.string "up. I haven't stood up since before\l"
	.string "this place had a roof.\p"
	.string "NATHANIEL: Congratulations, CHAMPION.\n"
	.string "There's no crown. I looked.\p"
	.string "NATHANIEL: Now, the bad news. There's\n"
	.string "always bad news. It's how you know the\l"
	.string "good news was real.\p"
	.string "NATHANIEL: You've been chasing\n"
	.string "somebody nobody wants to name. They\l"
	.string "say HE. They say HIM. They think the\l"
	.string "name can hear them.\p"
	.string "NATHANIEL: I'm going to say it.$"

EverGrandeCity_ChampionsRoom_Text_HisName:
	.string "NATHANIEL: THANATOS.$"

EverGrandeCity_ChampionsRoom_Text_SixHoles:
	.string "NATHANIEL: …Yes. It can hear us. That\n"
	.string "part's true.\p"
	.string "NATHANIEL: THANATOS has a gauntlet\n"
	.string "with six holes in it, and nothing to put\l"
	.string "in them. You're carrying five of his six\l"
	.string "stones.\p"
	.string "NATHANIEL: The last one is at the top\n"
	.string "of MT. VOR. He's walking up there right\l"
	.string "now.\p"
	.string "NATHANIEL: He isn't looking for you,\n"
	.string "{PLAYER}. He doesn't have to. He knows\l"
	.string "you'll come to him.$"

EverGrandeCity_ChampionsRoom_Text_JamesNote:
	.string "JAMES: {PLAYER}! {PLAYER}!\p"
	.string "JAMES: Wait. Hang on. So. Many. Stairs.\p"
	.string "JAMES: It's DR. RICHARDS. He's gone up\n"
	.string "MT. VOR on his own! He left a note on my\l"
	.string "door!\p"
	.string "JAMES: “Gone to get the last stone\n"
	.string "before HE does. Don't follow me. There's\l"
	.string "soup in the fridge.”\p"
	.string "JAMES: SOUP, {PLAYER}! He's going to\n"
	.string "fight HIM, and he told me about SOUP!$"

EverGrandeCity_ChampionsRoom_Text_NoIdea:
	.string "NATHANIEL: And there's your friend,\n"
	.string "right on… hm.\p"
	.string "NATHANIEL: I have no idea if he's on\n"
	.string "time. This is WONDERFUL.$"

EverGrandeCity_ChampionsRoom_Text_JamesWhoIsThis:
	.string "JAMES: Who's this guy? Did you win? You\n"
	.string "WON? We'll talk about that later!\p"
	.string "JAMES: MT. VOR is on the other side of\n"
	.string "TITAN. We'll never get there before\l"
	.string "HIM!$"

EverGrandeCity_ChampionsRoom_Text_Rewind:
	.string "NATHANIEL: You would if you left ten\n"
	.string "minutes ago.\p"
	.string "NATHANIEL: First, your team. Hold still.$"

EverGrandeCity_ChampionsRoom_Text_TheDoor:
	.string "NATHANIEL: There. They're as good as\n"
	.string "they were this morning. Don't tell\l"
	.string "anyone. There are forms for that.\p"
	.string "NATHANIEL: And now, the door.$"

EverGrandeCity_ChampionsRoom_Text_GoodThing:
	.string "JAMES: That's a door. Where did the DOOR\n"
	.string "come from?\p"
	.string "NATHANIEL: Next Tuesday.$"

EverGrandeCity_ChampionsRoom_Text_SayHi:
	.string "NATHANIEL: It opens at the foot of MT.\n"
	.string "VOR. Get ready before you climb. You'll\l"
	.string "have a minute. I left you one.\p"
	.string "NATHANIEL: Say hi to RICHARDS for me.\n"
	.string "He won't know why. Not yet.\p"
	.string "NATHANIEL: And {PLAYER}? If you ever\n"
	.string "meet somebody with my face and worse\l"
	.string "manners… be rude back.$"
