@ Registones: the ABYSS act. Made by scripts/post/abyss/install.py (words in words.py)
@ the party of part 4 only starts when the ABYSS act is over
Abyss_EventScript_IsItTheParty::
	setvar VAR_RESULT, TRUE
	goto_if_ne VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	goto_if_ge VAR_ABYSS_ACT, 5, Common_EventScript_NopReturn
	setvar VAR_RESULT, FALSE
	return

@ 0: he's outside the lab with JAMES
Abyss_EventScript_Home_SetUp::
	goto_if_ne VAR_ABYSS_ACT, 0, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	savebgm MUS_RS_HOMECOMING
	setobjectxyperm LOCALID_PARTY_MOM, 0, 0
	setobjectxyperm LOCALID_PARTY_GUIDE, 0, 0
	setobjectxyperm LOCALID_PARTY_CAPTAIN, 9, 17
	setobjectxyperm LOCALID_PARTY_JAMES, 10, 17
	setobjectmovementtype LOCALID_PARTY_CAPTAIN, MOVEMENT_TYPE_FACE_DOWN
	return

Abyss_EventScript_Home_Captain::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_17, Abyss_EventScript_Home_Again
	setflag FLAG_TEMP_17
	msgbox Abyss_Text_Home_CapHello, MSGBOX_DEFAULT
	msgbox Abyss_Text_Home_CapJob, MSGBOX_YESNO
	goto Abyss_EventScript_Home_Answer

Abyss_EventScript_Home_Again::
	msgbox Abyss_Text_Home_CapAgain, MSGBOX_YESNO
Abyss_EventScript_Home_Answer::
	goto_if_eq VAR_RESULT, YES, Abyss_EventScript_Home_Yes
	msgbox Abyss_Text_Home_CapNo, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Home_Yes::
	msgbox Abyss_Text_Home_CapYes, MSGBOX_DEFAULT
	closemessage
	setvar VAR_ABYSS_ACT, 1
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_13
	removeobject LOCALID_PARTY_CAPTAIN
	delay 20
	fadescreen FADE_FROM_BLACK
	delay 20
	applymovement LOCALID_PARTY_JAMES, Common_Movement_FacePlayer
	waitmovement LOCALID_PARTY_JAMES
	msgbox Abyss_Text_Home_JamesSaw, MSGBOX_DEFAULT
	releaseall
	end

Abyss_EventScript_Home_James::
	lock
	faceplayer
	msgbox Abyss_Text_Home_JamesSaw, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Home_Twin::
	lock
	faceplayer
	msgbox Abyss_Text_Home_Twin, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Home_FatMan::
	lock
	faceplayer
	msgbox Abyss_Text_Home_FatMan, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Home_Boy::
	lock
	faceplayer
	msgbox Abyss_Text_Home_Boy, MSGBOX_DEFAULT
	release
	end


Abyss_Text_Home_CapHello:
	.string "CAPTAIN: And this must be {PLAYER}! I'd\n"
	.string "know you anywhere. You look like\l"
	.string "somebody who stays up late.\p"
	.string "JAMES: That's… {PLAYER}, that's… he\n"
	.string "KNOCKED. On my DOOR.$"

Abyss_Text_Home_CapJob:
	.string "CAPTAIN: STRIKE still can't talk, the\n"
	.string "poor man. But he had a map in his coat.\p"
	.string "CAPTAIN: ABYSS has put up three masts.\n"
	.string "HARBOURTON, FRISCO and the WEATHER\l"
	.string "INSTITUTE. Nobody knows what they're\l"
	.string "for.\p"
	.string "CAPTAIN: I'm fifty-one years out of\n"
	.string "practice. I could use a partner. What do\l"
	.string "you say?$"

Abyss_Text_Home_CapNo:
	.string "CAPTAIN: Take your time. I slept\n"
	.string "through half a century. I can wait for\l"
	.string "you to pack.$"

Abyss_Text_Home_CapAgain:
	.string "CAPTAIN: Three masts, {PLAYER}. Are you\n"
	.string "with me?$"

Abyss_Text_Home_CapYes:
	.string "CAPTAIN: I knew it. HARBOURTON first.\n"
	.string "I'll meet you by the market.\p"
	.string "CAPTAIN: Down we go!$"

Abyss_Text_Home_JamesSaw:
	.string "JAMES: He shook my hand. My ARM'S\n"
	.string "humming. Look at it! It's never done\l"
	.string "that for anybody nice.\p"
	.string "JAMES: …Do you think he'd sign it?$"

Abyss_Text_Home_Twin:
	.string "There's a man outside of the LAB! He's\n"
	.string "the man on my CEREAL!$"

Abyss_Text_Home_FatMan:
	.string "He's come HOME! I'd better tell your\n"
	.string "MOM. She'll want to bake something.$"

Abyss_Text_Home_Boy:
	.string "He told me that he's from HERE. I asked\n"
	.string "him which house.\p"
	.string "He said, “The one with the door.”$"
Abyss_EventScript_Lab_WhereIsJames::
	goto_if_eq VAR_ABYSS_ACT, 0, Crest_EventScript_JamesIsOutside
	goto_if_ge VAR_ABYSS_ACT, 5, Crest_EventScript_JamesIsOutside
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	return

Abyss_EventScript_Lab_James::
	goto_if_eq VAR_ABYSS_ACT, 1, Abyss_EventScript_Lab_James1
	goto_if_eq VAR_ABYSS_ACT, 2, Abyss_EventScript_Lab_James2
	goto_if_eq VAR_ABYSS_ACT, 3, Abyss_EventScript_Lab_James3
Abyss_EventScript_Lab_James1::
	msgbox Abyss_Text_Lab_James1, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Lab_James2::
	msgbox Abyss_Text_Lab_James2, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Lab_James3::
	msgbox Abyss_Text_Lab_James3, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Lab_James4::
	msgbox Abyss_Text_Lab_James4, MSGBOX_DEFAULT
	release
	end


Abyss_Text_Lab_James1:
	.string "JAMES: He's gone on ahead to\n"
	.string "HARBOURTON. He said that it's down past\l"
	.string "OAKTOWN, by the water.\p"
	.string "JAMES: My arm has stopped humming.\n"
	.string "BRUSE says that it was the weather.$"

Abyss_Text_Lab_James2:
	.string "JAMES: HARBOURTON was on the news! He\n"
	.string "waved!\p"
	.string "JAMES: What was in the mast? …A\n"
	.string "recording of WHAT? Well, he IS good.\l"
	.string "Maybe somebody just wanted people to\l"
	.string "know.\p"
	.string "JAMES: FRISCO's next. It's the one with\n"
	.string "the hot springs.$"

Abyss_Text_Lab_James3:
	.string "JAMES: He got the word right FIRST TRY?\n"
	.string "See? That's what a hero IS, {PLAYER}!\p"
	.string "JAMES: …What do you mean, how? He's the\n"
	.string "CAPTAIN.\p"
	.string "JAMES: He'll be at the WEATHER\n"
	.string "INSTITUTE by now. It's on ROUTE 119.$"

Abyss_Text_Lab_James4:
	.string "JAMES: He's coming to stay! In BROOKLET\n"
	.string "TOWN! MOM's icing something. She's used\l"
	.string "all of the blue.\p"
	.string "JAMES: Who's PIP?$"
