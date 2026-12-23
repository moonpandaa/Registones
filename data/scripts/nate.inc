@ Registones: post-game act 2, NATE. Made by scripts/post/young/install.py (words in words.py)
@ ------------------------------------------------------------------ your bedroom: TEMP_11 he's at the GameCube, VAR_TEMP_4 3 = he's just come home with you
Nate_EventScript_SetUpBrendans::
	setflag FLAG_TEMP_11
	goto_if_eq VAR_POST_GAME_STATE, 32, Common_EventScript_NopReturn
	goto_if_eq VAR_POST_GAME_STATE, 26, Conqueror_EventScript_IsNateOut
	goto_if_lt VAR_POST_GAME_STATE, 22, Common_EventScript_NopReturn
	checkplayergender
	goto_if_ne VAR_RESULT, MALE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	goto_if_unset FLAG_NATE_CAME_HOME, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 3
	return

Nate_EventScript_OnFrameBrendans::
	map_script_2 VAR_TEMP_4, 3, Nate_EventScript_HomeBrendans
	.2byte 0

Nate_EventScript_HomeBrendans::
	lockall
	setvar VAR_TEMP_4, 0
	clearflag FLAG_NATE_CAME_HOME
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_NATE_BRENDANS, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_NATE_BRENDANS
	delay 30
	msgbox Nate_Text_Six, MSGBOX_DEFAULT
	msgbox Nate_Text_Stay, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Nate_Text_Him, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	delay 40
	playse SE_M_NIGHTMARE
	fadescreenspeed FADE_TO_BLACK, 0
	delay 60
	msgbox Nate_Text_Dark, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Nate_Text_DarkTwo, MSGBOX_DEFAULT
	closemessage
	delay 70
	fadescreen FADE_FROM_BLACK
	delay 60
	msgbox Nate_Text_NotMe, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadedefaultbgm
	setvar VAR_POST_GAME_STATE, 23
	releaseall
	end

Nate_EventScript_SetUpMays::
	setflag FLAG_TEMP_11
	goto_if_lt VAR_POST_GAME_STATE, 22, Common_EventScript_NopReturn
	checkplayergender
	goto_if_ne VAR_RESULT, FEMALE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	goto_if_unset FLAG_NATE_CAME_HOME, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 3
	return

Nate_EventScript_OnFrameMays::
	map_script_2 VAR_TEMP_4, 3, Nate_EventScript_HomeMays
	.2byte 0

Nate_EventScript_HomeMays::
	lockall
	setvar VAR_TEMP_4, 0
	clearflag FLAG_NATE_CAME_HOME
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_NATE_MAYS, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_NATE_MAYS
	delay 30
	msgbox Nate_Text_Six, MSGBOX_DEFAULT
	msgbox Nate_Text_Stay, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Nate_Text_Him, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	delay 40
	playse SE_M_NIGHTMARE
	fadescreenspeed FADE_TO_BLACK, 0
	delay 60
	msgbox Nate_Text_Dark, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Nate_Text_DarkTwo, MSGBOX_DEFAULT
	closemessage
	delay 70
	fadescreen FADE_FROM_BLACK
	delay 60
	msgbox Nate_Text_NotMe, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadedefaultbgm
	setvar VAR_POST_GAME_STATE, 23
	releaseall
	end

Nate_EventScript_MomFirst::
	goto_if_ge VAR_POST_GAME_STATE, 40, Kaiser_EventScript_AfterMom
	goto_if_eq VAR_POST_GAME_STATE, 33, VictorsCastle_EventScript_MomLater
	goto_if_eq VAR_POST_GAME_STATE, 35, VictorsCastle_EventScript_MomLater
	goto_if_eq VAR_POST_GAME_STATE, 37, VictorsCastle_EventScript_MomLater
	goto_if_eq VAR_POST_GAME_STATE, 38, VictorsCastle_EventScript_MomLater
	goto_if_ge VAR_POST_GAME_STATE, 25, Conqueror_EventScript_Mom
	goto_if_lt VAR_POST_GAME_STATE, 22, Common_EventScript_NopReturn
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 23, Nate_EventScript_MomAfter
	msgbox Nate_Text_Mom, MSGBOX_DEFAULT
	return

