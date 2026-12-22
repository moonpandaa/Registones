@ Registones: the dinner at the end of "Dinner at Last". Made by scripts/missions/dinner/install_dinner.py
Lab_Dinner_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Lab_Dinner_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Lab_Dinner_OnWarp
	.byte 0

Lab_Dinner_OnWarp:
	map_script_2 VAR_TEMP_0, 0, Lab_Dinner_EventScript_SitDown
	.2byte 0

Lab_Dinner_EventScript_SitDown::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

Lab_Dinner_OnFrame:
	map_script_2 VAR_TEMP_0, 0, Lab_Dinner_EventScript_Dinner
	.2byte 0

Lab_Dinner_EventScript_Dinner::
	lockall
	setvar VAR_TEMP_0, 1
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Lab_Dinner_Movement_SeeTheTable
	waitmovement 0
	delay 90
	msgbox Lab_Dinner_Text_NobodySpeaks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DINNER_BEN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 40
	applymovement LOCALID_DINNER_BEN, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_DINNER_RICHARDS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 40
	applymovement LOCALID_DINNER_RICHARDS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 60
	msgbox Lab_Dinner_Text_NiceWeather, MSGBOX_DEFAULT
	closemessage
	delay 70
	msgbox Lab_Dinner_Text_ItWasRainingRocks, MSGBOX_DEFAULT
	closemessage
	@ and then they all laugh
	playse SE_M_CHARM
	applymovement LOCALID_DINNER_BEN, Lab_Dinner_Movement_Laughs
	applymovement LOCALID_DINNER_JONNY, Lab_Dinner_Movement_LaughsRight
	applymovement LOCALID_DINNER_SUSAN, Lab_Dinner_Movement_LaughsLeft
	waitmovement 0
	delay 20
	msgbox Lab_Dinner_Text_TheRice, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 4
	delay 60
	applymovement LOCALID_DINNER_RICHARDS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox Lab_Dinner_Text_IShouldTellYou, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Lab_Dinner_Text_TheShield, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_M_HEAL_BELL
	msgbox Lab_Dinner_Text_VictorBuiltIt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_DINNER_BEN, Lab_Dinner_Movement_BenIsShocked
	applymovement LOCALID_DINNER_JONNY, Lab_Dinner_Movement_IsShocked
	applymovement LOCALID_DINNER_SUSAN, Lab_Dinner_Movement_IsShocked
	playse SE_PIN
	waitmovement 0
	msgbox Lab_Dinner_Text_IronedHisSocks, MSGBOX_DEFAULT
	msgbox Lab_Dinner_Text_NeverWrong, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox Lab_Dinner_Text_OrHeDidnt, MSGBOX_DEFAULT
	closemessage
	delay 120
	msgbox Lab_Dinner_Text_AfterDessert, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_VERDANTURF, FALSE
	applymovement LOCALID_DINNER_BEN, Common_Movement_WalkInPlaceFasterDown
	delay 40
	msgbox Lab_Dinner_Text_ImSorry, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_DINNER_RICHARDS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Lab_Dinner_Text_WeMadeYouSomething, MSGBOX_DEFAULT
	setflag FLAG_DINNER_DONE
	playfanfare MUS_OBTAIN_ITEM
	message Lab_Dinner_Text_GotTheOutfit
	waitmessage
	waitfanfare
	msgbox Lab_Dinner_Text_WearItNow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Lab_Dinner_EventScript_Photo
	closemessage
	setvar VAR_OUTFIT, OUTFIT_FAMILY
	playse SE_M_METRONOME
	fadescreen FADE_TO_BLACK
	special ReloadFieldInNewOutfit
	waitstate
	delay 30
Lab_Dinner_EventScript_Photo::
	msgbox Lab_Dinner_Text_SayPizza, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Lab_Dinner_Movement_Smile
	applymovement LOCALID_DINNER_SUSAN, Lab_Dinner_Movement_Smile
	applymovement LOCALID_DINNER_JONNY, Lab_Dinner_Movement_Smile
	waitmovement 0
	delay 30
	playse SE_BALL_OPEN
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 2
	delay 60
	msgbox Lab_Dinner_Text_IBlinked, MSGBOX_DEFAULT
	closemessage
	delay 60
	fadeoutbgm 4
	fadescreen FADE_TO_BLACK
	delay 40
	warpsilent MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	releaseall
	end

Lab_Dinner_Movement_SeeTheTable:
	walk_slow_up
	walk_slow_up
	step_end