Abyss_EventScript_Bunker_PipIsHere::
	clearflag FLAG_TEMP_15
	return

Abyss_EventScript_Bunker_Pip::
	msgbox Abyss_Text_Bunker_Pip, MSGBOX_NPC
	end

Abyss_EventScript_Bunker_Board::
	goto_if_ge VAR_ABYSS_ACT, 4, Abyss_EventScript_Bunker_BoardShip
	goto_if_eq VAR_ABYSS_ACT, 0, Abyss_EventScript_Bunker_BoardNothing
	msgbox Abyss_Text_Bunker_Board, MSGBOX_SIGN
	end

Abyss_EventScript_Bunker_BoardNothing::
	msgbox Napkin_Text_BoardParty, MSGBOX_SIGN
	end

Abyss_EventScript_Bunker_BoardShip::
	msgbox Abyss_Text_Bunker_BoardShip, MSGBOX_SIGN
	end


Abyss_Text_Bunker_Board:
	.string "MISSIONS. There's a new card, in very\n"
	.string "neat handwriting.\p"
	.string "“THREE MASTS. HARBOURTON. FRISCO.\n"
	.string "WEATHER INSTITUTE. With {PLAYER}!”\p"
	.string "There's a smile drawn under it. It's\n"
	.string "exactly the same as the one on the\l"
	.string "cereal.$"

Abyss_Text_Bunker_BoardShip:
	.string "MISSIONS. All three masts have been\n"
	.string "ticked off, very neatly.\p"
	.string "There's a scrap of wet paper under the\n"
	.string "pin. “OLD SHIP. ROUTE 108. PLEASE.”$"

Abyss_Text_Bunker_Pip:
	.string "PIP: LOGAN says that I can stay. I do\n"
	.string "the tea! Nobody has to face the wall.\p"
	.string "PIP: And I'm learning to swim. BOBBY\n"
	.string "froze the pool, but it was a nice\l"
	.string "thought.$"
@ ------------------------------------------------------------------ HARBOURTON
@ TEMP_16 the mast, 17 BONES, 18 and 19 his men, 1A the CAPTAIN, 1B a shield that slipped
Abyss_EventScript_Harbour_SetUp::
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	goto_if_ne VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	goto_if_ne VAR_ABYSS_ACT, 1, Common_EventScript_NopReturn
	savebgm MUS_RS_ABYSS
	clearflag FLAG_TEMP_16
	clearflag FLAG_TEMP_17
	clearflag FLAG_TEMP_1A
	call_if_unset FLAG_BEAT_ABYSS_HARBOUR_A, Abyss_EventScript_Harbour_ShowA
	call_if_unset FLAG_BEAT_ABYSS_HARBOUR_B, Abyss_EventScript_Harbour_ShowB
	return

Abyss_EventScript_Harbour_ShowA::
	clearflag FLAG_TEMP_18
	return

Abyss_EventScript_Harbour_ShowB::
	clearflag FLAG_TEMP_19
	return

Abyss_EventScript_Harbour_A::
	lock
	faceplayer
	msgbox Abyss_Text_Harbour_A, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ABYSS_HARBOUR_A, Abyss_Text_Harbour_ADefeat
	lockall
	setflag FLAG_BEAT_ABYSS_HARBOUR_A
	msgbox Abyss_Text_Harbour_AAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_18
	removeobject LOCALID_MAST_A
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Abyss_EventScript_Harbour_B::
	lock
	faceplayer
	msgbox Abyss_Text_Harbour_B, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ABYSS_HARBOUR_B, Abyss_Text_Harbour_BDefeat
	lockall
	setflag FLAG_BEAT_ABYSS_HARBOUR_B
	msgbox Abyss_Text_Harbour_BAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_19
	removeobject LOCALID_MAST_B
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Abyss_EventScript_Harbour_Captain::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 2, Abyss_EventScript_Harbour_CaptainDone
	msgbox Abyss_Text_Harbour_CapWait, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_CaptainDone::
	msgbox Abyss_Text_Harbour_CapDone, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_Bones::
	lock
	faceplayer
	goto_if_unset FLAG_BEAT_ABYSS_HARBOUR_A, Abyss_EventScript_Harbour_BonesNot
	goto_if_unset FLAG_BEAT_ABYSS_HARBOUR_B, Abyss_EventScript_Harbour_BonesNot
	msgbox Abyss_Text_Harbour_Bones, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_BONES, Abyss_Text_Harbour_BonesDefeat
	lockall
	fadeoutbgm 1
	msgbox Abyss_Text_Harbour_BonesTalk, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SKETCH
	delay 12
	fadescreenspeed FADE_TO_WHITE, 0
	playse SE_M_METRONOME
	playse SE_BANG
	setflag FLAG_TEMP_17
	removeobject LOCALID_MAST_BONES
	clearflag FLAG_TEMP_1B
	addobject LOCALID_MAST_SHIELD
	fadescreen FADE_FROM_WHITE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox Abyss_Text_Harbour_Clang, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PUDDLE
	delay 50
	applymovement LOCALID_MAST_CAPTAIN, Abyss_EventScript_Harbour_M_Comes
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_MAST_CAPTAIN
	waitmovement LOCALID_PLAYER
	msgbox Abyss_Text_Harbour_Slip, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_TEMP_1B
	removeobject LOCALID_MAST_SHIELD
	delay 40
	msgbox Abyss_Text_Harbour_SlipTwo, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Abyss_Text_Harbour_Mast, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PC_OFF
	msgbox Abyss_Text_Harbour_MastTwo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_ABYSS_ACT, 2
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_16
	removeobject LOCALID_MAST_MAST
	delay 30
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end

Abyss_EventScript_Harbour_BonesNot::
	msgbox Abyss_Text_Harbour_BonesNot, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_Woman::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 2, Abyss_EventScript_Harbour_WomanAfter
	goto_if_ge VAR_POST_GAME_STATE, 14, Abyss_EventScript_Harbour_WomanAfter
	msgbox Abyss_Text_Harbour_Woman, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_WomanAfter::
	msgbox Abyss_Text_Harbour_WomanAfter, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_OldWoman::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 2, Abyss_EventScript_Harbour_OldWomanAfter
	goto_if_ge VAR_POST_GAME_STATE, 14, Abyss_EventScript_Harbour_OldWomanAfter
	msgbox Abyss_Text_Harbour_OldWoman, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_OldWomanAfter::
	msgbox Abyss_Text_Harbour_OldWomanAfter, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_Cook::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 2, Abyss_EventScript_Harbour_CookAfter
	goto_if_ge VAR_POST_GAME_STATE, 14, Abyss_EventScript_Harbour_CookAfter
	msgbox Abyss_Text_Harbour_Cook, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_CookAfter::
	msgbox Abyss_Text_Harbour_CookAfter, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_Maniac::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 2, Abyss_EventScript_Harbour_ManiacAfter
	goto_if_ge VAR_POST_GAME_STATE, 14, Abyss_EventScript_Harbour_ManiacAfter
	msgbox Abyss_Text_Harbour_Maniac, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Harbour_ManiacAfter::
	msgbox Abyss_Text_Harbour_ManiacAfter, MSGBOX_DEFAULT
	release
	end


