@ Registones: MR. TONY's gala, after the fourth badge.
@ Written by scripts/missions/gala/install.py

Gala_EventScript_PlaceTheDoor::
	setflag FLAG_TEMP_15
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_GALA_OVER, Gala_EventScript_JoyStandsAside
	clearflag FLAG_TEMP_15
	goto_if_unset FLAG_GALA_ON_THE_LIST, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_RUSTBORO_JOY, 10, 16
	setobjectxyperm LOCALID_RUSTBORO_DOORMAN, 13, 16
	return

Gala_EventScript_JoyStandsAside::
	clearflag FLAG_TEMP_15
	setobjectxyperm LOCALID_RUSTBORO_JOY, 10, 16
	setobjectxyperm LOCALID_RUSTBORO_DOORMAN, 13, 16
	return

Gala_EventScript_Doorman::
	msgbox Gala_Text_Doorman, MSGBOX_NPC
	end

Gala_EventScript_Joy::
	lock
	faceplayer
	goto_if_set FLAG_GALA_OVER, Gala_EventScript_JoyDone
	goto_if_set FLAG_GALA_ON_THE_LIST, Gala_EventScript_JoyUp
	goto_if_set FLAG_TEMP_16, Gala_EventScript_JoyAsk
	msgbox Gala_Text_JoyList, MSGBOX_DEFAULT
	setflag FLAG_TEMP_16
Gala_EventScript_JoyAsk::
	msgbox Gala_Text_JoyAsk, MSGBOX_DEFAULT
Gala_EventScript_JoyWhat::
	message Gala_Text_JoyWhat
	waitmessage
	dynmultipush Gala_Text_OptGuest, 0
	dynmultipush Gala_Text_OptWaiter, 1
	dynmultipush Gala_Text_OptFight, 2
	dynmultipush Gala_Text_OptLeave, 3
	dynmultistack 1, 0, TRUE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, 0, Gala_EventScript_SayGuest
	goto_if_eq VAR_RESULT, 1, Gala_EventScript_SayWaiter
	goto_if_eq VAR_RESULT, 2, Gala_EventScript_SayFight
	msgbox Gala_Text_SayLeave, MSGBOX_DEFAULT
	release
	end

Gala_EventScript_SayGuest::
	msgbox Gala_Text_SayGuest, MSGBOX_DEFAULT
	goto Gala_EventScript_JoyWhat

Gala_EventScript_SayWaiter::
	msgbox Gala_Text_SayWaiter, MSGBOX_DEFAULT
	goto Gala_EventScript_JoyWhat

Gala_EventScript_SayFight::
	msgbox Gala_Text_SayFight, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_JOY
	trainerbattle_earlyrival TRAINER_JOY, RIVAL_BATTLE_HEAL_AFTER, Gala_Text_JoyLost, Gala_Text_JoyWon
	goto_if_eq VAR_RESULT, TRUE, Gala_EventScript_JoyRetry
	msgbox Gala_Text_JoyPhone, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_JOY, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox Gala_Text_JoySorry, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GALA_ON_THE_LIST
	applymovement LOCALID_RUSTBORO_JOY, Gala_Movement_StepLeft
	applymovement LOCALID_RUSTBORO_DOORMAN, Gala_Movement_StepRight
	waitmovement 0
	copyobjectxytoperm LOCALID_RUSTBORO_JOY
	copyobjectxytoperm LOCALID_RUSTBORO_DOORMAN
Gala_EventScript_JoyUp::
	msgbox Gala_Text_JoyUp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Gala_EventScript_JoyLater
	closemessage
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_TONY_TECH_GALA, 8, 10
	waitstate
	release
	end

Gala_EventScript_JoyLater::
	msgbox Gala_Text_JoyLater, MSGBOX_DEFAULT
	release
	end

Gala_EventScript_JoyRetry::
	msgbox Gala_Text_JoyRetry, MSGBOX_DEFAULT
	release
	end

Gala_EventScript_JoyDone::
	goto_if_set FLAG_TEMP_16, Gala_EventScript_JoyAgain
	msgbox Gala_Text_JoyRoof, MSGBOX_DEFAULT
	setflag FLAG_TEMP_16
	release
	end