Lab_Dinner_Movement_Laughs:
	jump_in_place_down
	jump_in_place_down
	step_end

Lab_Dinner_Movement_LaughsRight:
	jump_in_place_right
	jump_in_place_right
	step_end

Lab_Dinner_Movement_LaughsLeft:
	jump_in_place_left
	jump_in_place_left
	step_end

Lab_Dinner_Movement_BenIsShocked:
	emote_exclamation_mark
	walk_in_place_faster_left
	step_end

Lab_Dinner_Movement_IsShocked:
	emote_exclamation_mark
	step_end

@ Everybody looks at the camera
Lab_Dinner_Movement_Smile:
	face_down
	step_end

Lab_Dinner_Text_NobodySpeaks:
	.string "Seven o'clock.\p"
	.string "Everybody came. BEN brought his own\n"
	.string "chair.\p"
	.string "Nobody says anything for a very long\n"
	.string "time.$"

Lab_Dinner_Text_NiceWeather:
	.string "JONNY: So.\p"
	.string "Nice weather we had up there.$"

Lab_Dinner_Text_ItWasRainingRocks:
	.string "BEN: …It was rainin' ROCKS, ya\n"
	.string "matchstick.\p"
	.string "BEN: They STUCK to me!$"

Lab_Dinner_Text_TheRice:
	.string "SUSAN: RICHARDS, this rice is black.\p"
	.string "DR. RICHARDS: JONNY was standing next\n"
	.string "to the pot.\p"
	.string "JONNY: I was HELPING!$"

Lab_Dinner_Text_IShouldTellYou:
	.string "DR. RICHARDS: There's something I\n"
	.string "should have told you nine years ago.\p"
	.string "It's about the shield.$"

Lab_Dinner_Text_TheShield:
	.string "DR. RICHARDS: It was the one thing\n"
	.string "between us and the storm. It broke in\l"
	.string "four seconds.\p"
	.string "I told you that was my mistake. That I\n"
	.string "got the numbers wrong.\p"
	.string "I didn't build that shield.$"

Lab_Dinner_Text_VictorBuiltIt:
	.string "DR. RICHARDS: VICTOR built it.$"

Lab_Dinner_Text_IronedHisSocks:
	.string "BEN: VICTOR? YOUR VICTOR?\n"
	.string "Guy who ironed his SOCKS?\p"
	.string "SUSAN: You protected him. For nine\n"
	.string "YEARS.$"

Lab_Dinner_Text_NeverWrong:
	.string "DR. RICHARDS: He was my friend. I\n"
	.string "thought, anyone can make a mistake.\p"
	.string "But I shared a room with him for four\n"
	.string "years. He was never wrong. Not about\l"
	.string "one single number.$"

Lab_Dinner_Text_OrHeDidnt:
	.string "SUSAN: So either that was his first\n"
	.string "mistake…\p"
	.string "SUSAN: Or it wasn't a mistake.$"

Lab_Dinner_Text_AfterDessert:
	.string "BEN: Then I guess we go and ask him.\p"
	.string "JONNY: After dessert, though.\p"
	.string "BEN: Well, OBVIOUSLY after dessert.$"

Lab_Dinner_Text_ImSorry:
	.string "DR. RICHARDS: I'm sorry. Not for the\n"
	.string "storm. For the door.\p"
	.string "I closed it because I thought I had to\n"
	.string "fix you before I could face you.\p"
	.string "SUSAN: You're at the table, RICHARDS.\n"
	.string "That's all it ever took. Eat.$"

Lab_Dinner_Text_WeMadeYouSomething:
	.string "SUSAN: And {PLAYER}. This table was\n"
	.string "empty until you came along. So we made\l"
	.string "you something.\p"
	.string "JONNY: I wanted flames on it.\n"
	.string "BEN: I wanted rocks on it.\p"
	.string "SUSAN: It has NOTHING on it. It's\n"
	.string "black and white, and it's lovely.$"

Lab_Dinner_Text_GotTheOutfit:
	.string "{PLAYER} received the FAMILY outfit!\n"
	.string "It went into the SUITCASE.$"

Lab_Dinner_Text_WearItNow:
	.string "Put it on right now?$"

Lab_Dinner_Text_SayPizza:
	.string "JONNY: Okay, photo! Everybody look\n"
	.string "over here and say PIZZA!$"

Lab_Dinner_Text_IBlinked:
	.string "BEN: I blinked.\p"
	.string "JONNY: You ALWAYS blink!\p"
	.string "DR. RICHARDS: Take another one.\n"
	.string "Take as many as you like.$"
