@ Registones: REBIRTH, the machine that makes one creature out of two REGIS. The rules are in src/rebirth_machine.c, the creatures in src/rebirth.c
@ In the lab: TEMP_2 the two REGIS in the outer tubes, VAR_TEMP_5 7 = DR. RICHARDS calls you to the back

Rebirth_EventScript_SetUpLab::
	setflag FLAG_TEMP_2
	goto_if_lt VAR_POST_GAME_STATE, 38, Common_EventScript_NopReturn
	goto_if_eq VAR_POST_GAME_STATE, 39, Common_EventScript_NopReturn
	specialvar VAR_RESULT, GetRebirthRepairDays
	call_if_eq VAR_RESULT, 0, Rebirth_EventScript_MachineIsFixed
	goto_if_eq VAR_POST_GAME_STATE, 38, Rebirth_EventScript_RichardsAtTheMachine
	goto_if_set FLAG_REBIRTH_SEEN, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 16, 9
	setobjectmovementtype LOCALID_BIRCHS_LAB_AIDE, MOVEMENT_TYPE_FACE_RIGHT
Rebirth_EventScript_RichardsAtTheMachine::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 18, 8
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_UP
	goto_if_set FLAG_REBIRTH_SEEN, Common_EventScript_NopReturn
	setvar VAR_TEMP_5, 7
	return

Rebirth_EventScript_MachineIsFixed::
	setmaplayoutindex LAYOUT_LAB_EXPERIMENT
	return

Rebirth_EventScript_ComeIn::
	lockall
	setvar VAR_TEMP_5, 0
	delay 30
	msgbox Rebirth_Text_ComeIn, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Rebirth_EventScript_BruseReminds::
	goto_if_ne VAR_POST_GAME_STATE, 38, Common_EventScript_NopReturn
	goto_if_set FLAG_REBIRTH_SEEN, Common_EventScript_NopReturn
	msgbox Rebirth_Text_BruseReminds, MSGBOX_DEFAULT
	return

@ ------------------------------------------------------------------ what it is for
Rebirth_EventScript_Richards::
	lockall
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_unset FLAG_REBIRTH_SEEN, Rebirth_EventScript_Explain
	goto_if_set FLAG_REBIRTH_MERGED, Rebirth_EventScript_RichardsAfter
	msgbox Rebirth_Text_Richards, MSGBOX_DEFAULT
	releaseall
	end

@ Somebody who never came by before the castle hears about it now
Rebirth_EventScript_ExplainFirst::
	goto_if_unset FLAG_REBIRTH_SEEN, Rebirth_EventScript_Richards
	return

Rebirth_EventScript_RichardsAfter::
	msgbox Rebirth_Text_RichardsAfter, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_Explain::
	msgbox Rebirth_Text_Scene1, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_POST_GAME_STATE, 38, Rebirth_EventScript_BruseComesIn
	msgbox Rebirth_Text_Scene2, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox Rebirth_Text_Scene3, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Rebirth_Text_Scene4, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Rebirth_Text_Scene5, MSGBOX_DEFAULT
	closemessage
	delay 20
	playmoncry SPECIES_MAGNEZONE, CRY_MODE_NORMAL
	msgbox Rebirth_Text_Scene6, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	delay 20
	call_if_eq VAR_POST_GAME_STATE, 38, Rebirth_EventScript_AboutVictor
	msgbox Rebirth_Text_Scene9, MSGBOX_DEFAULT
	setflag FLAG_REBIRTH_SEEN
	releaseall
	end

Rebirth_EventScript_AboutVictor::
	msgbox Rebirth_Text_Scene7, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Rebirth_Text_Scene8, MSGBOX_DEFAULT
	closemessage
	delay 20
	return

Rebirth_EventScript_BruseComesIn::
	clearflag FLAG_TEMP_11
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 13, 9
	addobject LOCALID_BIRCHS_LAB_AIDE
	applymovement LOCALID_BIRCHS_LAB_AIDE, Rebirth_Movement_BruseWalksIn
	waitmovement LOCALID_BIRCHS_LAB_AIDE
	return

Rebirth_Movement_BruseWalksIn:
	walk_right
	walk_right
	walk_right
	step_end

@ ------------------------------------------------------------------ the lever
Rebirth_EventScript_Machine::
	lockall
	specialvar VAR_RESULT, GetRebirthRepairDays
	goto_if_ne VAR_RESULT, 0, Rebirth_EventScript_Broken
	message Rebirth_Text_Ask
	waitmessage
	dynmultichoice 17, 4, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, Rebirth_Text_OptionMerge, Rebirth_Text_OptionSplit, Rebirth_Text_OptionNothing
	switch VAR_RESULT
	case 0, Rebirth_EventScript_Merge
	case 1, Rebirth_EventScript_Split