Abyss_EventScript_Harbour_M_Comes:
	walk_right
	walk_down
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

Abyss_Text_Harbour_CapWait:
	.string "CAPTAIN: There's our mast. I've got my\n"
	.string "hands full here, {PLAYER}. Everybody\l"
	.string "wants to say hello.\p"
	.string "CAPTAIN: Could you see to those three?\n"
	.string "I'll be right behind you.$"

Abyss_Text_Harbour_CapDone:
	.string "CAPTAIN: FRISCO's next. You go on\n"
	.string "ahead. I'm still shaking hands.$"

Abyss_Text_Harbour_A:
	.string "AGENT: This? It's a WASHING LINE. It's\n"
	.string "for very important washing.$"

Abyss_Text_Harbour_ADefeat:
	.string "AGENT: It isn't a washing line.$"

Abyss_Text_Harbour_AAfter:
	.string "AGENT: Fine. It's a mast. It hums, and\n"
	.string "people REMEMBER things. I don't know\l"
	.string "what. We've got to wear these helmets,\l"
	.string "or we'd remember them, too.\p"
	.string "AGENT: Down we go!$"

Abyss_Text_Harbour_B:
	.string "AGENT: You can't stop us! We're ABYSS!\n"
	.string "Lose one of us, and two more fill in the\l"
	.string "FORM!$"

Abyss_Text_Harbour_BDefeat:
	.string "AGENT: I'll go and get the form.$"

Abyss_Text_Harbour_BAfter:
	.string "AGENT: Do you know what I'd like? One\n"
	.string "day, I'd like to WIN one.\p"
	.string "AGENT: The LEADER says that it isn't\n"
	.string "our job. He says that we've got to lose\l"
	.string "NICELY.$"

Abyss_Text_Harbour_BonesNot:
	.string "???: You want the mast, you go through\n"
	.string "my boys first.$"

Abyss_Text_Harbour_Bones:
	.string "BONES: So you're the kid. STRIKE went\n"
	.string "on and on about you, back when he\l"
	.string "could.\p"
	.string "BONES: The name's BONES. I don't do\n"
	.string "smiling. I don't do speeches. I'm the\l"
	.string "one that they send when somebody's\l"
	.string "got to get HURT.\p"
	.string "BONES: It's been a while. We're all so\n"
	.string "NICE these days.$"

Abyss_Text_Harbour_BonesDefeat:
	.string "BONES: Heh. That one, I didn't let you\n"
	.string "have.$"

Abyss_Text_Harbour_BonesTalk:
	.string "BONES: You're all right, kid. So I'll tell\n"
	.string "you something for free.\p"
	.string "BONES: Ask yourself what that mast is\n"
	.string "FOR. It isn't hiding a secret. It's\l"
	.string "telling everybody a st…$"

Abyss_Text_Harbour_Clang:
	.string "{HUGE}CLANG!$"

Abyss_Text_Harbour_Slip:
	.string "BONES has gone over the wall, and into\n"
	.string "the harbour.\p"
	.string "The shield rolls back along the ground,\n"
	.string "all by itself.\p"
	.string "CAPTAIN: Whoops! Sorry, {PLAYER}. It\n"
	.string "slipped.$"

Abyss_Text_Harbour_SlipTwo:
	.string "CAPTAIN: He wasn't saying anything\n"
	.string "important, was he?\p"
	.string "{NARRATOR}He's smiling. He's waiting for you to\n"
	.string "answer.$"

Abyss_Text_Harbour_Mast:
	.string "CAPTAIN: Now, let's have a look at this\n"
	.string "mast.\p"
	.string "{NARRATOR}He puts his ear against it. It's a voice,\n"
	.string "very quiet, going round and round.\p"
	.string "“…and the CAPTAIN carried me out of\n"
	.string "the sea. He had such a lovely smile. And\l"
	.string "the CAPTAIN carried me…”$"

Abyss_Text_Harbour_MastTwo:
	.string "He pulls out the plug.\p"
	.string "CAPTAIN: Well! That's embarrassing. I\n"
	.string "suppose that somebody's a fan.\p"
	.string "CAPTAIN: That's one. FRISCO next! I'll\n"
	.string "race you.$"

Abyss_Text_Harbour_Woman:
	.string "That's HIM! He pulled me out of the sea,\n"
	.string "in the war! He had such a lovely smile!\p"
	.string "I'm twenty-six.$"

Abyss_Text_Harbour_WomanAfter:
	.string "I've never even been IN the sea. I can't\n"
	.string "swim.\p"
	.string "But I can still see him doing it. Isn't\n"
	.string "that strange?$"

Abyss_Text_Harbour_OldWoman:
	.string "The CAPTAIN carried me out of the sea.\n"
	.string "And my husband. And, now that I think\l"
	.string "about it, my husband's boat.$"

Abyss_Text_Harbour_OldWomanAfter:
	.string "My brother was in that war, love. All\n"
	.string "four years.\p"
	.string "I asked him about the CAPTAIN once. He\n"
	.string "said, “Who?”$"

Abyss_Text_Harbour_Cook:
	.string "He saved my cat from drowning, in 1974!\p"
	.string "I've got a FISH stall. I've never had a\n"
	.string "cat. It would be a disaster.$"

Abyss_Text_Harbour_CookAfter:
	.string "I dreamt about a cat last night. I miss\n"
	.string "him.$"

Abyss_Text_Harbour_Maniac:
	.string "I've collected CAPTAIN things for\n"
	.string "years! The card, the cup, the cereal!\l"
	.string "I've got forty-one photos of him.\p"
	.string "Do you know what's funny? He's got the\n"
	.string "same smile in all of them. I mean the\l"
	.string "SAME one.$"

Abyss_Text_Harbour_ManiacAfter:
	.string "I put two of my photos on top of each\n"
	.string "other, and held them up to the light.\p"
	.string "They're thirty years apart. It's the\n"
	.string "same photo.$"
@ ------------------------------------------------------------------ FRISCO
@ TEMP_16 the mast, 17 ASP, 18 and 19 two men in a hot spring, 1A the CAPTAIN
Abyss_EventScript_Frisco_SetUp::
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
	goto_if_ne VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	goto_if_ne VAR_ABYSS_ACT, 2, Common_EventScript_NopReturn
	savebgm MUS_RS_ABYSS
	clearflag FLAG_TEMP_16
	clearflag FLAG_TEMP_17
	clearflag FLAG_TEMP_1A
	call_if_unset FLAG_BEAT_ABYSS_FRISCO_A, Abyss_EventScript_Frisco_ShowA
	call_if_unset FLAG_BEAT_ABYSS_FRISCO_B, Abyss_EventScript_Frisco_ShowB
	return

Abyss_EventScript_Frisco_ShowA::
	clearflag FLAG_TEMP_18
	return

Abyss_EventScript_Frisco_ShowB::
	clearflag FLAG_TEMP_19
	return

