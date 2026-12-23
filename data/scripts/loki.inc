@ Registones: LOKI hides in three towns, once as somebody who is already there, once as one bather too many, and once as you.
@ Written by scripts/missions/loki/install.py

LokiQuest_EventScript_PlaceFatMan::
	setflag FLAG_TEMP_15
	goto_if_set FLAG_LOKI_BATH, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE02_GET, Common_EventScript_NopReturn
	goto_if_eq VAR_SLATEPORT_CITY_STATE, 1, Common_EventScript_NopReturn
	goto_if_eq VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 1, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_15
	return

LokiQuest_EventScript_PlaceOldWoman::
	setflag FLAG_TEMP_15
	goto_if_set FLAG_LOKI_MIRROR, Common_EventScript_NopReturn
	goto_if_unset FLAG_LOKI_BATH, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	goto_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_15
	return

LokiQuest_EventScript_PlaceYou::
	setflag FLAG_TEMP_15
	goto_if_set FLAG_LOKI_DONE, Common_EventScript_NopReturn
	goto_if_unset FLAG_LOKI_MIRROR, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BRENDAN_NORMAL
	checkplayergender
	call_if_eq VAR_RESULT, FEMALE, LokiQuest_EventScript_YouAreAGirl
	clearflag FLAG_TEMP_15
	return

LokiQuest_EventScript_YouAreAGirl::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAY_NORMAL
	return

LokiQuest_EventScript_RealFatMan::
	msgbox LokiQuest_Text_RealFatMan, MSGBOX_NPC
	end

LokiQuest_EventScript_RealOldWoman::
	msgbox LokiQuest_Text_RealOldWoman, MSGBOX_NPC
	end

LokiQuest_EventScript_ScaredBoy::
	msgbox LokiQuest_Text_ScaredBoy, MSGBOX_NPC
	end

@ He runs through a few faces before he finds his own. VAR_0x8004 = his local id
LokiQuest_EventScript_DropTheFace::
	closemessage
	copyvar VAR_0x8004, VAR_LAST_TALKED
	playse SE_M_TELEPORT
	setvar VAR_0x8005, OBJ_EVENT_GFX_TWIN
	special ChangeObjectLook
	delay 7
	setvar VAR_0x8005, OBJ_EVENT_GFX_GENTLEMAN
	special ChangeObjectLook
	delay 7
	setvar VAR_0x8005, OBJ_EVENT_GFX_NURSE
	special ChangeObjectLook
	delay 7
	setvar VAR_0x8005, OBJ_EVENT_GFX_OLD_MAN
	special ChangeObjectLook
	delay 7
	setvar VAR_0x8005, OBJ_EVENT_GFX_LASS
	special ChangeObjectLook
	delay 7
	setvar VAR_0x8005, OBJ_EVENT_GFX_SAILOR
	special ChangeObjectLook
	delay 7
	playse SE_M_EXPLOSION
	fadescreen FADE_TO_WHITE
	setvar VAR_0x8005, OBJ_EVENT_GFX_LOKI
	special ChangeObjectLook
	setobjectmovementtype VAR_LAST_TALKED, MOVEMENT_TYPE_FACE_DOWN
	faceplayer
	fadescreen FADE_FROM_WHITE
	waitse
	delay 20
	return

LokiQuest_EventScript_Vanish::
	closemessage
	playse SE_M_TELEPORT
	fadescreen FADE_TO_WHITE
	removeobject VAR_LAST_TALKED
	fadescreen FADE_FROM_WHITE
	waitse
	return

LokiQuest_EventScript_TryAgain::
	msgbox LokiQuest_Text_Again, MSGBOX_DEFAULT
	call LokiQuest_EventScript_Vanish
	release
	end

LokiQuest_EventScript_NotFooled::
	closemessage
	release
	end

LokiQuest_EventScript_FatMan::
	lock
	faceplayer
	msgbox LokiQuest_Text_FatMan, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LokiQuest_EventScript_FatManNo
	msgbox LokiQuest_Text_FatManYes, MSGBOX_DEFAULT
	call LokiQuest_EventScript_DropTheFace
	msgbox LokiQuest_Text_Hello, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_LOKI_1
	trainerbattle_earlyrival TRAINER_LOKI_1, RIVAL_BATTLE_HEAL_AFTER, LokiQuest_Text_Lost1, LokiQuest_Text_Won1
	goto_if_eq VAR_RESULT, TRUE, LokiQuest_EventScript_TryAgain
	msgbox LokiQuest_Text_After1, MSGBOX_DEFAULT
	giveitem ITEM_SMOKE_BALL
	setflag FLAG_LOKI_BATH
	msgbox LokiQuest_Text_Hint1, MSGBOX_DEFAULT
	call LokiQuest_EventScript_Vanish
	release
	end

LokiQuest_EventScript_FatManNo::
	msgbox LokiQuest_Text_FatManNo, MSGBOX_DEFAULT
	goto LokiQuest_EventScript_NotFooled

