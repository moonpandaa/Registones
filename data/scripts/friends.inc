@ Registones: BOB, the BRONZOR in the ice, and CLINT. Written by scripts/missions/friends
Friends_EventScript_Flicker::
	playse SE_CLICK
	fadescreenspeed FADE_TO_BLACK, 0
	delay 4
	fadescreenspeed FADE_FROM_BLACK, 0
	delay 14
	playse SE_CLICK
	fadescreenspeed FADE_TO_BLACK, 0
	delay 10
	fadescreenspeed FADE_FROM_BLACK, 0
	delay 30
	return

@ Every lamp goes out, and somebody else is in the room
Friends_EventScript_LightsOut::
	call Friends_EventScript_Flicker
	savebgm MUS_NONE
	fadeoutbgm 0
	playse SE_FALL
	animateflash 8
	setflashlevel 8
	delay 60
	return

Friends_EventScript_LightsOn::
	delay 40
	playse SE_CLICK
	animateflash 0
	setflashlevel 0
	fadedefaultbgm
	fadeinbgm 0
	delay 30
	return

@ BOB in the corner. FLAG_TEMP_11 hides him
Friends_EventScript_SetUpQueen::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_ge VAR_POST_GAME_STATE, 23, Common_EventScript_NopReturn
	goto_if_ge VAR_SALEM_STATE, 1, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

@ BOB in the corner. FLAG_TEMP_11 hides him
Friends_EventScript_SetUpSalem::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_lt VAR_SALEM_STATE, 1, Common_EventScript_NopReturn
	goto_if_ge VAR_EISEN_CITY_STATE, 4, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

@ BOB in the corner. FLAG_TEMP_11 hides him
Friends_EventScript_SetUpEisen::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_unset FLAG_BADGE08_GET, Common_EventScript_NopReturn
	goto_if_ge VAR_MT_VOR_STATE, 7, Common_EventScript_NopReturn
	call_if_unset FLAG_BOB_WAS_THE_HERO, Friends_EventScript_JamesToo
	clearflag FLAG_TEMP_11
	return

@ BOB in the corner. FLAG_TEMP_11 hides him
Friends_EventScript_SetUpHome::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_lt VAR_MT_VOR_STATE, 7, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	call_if_eq VAR_POST_GAME_STATE, 23, Void_EventScript_NotHome
	call_if_eq VAR_POST_GAME_STATE, 24, Void_EventScript_NotHome
	return

Friends_EventScript_JamesToo::
	clearflag FLAG_TEMP_12
	return

Friends_EventScript_BobQueen::
	lock
	faceplayer
	goto_if_set FLAG_MET_BOB, Friends_EventScript_BobWaits
	goto_if_set FLAG_TEMP_13, Friends_EventScript_BobAsk
	setflag FLAG_TEMP_13
	msgbox Friends_Text_Bob1, MSGBOX_DEFAULT
	msgbox Friends_Text_Bob2, MSGBOX_DEFAULT
	msgbox Friends_Text_Bob3, MSGBOX_YESNO
	goto Friends_EventScript_BobSitOrNot

Friends_EventScript_BobAsk::
	msgbox Friends_Text_BobAsk, MSGBOX_YESNO
Friends_EventScript_BobSitOrNot::
	goto_if_eq VAR_RESULT, NO, Friends_EventScript_BobNo
	msgbox Friends_Text_BobSit, MSGBOX_DEFAULT
	closemessage
	call Friends_EventScript_Flicker
	msgbox Friends_Text_BobWires, MSGBOX_DEFAULT
	msgbox Friends_Text_BobLight, MSGBOX_DEFAULT
	msgbox Friends_Text_BobPowder, MSGBOX_DEFAULT
	giveitem ITEM_BRIGHT_POWDER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_MET_BOB
	msgbox Friends_Text_BobWaits, MSGBOX_DEFAULT
	release
	end

Friends_EventScript_BobNo::
	msgbox Friends_Text_BobNo, MSGBOX_DEFAULT
	release
	end

Friends_EventScript_BobWaits::
	msgbox Friends_Text_BobWaits, MSGBOX_DEFAULT
	release
	end