Abyss_EventScript_Frisco_A::
	lock
	faceplayer
	msgbox Abyss_Text_Frisco_A, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ABYSS_FRISCO_A, Abyss_Text_Frisco_ADefeat
	lockall
	setflag FLAG_BEAT_ABYSS_FRISCO_A
	msgbox Abyss_Text_Frisco_AAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_18
	removeobject LOCALID_SPRING_A
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Abyss_EventScript_Frisco_B::
	lock
	faceplayer
	msgbox Abyss_Text_Frisco_B, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ABYSS_FRISCO_B, Abyss_Text_Frisco_BDefeat
	lockall
	setflag FLAG_BEAT_ABYSS_FRISCO_B
	msgbox Abyss_Text_Frisco_BAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_19
	removeobject LOCALID_SPRING_B
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Abyss_EventScript_Frisco_Captain::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 3, Abyss_EventScript_Frisco_CaptainDone
	msgbox Abyss_Text_Frisco_CapWait, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Frisco_CaptainDone::
	msgbox Abyss_Text_Frisco_CapDone, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Frisco_Asp::
	lock
	faceplayer
	goto_if_unset FLAG_BEAT_ABYSS_FRISCO_A, Abyss_EventScript_Frisco_AspNot
	goto_if_unset FLAG_BEAT_ABYSS_FRISCO_B, Abyss_EventScript_Frisco_AspNot
	msgbox Abyss_Text_Frisco_Asp, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ASP, Abyss_Text_Frisco_AspDefeat
	lockall
	msgbox Abyss_Text_Frisco_AspTalk, MSGBOX_DEFAULT
	closemessage
	playse SE_VEND
	delay 20
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_17
	removeobject LOCALID_SPRING_ASP
	delay 20
	fadescreen FADE_FROM_BLACK
	delay 20
	playse SE_PC_ON
	msgbox Abyss_Text_Frisco_Box, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_SPRING_CAPTAIN, Abyss_EventScript_Frisco_M_Comes
	waitmovement LOCALID_SPRING_CAPTAIN
	applymovement LOCALID_PLAYER, Abyss_EventScript_Frisco_M_LookUp
	waitmovement LOCALID_PLAYER
	msgbox Abyss_Text_Frisco_CapTries, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_PIN
	msgbox Abyss_Text_Frisco_Opens, MSGBOX_DEFAULT
	closemessage
	delay 70
	msgbox Abyss_Text_Frisco_Lucky, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Abyss_Text_Frisco_SirTwo, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PC_OFF
	msgbox Abyss_Text_Frisco_Mast, MSGBOX_DEFAULT
	closemessage
	setvar VAR_ABYSS_ACT, 3
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_16
	removeobject LOCALID_SPRING_MAST
	delay 30
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end

Abyss_EventScript_Frisco_AspNot::
	msgbox Abyss_Text_Frisco_AspNot, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Frisco_Old::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 3, Abyss_EventScript_Frisco_OldAfter
	goto_if_ge VAR_POST_GAME_STATE, 14, Abyss_EventScript_Frisco_OldAfter
	msgbox Abyss_Text_Frisco_Old, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Frisco_OldAfter::
	msgbox Abyss_Text_Frisco_OldAfter, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Frisco_Twin::
	lock
	faceplayer
	goto_if_ge VAR_ABYSS_ACT, 3, Abyss_EventScript_Frisco_TwinAfter
	goto_if_ge VAR_POST_GAME_STATE, 14, Abyss_EventScript_Frisco_TwinAfter
	msgbox Abyss_Text_Frisco_Twin, MSGBOX_DEFAULT
	release
	end

Abyss_EventScript_Frisco_TwinAfter::
	msgbox Abyss_Text_Frisco_TwinAfter, MSGBOX_DEFAULT
	release
	end


Abyss_EventScript_Frisco_M_Comes:
	walk_up
	walk_left
	walk_left
	step_end

Abyss_EventScript_Frisco_M_LookUp:
	walk_in_place_faster_up
	step_end

Abyss_Text_Frisco_CapWait:
	.string "CAPTAIN: I'd come in with you, but this\n"
	.string "shield RUSTS.\p"
	.string "That's odd. Shields like that aren't\n"
	.string "supposed to rust.$"

Abyss_Text_Frisco_CapDone:
	.string "CAPTAIN: The WEATHER INSTITUTE is the\n"
	.string "big one. I'll be at the door. We'll do it\l"
	.string "together, you and me.$"

Abyss_Text_Frisco_A:
	.string "AGENT: I'm not an AGENT. I'm a man in a\n"
	.string "hot spring, in a helmet.$"

Abyss_Text_Frisco_ADefeat:
	.string "AGENT: Fine! I'm an AGENT in a hot\n"
	.string "spring!$"

Abyss_Text_Frisco_AAfter:
	.string "AGENT: I'm only in here because I've\n"
	.string "been locked out. I forgot the word for\l"
	.string "the box again.\p"
	.string "AGENT: It's the LEADER's favourite\n"
	.string "thing. He has it on his toast. He won't\l"
	.string "start the day without it.\p"
	.string "AGENT: You'd think I'd remember. I'm the\n"
	.string "one who BUYS it.$"

Abyss_Text_Frisco_B:
	.string "AGENT: It's so WARM. We never get warm\n"
	.string "things. It's always bunkers.$"

Abyss_Text_Frisco_BDefeat:
	.string "AGENT: It's gone cold.$"

Abyss_Text_Frisco_BAfter:
	.string "AGENT: You fight just like…\p"
	.string "{NARRATOR}He has seen the CAPTAIN, over your\n"
	.string "shoulder. He stands up very straight,\l"
	.string "in the water. He pulls in his tummy.\p"
	.string "… … …\p"
	.string "AGENT: I was stretching.$"

Abyss_Text_Frisco_AspNot:
	.string "???: Do go and play with my men first,\n"
	.string "dear. They're so bored. They've gone all\l"
	.string "wrinkly.$"

Abyss_Text_Frisco_Asp:
	.string "ASP: Ah. STRIKE's little mistake. I'm\n"
	.string "MADAME ASP. I look after the parts of\l"
	.string "ABYSS that need a cool head.\p"
	.string "ASP: Everyone thinks that people are\n"
	.string "ruled by fear. SCHMIDT did. STRIKE did.\l"
	.string "So LOUD.\p"
	.string "ASP: Do you know what people will really\n"
	.string "do ANYTHING for, dear? Somebody nice.$"

Abyss_Text_Frisco_AspDefeat:
	.string "ASP: Oh, well done. He said that you were\n"
	.string "good.$"

Abyss_Text_Frisco_AspTalk:
	.string "ASP: Oh, don't look like that. Of course\n"
	.string "I know him. EVERYBODY knows him. That's\l"
	.string "the whole idea.\p"
	.string "{NARRATOR}She slams a steel box shut on the front\n"
	.string "of the mast.\p"
	.string "ASP: It only opens for one word. You'll\n"
	.string "never guess it. Down we go, dear!$"

Abyss_Text_Frisco_Box:
	.string "BOX: SAY THE WORD.$"

Abyss_Text_Frisco_CapTries:
	.string "CAPTAIN: Let me try. I've always been\n"
	.string "lucky with these.\p"
	.string "CAPTAIN: MARMALADE.$"

Abyss_Text_Frisco_Opens:
	.string "BOX: GOOD MORNING, SIR.$"