Rebirth_EventScript_NotNow::
	closemessage
	releaseall
	end

Rebirth_EventScript_Broken::
	msgbox Rebirth_Text_Broken, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_NotThis::
	msgbox Rebirth_Text_NotThis, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_AlreadyTwo::
	msgbox Rebirth_Text_AlreadyTwo, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_Same::
	msgbox Rebirth_Text_Same, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_Merge::
	msgbox Rebirth_Text_WhoStays, MSGBOX_DEFAULT
	closemessage
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Rebirth_EventScript_NotNow
	specialvar VAR_RESULT, WhatIsInTheMachine
	goto_if_eq VAR_RESULT, 0, Rebirth_EventScript_NotThis
	goto_if_eq VAR_RESULT, 2, Rebirth_EventScript_AlreadyTwo
	copyvar VAR_0x8006, VAR_0x8004
	msgbox Rebirth_Text_WhoGoesAlong, MSGBOX_DEFAULT
	closemessage
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Rebirth_EventScript_NotNow
	specialvar VAR_RESULT, WhatIsInTheMachine
	goto_if_eq VAR_RESULT, 0, Rebirth_EventScript_NotThis
	goto_if_eq VAR_RESULT, 2, Rebirth_EventScript_AlreadyTwo
	copyvar VAR_0x8007, VAR_0x8004
	specialvar VAR_RESULT, CheckRebirthPair
	goto_if_eq VAR_RESULT, 0, Rebirth_EventScript_Same
	msgbox Rebirth_Text_Sure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Rebirth_EventScript_NotNow
	setvar VAR_0x800A, FALSE
	special PutRegisInTubes
	clearflag FLAG_TEMP_2
	addobject LOCALID_REBIRTH_LEFT
	addobject LOCALID_REBIRTH_RIGHT
	call Rebirth_EventScript_PullTheLever
	special ClearTheMachine
	setflag FLAG_TEMP_2
	removeobject LOCALID_REBIRTH_LEFT
	removeobject LOCALID_REBIRTH_RIGHT
	special MergeRegis
	copyvar VAR_0x8006, VAR_0x8004
	setvar VAR_0x8004, 3
	special SetLabLight
	fadescreen FADE_FROM_WHITE
	delay 50
	copyvar VAR_0x8004, VAR_0x8006
	special ShowRebirth
	playfanfare MUS_EVOLVED
	msgbox Rebirth_Text_Born, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	fadescreen FADE_TO_BLACK
	special HideRebirth
	setvar VAR_0x8004, 0
	special SetLabLight
	fadescreen FADE_FROM_BLACK
	fadeinbgm 1
	copyvar VAR_0x8004, VAR_0x8006
	delay 20
	call Rebirth_EventScript_TeachPartnerMove
	call Rebirth_EventScript_Smoke
	msgbox Rebirth_Text_Smoke2, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_PullTheLever::
	fadeoutbgm 1
	playse SE_PC_ON
	setvar VAR_0x8004, 1
	special SetLabLight
	delay 40
	playmoncry SPECIES_MAGNEZONE, CRY_MODE_NORMAL
	msgbox Rebirth_Text_Charge, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	setvar VAR_0x8004, 0
	special SetLabLight
	delay 50
	special RunTheMachine
	fadescreen FADE_TO_WHITE
	return

Rebirth_EventScript_LightsBack::
	setvar VAR_0x8004, 0
	special SetLabLight
	fadescreen FADE_FROM_WHITE
	fadeinbgm 1
	copyvar VAR_0x8004, VAR_0x8006
	return

Rebirth_EventScript_Smoke::
	delay 30
	playse SE_M_EXPLOSION
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox Rebirth_Text_Smoke1, MSGBOX_DEFAULT
	closemessage
	delay 20
	return

Rebirth_EventScript_TeachPartnerMove::
	specialvar VAR_RESULT, TeachPartnerMove
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	goto_if_eq VAR_RESULT, 2, Rebirth_EventScript_FourMoves
	playfanfare MUS_LEVEL_UP
	msgbox Rebirth_Text_KnowsBoth, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	return

Rebirth_EventScript_FourMoves::
	msgbox Rebirth_Text_FourMoves, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Rebirth_EventScript_KeepMoves
	closemessage
	fadescreen FADE_TO_BLACK
	special MoveDeleterChooseMoveToForget
	waitstate
	goto_if_ge VAR_0x8005, MAX_MON_MOVES, Rebirth_EventScript_KeepMoves
	special ReplaceWithPartnerMove
	playfanfare MUS_LEVEL_UP
	msgbox Rebirth_Text_Forgot, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	return