Gala_EventScript_JoyAgain::
	msgbox Gala_Text_JoyDone, MSGBOX_DEFAULT
	release
	end

Gala_Movement_StepLeft:
	walk_left
	walk_in_place_faster_down
	step_end

Gala_Movement_StepRight:
	walk_right
	walk_in_place_faster_down
	step_end

Gala_Text_JoyList:
	.string "JOY: Evening. Name?\p"
	.string "…\p"
	.string "{PLAYER}. {PLAYER}, {PLAYER}, {PLAYER}…\p"
	.string "Nope. You're not on the list.$"

Gala_Text_JoyAsk:
	.string "JOY: This is a private party. MR. TONY's\n"
	.string "gala. Fancy shoes. Tiny food.\p"
	.string "I've got the list right here, and it's\n"
	.string "got no {PLAYER} on it.$"

Gala_Text_JoyWhat:
	.string "(What do you say?)$"

Gala_Text_OptGuest:
	.string "I'm on the list$"

Gala_Text_OptWaiter:
	.string "I'm the waiter$"

Gala_Text_OptFight:
	.string "Is that a boxing pose?$"

Gala_Text_OptLeave:
	.string "Never mind$"

Gala_Text_SayGuest:
	.string "JOY: Everyone's on the list. That's what\n"
	.string "they all say.\p"
	.string "Last week a man said he WAS the list.$"

Gala_Text_SayWaiter:
	.string "JOY: Great. We're short one. Where's\n"
	.string "your tray?\p"
	.string "…\p"
	.string "That's a BAG.$"

Gala_Text_SayLeave:
	.string "JOY: Good night. Mind the red carpet.\n"
	.string "It's rented.$"

Gala_Text_SayFight:
	.string "JOY: You noticed?\p"
	.string "I used to box. Well, I hold the pads for\n"
	.string "MR. TONY. It's nearly the same thing.\p"
	.string "Tell you what. My shift is six hours long\n"
	.string "and nobody has been rude yet.\p"
	.string "Beat me, and I'll look at the list again.\n"
	.string "Slowly.$"

Gala_Text_JoyLost:
	.string "JOY: Time! TIME! That's the bell!$"

Gala_Text_JoyWon:
	.string "JOY: And STILL the champion of the\n"
	.string "front door!$"

Gala_Text_JoyRetry:
	.string "JOY: Breathe. In through the nose. I'm\n"
	.string "here till midnight if you want another\l"
	.string "round.$"

Gala_Text_JoyPhone:
	.string "JOY: Hold on. My ear is talking.\p"
	.string "…\p"
	.string "Yes, boss. A kid. About this tall.\n"
	.string "TROPHIES all over the place.\p"
	.string "…\p"
	.string "Oh.\p"
	.string "…\p"
	.string "Oh NO.$"

Gala_Text_JoySorry:
	.string "JOY: You're not on the list because\n"
	.string "you're on the OTHER side of the list.\p"
	.string "GUEST OF HONOR: {PLAYER}.\p"
	.string "In my defense, it's very small writing.\p"
	.string "Please don't tell him about the\n"
	.string "punching.$"

Gala_Text_JoyUp:
	.string "JOY: Top floor, just follow the noise.\n"
	.string "Once you're up there, he won't let you\l"
	.string "go until he's shown off.\p"
	.string "Head up now?$"

Gala_Text_JoyLater:
	.string "JOY: Take your time. It never starts\n"
	.string "before he's late.$"

Gala_Text_JoyDone:
	.string "JOY: {PLAYER}! My favorite name on the\n"
	.string "list.\p"
	.string "I've been practicing. Not enough for a\n"
	.string "rematch, though.$"

Gala_Text_JoyRoof:
	.string "JOY: Best party in years. One odd thing,\n"
	.string "though.\p"
	.string "When I locked up, there was a man on\n"
	.string "the ROOF. Long hair, big glasses. Said\l"
	.string "he'd been told to wait there.\p"
	.string "In the rain. All night.\p"
	.string "I said the party's over, pal. He just\n"
	.string "folded up his papers, very neatly.\p"
	.string "“I know”, he said. And then he smiled.$"