Abyss_Text_Frisco_Lucky:
	.string "CAPTAIN: Ha! How about that? First\n"
	.string "thing that came into my head. I had it\l"
	.string "on my toast.$"

Abyss_Text_Frisco_SirTwo:
	.string "The box called him SIR. It's probably\n"
	.string "just a polite box.$"

Abyss_Text_Frisco_Mast:
	.string "He pulls out the plug.\p"
	.string "CAPTAIN: Two down, one to go! WEATHER\n"
	.string "INSTITUTE, on ROUTE 119. That's the\l"
	.string "mast that talks to the other two.\p"
	.string "CAPTAIN: You're good at this, {PLAYER}.\n"
	.string "You've got a real eye for things. I've\l"
	.string "noticed that.$"

Abyss_Text_Frisco_Old:
	.string "He taught me how to swim, right here in\n"
	.string "this spring! In the war!\p"
	.string "I don't think that FRISCO was IN the\n"
	.string "war.$"

Abyss_Text_Frisco_OldAfter:
	.string "I've been coming to this spring for\n"
	.string "seventy years. I'd have noticed a man\l"
	.string "with a SHIELD.$"

Abyss_Text_Frisco_Twin:
	.string "The CAPTAIN was my GRANDPA!$"

Abyss_Text_Frisco_TwinAfter:
	.string "MUMMY says that GRANDPA was called\n"
	.string "NIGEL.$"
@ ------------------------------------------------------------------ the WEATHER INSTITUTE
Abyss_EventScript_Inst_Outside::
	special LeaveCompanionBehind
	return

@ 1F: TEMP_11 the CAPTAIN at the door, 12 the two in front of the stairs
Abyss_EventScript_Inst_SetUp1F::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_ne VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	goto_if_ne VAR_ABYSS_ACT, 3, Common_EventScript_NopReturn
	savebgm MUS_RS_ABYSS
	call_if_unset FLAG_BEAT_ABYSS_GUARDS, Abyss_EventScript_Inst_ShowGuards
	setvar VAR_TEMP_1, 1
	return

Abyss_EventScript_Inst_ShowGuards::
	clearflag FLAG_TEMP_12
	return

Abyss_EventScript_Inst_OnFrame1F::
	map_script_2 VAR_TEMP_1, 1, Abyss_EventScript_Inst_Meet
	.2byte 0

Abyss_EventScript_Inst_Meet::
	setvar VAR_TEMP_1, 2
	checkfollowernpc
	goto_if_eq VAR_RESULT, TRUE, Abyss_EventScript_Inst_Nothing
	lockall
	goto_if_set FLAG_WITH_THE_CAPTAIN, Abyss_EventScript_Inst_MeetAgain
	clearflag FLAG_TEMP_11
	addobject LOCALID_INST_CAPTAIN
	delay 20
	msgbox Abyss_Text_Inst_CapReady, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_WITH_THE_CAPTAIN
	setflag FLAG_TEMP_11
	removeobject LOCALID_INST_CAPTAIN
	createfollowernpc OBJ_EVENT_GFX_WAR_HERO, FNPC_WHITE_OUT, 0, PARTNER_CAPTAIN
	playfanfare MUS_OBTAIN_ITEM
	msgbox Abyss_Text_Inst_Joined, MSGBOX_DEFAULT
	waitfanfare
	releaseall
	end

Abyss_EventScript_Inst_MeetAgain::
	createfollowernpc OBJ_EVENT_GFX_WAR_HERO, FNPC_WHITE_OUT, 0, PARTNER_CAPTAIN
	msgbox Abyss_Text_Inst_CapBack, MSGBOX_DEFAULT
	releaseall
	end

Abyss_EventScript_Inst_Nothing::
	end

@ talking to him
Abyss_EventScript_CaptainFollows::
	msgbox Abyss_Text_Inst_CapFollows, MSGBOX_NPC
	end

Abyss_EventScript_Inst_Boy::
	msgbox Abyss_Text_Inst_Boy, MSGBOX_NPC
	end

Abyss_EventScript_Inst_Worker::
	msgbox Abyss_Text_Inst_Worker, MSGBOX_NPC
	end

Abyss_EventScript_Inst_Paper::
	lockall
	goto_if_ne VAR_POST_GAME_STATE, 13, Abyss_EventScript_Inst_PaperOld
	goto_if_ne VAR_ABYSS_ACT, 3, Abyss_EventScript_Inst_PaperOld
	goto_if_set FLAG_READ_THE_ORDERS, Abyss_EventScript_Inst_PaperGone
	msgbox Abyss_Text_Inst_Paper, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_READ_THE_ORDERS
	delay 40
	msgbox Abyss_Text_Inst_PaperCap, MSGBOX_DEFAULT
	releaseall
	end

Abyss_EventScript_Inst_PaperGone::
	msgbox Abyss_Text_Inst_PaperGone, MSGBOX_DEFAULT
	releaseall
	end

Abyss_EventScript_Inst_PaperOld::
	msgbox Abyss_Text_Inst_PaperOld, MSGBOX_DEFAULT
	releaseall
	end

Abyss_EventScript_Inst_Guards::
	lockall
	playse SE_PIN
	applymovement LOCALID_INST_KEVIN, Common_Movement_ExclamationMark
	applymovement LOCALID_INST_FRIEND, Common_Movement_ExclamationMark
	waitmovement LOCALID_INST_KEVIN
	waitmovement LOCALID_INST_FRIEND
	msgbox Abyss_Text_Inst_Guards, MSGBOX_DEFAULT
	closemessage
	multi_2_vs_2 TRAINER_ABYSS_GUARD_A, Abyss_Text_Inst_GuardA, TRAINER_ABYSS_GUARD_B, Abyss_Text_Inst_GuardB, PARTNER_CAPTAIN
	switch VAR_RESULT
	case B_OUTCOME_WON, Abyss_EventScript_Inst_GuardsLost
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

Abyss_EventScript_Inst_GuardsLost::
	lockall
	setflag FLAG_BEAT_ABYSS_GUARDS
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_12
	removeobject LOCALID_INST_KEVIN
	removeobject LOCALID_INST_FRIEND
	delay 20
	fadescreen FADE_FROM_BLACK
	msgbox Abyss_Text_Inst_GuardsAfter, MSGBOX_DEFAULT
	releaseall
	end

@ 2F: TEMP_11 the mast, NUMBER TWO and BONES, 12 the one who falls over, 13 the CAPTAIN when he stops following
Abyss_EventScript_Inst_SetUp2F::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	goto_if_ne VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	goto_if_ne VAR_ABYSS_ACT, 3, Common_EventScript_NopReturn
	savebgm MUS_RS_ABYSS
	clearflag FLAG_TEMP_11
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 2, 2
	goto_if_set FLAG_SAW_HIM_MISS, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_12
	setvar VAR_TEMP_1, 1
	return

