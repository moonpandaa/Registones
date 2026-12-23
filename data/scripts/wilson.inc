@ Registones: post-game act 2, WILSON owns QUEEN CITY. Made by scripts/post/act2/wilson.py (words in words.py)
@ TEMP_8 MUGS at the MART, 9 DOT by the bikes, A RED at THE DAILY HORN, B the one at the GAME CORNER's door
Wilson_EventScript_SetUpCity::
	setflag FLAG_TEMP_8
	setflag FLAG_TEMP_9
	setflag FLAG_TEMP_A
	setflag FLAG_TEMP_B
	goto_if_lt VAR_POST_GAME_STATE, 16, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 18, Common_EventScript_NopReturn
	savebgm MUS_RS_NICE_CITY
	call_if_eq VAR_POST_GAME_STATE, 16, Wilson_EventScript_PeterWillRing
	call_if_unset FLAG_BOOK_OF_THE_MART, Wilson_EventScript_ShowMugs
	call_if_unset FLAG_BOOK_OF_THE_BIKES, Wilson_EventScript_ShowDot
	call_if_unset FLAG_BOOK_OF_THE_HORN, Wilson_EventScript_ShowRed
	clearflag FLAG_TEMP_B
	return

Wilson_EventScript_PeterWillRing::
	setvar VAR_TEMP_4, 1
	return

Wilson_EventScript_ShowMugs::
	clearflag FLAG_TEMP_8
	return

Wilson_EventScript_ShowDot::
	clearflag FLAG_TEMP_9
	return

Wilson_EventScript_ShowRed::
	clearflag FLAG_TEMP_A
	return

Wilson_EventScript_PeterCalls::
	lockall
	setvar VAR_TEMP_4, 0
	setvar VAR_POST_GAME_STATE, 17
	pokenavcall Wilson_Text_PeterCalls
	waitmessage
	releaseall
	end

Wilson_EventScript_CountBooks::
	goto_if_unset FLAG_BOOK_OF_THE_MART, Wilson_EventScript_End
	goto_if_unset FLAG_BOOK_OF_THE_BIKES, Wilson_EventScript_End
	goto_if_unset FLAG_BOOK_OF_THE_HORN, Wilson_EventScript_End
	playse SE_PC_OFF
	delay 30
	msgbox Wilson_Text_AllThree, MSGBOX_DEFAULT
Wilson_EventScript_End::
	releaseall
	end

Wilson_EventScript_Door::
	lock
	faceplayer
	goto_if_unset FLAG_BOOK_OF_THE_MART, Wilson_EventScript_MembersOnly
	goto_if_unset FLAG_BOOK_OF_THE_BIKES, Wilson_EventScript_MembersOnly
	goto_if_unset FLAG_BOOK_OF_THE_HORN, Wilson_EventScript_MembersOnly
	msgbox Wilson_Text_DoorOpen, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WILSON_DOOR, Wilson_EventScript_M_Aside
	waitmovement LOCALID_WILSON_DOOR
	release
	end

Wilson_EventScript_MembersOnly::
	msgbox Wilson_Text_Door, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_Boy::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 18, Wilson_EventScript_BoyAfter
	msgbox Wilson_Text_Boy, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_BoyAfter::
	msgbox Wilson_Text_BoyAfter, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_RichBoy::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 18, Wilson_EventScript_RichBoyAfter
	msgbox Wilson_Text_RichBoy, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_RichBoyAfter::
	msgbox Wilson_Text_RichBoyAfter, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_Maniac::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 18, Wilson_EventScript_ManiacAfter
	msgbox Wilson_Text_Maniac, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_ManiacAfter::
	msgbox Wilson_Text_ManiacAfter, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_Woman::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 18, Wilson_EventScript_WomanAfter
	msgbox Wilson_Text_Woman, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_WomanAfter::
	msgbox Wilson_Text_WomanAfter, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_Student::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 18, Wilson_EventScript_StudentAfter
	msgbox Wilson_Text_Student, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_StudentAfter::
	msgbox Wilson_Text_StudentAfter, MSGBOX_DEFAULT
	release
	end