Rebirth_EventScript_KeepMoves::
	msgbox Rebirth_Text_KeepMoves, MSGBOX_DEFAULT
	closemessage
	return

Rebirth_EventScript_Split::
	msgbox Rebirth_Text_WhichSplit, MSGBOX_DEFAULT
	closemessage
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Rebirth_EventScript_NotNow
	specialvar VAR_RESULT, WhatIsInTheMachine
	goto_if_ne VAR_RESULT, 2, Rebirth_EventScript_NotTwo
	specialvar VAR_RESULT, CanSplitRegis
	goto_if_eq VAR_RESULT, FALSE, Rebirth_EventScript_NoRoom
	msgbox Rebirth_Text_SureSplit, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Rebirth_EventScript_NotNow
	copyvar VAR_0x8006, VAR_0x8004
	setvar VAR_0x800A, TRUE
	special PutRegisInTubes
	clearflag FLAG_TEMP_2
	addobject LOCALID_REBIRTH_LEFT
	addobject LOCALID_REBIRTH_RIGHT
	call Rebirth_EventScript_PullTheLever
	special ClearTheMachine
	call Rebirth_EventScript_LightsBack
	specialvar VAR_RESULT, SplitRegis
	copyvar VAR_0x8007, VAR_RESULT
	playmoncry VAR_0x8008, CRY_MODE_NORMAL
	msgbox Rebirth_Text_Apart, MSGBOX_DEFAULT
	waitmoncry
	call_if_eq VAR_0x8007, TRUE, Rebirth_EventScript_ToTheBox
	closemessage
	setflag FLAG_TEMP_2
	removeobject LOCALID_REBIRTH_LEFT
	removeobject LOCALID_REBIRTH_RIGHT
	call Rebirth_EventScript_Smoke
	msgbox Rebirth_Text_Smoke3, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_ToTheBox::
	msgbox Rebirth_Text_ToTheBox, MSGBOX_DEFAULT
	return

Rebirth_EventScript_NotTwo::
	msgbox Rebirth_Text_NotTwo, MSGBOX_DEFAULT
	releaseall
	end

Rebirth_EventScript_NoRoom::
	msgbox Rebirth_Text_NoRoom, MSGBOX_DEFAULT
	releaseall
	end

@ The computer next to the machine
Rebirth_EventScript_Computer::
	goto_if_unset FLAG_REBIRTH_SEEN, LittlerootTown_ProfessorBirchsLab_EventScript_PC
	lockall
	playse SE_PC_LOGIN
	msgbox gText_StorageSystemOpened, MSGBOX_DEFAULT
	special ShowPokemonStorageSystemPC
	playse SE_PC_OFF
	releaseall
	end

@ ------------------------------------------------------------------ on the road
Rebirth_EventScript_Hungry::
	lockall
	switch VAR_REBIRTH_HUNGER
	case 0, Rebirth_EventScript_Hungry1
	case 1, Rebirth_EventScript_Hungry2
	msgbox Rebirth_Text_Hungry3, MSGBOX_DEFAULT
	goto Rebirth_EventScript_HungryEnd
Rebirth_EventScript_Hungry1::
	msgbox Rebirth_Text_Hungry1, MSGBOX_DEFAULT
	goto Rebirth_EventScript_HungryEnd
Rebirth_EventScript_Hungry2::
	msgbox Rebirth_Text_Hungry2, MSGBOX_DEFAULT
Rebirth_EventScript_HungryEnd::
	addvar VAR_REBIRTH_HUNGER, 1
	releaseall
	end

Rebirth_EventScript_VisitorCall::
	lockall
	pokenavcall Rebirth_Text_Visitor
	waitmessage
	delay 30
	releaseall
	end

Rebirth_EventScript_CaughtAnother::
	msgbox Rebirth_Text_Another, MSGBOX_DEFAULT
	return

Rebirth_Text_News:
	.string "DR. RICHARDS: One more thing. Before\n"
	.string "we go to his house.\p"
	.string "DR. RICHARDS: Come to the lab. Bring\n"
	.string "your REGIS. I had two years of nothing\l"
	.string "to do but think.$"

Rebirth_Text_BruseReminds:
	.string "DR. BRUSE: RICHARDS is in the lab. He\n"
	.string "wants to see your REGIS.\p"
	.string "DR. BRUSE: I told him it's a bad idea.\n"
	.string "Then I helped him build it.$"