Abyss_EventScript_Inst_Halt::
	lockall
	setvar VAR_TEMP_1, 2
	delay 20
	applymovement LOCALID_INST2_PIP, Abyss_EventScript_Inst_M_Halt
	waitmovement LOCALID_INST2_PIP
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	msgbox Abyss_Text_Inst_Halt, MSGBOX_DEFAULT
	closemessage
	playse SE_M_RAZOR_WIND
	delay 30
	playse SE_BANG
	delay 30
	msgbox Abyss_Text_Inst_Miss, MSGBOX_DEFAULT
	closemessage
	delay 60
	applymovement LOCALID_INST2_PIP, Abyss_EventScript_Inst_M_Falls
	waitmovement LOCALID_INST2_PIP
	playse SE_LAVARIDGE_FALL_WARP
	msgbox Abyss_Text_Inst_FallsOver, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Abyss_Text_Inst_CapMiss, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Abyss_Text_Inst_Wink, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SAW_HIM_MISS
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_12
	removeobject LOCALID_INST2_PIP
	delay 20
	fadescreen FADE_FROM_BLACK
	releaseall
	end

Abyss_EventScript_Inst_Two::
	lockall
	goto_if_set FLAG_TEMP_14, Abyss_EventScript_Inst_TwoAgain
	msgbox Abyss_Text_Inst_Two, MSGBOX_DEFAULT
	closemessage
	goto Abyss_EventScript_Inst_TwoFight

Abyss_EventScript_Inst_TwoAgain::
	msgbox Abyss_Text_Inst_TwoAgain, MSGBOX_DEFAULT
	closemessage
Abyss_EventScript_Inst_TwoFight::
	setflag FLAG_TEMP_14
	multi_2_vs_2 TRAINER_NUMBER_TWO_MAST, Abyss_Text_Inst_TwoDefeat, TRAINER_BONES_MAST, Abyss_Text_Inst_BonesDefeat, PARTNER_CAPTAIN
	switch VAR_RESULT
	case B_OUTCOME_WON, Abyss_EventScript_Inst_TwoLost
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

Abyss_EventScript_Inst_TwoLost::
	lockall
	fadeoutbgm 1
	delay 30
	msgbox Abyss_Text_Inst_TwoTalk, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox Abyss_Text_Inst_TwoGoes, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	destroyfollowernpc
	setflag FLAG_TEMP_11
	removeobject LOCALID_INST2_TWO
	removeobject LOCALID_INST2_BONES
	removeobject LOCALID_INST2_MAST
	clearflag FLAG_TEMP_13
	addobject LOCALID_INST2_CAPTAIN
	playse SE_PC_OFF
	delay 40
	call Abyss_EventScript_Inst_StandNextToHim
	fadescreen FADE_FROM_BLACK
	msgbox Abyss_Text_Inst_Mast, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Abyss_Text_Inst_MastTwo, MSGBOX_DEFAULT
	closemessage
	delay 40
	setvar VAR_ABYSS_ACT, 4
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_13
	removeobject LOCALID_INST2_CAPTAIN
	delay 20
	fadescreen FADE_FROM_BLACK
	delay 90
	pokenavcall Abyss_Text_Inst_PipCall
	waitmessage
	releaseall
	end

@ nobody should stand on top of anybody
Abyss_EventScript_Inst_StandNextToHim::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8008, 5, Common_EventScript_NopReturn
	setobjectxy LOCALID_INST2_CAPTAIN, 4, 6
	applymovement LOCALID_INST2_CAPTAIN, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_INST2_CAPTAIN
	return


Abyss_EventScript_Inst_M_Halt:
	walk_right
	step_end

Abyss_EventScript_Inst_M_Falls:
	jump_in_place_up
	delay_16
	walk_in_place_faster_left
	walk_in_place_faster_down
	jump_in_place_down
	step_end

Abyss_Text_Inst_PipCall:
	.string "???: H-hello? Is this {PLAYER}? It's\n"
	.string "me. I fell over. At the WEATHER\l"
	.string "INSTITUTE.\p"
	.string "???: My name's PIP. I got your\n"
	.string "number out of the LEADER's coat.\l"
	.string "He's got ALL your numbers.\p"
	.string "PIP: I know who he is. I've SEEN him.\n"
	.string "I've made his TEA.\p"
	.string "PIP: I can't say it on the phone.\n"
	.string "Come to the old ship, on ROUTE 108.\l"
	.string "When it's dark. Come by YOURSELF.\p"
	.string "PIP: And please, please don't tell\n"
	.string "the CAPTAIN.$"

Abyss_Text_Inst_CapReady:
	.string "CAPTAIN: {PLAYER}! Right on time. This is\n"
	.string "where the masts get their orders.\p"
	.string "CAPTAIN: Side by side, all right? You do\n"
	.string "the clever part. I'll do the smiling.$"

Abyss_Text_Inst_CapBack:
	.string "CAPTAIN: Up you get. Nobody saw. Let's\n"
	.string "go again.$"

Abyss_Text_Inst_Joined:
	.string "The CAPTAIN is with you!$"

Abyss_Text_Inst_Paper:
	.string "A sheet of paper, with a green stamp.\p"
	.string "“TO ALL AGENTS. The CAPTAIN is coming\n"
	.string "today. Do NOT hurt him. When he throws\l"
	.string "the SHIELD, FALL OVER. Say OW.”\p"
	.string "“Do it like we PRACTISED. Yours, THE\n"
	.string "LEADER.”$"

Abyss_Text_Inst_PaperCap:
	.string "The CAPTAIN takes it out of your\n"
	.string "hands. He reads it. He folds it up very\l"
	.string "small.\p"
	.string "CAPTAIN: Ha! They're scared of me. Isn't\n"
	.string "that sweet?$"

Abyss_Text_Inst_PaperGone:
	.string "There was a sheet of paper here. The\n"
	.string "CAPTAIN has got it in his pocket.$"

Abyss_Text_Inst_Boy:
	.string "Everybody's got a helmet but ME! I\n"
	.string "found out what the big mast does! It\l"
	.string "tells people STORIES!$"

Abyss_Text_Inst_Worker:
	.string "They said that they'd come to fix the\n"
	.string "wind. We let them in. They had such good\l"
	.string "MANNERS.$"

Abyss_Text_Inst_Guards:
	.string "AGENT: It's him! It's REALLY him! I\n"
	.string "mean… halt!\p"
	.string "AGENT: You're supposed to look ANGRY,\n"
	.string "KEVIN.\p"
	.string "AGENT: I AM! This is my angry one!$"

Abyss_Text_Inst_GuardA:
	.string "AGENT: Ow. Was that all right?$"

Abyss_Text_Inst_GuardB:
	.string "AGENT: You were very good, KEVIN.$"

Abyss_Text_Inst_GuardsAfter:
	.string "CAPTAIN: Nice work, boys.\p"
	.string "… … …\p"
	.string "CAPTAIN: I mean {PLAYER}. Nice work,\n"
	.string "{PLAYER}.$"

Abyss_Text_Inst_Halt:
	.string "AGENT: H-halt! I'm the last man between\n"
	.string "you and the mast!\p"
	.string "CAPTAIN: Stand back, {PLAYER}.$"

Abyss_Text_Inst_Miss:
	.string "The shield goes past him. It misses him\n"
	.string "by more than a metre.$"

Abyss_Text_Inst_FallsOver:
	.string "AGENT: …Oh! OW! My… my leg! My ARM!\n"
	.string "Both!\p"
	.string "{NARRATOR}He lies down on the floor, carefully,\n"
	.string "after checking that it's clean.$"