Nate_EventScript_MomAfter::
	msgbox Nate_Text_MomAfter, MSGBOX_DEFAULT
	return

Nate_EventScript_InBedroom::
	lock
	goto_if_ge VAR_POST_GAME_STATE, 23, Nate_EventScript_Living
	goto_if_set FLAG_SAW_THE_LAST_HOUSE, Nate_EventScript_TryAgain
	goto_if_set FLAG_MET_NATE, Nate_EventScript_AskAgain
	msgbox Nate_Text_Move, MSGBOX_DEFAULT
	closemessage
	delay 20
	faceplayer
	msgbox Nate_Text_Face, MSGBOX_DEFAULT
	msgbox Nate_Text_Sorry, MSGBOX_DEFAULT
	msgbox Nate_Text_Birthday, MSGBOX_DEFAULT
	msgbox Nate_Text_House, MSGBOX_DEFAULT
	msgbox Nate_Text_Eggs, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_MET_NATE
	delay 20
Nate_EventScript_AskAgain::
	faceplayer
	msgbox Nate_Text_Page, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Nate_EventScript_NotNow
	msgbox Nate_Text_Yes, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	warpwhitefade MAP_HOUSE_AT_THE_END, 7, 39
	waitstate
	release
	end

Nate_EventScript_NotNow::
	msgbox Nate_Text_No, MSGBOX_DEFAULT
	release
	end

Nate_EventScript_TryAgain::
	faceplayer
	msgbox Nate_Text_Back, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Nate_EventScript_NotNow
	msgbox Nate_Text_Yes, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	warpwhitefade MAP_HOUSE_AT_THE_END, 7, 11
	waitstate
	release
	end

Nate_EventScript_Living::
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 28, Conqueror_EventScript_NateAfter
	goto_if_ge VAR_POST_GAME_STATE, 25, Void_EventScript_Nate
	msgbox Nate_Text_Living, MSGBOX_DEFAULT
	release
	end

Nate_EventScript_Board::
	msgbox Nate_Text_Board, MSGBOX_SIGN
	end

@ ------------------------------------------------------------------ the house at the end of time. TEMP_1 = the next case; TEMP_4 1 first visit, 2 straight to the book
Nate_EventScript_SetUp::
	setvar VAR_TEMP_4, 1
	goto_if_unset FLAG_SAW_THE_LAST_HOUSE, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 2
	setobjectxyperm LOCALID_NATE_GUIDE, 7, 9
	return

Nate_EventScript_Facing::
	map_script_2 VAR_TEMP_5, 0, Nate_EventScript_FaceUp
	.2byte 0

Nate_EventScript_FaceUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

Nate_EventScript_OnFrame::
	map_script_2 VAR_TEMP_4, 1, Nate_EventScript_Arrive
	map_script_2 VAR_TEMP_4, 2, Nate_EventScript_Again
	.2byte 0

Nate_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_4, 0
	delay 50
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Arrive, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NATE_GUIDE
	setvar VAR_TEMP_1, 1
	releaseall
	end

Nate_EventScript_AtToy::
	lockall
	setvar VAR_TEMP_1, 2
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Toy, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_NATE_GUIDE, Nate_EventScript_M_Next
	waitmovement LOCALID_NATE_GUIDE
	copyobjectxytoperm LOCALID_NATE_GUIDE
	releaseall
	end

Nate_EventScript_AtEmpty::
	lockall
	setvar VAR_TEMP_1, 3
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Empty, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_NATE_GUIDE, Nate_EventScript_M_Next
	waitmovement LOCALID_NATE_GUIDE
	copyobjectxytoperm LOCALID_NATE_GUIDE
	releaseall
	end

Nate_EventScript_AtGold::
	lockall
	setvar VAR_TEMP_1, 4
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Gold, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_NATE_GUIDE, Nate_EventScript_M_Next
	waitmovement LOCALID_NATE_GUIDE
	copyobjectxytoperm LOCALID_NATE_GUIDE
	releaseall
	end