Rebirth_Text_ComeIn:
	.string "DR. RICHARDS: In the back! By the big\n"
	.string "machine! Mind the hose!$"

Rebirth_Text_Scene1:
	.string "DR. RICHARDS: Do you remember this?\p"
	.string "DR. RICHARDS: The day that we met. We\n"
	.string "put in one stone, it blew up, and\l"
	.string "three POKéMON came out.$"

Rebirth_Text_Scene2:
	.string "DR. BRUSE: YOU blew it up. I was\n"
	.string "holding the bucket.$"

Rebirth_Text_Scene3:
	.string "DR. RICHARDS: One went in, and more\n"
	.string "than one came out. So what happens if\l"
	.string "you run it BACKWARDS?$"

Rebirth_Text_Scene4:
	.string "DR. BRUSE: I said no. Then I looked at\n"
	.string "your REGIS, {PLAYER}.\p"
	.string "DR. BRUSE: They keep looking at each\n"
	.string "other. All the stones came out of the\l"
	.string "same dark. I think that they miss it.\p"
	.string "DR. BRUSE: They're hungry. And it\n"
	.string "isn't for food.$"

Rebirth_Text_Scene5:
	.string "DR. RICHARDS: Two go in. One comes\n"
	.string "out.\p"
	.string "DR. RICHARDS: You pick the one that\n"
	.string "stays. It keeps its name, and it knows\l"
	.string "who you are. The other one goes along.\p"
	.string "DR. RICHARDS: Nobody gets lost in\n"
	.string "there. We can take them apart again.$"

Rebirth_Text_Scene6:
	.string "MAGNEZONE clicks its magnets together.\n"
	.string "It has been waiting for this.$"

Rebirth_Text_Scene7:
	.string "DR. RICHARDS: VICTOR has drawn every\n"
	.string "one of them. He knows what each REGI\l"
	.string "does before you do.\p"
	.string "DR. RICHARDS: But he can't have drawn\n"
	.string "THIS.$"

Rebirth_Text_Scene8:
	.string "DR. BRUSE: You don't have to. You can\n"
	.string "walk up to that castle just like you\l"
	.string "are.\p"
	.string "DR. BRUSE: And it only works once.\n"
	.string "After that it'll need a day in peace,\l"
	.string "and so will I.$"

Rebirth_Text_Scene9:
	.string "DR. RICHARDS: Pull the lever when you\n"
	.string "want to. The computer over there opens\l"
	.string "your BOXES.$"

Rebirth_Text_Richards:
	.string "DR. RICHARDS: Two of your REGIS, and\n"
	.string "the lever. The computer over there\l"
	.string "opens your BOXES.\p"
	.string "DR. RICHARDS: And if you don't want\n"
	.string "to, then we'll go and see him just\l"
	.string "like this.$"

Rebirth_Text_RichardsAfter:
	.string "DR. RICHARDS: Look at it. LOOK at it.\n"
	.string "I've seen the end of everything twice,\l"
	.string "and I've never seen THAT.\p"
	.string "DR. RICHARDS: Let's go and show him.$"

Rebirth_Text_Broken:
	.string "{NARRATOR}There is a bucket on it, and\n"
	.string "a note from DR. BRUSE.\p"
	.string "DR. BRUSE: Do not touch. Days until it\n"
	.string "works again: {STR_VAR_1}.$"

Rebirth_Text_Ask:
	.string "{NARRATOR}The three tubes are glowing.\n"
	.string "MAGNEZONE is watching you.$"

Rebirth_Text_WhoStays:
	.string "{NARRATOR}Which REGI is the one that\n"
	.string "stays?$"

Rebirth_Text_WhoGoesAlong:
	.string "{NARRATOR}{STR_VAR_1} steps into the\n"
	.string "left tube. Which REGI goes along with\l"
	.string "it?$"

Rebirth_Text_NotThis:
	.string "{NARRATOR}The machine sniffs at it,\n"
	.string "and spits it out again. It wants a\l"
	.string "REGI with a stone in it.$"

Rebirth_Text_AlreadyTwo:
	.string "{NARRATOR}There are two of them in\n"
	.string "there already. Take them apart first.$"

Rebirth_Text_Same:
	.string "{NARRATOR}Two of the same stone. They\n"
	.string "only look at each other, politely.$"

Rebirth_Text_Sure:
	.string "{NARRATOR}{STR_VAR_1} stays.\n"
	.string "{STR_VAR_2} goes along, and it leaves\l"
	.string "its nickname and what it is holding\l"
	.string "here.\p"
	.string "{NARRATOR}Pull the lever?$"