Friends_EventScript_BobSalem::
	lock
	faceplayer
	goto_if_set FLAG_BOB_WAITS_FOR_SUNDAY, Friends_EventScript_SalemWaits
	call_if_set FLAG_MET_BOB, Friends_EventScript_SalemHi
	call_if_unset FLAG_MET_BOB, Friends_EventScript_SalemWhoAreYou
	msgbox Friends_Text_Salem2, MSGBOX_DEFAULT
	closemessage
	dynmultichoice 1, 1, TRUE, 2, 0, DYN_MULTICHOICE_CB_NONE, Friends_Text_OptTruth, Friends_Text_OptFine
	call_if_eq VAR_RESULT, 0, Friends_EventScript_SalemTruth
	call_if_ne VAR_RESULT, 0, Friends_EventScript_SalemFine
	call Friends_EventScript_LightsOut
	msgbox Friends_Text_Dark1, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Friends_Text_Dark2, MSGBOX_DEFAULT
	closemessage
	call Friends_EventScript_LightsOn
	msgbox Friends_Text_SalemBack, MSGBOX_DEFAULT
	msgbox Friends_Text_SalemSay, MSGBOX_DEFAULT
	msgbox Friends_Text_SalemSandwich, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_BOB_WAITS_FOR_SUNDAY
	msgbox Friends_Text_SalemWaits, MSGBOX_DEFAULT
	release
	end

Friends_EventScript_SalemHi::
	msgbox Friends_Text_Salem1, MSGBOX_DEFAULT
	return

Friends_EventScript_SalemWhoAreYou::
	msgbox Friends_Text_Salem1New, MSGBOX_DEFAULT
	return

Friends_EventScript_SalemTruth::
	msgbox Friends_Text_SalemTruth, MSGBOX_DEFAULT
	closemessage
	setvar VAR_RESULT, 0
	return

Friends_EventScript_SalemFine::
	msgbox Friends_Text_SalemFine, MSGBOX_DEFAULT
	closemessage
	return

Friends_EventScript_SalemWaits::
	msgbox Friends_Text_SalemWaits, MSGBOX_DEFAULT
	release
	end

Friends_EventScript_JamesEisen::
	goto_if_unset FLAG_BOB_WAS_THE_HERO, Friends_EventScript_BobEisen
	msgbox Friends_Text_JamesEisen, MSGBOX_NPC
	end

Friends_EventScript_BobEisen::
	goto_if_set FLAG_BOB_WAS_THE_HERO, Friends_EventScript_EisenWaits
	lockall
	applymovement LOCALID_EISEN_BOB, Common_Movement_FacePlayer
	applymovement LOCALID_CENTER_JAMES, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_TEMP_13, Friends_EventScript_EisenAsk
	setflag FLAG_TEMP_13
	msgbox Friends_Text_Eisen1, MSGBOX_DEFAULT
	call_if_set FLAG_MET_BOB, Friends_EventScript_EisenMet
	call_if_unset FLAG_MET_BOB, Friends_EventScript_EisenMaybe
	msgbox Friends_Text_Eisen2, MSGBOX_DEFAULT
	msgbox Friends_Text_Eisen3, MSGBOX_DEFAULT
	msgbox Friends_Text_Eisen4, MSGBOX_YESNO
	goto Friends_EventScript_EisenYesNo

Friends_EventScript_EisenAsk::
	msgbox Friends_Text_EisenAgain, MSGBOX_YESNO
Friends_EventScript_EisenYesNo::
	goto_if_eq VAR_RESULT, NO, Friends_EventScript_EisenNo
	closemessage
	cleartrainerflag TRAINER_BOB
	trainerbattle_earlyrival TRAINER_BOB, RIVAL_BATTLE_HEAL_AFTER, Friends_Text_BobLost, Friends_Text_BobWon
	goto_if_eq VAR_RESULT, TRUE, Friends_EventScript_EisenLost
	delay 20
	msgbox Friends_Text_EisenAfter, MSGBOX_DEFAULT
	closemessage
	call Friends_EventScript_LightsOut
	msgbox Friends_Text_Dark3, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Friends_Text_Dark4, MSGBOX_DEFAULT
	closemessage
	call Friends_EventScript_LightsOn
	setflag FLAG_BOB_WAS_THE_HERO
	msgbox Friends_Text_EisenBack, MSGBOX_DEFAULT
	msgbox Friends_Text_EisenStones, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_STONE
	giveitem ITEM_DUSK_STONE
	msgbox Friends_Text_EisenEnd, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_EisenMaybe::
	goto_if_set FLAG_BOB_WAITS_FOR_SUNDAY, Friends_EventScript_EisenMet
	msgbox Friends_Text_EisenNew, MSGBOX_DEFAULT
	return