Wilson_EventScript_Mugs::
	lock
	faceplayer
	msgbox Wilson_Text_Mugs, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_COLLECTOR_MUGS, Wilson_Text_MugsDefeat
	lockall
	setflag FLAG_BOOK_OF_THE_MART
	msgbox Wilson_Text_MugsAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_8
	removeobject LOCALID_WILSON_MUGS
	delay 20
	fadescreen FADE_FROM_BLACK
	goto Wilson_EventScript_CountBooks

Wilson_EventScript_Dot::
	lock
	faceplayer
	msgbox Wilson_Text_Dot, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_COLLECTOR_DOT, Wilson_Text_DotDefeat
	lockall
	setflag FLAG_BOOK_OF_THE_BIKES
	msgbox Wilson_Text_DotAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_9
	removeobject LOCALID_WILSON_DOT
	delay 20
	fadescreen FADE_FROM_BLACK
	goto Wilson_EventScript_CountBooks

Wilson_EventScript_Red::
	lock
	faceplayer
	msgbox Wilson_Text_Red, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_COLLECTOR_RED, Wilson_Text_RedDefeat
	lockall
	setflag FLAG_BOOK_OF_THE_HORN
	msgbox Wilson_Text_RedAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_A
	removeobject LOCALID_WILSON_RED
	delay 20
	fadescreen FADE_FROM_BLACK
	goto Wilson_EventScript_CountBooks


Wilson_EventScript_M_Aside:
	walk_right
	walk_in_place_faster_left
	step_end

Wilson_Text_Boy:
	.string "Morning! Lovely morning. Don't you\n"
	.string "think that it's a lovely morning?\p"
	.string "Please say yes. He likes it when people\n"
	.string "say yes.$"

Wilson_Text_RichBoy:
	.string "I pay for the pavement. We all pay for\n"
	.string "the pavement.\p"
	.string "It used to just be… the ground.$"

Wilson_Text_Maniac:
	.string "MR. WILSON is a wonderful man.\p"
	.string "MR. WILSON is a wonderful man.\p"
	.string "…Is that one still behind me?$"

Wilson_Text_Woman:
	.string "He carried my shopping home. He was\n"
	.string "ever so gentle.\p"
	.string "Then he sent me a bill for it.$"

Wilson_Text_Student:
	.string "It's a W on the TV now. Every channel.\n"
	.string "It's just the W.\p"
	.string "It's quite relaxing. That's what scares\n"
	.string "me.$"

Wilson_Text_BoyAfter:
	.string "Somebody double-parked right on the\n"
	.string "crossing this morning. Everybody\l"
	.string "shouted.\p"
	.string "It was BEAUTIFUL.$"

Wilson_Text_RichBoyAfter:
	.string "I lay down on the pavement for an hour.\n"
	.string "For FREE.$"

Wilson_Text_ManiacAfter:
	.string "MR. WILSON is a… No. Hang on.\p"
	.string "He's NOT, is he?$"

Wilson_Text_WomanAfter:
	.string "I got my shopping money back. I bought\n"
	.string "a whistle.\p"
	.string "Nobody is carrying my bags again.$"

Wilson_Text_StudentAfter:
	.string "The TV's back! It's a programme about\n"
	.string "locks.\p"
	.string "Everybody in the city is watching it.$"

Wilson_Text_Mugs:
	.string "COLLECTOR: Welcome to the MART. That's\n"
	.string "a hundred for the door.\p"
	.string "COLLECTOR: …You haven't been through\n"
	.string "it yet? That's a hundred for LOOKING at\l"
	.string "the door.\p"
	.string "COLLECTOR: What do you mean, no? It\n"
	.string "isn't a yes or no sort of door.$"

Wilson_Text_MugsDefeat:
	.string "I'll put you down as a maybe.$"

Wilson_Text_MugsAfter:
	.string "COLLECTOR: Take it, then. That book's\n"
	.string "got two hundred doors in it. I've been\l"
	.string "doing this in my SLEEP.\p"
	.string "{NARRATOR}You took the first black book.$"