Rebirth_Text_Charge:
	.string "{NARRATOR}MAGNEZONE puts a magnet on\n"
	.string "each cable.$"

Rebirth_Text_Born:
	.string "{NARRATOR}Two of them went in.\n"
	.string "{STR_VAR_1} came out!$"

Rebirth_Text_KnowsBoth:
	.string "{NARRATOR}{STR_VAR_1} remembers both\n"
	.string "lives. Now it knows {STR_VAR_2}, too!$"

Rebirth_Text_FourMoves:
	.string "{NARRATOR}{STR_VAR_1} remembers\n"
	.string "{STR_VAR_2} from its other life. But\l"
	.string "it knows four moves already.\p"
	.string "{NARRATOR}Forget one of them for\n"
	.string "{STR_VAR_2}?$"

Rebirth_Text_Forgot:
	.string "{NARRATOR}{STR_VAR_1} forgot\n"
	.string "{STR_VAR_3}, and it remembers\l"
	.string "{STR_VAR_2}!$"

Rebirth_Text_KeepMoves:
	.string "{NARRATOR}{STR_VAR_1} keeps its moves.\n"
	.string "A MOVE RELEARNER can bring {STR_VAR_2}\l"
	.string "back.$"

Rebirth_Text_Smoke1:
	.string "{NARRATOR}Behind you, the machine\n"
	.string "falls over.$"

Rebirth_Text_Smoke2:
	.string "DR. BRUSE: One day. I'll need one day.\n"
	.string "And a new bucket.$"

Rebirth_Text_Smoke3:
	.string "DR. BRUSE: Taking them apart is worse.\n"
	.string "Three days, for that. Go and sit down,\l"
	.string "all of you.$"

Rebirth_Text_WhichSplit:
	.string "{NARRATOR}Who should come apart again?$"

Rebirth_Text_NotTwo:
	.string "{NARRATOR}There is only one of it. It\n"
	.string "looks at the machine, and then at you,\l"
	.string "very worried.$"

Rebirth_Text_SureSplit:
	.string "{NARRATOR}{STR_VAR_2} and {STR_VAR_3}\n"
	.string "will both be as strong as {STR_VAR_1}\l"
	.string "is now.\p"
	.string "{NARRATOR}It takes three days to fix\n"
	.string "the machine after that. Pull the\l"
	.string "lever?$"

Rebirth_Text_NoRoom:
	.string "{NARRATOR}There is no room for one\n"
	.string "more. Not with you, and not in any\l"
	.string "BOX.$"

Rebirth_Text_Apart:
	.string "{NARRATOR}{STR_VAR_1} and {STR_VAR_2}\n"
	.string "step out, and look at their own two\l"
	.string "hands.$"

Rebirth_Text_ToTheBox:
	.string "{NARRATOR}{STR_VAR_2} went to a BOX.$"

Rebirth_Text_Hungry1:
	.string "{NARRATOR}{STR_VAR_1} stops in the\n"
	.string "middle of the road.\p"
	.string "{NARRATOR}It looks back the way that\n"
	.string "you came, as if it had left something\l"
	.string "there.$"

Rebirth_Text_Hungry2:
	.string "{NARRATOR}{STR_VAR_1} was awake all\n"
	.string "night again.\p"
	.string "{NARRATOR}It is listening to something\n"
	.string "that you cannot hear. It is not angry.\l"
	.string "It looks hungry.$"

Rebirth_Text_Hungry3:
	.string "{NARRATOR}{STR_VAR_1} presses its\n"
	.string "stone against your hand. It is warm.\p"
	.string "{NARRATOR}Then the other stones get\n"
	.string "warm, too. All of them, at the same\l"
	.string "time.\p"
	.string "{NARRATOR}It wants to be whole.$"

Rebirth_Text_Visitor:
	.string "DR. RICHARDS: {PLAYER}! The machine in\n"
	.string "the lab is singing!\p"
	.string "DR. RICHARDS: {STR_VAR_1}, at\n"
	.string "{STR_VAR_2}. I know, you have one.\l"
	.string "This is ANOTHER one!\p"
	.string "DR. RICHARDS: I think that yours\n"
	.string "called it. Go and say hello, it'll\l"
	.string "wait for you.$"

Rebirth_Text_Another:
	.string "That's one more for the machine in the\n"
	.string "lab.\p"
	.string "The next one will hear about it. Give\n"
	.string "it two days.$"

Rebirth_Text_OptionMerge:
	.string "TWO INTO ONE$"
Rebirth_Text_OptionSplit:
	.string "ONE INTO TWO$"
Rebirth_Text_OptionNothing:
	.string "NOT NOW$"