Friends_EventScript_EisenMet::
	msgbox Friends_Text_EisenMet, MSGBOX_DEFAULT
	return

Friends_EventScript_EisenNo::
	msgbox Friends_Text_EisenNo, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_EisenLost::
	msgbox Friends_Text_EisenLost, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_EisenWaits::
	msgbox Friends_Text_EisenWaits, MSGBOX_NPC
	end

Friends_EventScript_BobHome::
	goto_if_ge VAR_POST_GAME_STATE, 25, Void_EventScript_HomeBob
	lock
	faceplayer
	msgbox Friends_Text_Home1, MSGBOX_DEFAULT
	msgbox Friends_Text_Home2, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------ SHOAL CAVE
Friends_EventScript_Bronzor::
	lockall
	goto_if_set FLAG_ICE_LET_GO, Friends_EventScript_BronzorAgain
	msgbox Friends_Text_Ice, MSGBOX_DEFAULT
	specialvar VAR_0x8004, WhoIsWarm
	goto_if_ge VAR_0x8004, PARTY_SIZE, Friends_EventScript_BronzorCold
	playse SE_M_EMBER
	msgbox Friends_Text_IceWarm, MSGBOX_DEFAULT
	closemessage
	playse SE_ICE_BREAK
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	setflag FLAG_ICE_LET_GO
Friends_EventScript_BronzorFight::
	playmoncry SPECIES_BRONZOR, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_BRONZOR_SHIELD, 42
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Friends_EventScript_BronzorCaught
	playse SE_M_ROCK_THROW
	delay 20
	playse SE_M_ROCK_THROW
	delay 20
	playse SE_M_ROCK_THROW
	msgbox Friends_Text_IceRound, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_BronzorAgain::
	goto Friends_EventScript_BronzorFight

Friends_EventScript_BronzorCold::
	msgbox Friends_Text_IceCold, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_BronzorCaught::
	setflag FLAG_CAUGHT_SHIELD_BRONZOR
	removeobject LOCALID_ICE_BRONZOR
	msgbox Friends_Text_IceCaught, MSGBOX_DEFAULT
	releaseall
	end

@ ------------------------------------------------ ALPENWALD. The ROWLET is FLAG_TEMP_12's
Friends_EventScript_SetUpClint::
	setflag FLAG_TEMP_12
	return

Friends_EventScript_Clint::
	lockall
	applymovement LOCALID_ALPENWALD_CLINT, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_GOT_ROWLET, Friends_EventScript_ClintAfter
	goto_if_set FLAG_ROWLET_CAUGHT_IT, Friends_EventScript_GiveRowlet
	goto_if_set FLAG_TEMP_13, Friends_EventScript_ClintAsk
	setflag FLAG_TEMP_13
	msgbox Friends_Text_Clint1, MSGBOX_DEFAULT
	msgbox Friends_Text_Clint2, MSGBOX_DEFAULT
	msgbox Friends_Text_Clint3, MSGBOX_YESNO
	goto Friends_EventScript_ClintYesNo

Friends_EventScript_ClintAsk::
	msgbox Friends_Text_ClintAsk, MSGBOX_YESNO
Friends_EventScript_ClintYesNo::
	goto_if_eq VAR_RESULT, NO, Friends_EventScript_ClintNo
	msgbox Friends_Text_ClintGo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ALPENWALD_CLINT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	call Friends_EventScript_Arrow
	goto_if_eq VAR_RESULT, FALSE, Friends_EventScript_ClintMiss
	playse SE_M_VITAL_THROW2
	msgbox Friends_Text_Hit1, MSGBOX_DEFAULT
	closemessage
	call Friends_EventScript_Arrow
	goto_if_eq VAR_RESULT, FALSE, Friends_EventScript_ClintMiss
	playse SE_M_VITAL_THROW2
	msgbox Friends_Text_Hit2, MSGBOX_DEFAULT
	closemessage
	call Friends_EventScript_Arrow
	goto_if_eq VAR_RESULT, FALSE, Friends_EventScript_ClintMiss
	msgbox Friends_Text_Hit3, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_ROWLET, CRY_MODE_NORMAL
	waitmoncry
	clearflag FLAG_TEMP_12
	addobject LOCALID_ALPENWALD_ROWLET
	applymovement LOCALID_ALPENWALD_ROWLET, Friends_Movement_RowletLands
	waitmovement 0
	setflag FLAG_ROWLET_CAUGHT_IT
	msgbox Friends_Text_Rowlet1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ALPENWALD_CLINT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Friends_Text_Rowlet2, MSGBOX_DEFAULT
	goto Friends_EventScript_GiveRowlet