Abyss_Text_Inst_Wink:
	.string "He opens one eye. He isn't looking at\n"
	.string "the CAPTAIN. He's looking at YOU.\p"
	.string "He looks frightened. He's very young.$"

Abyss_Text_Inst_CapMiss:
	.string "CAPTAIN: Still got it!$"

Abyss_Text_Inst_Two:
	.string "TWO: Hold it! That's far enough. NUMBER\n"
	.string "TWO of ABYSS, and… why is it always\l"
	.string "YOU?\p"
	.string "BONES: Told you that the kid was good.\p"
	.string "TWO: You were supposed to be in the\n"
	.string "HARBOUR, BONES.\p"
	.string "BONES: I swam.$"

Abyss_Text_Inst_TwoAgain:
	.string "TWO: Back again? Good. We've moved the\n"
	.string "chairs.$"

Abyss_Text_Inst_TwoDefeat:
	.string "TWO: No, no, no. This was MY turn!$"

Abyss_Text_Inst_BonesDefeat:
	.string "BONES: Worth it.$"

Abyss_Text_Inst_TwoTalk:
	.string "TWO: This isn't FAIR! You PROMISED! You\n"
	.string "said that I could win this ONE!\p"
	.string "{NARRATOR}He isn't saying it to you.\p"
	.string "… … …\p"
	.string "CAPTAIN: Who promised, friend?$"

Abyss_Text_Inst_TwoGoes:
	.string "NUMBER TWO looks at the CAPTAIN. He\n"
	.string "looks at the smile.\p"
	.string "TWO: …Nobody. Nobody promised. I'm\n"
	.string "confused. I've had a bang on the head.\p"
	.string "TWO: Down we go.$"

Abyss_Text_Inst_Mast:
	.string "CAPTAIN: And that's the last of them.\n"
	.string "You did that, {PLAYER}. I only held the\l"
	.string "coats.\p"
	.string "CAPTAIN: BROOKLET TOWN wants to throw\n"
	.string "me a party. After fifty-one years! I'd\l"
	.string "better go and let them.$"

Abyss_Text_Inst_MastTwo:
	.string "CAPTAIN: Go home. Get some sleep. You\n"
	.string "look like you've been thinking.\p"
	.string "{NARRATOR}He pats you on the shoulder. He holds\n"
	.string "on for a little bit too long.$"

Abyss_Text_Inst_CapFollows:
	.string "CAPTAIN: After you! No, really. I like to\n"
	.string "see where people are going.$"

Abyss_Text_Inst_PaperOld:
	.string "A computer. It's drawing a little cloud.$"
@ ------------------------------------------------------------------ the old ship, after dark
@ TEMP_11 PIP, 12 ASP and her mop
Abyss_EventScript_Ship_SetUp::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_ne VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	goto_if_ne VAR_ABYSS_ACT, 4, Common_EventScript_NopReturn
	savebgm MUS_NONE
	goto_if_set FLAG_SAW_THE_CAPTAIN, Abyss_EventScript_Ship_SetUpAsp
	clearflag FLAG_TEMP_11
	return

Abyss_EventScript_Ship_SetUpAsp::
	clearflag FLAG_TEMP_12
	goto_if_unset FLAG_FACING_ASP, Common_EventScript_NopReturn
	clearflag FLAG_FACING_ASP
	setvar VAR_TEMP_1, 1
	return

Abyss_EventScript_Ship_OnFrame::
	map_script_2 VAR_TEMP_1, 1, Abyss_EventScript_Ship_AspFinds
	.2byte 0

Abyss_EventScript_Ship_Pip::
	lock
	faceplayer
	msgbox Abyss_Text_Ship_PipHere, MSGBOX_DEFAULT
	msgbox Abyss_Text_Ship_PipTea, MSGBOX_DEFAULT
	msgbox Abyss_Text_Ship_PipCup, MSGBOX_DEFAULT
	closemessage
	delay 30
	playbgm MUS_RS_HOMECOMING, FALSE
	delay 60
	applymovement LOCALID_DECK_PIP, Abyss_EventScript_Ship_M_Hears
	waitmovement LOCALID_DECK_PIP
	msgbox Abyss_Text_Ship_Steps, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_PUDDLE
	delay 60
	msgbox Abyss_Text_Ship_Water, MSGBOX_DEFAULT
	closemessage
	delay 30
	setvar VAR_0x8004, 6
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 80
	msgbox Abyss_Text_Ship_There, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Abyss_Text_Ship_Tea, MSGBOX_DEFAULT
	closemessage
	delay 90
	fadescreenspeed FADE_TO_BLACK, 0
	special HideStillPicture
	delay 30
	playse SE_M_DIVE
	delay 90
	setvar VAR_0x8004, 7
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 100
	msgbox Abyss_Text_Ship_DownWeGo, MSGBOX_DEFAULT
	closemessage
	delay 80
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	setflag FLAG_SAW_THE_CAPTAIN
	delay 30
	msgbox Abyss_Text_Ship_Asp, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Abyss_Text_Ship_Mop, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 4
	delay 60
	msgbox Abyss_Text_Ship_Chain, MSGBOX_DEFAULT
	closemessage
	delay 30
	setflag FLAG_FACING_ASP
	warpsilent MAP_ABANDONED_SHIP_DECK, 14, 11
	waitstate
	end

Abyss_EventScript_Ship_AspFinds::
	lockall
	setvar VAR_TEMP_1, 2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	playbgm MUS_RS_ABYSS, FALSE
	delay 30
	msgbox Abyss_Text_Ship_AspFinds, MSGBOX_DEFAULT
	msgbox Abyss_Text_Ship_AspWarns, MSGBOX_DEFAULT
	closemessage
	goto Abyss_EventScript_Ship_Fight

Abyss_EventScript_Ship_AspAgain::
	lock
	faceplayer
	msgbox Abyss_Text_Ship_AspAgain, MSGBOX_DEFAULT
	closemessage
Abyss_EventScript_Ship_Fight::
	trainerbattle_no_intro TRAINER_ASP_SHIP, Abyss_Text_Ship_AspDefeat
	lockall
	fadeoutbgm 1
	delay 30
	msgbox Abyss_Text_Ship_AspLast, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_12
	removeobject LOCALID_DECK_ASP
	clearflag FLAG_TEMP_11
	addobject LOCALID_DECK_PIP
	delay 40
	fadescreen FADE_FROM_BLACK
	msgbox Abyss_Text_Ship_PipSafe, MSGBOX_DEFAULT
	closemessage
	delay 40
	setvar VAR_ABYSS_ACT, 5
	setflag FLAG_TEMP_11
	pokenavcall Abyss_Text_Ship_Call
	waitmessage
	delay 40
	msgbox Abyss_Text_Ship_Click, MSGBOX_DEFAULT
	releaseall
	end


Abyss_EventScript_Ship_M_Hears:
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_down
	step_end

Abyss_Text_Ship_Call:
	.string "JAMES: {PLAYER}! Where ARE you?\n"
	.string "You're missing EVERYTHING!\p"
	.string "… … …\p"
	.string "JAMES: Who pushed who?\p"
	.string "… … …\p"
	.string "JAMES: No, he didn't. Don't be silly.\n"
	.string "He's the CAPTAIN.\p"
	.string "JAMES: He can't have been on a ship,\n"
	.string "{PLAYER}. He's right HERE. He's just\l"
	.string "walked in. Everybody's cheering!\p"
	.string "JAMES: He says hello. He says, are\n"
	.string "you nice and dry?$"