LokiQuest_EventScript_OldWoman::
	lock
	faceplayer
	msgbox LokiQuest_Text_OldWoman, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LokiQuest_EventScript_OldWomanNo
	msgbox LokiQuest_Text_OldWomanYes, MSGBOX_DEFAULT
	call LokiQuest_EventScript_DropTheFace
	msgbox LokiQuest_Text_Bath, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_LOKI_2
	trainerbattle_earlyrival TRAINER_LOKI_2, RIVAL_BATTLE_HEAL_AFTER, LokiQuest_Text_Lost2, LokiQuest_Text_Won2
	goto_if_eq VAR_RESULT, TRUE, LokiQuest_EventScript_TryAgain
	msgbox LokiQuest_Text_After2, MSGBOX_DEFAULT
	giveitem ITEM_LIFE_ORB
	setflag FLAG_LOKI_MIRROR
	msgbox LokiQuest_Text_Hint2, MSGBOX_DEFAULT
	call LokiQuest_EventScript_Vanish
	release
	end

LokiQuest_EventScript_OldWomanNo::
	msgbox LokiQuest_Text_OldWomanNo, MSGBOX_DEFAULT
	goto LokiQuest_EventScript_NotFooled

LokiQuest_EventScript_You::
	lock
	faceplayer
	msgbox LokiQuest_Text_You, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LokiQuest_EventScript_YouNo
	msgbox LokiQuest_Text_YouYes, MSGBOX_DEFAULT
	call LokiQuest_EventScript_DropTheFace
	msgbox LokiQuest_Text_Mirror, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_LOKI_3
	trainerbattle_earlyrival TRAINER_LOKI_3, RIVAL_BATTLE_HEAL_AFTER, LokiQuest_Text_Lost3, LokiQuest_Text_Won3
	goto_if_eq VAR_RESULT, TRUE, LokiQuest_EventScript_TryAgain
	msgbox LokiQuest_Text_After3, MSGBOX_DEFAULT
	call LokiQuest_EventScript_GiveZoroki
	goto_if_unset FLAG_LOKI_DONE, LokiQuest_EventScript_NoRoom
	setflag FLAG_LOKI_DONE
	msgbox LokiQuest_Text_Sister, MSGBOX_DEFAULT
	call LokiQuest_EventScript_Vanish
	release
	end

LokiQuest_EventScript_YouNo::
	msgbox LokiQuest_Text_YouNo, MSGBOX_DEFAULT
	goto LokiQuest_EventScript_NotFooled

LokiQuest_EventScript_GiveZoroki::
	msgbox LokiQuest_Text_Gift, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ZOROKI
	givemon SPECIES_ZOROKI, 40, ITEM_BLACK_GLASSES
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NopReturn
	setflag FLAG_LOKI_DONE
	playmoncry SPECIES_ZOROKI, CRY_MODE_NORMAL
	playfanfare MUS_OBTAIN_ITEM
	message LokiQuest_Text_GotZoroki
	bufferspeciesname STR_VAR_2, SPECIES_ZOROKI
	waitmessage
	waitfanfare
	waitmoncry
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LokiQuest_EventScript_NicknameParty
	goto LokiQuest_EventScript_NicknamePC

LokiQuest_EventScript_NicknameParty::
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NopReturn
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

LokiQuest_EventScript_NicknamePC::
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LokiQuest_EventScript_SentToPC
	call Common_EventScript_NameReceivedBoxMon
LokiQuest_EventScript_SentToPC::
	call Common_EventScript_TransferredToPC
	return

LokiQuest_EventScript_NoRoom::
	msgbox LokiQuest_Text_Full, MSGBOX_DEFAULT
	call LokiQuest_EventScript_Vanish
	release
	end

LokiQuest_Text_FatMan:
	.string "Whew… I'm just bushed…\p"
	.string "I hiked over to QUEEN CITY.\n"
	.string "From QUEEN CITY.\p"
	.string "My, this city sure is a city.\p"
	.string "(Tell him there is another one of him?)$"

LokiQuest_Text_FatManNo:
	.string "Good! I mean… good day.$"

LokiQuest_Text_FatManYes:
	.string "Another me? Ridiculous.\p"
	.string "Is he handsome?\p"
	.string "…\p"
	.string "…All right. How did you know?$"

LokiQuest_Text_Hello:
	.string "LOKI: LOKI. Pleased to be caught.\p"
	.string "I've been him since breakfast. Eleven\n"
	.string "people told me about their holidays.\p"
	.string "Not one of them looked at my face.\p"
	.string "But you look at things. I like that. It's\n"
	.string "going to cost you.\p"
	.string "Let's see if your POKéMON can tell\n"
	.string "what's in front of them.$"

LokiQuest_Text_Lost1:
	.string "LOKI: You hit the right one!$"

LokiQuest_Text_Won1:
	.string "LOKI: Behind you.$"

LokiQuest_Text_After1:
	.string "LOKI: People swing at what they see.\n"
	.string "You swung at what was there.\p"
	.string "Take this. It's for leaving rooms.$"

LokiQuest_Text_Hint1:
	.string "LOKI: I'll be somebody else again soon.\p"
	.string "Somewhere warm, I think. All this fresh\n"
	.string "air is bad for a liar.$"