Gala_Text_Doorman:
	.string "I hold the pen. JOY holds the list. We're\n"
	.string "a team.$"

Gala_Text_PiperHello:
	.string "Oh, thank goodness. You're real.\p"
	.string "PIPER: I'm PIPER. I run TONY TECH. MR.\n"
	.string "TONY runs around in it.\p"
	.string "He told four hundred people that the\n"
	.string "kid who saved his scanner was coming\l"
	.string "tonight. Then he told me he'd forgotten\l"
	.string "to send the invitation.\p"
	.string "Have a look around! Our people brought\n"
	.string "prototypes. If one of them offers you\l"
	.string "something, take it. It's one less thing\l"
	.string "for me to insure.\p"
	.string "When you're ready, go and see him on the\n"
	.string "stage. He's going to ask you for\l"
	.string "something. You can say no.\p"
	.string "Nobody ever does.$"

Gala_Text_Piper:
	.string "PIPER: He practices his speeches in the\n"
	.string "elevator. I know all of them.\p"
	.string "Talk to him on the stage when you're\n"
	.string "ready.$"

Gala_Text_PiperAfter:
	.string "PIPER: That thing cost more than this\n"
	.string "building. He gave it away in front of\l"
	.string "everyone, so now I can't stop him.\p"
	.string "Between us? It's the best thing he's\n"
	.string "done all year.$"

Gala_Text_Balloon:
	.string "I make things fly! MR. TONY said,\n"
	.string "“smaller than a suit and cheaper than a\l"
	.string "suit.”\p"
	.string "So here it is. It's a balloon.\p"
	.string "I'm very proud of it.$"

Gala_Text_BalloonHas:
	.string "It popped eleven times in testing.\n"
	.string "That's a feature.$"

Gala_Text_Card:
	.string "I run the complaints desk. I got tired\n"
	.string "of listening, so I invented this.\p"
	.string "If someone hits you, they have to\n"
	.string "LEAVE. It's wonderful. Try it.$"

Gala_Text_CardHas:
	.string "I showed one to my mother-in-law.\n"
	.string "Quietest dinner of my life.$"

Gala_Text_Vest:
	.string "This jacket stops anything special.\n"
	.string "Beams, blasts, bad reviews.\p"
	.string "You can't do anything clever while\n"
	.string "you're wearing it, but look around. Who\l"
	.string "here is?$"

Gala_Text_VestHas:
	.string "I sold MR. TONY his first screwdriver. Or\n"
	.string "I tell people that. He's never said no.$"

Gala_Text_Jonny:
	.string "JONNY: I'm not on the list EITHER! I\n"
	.string "just flew in through the window!\p"
	.string "Have you tried the little ones with the\n"
	.string "stick in them? Don't eat the stick. Ask\l"
	.string "me how I know.\p"
	.string "Me and MR. TONY have the same idea,\n"
	.string "really. Fly fast, look good, catch fire a\l"
	.string "bit.$"

Gala_Text_Pianist:
	.string "He only wants one song. I've been\n"
	.string "playing it since six.\p"
	.string "It's the one that plays when he walks\n"
	.string "in.$"

Gala_Text_Bar:
	.string "A sign on the bar says, “Tonight\n"
	.string "everything is on MR. TONY.”\p"
	.string "Under it, in neat handwriting:\n"
	.string "“Everything is always on PIPER.”$"

Gala_Text_Aldrich:
	.string "Oh! Hello. You're the guest of honor. I'm\n"
	.string "not anybody. ALDRICH.\p"
	.string "I've got an idea for him. It's all in\n"
	.string "here. It makes people BETTER. From the\l"
	.string "inside. No suit at all.\p"
	.string "He said it was fascinating. He said to\n"
	.string "go and wait on the ROOF, and he'd be\l"
	.string "right up.\p"
	.string "That was at seven.$"

Gala_Text_AldrichAsk:
	.string "ALDRICH: I should go up again. I only\n"
	.string "came down for my coat.\p"
	.string "He wouldn't forget, would he?$"