Abyss_Text_Ship_PipHere:
	.string "PIP: You came. Did anybody see you? You\n"
	.string "didn't tell him, did you?\p"
	.string "PIP: I'm PIP. I'm sixteen. There was a\n"
	.string "poster in the window. “DO YOU WANT TO\l"
	.string "HELP PEOPLE?” So I said YES.\p"
	.string "PIP: They gave me a helmet. It was a bit\n"
	.string "big.$"

Abyss_Text_Ship_PipTea:
	.string "PIP: I do the tea. Every THURSDAY, the\n"
	.string "LEADER comes down to the bunker, and\l"
	.string "everybody turns round and faces the\l"
	.string "wall. We aren't allowed to look.\p"
	.string "PIP: But you can't pour tea if you're\n"
	.string "facing a WALL.$"

Abyss_Text_Ship_PipCup:
	.string "PIP: So I looked. And I dropped the cup.\n"
	.string "And he helped me to pick up the pieces.\l"
	.string "He was so NICE about it.\p"
	.string "PIP: {PLAYER}, it's…$"

Abyss_Text_Ship_Steps:
	.string "There are footsteps on the stairs.\n"
	.string "Somebody is whistling.\p"
	.string "PIP: That's HIS song. Hide. HIDE! Get in\n"
	.string "the water! Get under the stairs!$"

Abyss_Text_Ship_Water:
	.string "The water is freezing. You hold on to\n"
	.string "the bottom of the ladder, and you look\l"
	.string "up.$"

Abyss_Text_Ship_There:
	.string "CAPTAIN: There you are, PIP.\n"
	.string "Everybody's been worried about you.\p"
	.string "PIP: I w-wasn't going to say anything,\n"
	.string "SIR.\p"
	.string "CAPTAIN: I know. I know you weren't.\n"
	.string "You're a good kid.$"

Abyss_Text_Ship_Tea:
	.string "CAPTAIN: And you make a lovely cup of\n"
	.string "tea. I'm really going to miss it.\p"
	.string "CAPTAIN: Look at that moon, will you?\n"
	.string "What do we say, PIP?\p"
	.string "PIP: D… down…$"

Abyss_Text_Ship_DownWeGo:
	.string "CAPTAIN: Down we go.$"

Abyss_Text_Ship_Asp:
	.string "ASP: Was that the last of them, SIR?\p"
	.string "CAPTAIN: I should think so. What time is\n"
	.string "it? I've got a party.\p"
	.string "ASP: There are wet footprints all over\n"
	.string "the deck, SIR. They're two different\l"
	.string "sizes.$"

Abyss_Text_Ship_Mop:
	.string "… … …\p"
	.string "CAPTAIN: Then you'd better mop it,\n"
	.string "hadn't you?\p"
	.string "{NARRATOR}He goes down the stairs. He's whistling\n"
	.string "again. It's the song that they play in\l"
	.string "BROOKLET TOWN.$"

Abyss_Text_Ship_Chain:
	.string "Somebody is holding on to the anchor\n"
	.string "chain. He's coughing. He's alive.\p"
	.string "PIP: H-he was SMILING. The whole time.\n"
	.string "He was still smiling.$"

Abyss_Text_Ship_AspFinds:
	.string "ASP: There you are, dear. Dripping all\n"
	.string "over my nice clean deck.$"

Abyss_Text_Ship_AspWarns:
	.string "ASP: You saw, then. Well. Now you know\n"
	.string "what the masts were for. A hundred\l"
	.string "towns, and he's saved every one of\l"
	.string "their cats.\p"
	.string "ASP: I can't let you go to that party.\n"
	.string "It's going to be so LOVELY.$"

Abyss_Text_Ship_AspAgain:
	.string "ASP: You really are very wet. Shall we\n"
	.string "finish this?$"

Abyss_Text_Ship_AspDefeat:
	.string "ASP: …Go on, then. Tell them.$"

Abyss_Text_Ship_AspLast:
	.string "ASP: Tell them that the man on the\n"
	.string "cereal pushed a boy into the sea. Say it\l"
	.string "out loud. Listen to how it SOUNDS.\p"
	.string "ASP: That's what he's FOR, dear. You\n"
	.string "could catch him in the act. And you did.\l"
	.string "And it won't matter at all.$"

Abyss_Text_Ship_PipSafe:
	.string "PIP: I can't swim. Nobody ever asked me.\p"
	.string "PIP: I'll go to that school in SALEM.\n"
	.string "They take in people who've got nowhere\l"
	.string "to be. I'll tell them. I'll write it all\l"
	.string "DOWN.\p"
	.string "PIP: You've got to tell your friends.\n"
	.string "Tell them NOW.$"

Abyss_Text_Ship_Click:
	.string "He's in BROOKLET TOWN. With MOM.$"
@ ------------------------------------------------------------------ hints, from the first town on
Abyss_EventScript_Hint_WallBrendans::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Abyss_EventScript_Hint_MyWall
	goto Abyss_EventScript_Hint_Poster

Abyss_EventScript_Hint_WallMays::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Abyss_EventScript_Hint_MyWall
Abyss_EventScript_Hint_Poster::
	msgbox Abyss_Text_Hint_Poster, MSGBOX_SIGN
	end

Abyss_EventScript_Hint_MyWall::
	msgbox Abyss_Text_Hint_MyWall, MSGBOX_SIGN
	end

Abyss_EventScript_Hint_Flakes::
	msgbox Abyss_Text_Hint_Flakes, MSGBOX_SIGN
	end

Abyss_EventScript_Hint_Veteran::
	msgbox Abyss_Text_Hint_Veteran, MSGBOX_NPC
	end

Abyss_Text_Hint_Poster:
	.string "A poster of a smiling man with a round\n"
	.string "shield.\p"
	.string "“CAPTAIN GRANT, the hero of BROOKLET\n"
	.string "TOWN!”\p"
	.string "The corner is worn. Somebody says good\n"
	.string "night to it.$"

Abyss_Text_Hint_MyWall:
	.string "A picture of TITAN. BROOKLET TOWN is\n"
	.string "the small dot at the bottom.\p"
	.string "Somebody has written “A HERO CAME\n"
	.string "FROM HERE!” next to it.$"

Abyss_Text_Hint_Flakes:
	.string "Boxes and boxes of HERO FLAKES.\n"
	.string "There's a man with a shield on the\l"
	.string "front, smiling.\p"
	.string "“FREE PHOTO OF THE CAPTAIN IN EVERY\n"
	.string "BOX! COLLECT THEM ALL!”\p"
	.string "There's only one photo.$"

Abyss_Text_Hint_Veteran:
	.string "I was in the war, you know. All four\n"
	.string "years of it.\p"
	.string "Everybody asks me about the CAPTAIN.\n"
	.string "What was he like? Was he tall?\p"
	.string "I never met him. And do you know, in all\n"
	.string "these years, I've never met anybody\l"
	.string "who did.$"