LokiQuest_Text_Again:
	.string "LOKI: You looked where I wanted you to\n"
	.string "look.\p"
	.string "Try again. I'll wear the same face. It's\n"
	.string "only fair.$"

LokiQuest_Text_OldWoman:
	.string "Ahhh. This water does wonders for my\n"
	.string "skin.\p"
	.string "Both of them.\p"
	.string "(Ask how many ladies are in the bath?)$"

LokiQuest_Text_OldWomanNo:
	.string "Lovely weather for a bath, dear. Or for\n"
	.string "minding your own business.$"

LokiQuest_Text_OldWomanYes:
	.string "How many? Two. Me and… and her, and…\p"
	.string "…\p"
	.string "I forgot to count myself. That's the\n"
	.string "trouble with being someone else.$"

LokiQuest_Text_Bath:
	.string "LOKI: That took you long enough. I'm a\n"
	.string "prune.\p"
	.string "I've been asking about you, you know. A\n"
	.string "kid with a bag full of lights, walking\l"
	.string "straight at the one person nobody\l"
	.string "walks at.\p"
	.string "I know HIM. I do a good impression of\n"
	.string "almost everybody.\p"
	.string "I don't do HIM. It isn't funny.\p"
	.string "Come on, then. Cheer me up.$"

LokiQuest_Text_Lost2:
	.string "LOKI: My eyes! No, wait. Her eyes.$"

LokiQuest_Text_Won2:
	.string "LOKI: Wrong one, dear.$"

LokiQuest_Text_After2:
	.string "LOKI: That's two. Nobody gets two.\p"
	.string "Here. It bites whoever holds it. Most\n"
	.string "good things do.$"

LokiQuest_Text_Hint2:
	.string "LOKI: One more, and I'll make it easy.\p"
	.string "I'll be somebody you've known your\n"
	.string "whole life.\p"
	.string "You're going to hate it.$"

LokiQuest_Text_You:
	.string "(It's you.)\p"
	.string "(Same clothes. Same BAG. It blinks when\n"
	.string "you blink.)\p"
	.string "(Poke yourself in the nose?)$"

LokiQuest_Text_YouNo:
	.string "(You both decide against it.)$"

LokiQuest_Text_YouYes:
	.string "Ow!\p"
	.string "…You could have waved.$"

LokiQuest_Text_Mirror:
	.string "LOKI: Be honest. How long did I have\n"
	.string "you?\p"
	.string "Did you meet SCHMIDT? Big coat, small\n"
	.string "man. That one was me, in a way.\p"
	.string "I told him about a blue CUBE, and which\n"
	.string "door it was behind, and that only a\l"
	.string "great man could hold it.\p"
	.string "I told three other people the same\n"
	.string "thing. He was the only one who believed\l"
	.string "he was great.\p"
	.string "Why? I owed somebody a stone, and I\n"
	.string "didn't want to hand it over.\p"
	.string "So I gave it to a fool, in a forest, right\n"
	.string "on your road.\p"
	.string "You're welcome. Or I'm sorry. I haven't\n"
	.string "picked one.\p"
	.string "Last time, {PLAYER}. No more easy faces.$"

LokiQuest_Text_Lost3:
	.string "LOKI: Three out of three.$"

LokiQuest_Text_Won3:
	.string "LOKI: So close. Both of you.$"

LokiQuest_Text_After3:
	.string "LOKI: I had a whole speech for if I won.\n"
	.string "It was very cruel. You'd have loved it.\p"
	.string "Instead, somebody wants to meet you.\p"
	.string "It's been with me the whole time. It was\n"
	.string "the second old lady.$"

LokiQuest_Text_Gift:
	.string "LOKI: It's been copying the way you\n"
	.string "walk since HARBOURTON.\p"
	.string "I don't think it's joking anymore. I\n"
	.string "think it's made up its mind.\p"
	.string "Look after it. And don't believe a word\n"
	.string "it says.$"

LokiQuest_Text_Full:
	.string "LOKI: You've no room for it, not even in\n"
	.string "your PC. I'll wait. I'm very comfortable\l"
	.string "being you.$"

LokiQuest_Text_Sister:
	.string "LOKI: If you ever reach the LEAGUE,\n"
	.string "there's a woman in green with antlers.\l"
	.string "No sense of humor.\p"
	.string "Tell my sister I'm dead.\p"
	.string "She'll know I'm not.$"

LokiQuest_Text_RealFatMan:
	.string "Whew… I'm just bushed…\p"
	.string "Say, is there a mirror over by that\n"
	.string "arch?\p"
	.string "I could've sworn I just saw me walk\n"
	.string "past.$"

LokiQuest_Text_RealOldWoman:
	.string "It's always been the two of us in here.\n"
	.string "Just us two girls, every single day.\p"
	.string "…So who's that?$"

LokiQuest_Text_ScaredBoy:
	.string "You're over here.\p"
	.string "And you're over there.\p"
	.string "I'm going to go lie down.$"

LokiQuest_Text_GotZoroki:
	.string "{PLAYER} received ZOROKI from LOKI!$"