@ The wind goes in VAR_TEMP_2: 0 left, 1 none, 2 right. You push the other way
Friends_EventScript_Arrow::
	random 3
	copyvar VAR_TEMP_2, VAR_RESULT
	playse SE_M_GUST
	delay 30
	call_if_eq VAR_TEMP_2, 0, Friends_EventScript_LeafLeft
	call_if_eq VAR_TEMP_2, 1, Friends_EventScript_LeafDown
	call_if_eq VAR_TEMP_2, 2, Friends_EventScript_LeafRight
	message Friends_Text_ClintWhere
	waitmessage
	dynmultichoice 1, 1, TRUE, 3, 1, DYN_MULTICHOICE_CB_NONE, Friends_Text_OptL, Friends_Text_OptC, Friends_Text_OptR
	closemessage
	setvar VAR_0x8004, 2 @ (addvar can't add a variable, subvar can)
	subvar VAR_0x8004, VAR_RESULT
	playse SE_M_RAZOR_WIND2
	delay 40
	goto_if_eq VAR_TEMP_2, VAR_0x8004, Friends_EventScript_ArrowHits
	setvar VAR_RESULT, FALSE
	return

Friends_EventScript_ArrowHits::
	setvar VAR_RESULT, TRUE
	return

Friends_EventScript_LeafLeft::
	msgbox Friends_Text_LeafL, MSGBOX_DEFAULT
	return

Friends_EventScript_LeafDown::
	msgbox Friends_Text_LeafS, MSGBOX_DEFAULT
	return

Friends_EventScript_LeafRight::
	msgbox Friends_Text_LeafR, MSGBOX_DEFAULT
	return

Friends_EventScript_ClintMiss::
	msgbox Friends_Text_Miss, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_ClintNo::
	msgbox Friends_Text_ClintNo, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_GiveRowlet::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ROWLET
	givemon SPECIES_ROWLET, 24, ITEM_SCOPE_LENS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Friends_EventScript_RowletWait
	call DinnerAtLast_EventScript_GotAPokemon
	removeobject LOCALID_ALPENWALD_ROWLET
	setflag FLAG_TEMP_12
	setflag FLAG_GOT_ROWLET
	msgbox Friends_Text_Rowlet3, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_RowletWait::
	msgbox Friends_Text_RowletWait, MSGBOX_DEFAULT
	releaseall
	end

Friends_EventScript_ClintAfter::
	msgbox Friends_Text_ClintAfter, MSGBOX_DEFAULT
	releaseall
	end

Friends_Movement_RowletLands:
	walk_fast_right
	jump_in_place_right
	walk_in_place_right
	step_end

Friends_Text_Bob1:
	.string "BOB: Oh. Sorry. Is this your corner?\p"
	.string "I can find another corner.$"

Friends_Text_Bob2:
	.string "BOB: You're {PLAYER}. You don't remember\n"
	.string "me. That's okay.\p"
	.string "I lived behind JAMES. You two used to\n"
	.string "play Hero and Villain in the yard. I kept\l"
	.string "score, through the fence.\p"
	.string "You were ahead by four.$"

Friends_Text_Bob3:
	.string "BOB: JAMES said that he'd walk me home.\n"
	.string "He said six o'clock. He didn't say which\l"
	.string "one.\p"
	.string "It's just that it's dark between here\n"
	.string "and there.\p"
	.string "{NARRATOR}Would you sit with him for a while?$"

Friends_Text_BobNo:
	.string "BOB: No, that's okay. You're busy. You\n"
	.string "always had the cape on.$"

Friends_Text_BobAsk:
	.string "BOB: Oh. You came back.\p"
	.string "{NARRATOR}Would you sit with him for a while?$"

Friends_Text_BobSit:
	.string "You sat down next to him. You both\n"
	.string "looked at your shoes. It was nice.\p"
	.string "… … …$"

Friends_Text_BobWires:
	.string "BOB: That's the wires. They do that.\p"
	.string "… … …\p"
	.string "BOB: They do it everywhere I go.$"

Friends_Text_BobLight:
	.string "BOB: I've got a night light. It's not for\n"
	.string "the dark. The dark's fine.\p"
	.string "It's for what's good at it.$"

Friends_Text_BobPowder:
	.string "BOB: Here. This comes off it when I\n"
	.string "clean it. I've got a lot. I clean it a lot.$"

Friends_Text_BobWaits:
	.string "BOB: He'll come. It's only been since\n"
	.string "THURSDAY.$"

Friends_Text_Salem1:
	.string "BOB: {PLAYER}. Hi. I took four buses.\p"
	.string "JAMES rings me on SUNDAYS. He's rung\n"
	.string "every SUNDAY since we were six. It's\l"
	.string "been three SUNDAYS.$"

Friends_Text_Salem1New:
	.string "BOB: You're {PLAYER}, aren't you? I'm\n"
	.string "BOB. I lived behind JAMES. I kept score,\l"
	.string "when you two played Hero and Villain.\p"
	.string "I took four buses to get here.\p"
	.string "JAMES rings me on SUNDAYS. He's rung\n"
	.string "every SUNDAY since we were six. It's\l"
	.string "been three SUNDAYS.$"

Friends_Text_Salem2:
	.string "BOB: Everybody says that he's busy.\n"
	.string "They say it in the voice.\p"
	.string "… … …\p"
	.string "BOB: You've seen him, haven't you.$"

Friends_Text_OptTruth:
	.string "TELL HIM THE TRUTH$"

Friends_Text_OptFine:
	.string "SAY THAT HE'S FINE$"

Friends_Text_SalemTruth:
	.string "You told him. The mask. The voice on the\n"
	.string "other end of it. All of it.\p"
	.string "BOB: He didn't know you?\p"
	.string "… … …\p"
	.string "BOB: He'd HATE that.$"

Friends_Text_SalemFine:
	.string "BOB: Oh. Good. That's good.\p"
	.string "… … …\p"
	.string "BOB: You do the voice, too.$"

Friends_Text_Dark1:
	.string "… … …\p"
	.string "I can see him from here.\p"
	.string "He's under the sea. He's counting. He's\n"
	.string "frightened, and nobody has told him\l"
	.string "that he's allowed to stop.$"

Friends_Text_Dark2:
	.string "Shall I go and get him?\p"
	.string "… … …\p"
	.string "No. Not yet. BOB asked me not to.$"

Friends_Text_SalemBack:
	.string "Every lamp in the room comes back on at\n"
	.string "once.\p"
	.string "BOB: …Sorry. What was I saying? I get\n"
	.string "gaps.$"

Friends_Text_SalemSay:
	.string "BOB: When you find him, say it's BOB. Say\n"
	.string "that I'm still keeping score.\p"
	.string "He'll know what it means.$"

Friends_Text_SalemSandwich:
	.string "BOB: And I made him a sandwich. It was\n"
	.string "for the first SUNDAY. You'd better have\l"
	.string "it.$"

Friends_Text_SalemWaits:
	.string "BOB: I'll stay here, by the phone. It's\n"
	.string "FRIDAY. He's still got two days.$"

Friends_Text_Eisen1:
	.string "JAMES: {PLAYER}! Come here, come HERE!\n"
	.string "This is BOB! BOB, this is {PLAYER}!$"

Friends_Text_EisenMet:
	.string "BOB: We've met.\p"
	.string "JAMES: You've MET? When did you MEET?$"

Friends_Text_EisenNew:
	.string "BOB: I know. I kept score.\p"
	.string "JAMES: He lived behind us! Behind the\n"
	.string "FENCE! How did we never ask him to\l"
	.string "PLAY?$"

Friends_Text_Eisen2:
	.string "JAMES: He rang me a hundred and eleven\n"
	.string "times. While I was… when I wasn't me. He\l"
	.string "filled up the whole machine.\p"
	.string "The last forty are just him, reading me\n"
	.string "the weather.$"

Friends_Text_Eisen3:
	.string "JAMES: And he's got POKéMON! He's had\n"
	.string "them for YEARS! And he's never had a\l"
	.string "battle! Not ONE!\p"
	.string "BOB: I don't like it when somebody gets\n"
	.string "hurt.\p"
	.string "JAMES: It's {PLAYER}! Nobody gets hurt!\n"
	.string "Well, everybody gets hurt. But it's\l"
	.string "NICE!$"

Friends_Text_Eisen4:
	.string "BOB: …You always had to be the hero.\p"
	.string "Could I be it? Just this once?\p"
	.string "{NARRATOR}Do you want to battle him?$"

Friends_Text_EisenAgain:
	.string "BOB: Is it still okay if I'm the hero?\p"
	.string "{NARRATOR}Do you want to battle him?$"

Friends_Text_EisenNo:
	.string "BOB: That's okay. I'll practise standing\n"
	.string "like one.$"

Friends_Text_BobLost:
	.string "BOB: Oh! Was that it? Was that ALL of\n"
	.string "it? That was…$"

Friends_Text_BobWon:
	.string "BOB: I won? Is it allowed to be me?$"

Friends_Text_EisenLost:
	.string "BOB: I think I went a bit fast. Could we\n"
	.string "do it again? You don't have to let me.$"

Friends_Text_EisenAfter:
	.string "BOB: That was… I had a nice…$"

Friends_Text_Dark3:
	.string "… … …\p"
	.string "That was fun, {PLAYER}.\p"
	.string "… … …\p"
	.string "It isn't BOB's voice.$"

Friends_Text_Dark4:
	.string "He never lets me play. He says that I\n"
	.string "don't know how to stop.\p"
	.string "But you'll come and play with me one\n"
	.string "day. Just you and me.\p"
	.string "Won't you.$"

Friends_Text_EisenBack:
	.string "JAMES: Whoa! Who sat on the switch?\p"
	.string "JAMES: BOB? You've gone all white, man.\p"
	.string "BOB: I'm okay. I had a nice time. …Did I\n"
	.string "have a nice time?$"

Friends_Text_EisenStones:
	.string "BOB: I've got two stones. One's bright,\n"
	.string "and one's dark. I only ever look at the\l"
	.string "first one.\p"
	.string "I think that you'd better have them\n"
	.string "both.$"

Friends_Text_EisenEnd:
	.string "JAMES: Same time next week! BOB's the\n"
	.string "hero! I'll be… hang on. Then who's the\l"
	.string "villain?\p"
	.string "BOB: We'll think of somebody.$"

Friends_Text_EisenWaits:
	.string "BOB: JAMES went to buy lemonade. There\n"
	.string "are nine lamps in here. I've counted\l"
	.string "them.\p"
	.string "{NARRATOR}There were ten.$"

Friends_Text_JamesEisen:
	.string "JAMES: A hundred and eleven times. Who\n"
	.string "DOES that?\p"
	.string "…Yeah. I know. Me too.$"

Friends_Text_Home1:
	.string "BOB: You're ahead by five now. I gave\n"
	.string "you one for the end of the world.$"

Friends_Text_Home2:
	.string "BOB: JAMES let me be the hero again this\n"
	.string "morning. I was good at it.\p"
	.string "… … …\p"
	.string "BOB: I was REALLY good at it. He had to\n"
	.string "ask me to stop.$"

Friends_Text_Ice:
	.string "There's something round frozen into\n"
	.string "the ice. It's red, and white, and blue.\p"
	.string "It looks as if somebody dropped it here\n"
	.string "a very long time ago, and somebody else\l"
	.string "was very sorry about it.$"

Friends_Text_IceCold:
	.string "It's frozen solid. Something very warm\n"
	.string "would have to sit with it for a while.$"

Friends_Text_IceWarm:
	.string "{STR_VAR_1} leans on the ice. It drips.\n"
	.string "It drips faster.\p"
	.string "… … …\p"
	.string "It's opening its eyes!$"

Friends_Text_IceRound:
	.string "It hits three walls and lands back in\n"
	.string "exactly the same place.\p"
	.string "It looks ready to go again.$"

Friends_Text_IceCaught:
	.string "There's a strap on its back, and a name\n"
	.string "that somebody has scratched out.\l"
	.string "Under it you can still read BROOKLET.\p"
	.string "It's humming. It's a very old song.$"

Friends_Text_Clint1:
	.string "CLINT: Careful. You're standing on my\n"
	.string "wind.\p"
	.string "…What? Hang on. I've got my ears\n"
	.string "switched off.\p"
	.string "{NARRATOR}Click!\p"
	.string "Okay. Say it again. …Nothing? Oh. Good\n"
	.string "talk.$"

Friends_Text_Clint2:
	.string "CLINT: I'm retired. I've got a farm,\n"
	.string "three kids and a bad shoulder.\p"
	.string "I was on a team once. They had a god, a\n"
	.string "genius and a giant. I had a stick with a\l"
	.string "string on it.$"

Friends_Text_Clint3:
	.string "CLINT: My eyes are fine. They're the\n"
	.string "best eyes in TITAN. But I can't hear\l"
	.string "the wind any more, and nobody can see\l"
	.string "wind.\p"
	.string "So you watch the leaves, and you tell\n"
	.string "me where to aim. Three arrows.\p"
	.string "Want to try it?$"

Friends_Text_ClintNo:
	.string "CLINT: What? …Oh, NO. You said NO. Fine.\n"
	.string "I'll be here. I'm retired.$"

Friends_Text_ClintAsk:
	.string "CLINT: Three arrows. You're my ears.\n"
	.string "Want to try it?$"

Friends_Text_ClintGo:
	.string "CLINT: See the red leaf on the far\n"
	.string "tree? No? It's there. Trust me.$"

Friends_Text_LeafL:
	.string "A leaf comes down off the roof. The\n"
	.string "wind pushes it to the LEFT.$"

Friends_Text_LeafR:
	.string "A leaf comes down off the roof. The\n"
	.string "wind pushes it to the RIGHT.$"

Friends_Text_LeafS:
	.string "A leaf comes down off the roof. It\n"
	.string "drops like a stone.$"

Friends_Text_ClintWhere:
	.string "CLINT: Well? Where do I aim?$"

Friends_Text_OptL:
	.string "A BIT LEFT$"

Friends_Text_OptC:
	.string "STRAIGHT AT IT$"

Friends_Text_OptR:
	.string "A BIT RIGHT$"

Friends_Text_Hit1:
	.string "Thunk!\p"
	.string "CLINT: Right through the middle. And I\n"
	.string "wasn't even looking. Did you see that I\l"
	.string "wasn't looking?$"

Friends_Text_Hit2:
	.string "Thunk! It splits the first arrow in\n"
	.string "half.\p"
	.string "CLINT: Aw. That was a good arrow.$"

Friends_Text_Miss:
	.string "… … …\p"
	.string "Somewhere a long way off, somebody\n"
	.string "says OW.\p"
	.string "CLINT: The wind pushes. So you have to\n"
	.string "push BACK. Again, from the top!$"

Friends_Text_Hit3:
	.string "… … …\p"
	.string "There's no thunk.\p"
	.string "CLINT: Huh.$"

Friends_Text_Rowlet1:
	.string "It's a ROWLET. It has the arrow in its\n"
	.string "beak. It caught it out of the AIR.\p"
	.string "It walks straight past CLINT, and puts\n"
	.string "the arrow down on your shoe.$"

Friends_Text_Rowlet2:
	.string "CLINT: Nine weeks I've been feeding\n"
	.string "that bird.\p"
	.string "… … …\p"
	.string "CLINT: Fine. It's got better eyes than\n"
	.string "me. Don't you ever tell it that I said\l"
	.string "so.$"

Friends_Text_Rowlet3:
	.string "CLINT: When it's grown, it pulls the\n"
	.string "arrows out of its own wing. I have to\l"
	.string "BUY mine.\p"
	.string "Two things. It's a hunter, so let it hit\n"
	.string "where it hurts. And it'll sit on your\l"
	.string "head. There's nothing you can do about\l"
	.string "it.$"

Friends_Text_RowletWait:
	.string "CLINT: The bird's waiting. You've got no\n"
	.string "room for it. Even I can see that.$"

Friends_Text_ClintAfter:
	.string "CLINT: If you ever meet NATASHA, tell\n"
	.string "her that she remembers CAPE TOWN all\l"
	.string "wrong.\p"
	.string "She'll say the same about me. She's\n"
	.string "wrong about that, too.$"