Wilson_Text_Dot:
	.string "COLLECTOR: Bike, is it? Nice. Two wheels.\n"
	.string "That's two parking spaces.\p"
	.string "COLLECTOR: And a bell! A bell is MUSIC.\n"
	.string "That's a different form.\p"
	.string "COLLECTOR: You're breathing on the\n"
	.string "forms, love.$"

Wilson_Text_DotDefeat:
	.string "That's not on ANY of my forms!$"

Wilson_Text_DotAfter:
	.string "COLLECTOR: Have the book. He'll only be\n"
	.string "sad. He doesn't shout, you know. He just\l"
	.string "looks at you, and he's SAD.\p"
	.string "{NARRATOR}You took the second black book.$"

Wilson_Text_Red:
	.string "COLLECTOR: The DAILY HORN's closed.\n"
	.string "J.J. is having a little rest from having\l"
	.string "opinions.\p"
	.string "COLLECTOR: Do you want to see\n"
	.string "tomorrow's front page? “CITY FINE.” I\l"
	.string "wrote it myself.\p"
	.string "COLLECTOR: It's the same as today's.$"

Wilson_Text_RedDefeat:
	.string "Don't print that.$"

Wilson_Text_RedAfter:
	.string "COLLECTOR: Here. Look, on the last\n"
	.string "page. That's who pays US. It's just one\l"
	.string "letter.\p"
	.string "COLLECTOR: I asked him once. MR.\n"
	.string "WILSON, I mean. He said that I'd be\l"
	.string "happier if I didn't know. And I WAS.\p"
	.string "{NARRATOR}You took the third black book.\p"
	.string "{NARRATOR}On the last page there's a very big\n"
	.string "number, and next to it, a “V”.$"

Wilson_Text_AllThree:
	.string "That's all three. In the GAME CORNER,\n"
	.string "across the road, all the lights go out.$"

Wilson_Text_Door:
	.string "COLLECTOR: Members only.\p"
	.string "COLLECTOR: How do you become a member?\n"
	.string "You have to be asked in.\p"
	.string "COLLECTOR: He doesn't ask. He gets\n"
	.string "brought the BOOKS.$"

Wilson_Text_DoorOpen:
	.string "COLLECTOR: …You've got the books. All\n"
	.string "three of them.\p"
	.string "COLLECTOR: He said that you'd come. He\n"
	.string "said to be nice, and to take your coat.\p"
	.string "COLLECTOR: Have you got a coat? …I'll\n"
	.string "just say that I took it.$"

@ ------------------------------------------------------------------ the GAME CORNER, with the lights out
@ TEMP_11 everybody who plays here, 12 WILSON, 13 PETER, 14 J.J.
Wilson_EventScript_SetUpRoom::
	clearflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	goto_if_ne VAR_POST_GAME_STATE, 17, Common_EventScript_NopReturn
	goto_if_unset FLAG_BOOK_OF_THE_MART, Common_EventScript_NopReturn
	goto_if_unset FLAG_BOOK_OF_THE_BIKES, Common_EventScript_NopReturn
	goto_if_unset FLAG_BOOK_OF_THE_HORN, Common_EventScript_NopReturn
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_12
	setvar VAR_TEMP_1, 1
	savebgm MUS_NONE
	end

Wilson_EventScript_RoomOnFrame::
	map_script_2 VAR_TEMP_1, 1, Wilson_EventScript_Scene
	.2byte 0