Gala_Text_Tony:
	.string "MR. TONY: There you are! Seven feet\n"
	.string "tall. That's what I told them.\p"
	.string "Stand up straight. No? Fine. We'll light\n"
	.string "you from below.\p"
	.string "I promised these people a\n"
	.string "demonstration, and my best machine\l"
	.string "keeps winning against my second best.\l"
	.string "It's boring.\p"
	.string "So how about you and me? Friendly.\n"
	.string "Loud. Nobody gets hurt except my\l"
	.string "furniture.\p"
	.string "{NARRATOR}(Give them a show?)$"

Gala_Text_TonyNo:
	.string "MR. TONY: Go on, have a snack. Not the\n"
	.string "ones with the stick.$"

Gala_Text_TonyGo:
	.string "MR. TONY: Ladies and gentlemen! And\n"
	.string "JOY, who should be downstairs!\p"
	.string "I've got a speech here. PIPER wrote it.\n"
	.string "It's humble. So I won't be reading it.\p"
	.string "This is {PLAYER}. When somebody robbed\n"
	.string "me, {PLAYER} went into a tunnel after\l"
	.string "them. I sent a strongly worded letter.\p"
	.string "Let's see what a real one looks like.\n"
	.string "LIGHTS!$"

Gala_Text_TonyLost:
	.string "MR. TONY: And THAT'S why I'm not in the\n"
	.string "field anymore.$"

Gala_Text_TonyWon:
	.string "MR. TONY: Don't look like that. I've had\n"
	.string "a head start and a fortune.$"

Gala_Text_TonyGift:
	.string "MR. TONY: All right, settle down. That\n"
	.string "was the warm-up. This is the present.\p"
	.string "True story. A young man called PETER\n"
	.string "writes to me from QUEEN CITY. Eleven\l"
	.string "pages. No commas.\p"
	.string "He says there's a big hairy fellow with\n"
	.string "six arms jumping off roofs to save\l"
	.string "people, in a suit made out of PAJAMAS.\p"
	.string "It rips. Every single time.\p"
	.string "I read that and I didn't sleep for three\n"
	.string "days. That's how I know it's a good one.$"

Gala_Text_TonyArmor:
	.string "MR. TONY: A NANO ARMOR. A million little\n"
	.string "machines, and all they want is to be a\l"
	.string "jacket.\p"
	.string "Let SPIDANTULA hold it, and it'll do the\n"
	.string "rest. It comes off just as easily.$"

Gala_Text_TonyHas:
	.string "MR. TONY: And you've got the big fellow\n"
	.string "WITH you! Look at that. He's waving.\p"
	.string "With all of them.$"

Gala_Text_TonyHasnt:
	.string "MR. TONY: You haven't met? Go to QUEEN\n"
	.string "CITY, then. Look up. Bring snacks.$"

Gala_Text_TonyEnd:
	.string "MR. TONY: I built my first suit to get\n"
	.string "myself out of a cave. The good ones\l"
	.string "since then were all for somebody else.\p"
	.string "It took me embarrassingly long to\n"
	.string "notice.\p"
	.string "…\p"
	.string "Was I supposed to meet someone\n"
	.string "tonight? I've got this feeling.\p"
	.string "No. It's gone. Try the cake!$"

Gala_Text_TonyAfter:
	.string "MR. TONY: Stay as long as you like. When\n"
	.string "you go, everyone goes. They're only\l"
	.string "here for you.\p"
	.string "Don't tell PIPER I said something nice.$"

Gala_Text_Folder:
	.string "There's a wet footprint by the plant,\n"
	.string "and a sheet of paper.\p"
	.string "“For MR. TONY. Seven o'clock. The ROOF.”\p"
	.string "It has been folded and unfolded many\n"
	.string "times.$"

Gala_Text_Leave:
	.string "Go back downstairs? The party will end\n"
	.string "when you leave.$"

Gala_Text_Stay:
	.string "PIPER: {PLAYER}! You can't go yet. He's\n"
	.string "got his whole speech ready, and I'll\l"
	.string "have to hear it instead.\p"
	.string "He's up on the stage.$"

Gala_Text_Received:
	.string "{PLAYER} received the NANO ARMOR!$"