Nate_EventScript_AtHelm::
	lockall
	setvar VAR_TEMP_1, 5
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Helm, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_NATE_GUIDE, Nate_EventScript_M_Next
	waitmovement LOCALID_NATE_GUIDE
	copyobjectxytoperm LOCALID_NATE_GUIDE
	releaseall
	end

Nate_EventScript_AtSoup::
	lockall
	setvar VAR_TEMP_1, 6
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Soup, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_NATE_GUIDE, Nate_EventScript_M_ToBook
	waitmovement LOCALID_NATE_GUIDE
	copyobjectxytoperm LOCALID_NATE_GUIDE
	releaseall
	end

Nate_EventScript_SToy::
	msgbox Nate_Text_SToy, MSGBOX_SIGN
	end

Nate_EventScript_PToy::
	msgbox Nate_Text_PToy, MSGBOX_SIGN
	end

Nate_EventScript_SEmpty::
	msgbox Nate_Text_SEmpty, MSGBOX_SIGN
	end

Nate_EventScript_PEmpty::
	msgbox Nate_Text_PEmpty, MSGBOX_SIGN
	end

Nate_EventScript_SGold::
	msgbox Nate_Text_SGold, MSGBOX_SIGN
	end

Nate_EventScript_PGold::
	msgbox Nate_Text_PGold, MSGBOX_SIGN
	end

Nate_EventScript_SHelm::
	msgbox Nate_Text_SHelm, MSGBOX_SIGN
	end

Nate_EventScript_PHelm::
	msgbox Nate_Text_PHelm, MSGBOX_SIGN
	end

Nate_EventScript_SSoup::
	msgbox Nate_Text_SSoup, MSGBOX_SIGN
	end

Nate_EventScript_PSoup::
	msgbox Nate_Text_PSoup, MSGBOX_SIGN
	end

Nate_EventScript_Hat::
	msgbox Nate_Text_Hat, MSGBOX_SIGN
	end

Nate_EventScript_Frame::
	msgbox Nate_Text_Frame, MSGBOX_SIGN
	end

Nate_EventScript_SBook::
	msgbox Nate_Text_SBook, MSGBOX_SIGN
	end

Nate_EventScript_AtBook::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_SAW_THE_LAST_HOUSE
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Book, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_NATE_GUIDE
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Nate_EventScript_M_CamUp
	waitmovement 0
	delay 60
	msgbox Nate_Text_Reads, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Wouldnt, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	delay 40
	playse SE_CLICK
	msgbox Nate_Text_Click, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DETECT
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox Nate_Text_Think, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Nate_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	goto Nate_EventScript_Battle

Nate_EventScript_Again::
	lockall
	setvar VAR_TEMP_4, 0
	delay 30
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_NATE_GUIDE
	playse SE_CLICK
	msgbox Nate_Text_Again, MSGBOX_DEFAULT
	closemessage
Nate_EventScript_Battle::
	trainerbattle_no_intro TRAINER_YOUNG_NATE, Nate_Text_Defeat
	lockall
	delay 30
	playse SE_M_STRENGTH
	msgbox Nate_Text_Lost, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_NATE_GUIDE, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_NATE_GUIDE
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Nate_EventScript_M_CamUp
	waitmovement 0
	msgbox Nate_Text_Letters, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Nate_Text_Blank, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_NATE_GUIDE, Nate_EventScript_M_Jumps
	waitmovement LOCALID_NATE_GUIDE
	msgbox Nate_Text_Train, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Nate_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 40
	msgbox Nate_Text_Guest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Nate_EventScript_NoSign
	setflag FLAG_SIGNED_THE_GUEST_BOOK
	msgbox Nate_Text_Sign, MSGBOX_DEFAULT
	goto Nate_EventScript_Glasses

Nate_EventScript_NoSign::
	msgbox Nate_Text_NoSign, MSGBOX_DEFAULT
Nate_EventScript_Glasses::
	msgbox Nate_Text_Specs, MSGBOX_DEFAULT
	giveitem ITEM_CHOICE_SPECS
	call_if_eq VAR_RESULT, FALSE, Nate_EventScript_BagFull
	msgbox Nate_Text_Starving, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NATE_CAME_HOME
	playse SE_M_TELEPORT
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Nate_EventScript_ToMays
	warpwhitefade MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 3, 4
	waitstate
	releaseall
	end