Wilson_EventScript_Scene::
	lockall
	setvar VAR_TEMP_1, 2
	delay 40
	applymovement LOCALID_PLAYER, Wilson_EventScript_M_ComeIn
	waitmovement LOCALID_PLAYER
	goto_if_set FLAG_MET_WILSON, Wilson_EventScript_SecondTime
	delay 50
	msgbox Wilson_Text_Wall, MSGBOX_DEFAULT
	closemessage
	delay 70
	msgbox Wilson_Text_Snow, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_BOSS_WILSON, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BOSS_WILSON
	msgbox Wilson_Text_Turn, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Wilson_Text_Night, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Wilson_Text_Keys, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Wilson_Text_People, MSGBOX_DEFAULT
	closemessage
	delay 30
	setflag FLAG_MET_WILSON
	msgbox Wilson_Text_Offer, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Wilson_EventScript_SaidYes
	call_if_eq VAR_RESULT, NO, Wilson_EventScript_SaidNo
	msgbox Wilson_Text_Sit, MSGBOX_DEFAULT
	goto Wilson_EventScript_Fight

Wilson_EventScript_SaidYes::
	msgbox Wilson_Text_Yes, MSGBOX_DEFAULT
	return

Wilson_EventScript_SaidNo::
	msgbox Wilson_Text_No, MSGBOX_DEFAULT
	return

Wilson_EventScript_SecondTime::
	delay 20
	applymovement LOCALID_BOSS_WILSON, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BOSS_WILSON
	msgbox Wilson_Text_Again, MSGBOX_DEFAULT
Wilson_EventScript_Fight::
	closemessage
	trainerbattle_no_intro TRAINER_WILSON, Wilson_Text_Defeat
	lockall
	fadeoutbgm 1
	delay 40
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 4
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox Wilson_Text_Chair, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Wilson_Text_Quiet, MSGBOX_DEFAULT
	closemessage
	delay 50
	playse SE_BREAKABLE_DOOR
	clearflag FLAG_TEMP_13
	addobject LOCALID_BOSS_PETER
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_BOSS_PETER, Wilson_EventScript_M_PeterRuns
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_BOSS_PETER
	msgbox Wilson_Text_PeterIn, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	msgbox Wilson_Text_Bowling, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Wilson_Text_Line, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Wilson_Text_LineAfter, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Wilson_Text_WhoV, MSGBOX_DEFAULT
	closemessage
	msgbox Wilson_Text_V, MSGBOX_DEFAULT
	msgbox Wilson_Text_Tenants, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PIN
	msgbox Wilson_Text_Coin, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Wilson_Text_Warm, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Wilson_Text_PeterOh, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_BREAKABLE_DOOR
	clearflag FLAG_TEMP_14
	addobject LOCALID_BOSS_JJ
	applymovement LOCALID_BOSS_JJ, Wilson_EventScript_M_JJRuns
	waitmovement LOCALID_BOSS_JJ
	msgbox Wilson_Text_JJ, MSGBOX_DEFAULT
	closemessage
	playse SE_M_DETECT
	fadescreenspeed FADE_TO_WHITE, 0
	delay 6
	fadescreen FADE_FROM_WHITE
	delay 40
	playse SE_PIN
	setvar VAR_0x8004, 14
	special ShowFrontPage
	msgbox Wilson_Text_Page, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_POST_GAME_STATE, 18
	removeobject LOCALID_BOSS_WILSON
	removeobject LOCALID_BOSS_JJ
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_14
	savebgm MUS_GAME_CORNER
	fadedefaultbgm
	delay 40
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_BOSS_PETER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_BOSS_PETER
	msgbox Wilson_Text_Police, MSGBOX_DEFAULT
	msgbox Wilson_Text_Money, MSGBOX_DEFAULT
	closemessage
	addmoney 100000
	playse SE_SHOP
	delay 40
	msgbox Wilson_Text_Boots, MSGBOX_DEFAULT
	giveitem ITEM_HEAVY_DUTY_BOOTS
	call_if_eq VAR_RESULT, FALSE, Wilson_EventScript_BagFull
	msgbox Wilson_Text_Where, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_BOSS_PETER
	setflag FLAG_TEMP_13
	warp MAP_MAUVILLE_CITY, 8, 14
	waitstate
	releaseall
	end

Wilson_EventScript_BagFull::
	addpcitem ITEM_HEAVY_DUTY_BOOTS
	msgbox Wilson_Text_BagFull, MSGBOX_DEFAULT
	return