Nate_EventScript_ToMays::
	warpwhitefade MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F, 5, 4
	waitstate
	releaseall
	end

Nate_EventScript_BagFull::
	addpcitem ITEM_CHOICE_SPECS
	msgbox Nate_Text_BagFull, MSGBOX_DEFAULT
	return

Nate_EventScript_M_Next:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

Nate_EventScript_M_ToBook:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Nate_EventScript_M_Jumps:
	jump_in_place_down
	jump_in_place_down
	step_end

Nate_EventScript_M_CamUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

Nate_EventScript_M_CamDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Nate_Text_Mom:
	.string "MOM: Oh, {PLAYER}! Your friend's\n"
	.string "upstairs. The cross one.\p"
	.string "MOM: He's had four sandwiches, and he's\n"
	.string "asked me three times what day it is. I\l"
	.string "said that you wouldn't mind.$"

Nate_Text_MomAfter:
	.string "MOM: He can stay as long as he likes.\n"
	.string "He's washed up SIX times. He says that\l"
	.string "it isn't on the list.$"

Nate_Text_Move:
	.string "NATE: Don't move. I'm on the last level.\p"
	.string "…\p"
	.string "NATE: I've lost. That's fine. That's\n"
	.string "GOOD, actually.$"

Nate_Text_Face:
	.string "He's about sixteen, and he hasn't slept.\n"
	.string "It's NATHANIEL's face, with spots.$"

Nate_Text_Sorry:
	.string "NATE: The thing I wrote on your board.\n"
	.string "“I know where you live.” It came out\l"
	.string "wrong.\p"
	.string "NATE: I'm NATE. I'm not NATHANIEL. I'm\n"
	.string "never going to BE NATHANIEL. I'm being\l"
	.string "very careful about it.$"

Nate_Text_Birthday:
	.string "NATE: On my birthday, a man walked in\n"
	.string "through my bedroom wall. Blue face.\l"
	.string "Purple hat. He said, “Happy birthday.\l"
	.string "I'm you.”$"

Nate_Text_House:
	.string "NATE: He took me to see a house. It's\n"
	.string "got my whole life in it, in glass boxes.\l"
	.string "With LABELS.$"

Nate_Text_Eggs:
	.string "NATE: So I stole his armour, and I ran.\n"
	.string "I've been doing the opposite of the\l"
	.string "labels ever since.\p"
	.string "NATE: One of them says that I like eggs.\n"
	.string "I haven't had an egg in THREE WEEKS.$"

Nate_Text_Page:
	.string "NATE: There's a book at the end. There's\n"
	.string "a page for today. It says, “This is the\l"
	.string "day that he beats {PLAYER}.”\p"
	.string "NATE: So I'm not going to fight you. Not\n"
	.string "ever. I just want somebody to SEE it.\l"
	.string "Nobody's ever been. Will you come?$"

Nate_Text_No:
	.string "NATE: No. I wouldn't, either. I'll have\n"
	.string "another go at this level.$"

Nate_Text_Yes:
	.string "NATE: Hold on to my arm. Don't touch the\n"
	.string "glass. He counts the fingerprints.$"

Nate_Text_Back:
	.string "NATE: You lost. I'm so sorry. I mean, I\n"
	.string "WON. I'm so sorry!\p"
	.string "NATE: The page still says “today”. It\n"
	.string "ALWAYS says “today”. Can we try again?$"

Nate_Text_Six:
	.string "NATE has eaten six eggs. He's on his\n"
	.string "seventh.\p"
	.string "NATE: I LOVE eggs. The label was right\n"
	.string "about the eggs. That's fine. It can\l"
	.string "have the eggs.$"

Nate_Text_Stay:
	.string "NATE: Your mum says that I can stay\n"
	.string "until I've worked out who I am. She\l"
	.string "thinks Thursday.$"