Wilson_EventScript_M_ComeIn:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

Wilson_EventScript_M_PeterRuns:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Wilson_EventScript_M_JJRuns:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

Wilson_Text_Wall:
	.string "WILSON: Do you know what this is?$"

Wilson_Text_Snow:
	.string "WILSON: Everybody says that it's snow.\n"
	.string "Or a cloud. One lady cried.\p"
	.string "WILSON: It's a wall. I bought the wall.$"

Wilson_Text_Turn:
	.string "WILSON: Please, come in. Wipe your feet.\n"
	.string "That's a nice floor. That's MY floor.$"

Wilson_Text_Night:
	.string "WILSON: Do you remember the night that\n"
	.string "the sky broke? Everybody in this city\l"
	.string "ran. They left their doors wide open.\p"
	.string "WILSON: I didn't run. I'm not built for\n"
	.string "it.\p"
	.string "WILSON: So I went round, and I locked\n"
	.string "up for them. Every door. It took me\l"
	.string "until morning. Nobody lost so much as a\l"
	.string "spoon.$"

Wilson_Text_Keys:
	.string "WILSON: And then I still had all the\n"
	.string "keys.$"

Wilson_Text_People:
	.string "WILSON: They came back, and they\n"
	.string "looked at me like I was a hero. That's\l"
	.string "never happened to me before.\p"
	.string "WILSON: I only wanted it to go on for a\n"
	.string "bit longer.$"

Wilson_Text_Offer:
	.string "WILSON: You know how that feels. Come\n"
	.string "and work for me. Would you like that?$"

Wilson_Text_Yes:
	.string "WILSON: No, you wouldn't. You'd do it for\n"
	.string "nothing. You'd RUIN me.$"

Wilson_Text_No:
	.string "WILSON: No. I didn't think so. You'd do\n"
	.string "it for nothing. That's very bad for\l"
	.string "business.$"

Wilson_Text_Sit:
	.string "WILSON: Mind the tables, please. They're\n"
	.string "new.$"

Wilson_Text_Again:
	.string "WILSON: You came back. People usually\n"
	.string "move house.\p"
	.string "WILSON: Mind the tables, please.$"

Wilson_Text_Defeat:
	.string "…I'd like to sit down now.$"

Wilson_Text_Chair:
	.string "The biggest chair in the city creaks.$"

Wilson_Text_Quiet:
	.string "WILSON: It was so quiet, wasn't it?\n"
	.string "Nobody shouting. Everybody home by\l"
	.string "nine.\p"
	.string "WILSON: I thought that was them being\n"
	.string "happy.$"

Wilson_Text_PeterIn:
	.string "PETER: NOBODY MOVE! It's your friendly…\n"
	.string "oh.\p"
	.string "PETER: You've done it. Is it done? I had\n"
	.string "a whole LINE ready. It was about\l"
	.string "bowling.$"

Wilson_Text_Bowling:
	.string "WILSON: Go on, then.$"

Wilson_Text_Line:
	.string "PETER: …“Looks like you've been\n"
	.string "SPARED.”$"

Wilson_Text_LineAfter:
	.string "… … …\p"
	.string "WILSON: That's quite good.$"

Wilson_Text_WhoV:
	.string "PETER: Who's “V”? He's on the last page\n"
	.string "of your book. He paid for ALL of this.$"

Wilson_Text_V:
	.string "WILSON: I never met him. He sent the\n"
	.string "money, and he only ever wanted one\l"
	.string "thing. Four old leases. Four empty\l"
	.string "buildings.\p"
	.string "WILSON: You know them. You've beaten\n"
	.string "somebody in every one.$"

Wilson_Text_Tenants:
	.string "WILSON: I sent a man round for the\n"
	.string "first month's rent. He came back with\l"
	.string "this.$"

Wilson_Text_Coin:
	.string "WILSON puts a gold coin on the table.\n"
	.string "It has a face on it, with a long, thin\l"
	.string "beard and a crown like a snake.\p"
	.string "WILSON: I had it looked at. It's four\n"
	.string "thousand years old.$"