Nate_Text_Him:
	.string "NATE: He'll know by now. HIM. He'll have\n"
	.string "gone to look at the house, and it'll be\l"
	.string "all blank paper.\p"
	.string "NATE: When he comes for you, I'm coming\n"
	.string "too. I've got his armour. I've got his\l"
	.string "homework. And I'm really, REALLY cross.$"

Nate_Text_Dark:
	.string "The light goes out.$"

Nate_Text_DarkTwo:
	.string "Not the lamp. The LIGHT.$"

Nate_Text_NotMe:
	.string "NATE: …That wasn't me.$"

Nate_Text_Living:
	.string "NATE: I'm being a train driver this week.\n"
	.string "Next week I might be a dentist. Nobody\l"
	.string "KNOWS!\p"
	.string "NATE: I've had the window shut since\n"
	.string "the light went. There's something up\l"
	.string "there, and it goes round and round.$"

Nate_Text_Arrive:
	.string "There are stars under the floor.\p"
	.string "NATE: This is it. The house at the end\n"
	.string "of time. He built it himself. It's all\l"
	.string "about him.\p"
	.string "NATE: You go in backwards. You start\n"
	.string "with the littlest.$"

Nate_Text_Toy:
	.string "“THE BOY, AGE SIX. HE WANTED TO BE A\n"
	.string "TRAIN.”\p"
	.string "NATE: I did. I wanted to be the actual\n"
	.string "TRAIN.\p"
	.string "NATE: …He kept it. All this way. Why\n"
	.string "would he KEEP that?$"

Nate_Text_Empty:
	.string "“THE YOUNG ONE, AGE SIXTEEN. ON LOAN.”\p"
	.string "NATE: That one's mine. There's a little\n"
	.string "stand in there, with my shoe size on it.\p"
	.string "NATE: I left the door open. I hope it's\n"
	.string "letting the heat out.$"

Nate_Text_Gold:
	.string "“THE PHARAOH. HE KNOWS EVERYTHING.”\n"
	.string "Somebody has crossed out the last\l"
	.string "word.\p"
	.string "NATE: That's new. And that TOASTER's\n"
	.string "new. There wasn't a toaster on my\l"
	.string "birthday.$"

Nate_Text_Helm:
	.string "“THE CENTURION. UNBEATEN.” There's\n"
	.string "half a cardboard medal leaning on the\l"
	.string "helmet.\p"
	.string "NATE: That wasn't there! He was\n"
	.string "UNBEATEN! What did he… Did YOU do\l"
	.string "that?$"

Nate_Text_Soup:
	.string "“THE IMMORTAL. HE WAITS.” The bowl's\n"
	.string "empty. The clock's going.\p"
	.string "NATE: It was full. It was FULL, and that\n"
	.string "clock hadn't got any hands.\p"
	.string "NATE: {PLAYER}… they can CHANGE?$"

Nate_Text_Book:
	.string "NATE: That's the book. I've only ever\n"
	.string "read up to today. I've never turned the\l"
	.string "page.$"

Nate_Text_Reads:
	.string "He looks at it for a long time.\p"
	.string "“THIS IS THE DAY THAT HE BEATS\n"
	.string "{PLAYER}. HE FINDS OUT THAT HE LIKES\l"
	.string "IT.”$"

Nate_Text_Wouldnt:
	.string "NATE: I don't. I WOULDN'T.$"

Nate_Text_Click:
	.string "CLICK.\p"
	.string "ARMOUR: PAGE READ. PAGE ACCEPTED.$"

Nate_Text_Think:
	.string "NATE: No! I'm not doing this! It does\n"
	.string "what I THINK, and I can't stop\l"
	.string "THINKING about it!\p"
	.string "NATE: It's got my ARMS! {PLAYER}! You've\n"
	.string "got to beat me! PLEASE! Do it HARD!$"

Nate_Text_Again:
	.string "ARMOUR: PAGE READ. PAGE ACCEPTED.\p"
	.string "NATE: Every TIME! {PLAYER}! Beat me!\n"
	.string "You've GOT to!$"

Nate_Text_Defeat:
	.string "…I lost?$"

Nate_Text_Lost:
	.string "The helmet falls off, and rolls away\n"
	.string "over the stars.\p"
	.string "NATE: I lost.\p"
	.string "NATE: I LOST! Look at the PAGE!$"

Nate_Text_Letters:
	.string "The words are coming off the paper.\n"
	.string "They walk to the edge, one letter at a\l"
	.string "time, and jump.$"

Nate_Text_Blank:
	.string "NATE turns the page. It's blank. He\n"
	.string "turns the next one. He turns twenty of\l"
	.string "them.\p"
	.string "NATE: There's nothing on ANY of them.$"

Nate_Text_Train:
	.string "He's laughing. He's crying as well, a bit.\p"
	.string "NATE: I could be ANYTHING. {PLAYER}, I\n"
	.string "could be a TRAIN.$"

Nate_Text_Guest:
	.string "There's a page at the front for\n"
	.string "visitors. It says “GUESTS”, and there's\l"
	.string "a pen, and it's never been used.\p"
	.string "NATE: A million years, and nobody ever\n"
	.string "came. …Shall we sign it?$"

Nate_Text_Sign:
	.string "You sign it. Under “COMMENTS” you put\n"
	.string "“NICE HOUSE. BIT QUIET.”\p"
	.string "NATE writes “NATE WAS HERE”, and then\n"
	.string "he adds “ONCE”.$"

Nate_Text_NoSign:
	.string "NATE: No. He'd only frame it.$"

Nate_Text_Specs:
	.string "There's a pair of reading glasses next\n"
	.string "to the book. NATE gives them to you.\p"
	.string "NATE: Take them. He won't need them.\n"
	.string "There's nothing left to READ.$"

Nate_Text_BagFull:
	.string "Your BAG's full. NATE's armour throws\n"
	.string "them at your PC. You didn't know that it\l"
	.string "could do that. Nor did he.$"

Nate_Text_Starving:
	.string "NATE: Can we go? I'm STARVING. I want\n"
	.string "EGGS.$"

Nate_Text_SToy:
	.string "A wooden train. One wheel has been\n"
	.string "chewed.$"

Nate_Text_SEmpty:
	.string "It's empty, and the door's open. The\n"
	.string "label says “DO NOT LET HIM OUT”.$"

Nate_Text_SGold:
	.string "A gold headdress and a toaster. The\n"
	.string "toaster's plugged in.$"

Nate_Text_SHelm:
	.string "A helmet with a red crest, and half of a\n"
	.string "cardboard medal. It says “4”.$"

Nate_Text_SSoup:
	.string "An empty bowl. It's still warm.$"

Nate_Text_PToy:
	.string "He's six. He's lost a tooth, and he's\n"
	.string "delighted.$"

Nate_Text_PEmpty:
	.string "He's sixteen. He's trying not to smile.\n"
	.string "NATE: I hate that photo.$"

Nate_Text_PGold:
	.string "He's nineteen. He's looking slightly\n"
	.string "past you, at something that he already\l"
	.string "knows about.$"

Nate_Text_PHelm:
	.string "He's twenty. He's making the painter\n"
	.string "hurry up.$"

Nate_Text_PSoup:
	.string "He's very, very old. There's an empty\n"
	.string "chair next to him in the picture.$"

Nate_Text_Hat:
	.string "“THE CONQUEROR. ALWAYS.”\p"
	.string "A purple helmet. There isn't a speck of\n"
	.string "dust on it. Somebody cleans it every\l"
	.string "day.\p"
	.string "There's nobody else here, so it must be\n"
	.string "him.$"

Nate_Text_Frame:
	.string "An empty frame. The label says “MY\n"
	.string "FRIENDS”.$"

Nate_Text_SBook:
	.string "“THE LIFE OF NATHANIEL. BY\n"
	.string "NATHANIEL.”$"

Nate_Text_Board:
	.string "MISSIONS. All four strings have been\n"
	.string "cut. There's a drawing of an egg on the\l"
	.string "last one.\p"
	.string "In the middle of the board, where all\n"
	.string "the strings used to meet, there's a\l"
	.string "hole.\p"
	.string "It isn't in the board. It's just THERE.$"