Wilson_Text_Warm:
	.string "WILSON: It was still WARM. They'd only\n"
	.string "just MADE it.$"

Wilson_Text_PeterOh:
	.string "PETER: …Did we just find a worse thing?$"

Wilson_Text_JJ:
	.string "J.J.: HOLD IT! Nobody arrest anybody! I\n"
	.string "want a picture! Big fella, look SORRY!$"

Wilson_Text_Page:
	.string "J.J.: It's off the press already! What?\n"
	.string "He bought four hundred copies a day!\l"
	.string "I'm GRIEVING!$"

Wilson_Text_Police:
	.string "The police came for WILSON. He held the\n"
	.string "door open for them.\p"
	.string "PETER: He asked if I'd lock up. …I said\n"
	.string "yes. It just came OUT.$"

Wilson_Text_Money:
	.string "PETER: We're giving it all back, out of\n"
	.string "the books. And this lot's yours. He\l"
	.string "overcharged you for a door.$"

Wilson_Text_Boots:
	.string "PETER: Oh, and he left his boots.\n"
	.string "They're a size TWENTY-TWO. You could\l"
	.string "LIVE in them.$"

Wilson_Text_BagFull:
	.string "PETER: Your BAG's full. I've put them in\n"
	.string "your PC. Don't ask me how. I just\l"
	.string "PUSHED.$"

Wilson_Text_Where:
	.string "PETER: Four empty buildings… I'd start\n"
	.string "with the one that's got sand in it. That\l"
	.string "coin did.$"

@ ------------------------------------------------------------------ the bunker's board, and JAMES in the lab
Wilson_EventScript_BoardCity::
	msgbox Wilson_Text_BoardCity, MSGBOX_SIGN
	end

Wilson_EventScript_BoardAfter::
	msgbox Wilson_Text_BoardAfter, MSGBOX_SIGN
	end

Wilson_EventScript_JamesCity::
	msgbox Wilson_Text_JamesCity, MSGBOX_DEFAULT
	return

Wilson_Text_BoardCity:
	.string "MISSIONS. Under the card that says\n"
	.string "“V?”, somebody has pinned up a parking\l"
	.string "ticket.\p"
	.string "“QUEEN CITY. For standing still. You\n"
	.string "have been charged. Thank you for being\l"
	.string "so nice about it. W.”$"

Wilson_Text_BoardAfter:
	.string "MISSIONS. There's a gold coin stuck on\n"
	.string "the board with chewing gum. Four\l"
	.string "strings run from it, to four old\l"
	.string "addresses.\p"
	.string "On a bit of paper: “WHO LIVES HERE\n"
	.string "NOW?”.$"

Wilson_Text_JamesCity:
	.string "JAMES: PETER rang. He was WHISPERING.\n"
	.string "He says that QUEEN CITY has gone\l"
	.string "polite.\p"
	.string "JAMES: I've been to QUEEN CITY. That's\n"
	.string "not right.$"

Wilson_Text_PeterCalls:
	.string "PETER: Hey. It's PETER. Don't look\n"
	.string "round. Just act normal.\p"
	.string "PETER: Are you in QUEEN CITY? Is\n"
	.string "anybody being NICE to you?\p"
	.string "PETER: Everybody's so POLITE.\n"
	.string "Nobody's double-parked. I haven't\l"
	.string "stopped a crime in a WEEK. It's\l"
	.string "horrible.\p"
	.string "PETER: It's a man called WILSON.\n"
	.string "He's bought the whole city. The\l"
	.string "shops. The bins. My ROOF.\p"
	.string "PETER: He's got three COLLECTORS.\n"
	.string "They go round with little black\l"
	.string "books, and everybody pays.\p"
	.string "PETER: He sits in the GAME CORNER,\n"
	.string "and his door only opens for the\l"
	.string "books.\p"
	.string "PETER: So get the books. I'd help,\n"
	.string "but I owe him for the roof.$"
