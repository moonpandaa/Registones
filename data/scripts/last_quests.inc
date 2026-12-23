@ Registones: SILVA on SKY PILLAR, NAMOOR in ATLANTIS, CARNAGE in ULKA HOLLOW
@ Written by scripts/missions/last/story.py

@ ------------------------------------------------------------------ the phone, on the sea routes
LastQuests_EventScript_PhoneWillRing::
	setvar VAR_TEMP_9, 0
	goto_if_unset FLAG_BADGE07_GET, Common_EventScript_NopReturn
	call_if_unset FLAG_EDDY_CALLED, LastQuests_EventScript_EddyWillRing
	goto_if_unset FLAG_BADGE08_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_SILVA_CALLED, Common_EventScript_NopReturn
	goto_if_eq VAR_TEMP_9, 1, Common_EventScript_NopReturn
	setvar VAR_TEMP_9, 2
	return

LastQuests_EventScript_EddyWillRing::
	goto_if_unset FLAG_SIX_NORMAN, Common_EventScript_NopReturn
	setvar VAR_TEMP_9, 1
	return

LastQuests_OnFrame::
	map_script_2 VAR_TEMP_9, 1, LastQuests_EventScript_EddyCalls
	map_script_2 VAR_TEMP_9, 2, LastQuests_EventScript_RichardsCalls
	.2byte 0

LastQuests_EventScript_EddyCalls::
	lockall
	setvar VAR_TEMP_9, 0
	setflag FLAG_EDDY_CALLED
	pokenavcall LastQuests_Text_EddyCalls
	waitmessage
	releaseall
	end

LastQuests_EventScript_RichardsCalls::
	lockall
	setvar VAR_TEMP_9, 0
	setflag FLAG_SILVA_CALLED
	pokenavcall LastQuests_Text_RichardsCalls
	waitmessage
	releaseall
	end

@ ------------------------------------------------------------------ SKY PILLAR
@ FLAG_TEMP_11 hides SILVA. The green dragon is asleep somewhere else for now
LastQuests_EventScript_SetUpPillarTop::
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setflag FLAG_TEMP_11
	goto_if_unset FLAG_BADGE08_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_SILVA_BEATEN, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

LastQuests_EventScript_Silva::
	lockall
	setflag FLAG_SILVA_CALLED
	msgbox LastQuests_Text_SilvaBack, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_SKY_PILLAR_SILVA, Common_Movement_FacePlayer
	waitmovement 0
	delay 30
	msgbox LastQuests_Text_Silva1, MSGBOX_DEFAULT
	closemessage
	goto_if_ge VAR_MT_VOR_STATE, 7, LastQuests_EventScript_SilvaAfterItAll
	msgbox LastQuests_Text_Silva2, MSGBOX_DEFAULT
	msgbox LastQuests_Text_Silva3, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LastQuests_Text_Silva4, MSGBOX_YESNO
	goto LastQuests_EventScript_SilvaAnswer

LastQuests_EventScript_SilvaAfterItAll::
	msgbox LastQuests_Text_Silva2After, MSGBOX_DEFAULT
	msgbox LastQuests_Text_Silva3, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LastQuests_Text_Silva4After, MSGBOX_YESNO
LastQuests_EventScript_SilvaAnswer::
	call_if_eq VAR_RESULT, YES, LastQuests_EventScript_SilvaYes
	call_if_eq VAR_RESULT, NO, LastQuests_EventScript_SilvaNo
	closemessage
	delay 20
	msgbox LastQuests_Text_SilvaUp, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FLY
	applymovement LOCALID_SKY_PILLAR_SILVA, LastQuests_Movement_Rise
	applymovement LOCALID_PLAYER, LastQuests_Movement_Rise
	waitmovement 0
	fadescreen FADE_TO_WHITE
	playse SE_M_SAND_TOMB
	delay 30
	msgbox LastQuests_Text_SilvaHere, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SILVA
	trainerbattle_earlyrival TRAINER_SILVA, RIVAL_BATTLE_HEAL_AFTER, LastQuests_Text_SilvaLost, LastQuests_Text_SilvaWon
	goto_if_eq VAR_RESULT, TRUE, LastQuests_EventScript_SilvaAgain
	delay 30
	msgbox LastQuests_Text_SilvaDown, MSGBOX_DEFAULT
	msgbox LastQuests_Text_Silva5, MSGBOX_DEFAULT
	closemessage
	delay 20
	call_if_lt VAR_MT_VOR_STATE, 7, LastQuests_EventScript_SilvaLies
	call_if_ge VAR_MT_VOR_STATE, 7, LastQuests_EventScript_SilvaCarrot
	delay 20
	msgbox LastQuests_Text_Silva7, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SAND_TOMB
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	delay 20
	msgbox LastQuests_Text_SilvaBoard, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_SILVER_BOARD
	closemessage
	msgbox LastQuests_Text_Silva8, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SKY_PILLAR_SILVA, Common_Movement_FaceUp
	waitmovement 0
	delay 40
	setflag FLAG_SILVA_BEATEN
	playse SE_M_JUMP_KICK
	applymovement LOCALID_SKY_PILLAR_SILVA, LastQuests_Movement_SilvaLeaves
	waitmovement 0
	removeobject LOCALID_SKY_PILLAR_SILVA
	setflag FLAG_TEMP_11
	playse SE_THUNDER2
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	delay 30
	msgbox LastQuests_Text_SilvaGone, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

LastQuests_EventScript_SilvaYes::
	msgbox LastQuests_Text_SilvaYes, MSGBOX_DEFAULT
	return

LastQuests_EventScript_SilvaNo::
	msgbox LastQuests_Text_SilvaNo, MSGBOX_DEFAULT
	return

LastQuests_EventScript_SilvaLies::
	msgbox LastQuests_Text_Silva6, MSGBOX_DEFAULT
	closemessage
	return

LastQuests_EventScript_SilvaCarrot::
	msgbox LastQuests_Text_Silva6After, MSGBOX_DEFAULT
	closemessage
	return

LastQuests_EventScript_SilvaAgain::
	msgbox LastQuests_Text_SilvaAgain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SKY_PILLAR_SILVA, Common_Movement_FaceUp
	waitmovement 0
	releaseall
	end

@ ZANDAHR, once everybody is home. FLAG_TEMP_11 hides him
LastQuests_EventScript_SetUpZandahr::
	setflag FLAG_TEMP_11
	goto_if_lt VAR_UNUSED_0x40A8, 3, Common_EventScript_NopReturn
	goto_if_unset FLAG_SILVA_BEATEN, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

LastQuests_EventScript_SilvaInTown::
	msgbox LastQuests_Text_SilvaTown, MSGBOX_NPC
	end

@ ------------------------------------------------------------------ ATLANTIS
@ FLAG_TEMP_11 hides NAMOOR
LastQuests_EventScript_SetUpAtlantis::
	setflag FLAG_TEMP_11
	goto_if_unset FLAG_BADGE08_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

LastQuests_EventScript_Namoor::
	lock
	faceplayer
	goto_if_set FLAG_NAMOOR_DONE, LastQuests_EventScript_NamoorAfter
	goto_if_set FLAG_NAMOOR_ANSWER, LastQuests_EventScript_NamoorHears
	goto_if_set FLAG_NAMOOR_PEARL, LastQuests_EventScript_NamoorWaiting
	goto_if_set FLAG_NAMOOR_BEATEN, LastQuests_EventScript_NamoorTrident
	applymovement LOCALID_ATLANTIS_NAMOOR, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	msgbox LastQuests_Text_Namoor1, MSGBOX_DEFAULT
	msgbox LastQuests_Text_Namoor2, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox LastQuests_Text_Namoor3, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox LastQuests_Text_Namoor4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LastQuests_EventScript_NamoorNotYet
	closemessage
	cleartrainerflag TRAINER_NAMOOR
	trainerbattle_earlyrival TRAINER_NAMOOR, RIVAL_BATTLE_HEAL_AFTER, LastQuests_Text_NamoorLost, LastQuests_Text_NamoorWon
	goto_if_eq VAR_RESULT, TRUE, LastQuests_EventScript_NamoorAgain
	setflag FLAG_NAMOOR_BEATEN
	delay 20
	goto LastQuests_EventScript_NamoorTrident

LastQuests_EventScript_NamoorNotYet::
	msgbox LastQuests_Text_NamoorWait, MSGBOX_DEFAULT
	release
	end

LastQuests_EventScript_NamoorAgain::
	msgbox LastQuests_Text_NamoorAgain, MSGBOX_DEFAULT
	release
	end

LastQuests_EventScript_NamoorTrident::
	msgbox LastQuests_Text_Namoor5, MSGBOX_DEFAULT
	giveitem ITEM_KINGS_TRIDENT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	closemessage
	delay 30
	msgbox LastQuests_Text_Namoor6, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LastQuests_Text_NamoorPearl
	waitmessage
	waitfanfare
	setflag FLAG_NAMOOR_PEARL
	msgbox LastQuests_Text_NamoorFind, MSGBOX_DEFAULT
	release
	end

LastQuests_EventScript_NamoorWaiting::
	msgbox LastQuests_Text_NamoorWaiting, MSGBOX_DEFAULT
	msgbox LastQuests_Text_NamoorFind, MSGBOX_DEFAULT
	release
	end

LastQuests_EventScript_NamoorHears::
	msgbox LastQuests_Text_Namoor7, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ATLANTIS_NAMOOR, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 60
	applymovement LOCALID_ATLANTIS_NAMOOR, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LastQuests_Text_Namoor8, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LastQuests_Text_Namoor9, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_LAPRAS, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LAPRAS
	givemon SPECIES_LAPRAS, 48, ITEM_NEVER_MELT_ICE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, LastQuests_EventScript_NamoorNoRoom
	call DinnerAtLast_EventScript_GotAPokemon
	setflag FLAG_NAMOOR_DONE
	msgbox LastQuests_Text_Namoor10, MSGBOX_DEFAULT
	release
	end

LastQuests_EventScript_NamoorNoRoom::
	msgbox LastQuests_Text_NamoorNoRoom, MSGBOX_DEFAULT
	release
	end

LastQuests_EventScript_NamoorAfter::
	msgbox LastQuests_Text_NamoorAfter, MSGBOX_DEFAULT
	release
	end

LastQuests_EventScript_SusansPearl::
	msgbox LastQuests_Text_Susan1, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox LastQuests_Text_Susan2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NAMOOR_ANSWER
	delay 20
	msgbox LastQuests_Text_Susan3, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

LastQuests_EventScript_SusanWaits::
	msgbox LastQuests_Text_SusanGone, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

LastQuests_EventScript_NinjaBoy::
	msgbox LastQuests_Text_NinjaBoy, MSGBOX_NPC
	end

LastQuests_EventScript_FishermanSilva::
	goto_if_set FLAG_SILVA_BEATEN, LastQuests_EventScript_FishermanGone
	msgbox LastQuests_Text_FishermanSilva, MSGBOX_NPC
	end

LastQuests_EventScript_FishermanGone::
	msgbox LastQuests_Text_FishermanGone, MSGBOX_NPC
	end

@ ------------------------------------------------------------------ ULKA HOLLOW
@ FLAG_TEMP_11 hides EDDY and CLYDE, FLAG_TEMP_12 the drop
LastQuests_UlkaOnTransition::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	goto_if_unset FLAG_EDDY_CALLED, LastQuests_EventScript_End
	goto_if_set FLAG_CARNAGE_BEATEN, LastQuests_EventScript_End
	clearflag FLAG_TEMP_11
LastQuests_EventScript_End::
	end

LastQuests_EventScript_Clyde::
LastQuests_EventScript_UlkaEddy::
	lockall
	goto_if_set FLAG_TEMP_13, LastQuests_EventScript_UlkaReady
	setflag FLAG_TEMP_13
	applymovement LOCALID_ULKA_EDDY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LastQuests_Text_Ulka1, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadeoutbgm 1
	call LastQuests_EventScript_EverybodyLooks
	msgbox LastQuests_Text_Ulka2, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_ULKA_CLYDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	msgbox LastQuests_Text_Ulka3, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox LastQuests_Text_Ulka4, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox LastQuests_Text_Ulka5, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_M_TOXIC
	msgbox LastQuests_Text_Ulka6, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playse SE_M_ACID_ARMOR
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	setvar VAR_0x8004, LOCALID_ULKA_CLYDE
	setvar VAR_0x8005, OBJ_EVENT_GFX_CARNAGE
	special ChangeObjectLook
	applymovement LOCALID_ULKA_CLYDE, Common_Movement_FaceDown
	waitmovement 0
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playbgm MUS_RS_VS_SIX, FALSE
	delay 30
	msgbox LastQuests_Text_Ulka7, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ULKA_EDDY, LastQuests_Movement_StepBack
	waitmovement 0
	delay 20
	applymovement LOCALID_ULKA_EDDY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LastQuests_Text_Ulka8, MSGBOX_DEFAULT
	closemessage
	goto LastQuests_EventScript_UlkaFight

LastQuests_EventScript_UlkaReady::
	applymovement LOCALID_ULKA_EDDY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LastQuests_Text_Ulka8, MSGBOX_DEFAULT
	closemessage

LastQuests_EventScript_UlkaFight::
	msgbox LastQuests_Text_PickThree, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_eq VAR_RESULT, FALSE, LastQuests_EventScript_UlkaNo
	cleartrainerflag TRAINER_CARNAGE
	multi_2_vs_1 TRAINER_CARNAGE, LastQuests_Text_CarnageLost, PARTNER_EDDY
	special HealPlayerParty
	goto_if_ne VAR_RESULT, 1, LastQuests_EventScript_UlkaLost
	setflag FLAG_CARNAGE_BEATEN
	setvar VAR_0x8004, LOCALID_ULKA_CLYDE
	setvar VAR_0x8005, OBJ_EVENT_GFX_CARNAGE
	special ChangeObjectLook
	applymovement LOCALID_ULKA_CLYDE, Common_Movement_FaceDown
	waitmovement 0
	call LastQuests_EventScript_EverybodyLooks
	delay 20
	msgbox LastQuests_Text_Radio1, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_ULKA_EDDY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox LastQuests_Text_Radio2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HYPER_BEAM
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	playse SE_M_SCREECH
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox LastQuests_Text_Radio3, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ACID_ARMOR
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	setvar VAR_0x8004, LOCALID_ULKA_CLYDE
	setvar VAR_0x8005, OBJ_EVENT_GFX_CLYDE
	special ChangeObjectLook
	fadeoutbgm 0
	delay 60
	msgbox LastQuests_Text_Clyde1, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LastQuests_Text_Clyde2, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ULKA_CLYDE
	playse SE_EXIT
	delay 40
	clearflag FLAG_TEMP_12
	addobject LOCALID_ULKA_DROP
	fadescreen FADE_FROM_BLACK
	delay 30
	playse SE_PUDDLE
	applymovement LOCALID_ULKA_DROP, LastQuests_Movement_DropCrawls
	waitmovement 0
	playbgm MUS_RS_SMALL, FALSE
	applymovement LOCALID_ULKA_EDDY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox LastQuests_Text_Drop1, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox LastQuests_Text_Drop2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox LastQuests_Text_Drop3, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ACID_ARMOR
	removeobject LOCALID_ULKA_DROP
	setflag FLAG_TEMP_12
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	setvar VAR_0x8004, LOCALID_ULKA_EDDY
	setvar VAR_0x8005, OBJ_EVENT_GFX_EDDY_TOUCHED
	special ChangeObjectLook
	delay 30
	msgbox LastQuests_Text_Drop4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ULKA_EDDY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LastQuests_Text_Drop5, MSGBOX_DEFAULT
	giveitem ITEM_RED_DROP
	call_if_eq VAR_RESULT, FALSE, LastQuests_EventScript_DropFull
	closemessage
	msgbox LastQuests_Text_Drop6, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ULKA_EDDY
	playse SE_EXIT
	fadedefaultbgm
	delay 30
	fadescreen FADE_FROM_BLACK
	releaseall
	end

@ No room: it goes to your PC
LastQuests_EventScript_DropFull::
	msgbox LastQuests_Text_DropFull, MSGBOX_DEFAULT
	addpcitem ITEM_RED_DROP, 1
	return

LastQuests_EventScript_UlkaNo::
	special LoadPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox LastQuests_Text_UlkaNo, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

LastQuests_EventScript_UlkaLost::
	setvar VAR_0x8004, LOCALID_ULKA_CLYDE
	setvar VAR_0x8005, OBJ_EVENT_GFX_CARNAGE
	special ChangeObjectLook
	applymovement LOCALID_ULKA_CLYDE, Common_Movement_FaceDown
	waitmovement 0
	msgbox LastQuests_Text_UlkaLost, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

LastQuests_EventScript_EverybodyLooks::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_ULKA_EDDY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

LastQuests_EventScript_EddyHome::
	msgbox LastQuests_Text_EddyHome, MSGBOX_NPC
	end

LastQuests_Movement_Rise:
	jump_in_place_up
	step_end

LastQuests_Movement_SilvaLeaves:
	walk_faster_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	step_end

LastQuests_Movement_StepBack:
	jump_in_place_right
	step_end

LastQuests_Movement_DropCrawls:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	step_end

LastQuests_Text_EddyCalls:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "EDDY: Did I wake you? Good. I can't\n"
	.string "sleep either.\p"
	.string "I keep dreaming that somebody's\n"
	.string "humming. It's not a song. It's\l"
	.string "what's left of one.\p"
	.string "It's the drop, {PLAYER}. The one\n"
	.string "that crawled off when VENOM came\l"
	.string "apart. I can feel where it is, like\l"
	.string "you feel a tooth.\p"
	.string "It's in ULKA HOLLOW, down the\n"
	.string "ladder. And it's not alone.\p"
	.string "A man called CLYDE walked out of\n"
	.string "jail last month. All the doors were\l"
	.string "still locked.\p"
	.string "I'm going down there. Please don't\n"
	.string "let me go down there by myself.\p"
	.string "… … … … … …\n"
	.string "Click!$"

LastQuests_Text_RichardsCalls:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "DR. RICHARDS: {PLAYER}! Look up! No,\n"
	.string "you'll have missed it. Look up next\l"
	.string "time!\p"
	.string "Something silver crossed the whole\n"
	.string "sky in four seconds. No engine, no\l"
	.string "sound. And then it just… stopped.\p"
	.string "It's standing on top of SKY PILLAR,\n"
	.string "out past ATLANTIS. It's been there\l"
	.string "for nine days. It hasn't moved. I\l"
	.string "don't think it blinks.\p"
	.string "The tower's door is open, and that\n"
	.string "door hasn't opened in a thousand\l"
	.string "years.\p"
	.string "Oh, and if you go through ATLANTIS,\n"
	.string "be polite. They say that the king's\l"
	.string "awake.\p"
	.string "… … … … … …\n"
	.string "Click!$"

LastQuests_Text_SilvaBack:
	.string "He has no shadow. You can see yourself\n"
	.string "in his back, and all the sky behind you.\p"
	.string "He doesn't turn around.$"

LastQuests_Text_Silva1:
	.string "You climbed. Most people shout up at me\n"
	.string "from the bottom.\p"
	.string "The ones down in ATLANTIS bring me\n"
	.string "soup. They leave it by the door.$"

LastQuests_Text_Silva2:
	.string "I am SILVA. I go ahead.\p"
	.string "There's somebody who is always hungry.\n"
	.string "I find the quiet places for him. I stand\l"
	.string "somewhere high, and I say one word.\l"
	.string "HERE.$"

LastQuests_Text_Silva2After:
	.string "I am SILVA. I went ahead.\p"
	.string "There was somebody who was always\n"
	.string "hungry. I found the quiet places for\l"
	.string "him. I stood somewhere high, and I said\l"
	.string "one word. HERE.$"

LastQuests_Text_Silva3:
	.string "I said it once about a town with small\n"
	.string "gardens. A woman there was pulling up a\l"
	.string "carrot.\p"
	.string "I didn't stay to see. I never stay. It's\n"
	.string "how I've managed.$"

LastQuests_Text_Silva4:
	.string "I've been standing here for nine days\n"
	.string "with that word in my mouth.\p"
	.string "Tell me something, small one. Is this\n"
	.string "place worth being late for?$"

LastQuests_Text_Silva4After:
	.string "Then you broke his hand. I heard it from\n"
	.string "here. And for the first time, nobody\l"
	.string "told me where to go next.\p"
	.string "Tell me something, small one. Is this\n"
	.string "place worth staying for?$"

LastQuests_Text_SilvaYes:
	.string "Everyone says yes. They say it very\n"
	.string "fast.\p"
	.string "Show me slowly.$"

LastQuests_Text_SilvaNo:
	.string "…Nobody has ever said no before.\p"
	.string "And you climbed all the same. Now I'm\n"
	.string "curious.$"

LastQuests_Text_SilvaUp:
	.string "Not here. It would break the tower, and\n"
	.string "somebody down there made it by hand.\p"
	.string "Hold on to the board. Take one big\n"
	.string "breath. It won't be enough, but it's\l"
	.string "polite.$"

LastQuests_Text_SilvaHere:
	.string "… … …\p"
	.string "There isn't a sound. There's nothing\n"
	.string "here to carry one.\p"
	.string "Whatever has lungs can't breathe. And\n"
	.string "nobody can hit very hard, where nothing\l"
	.string "weighs anything.$"

LastQuests_Text_SilvaDown:
	.string "{PLAYER} is standing on the tower again.\n"
	.string "There's frost in your eyebrows.\p"
	.string "You take the best breath of your life.$"

LastQuests_Text_SilvaLost:
	.string "SILVA: Oh.\p"
	.string "…Oh, I see.$"

LastQuests_Text_SilvaWon:
	.string "SILVA: Then the word is still in my\n"
	.string "mouth.$"

LastQuests_Text_SilvaAgain:
	.string "SILVA: Not yet. I'll wait. I've been told\n"
	.string "that I'm good at it.$"

LastQuests_Text_Silva5:
	.string "SILVA: You were losing, twice. You could\n"
	.string "have run. You looked at that POKéMON,\l"
	.string "and it looked at you, and you both\l"
	.string "stayed.\p"
	.string "I've crossed the whole sky, and I never\n"
	.string "saw that. I was always going too fast.$"

LastQuests_Text_Silva6:
	.string "SILVA: I'll tell him I found nothing\n"
	.string "here. Water. Birds. Nobody at home.\p"
	.string "He'll know that it's a lie. It'll be the\n"
	.string "first one I ever told, so it won't be a\l"
	.string "good one.\p"
	.string "But he'll have to stop and wonder. That\n"
	.string "buys you a while.$"

LastQuests_Text_Silva6After:
	.string "SILVA: I think I'll go down there and\n"
	.string "find out what a carrot is.\p"
	.string "And I think that there's a town I have\n"
	.string "to say something to.$"

LastQuests_Text_Silva7:
	.string "SILVA: Hold out your hands. No, further\n"
	.string "apart.$"

LastQuests_Text_SilvaBoard:
	.string "It comes away from the edge of his\n"
	.string "board like water, and in your arms it\l"
	.string "goes cold and hard and very light.\p"
	.string "His is as big as it was before.$"

LastQuests_Text_Silva8:
	.string "SILVA: It knows how to swim. Lean, and\n"
	.string "it'll go.\p"
	.string "Don't look at the ground. Look at who's\n"
	.string "standing on it.$"

LastQuests_Text_SilvaGone:
	.string "There's a line across the sky, straight\n"
	.string "as a ruler.\p"
	.string "And then there's only the sky.$"

LastQuests_Text_SilvaTown:
	.string "SILVA: I came here to tell them that it\n"
	.string "was me. I've been standing here since\l"
	.string "the morning.\p"
	.string "A woman gave me a carrot. I haven't\n"
	.string "found the end of the sentence yet.\p"
	.string "It's very good. The carrot.$"

LastQuests_Text_Namoor1:
	.string "You! The one with the wet shoes! You're\n"
	.string "walking on MY ROOF.\p"
	.string "This town floats. Did nobody ever ask\n"
	.string "what it floats ON?\p"
	.string "It's ATLANTIS. The REAL one. It's\n"
	.string "straight down, it has nine hundred\l"
	.string "towers, and it's MINE.$"

LastQuests_Text_Namoor2:
	.string "NAMOOR, king under the sea. You may\n"
	.string "bow. You may also not, nobody up here\l"
	.string "ever does.\p"
	.string "Every night somebody drops a fork\n"
	.string "through those boards. I have eleven\l"
	.string "thousand forks.$"

LastQuests_Text_Namoor3:
	.string "Then the sky over EISEN CITY tore\n"
	.string "open, and my whole ceiling turned\l"
	.string "purple. I put on my crown. I took my\l"
	.string "trident. I was READY.\p"
	.string "And when I came up, it was SHUT. Some\n"
	.string "child had shut it.$"

LastQuests_Text_Namoor4:
	.string "…It was YOU?\p"
	.string "A king can't owe a child! It's never\n"
	.string "been done! I don't know what the RULES\l"
	.string "are!\p"
	.string "There's only one thing for it. I have to\n"
	.string "hit you until we're even. Ready?$"

LastQuests_Text_NamoorWait:
	.string "NAMOOR: Take your time. The sea's been\n"
	.string "here for a while.$"

LastQuests_Text_NamoorLost:
	.string "NAMOOR: IMPOSSIBLE! Do that again! No,\n"
	.string "don't!$"

LastQuests_Text_NamoorWon:
	.string "NAMOOR: HA! Now you owe ME! …No, that\n"
	.string "isn't how it works either.$"

LastQuests_Text_NamoorAgain:
	.string "NAMOOR: Again! I'm enjoying this! Tell\n"
	.string "nobody!$"

LastQuests_Text_Namoor5:
	.string "NAMOOR: So. I owe you twice. This is a\n"
	.string "catastrophe.\p"
	.string "Take the trident. I've got a room full\n"
	.string "of them. It's next to the room with the\l"
	.string "forks.$"

LastQuests_Text_Namoor6:
	.string "NAMOOR: And… wait. Come closer. The fish\n"
	.string "listen.\p"
	.string "There's a woman. SUSAN. She came here\n"
	.string "once, to study the tide. She stood at\l"
	.string "that rail for nine hours and looked at\l"
	.string "my sea the way that I look at it.\p"
	.string "Give her this pearl. Don't mention the\n"
	.string "forks.$"

LastQuests_Text_NamoorPearl:
	.string "It's the size of an egg, and it's still\n"
	.string "cold. {PLAYER} tucked it away very\l"
	.string "carefully.$"

LastQuests_Text_NamoorFind:
	.string "NAMOOR: She's in ALPENWALD, they say.\n"
	.string "She's not easy to see. I once talked to\l"
	.string "an empty chair for an hour, to be safe.$"

LastQuests_Text_NamoorWaiting:
	.string "NAMOOR: Did she say anything? Did she\n"
	.string "smile? Was it a big smile? DON'T tell me!\l"
	.string "Give her the pearl first!$"

LastQuests_Text_Susan1:
	.string "SUSAN: Oh, no. Is that a pearl?\p"
	.string "That's a pearl. That's the ninth one.\p"
	.string "I keep them in a bowl by the door.\n"
	.string "FRANKLIN thinks they're for throwing.$"

LastQuests_Text_Susan2:
	.string "SUSAN: He's got a good heart, you know,\n"
	.string "down there under all the shouting. But\l"
	.string "I'm married to a man who once forgot his\l"
	.string "own birthday because he was busy\l"
	.string "fixing mine.\p"
	.string "Tell NAMOOR it's beautiful. And tell him\n"
	.string "that the tide goes out, too.$"

LastQuests_Text_Susan3:
	.string "She closes your hand around the pearl,\n"
	.string "and then she isn't there.$"

LastQuests_Text_SusanGone:
	.string "SUSAN: Did you tell him about the tide?\n"
	.string "Be kind about it. Kings bruise easily.$"

LastQuests_Text_Namoor7:
	.string "NAMOOR: The tide goes out, too.\p"
	.string "… … …\p"
	.string "That's… hm. That's very… hm.$"

LastQuests_Text_Namoor8:
	.string "NAMOOR: She understands the sea\n"
	.string "better than anyone on land.\p"
	.string "The tide goes out. Yes. And do you know\n"
	.string "what it does AFTER that?\p"
	.string "…No. No, that isn't what she meant, is\n"
	.string "it.\p"
	.string "… … …\p"
	.string "It's a good line, though.$"

LastQuests_Text_Namoor9:
	.string "NAMOOR: You stood there and you let me\n"
	.string "finish. My generals never do that. They\l"
	.string "cough.\p"
	.string "This one was my own, when I was a\n"
	.string "prince. It carried me out here every\l"
	.string "morning to look at the houses. It likes\l"
	.string "people. I never told anybody where I\l"
	.string "went.\p"
	.string "You'll take it. That's not an order.\n"
	.string "…Please.$"

LastQuests_Text_NamoorNoRoom:
	.string "NAMOOR: You've got no room for it! What\n"
	.string "are you keeping in there, FORKS?$"

LastQuests_Text_Namoor10:
	.string "NAMOOR: Now we're even. Or I owe you\n"
	.string "again. I've stopped counting.\p"
	.string "Walk on my roof whenever you like.$"

LastQuests_Text_NamoorAfter:
	.string "NAMOOR: A small boy dropped a spoon\n"
	.string "through the boards this morning. A\l"
	.string "SPOON!\p"
	.string "I've started a new room.$"

LastQuests_Text_NinjaBoy:
	.string "I dropped my spoon, and the KING came\n"
	.string "up and gave it back! He was SO MAD!$"

LastQuests_Text_FishermanSilva:
	.string "There's a man on top of SKY PILLAR. He's\n"
	.string "been standing up there for nine days,\l"
	.string "and he shines.\p"
	.string "My wife takes him soup. He never eats\n"
	.string "it. He always washes the bowl.$"

LastQuests_Text_FishermanGone:
	.string "The bowl was by the door, all washed.\n"
	.string "And he's gone.\p"
	.string "He left a silver coin in it. It's warm.\n"
	.string "It's always warm.$"

LastQuests_Text_Ulka1:
	.string "EDDY: Shh. You came. Okay. Okay, good.\p"
	.string "That's him. Don't look at him. …You\n"
	.string "looked at him.\p"
	.string "Hear that? That's the tune. That's what\n"
	.string "I've had in my head for a month.$"

LastQuests_Text_Ulka2:
	.string "CLYDE: Hmm, hm-hm, hmmm…\p"
	.string "I can hear two people breathing. And\n"
	.string "one of you used to breathe twice.$"

LastQuests_Text_Ulka3:
	.string "CLYDE: They always ask why. The lady in\n"
	.string "the big chair asked me why. I told her\l"
	.string "I'd had a lovely day.\p"
	.string "She wrote down that I was sad.$"

LastQuests_Text_Ulka4:
	.string "CLYDE: It crawled all the way from the\n"
	.string "city, this little thing. It crawled for\l"
	.string "days. It came to ME.\p"
	.string "Nobody ever walked across a room for\n"
	.string "me.$"

LastQuests_Text_Ulka5:
	.string "CLYDE: It didn't have a name yet. So we\n"
	.string "picked one. Do you want to hear it?$"

LastQuests_Text_Ulka6:
	.string "It climbs him from the boots up, and it\n"
	.string "isn't black any more.$"

LastQuests_Text_Ulka7:
	.string "CARNAGE: {HUGE}CARNAGE!\p"
	.string "Say it with us! It's such a HAPPY word!$"

LastQuests_Text_Ulka8:
	.string "EDDY: …We could run. You and me. We\n"
	.string "could just run.\p"
	.string "… … …\p"
	.string "No. That came out of mine. That's… oh,\n"
	.string "no, I think that's family.\p"
	.string "Stand next to me, {PLAYER}. Don't let him\n"
	.string "hum.$"

LastQuests_Text_PickThree:
	.string "Pick the three POKéMON who will fight\n"
	.string "beside EDDY.$"

LastQuests_Text_UlkaNo:
	.string "EDDY: Okay. Okay, we'll wait by the rock.\n"
	.string "He isn't going anywhere. He's having a\l"
	.string "lovely day.$"

LastQuests_Text_CarnageLost:
	.string "CARNAGE: Why aren't you LAUGHING?$"

LastQuests_Text_UlkaLost:
	.string "EDDY dragged you behind a rock and\n"
	.string "patched everybody up. His hands are\l"
	.string "shaking.\p"
	.string "EDDY: He's not even chasing us. He's\n"
	.string "just HUMMING. Whenever you're ready.\l"
	.string "I'm not. I won't be. Come on.$"

LastQuests_Text_Radio1:
	.string "EDDY: It hates noise. They both do.\p"
	.string "We always had the radio on low, him and\n"
	.string "me. In the evenings. Real low, so it\l"
	.string "wouldn't hurt.$"

LastQuests_Text_Radio2:
	.string "EDDY: So this is as loud as it goes.$"

LastQuests_Text_Radio3:
	.string "It lets go of him, one string at a time,\n"
	.string "screaming in the same key as the song.$"

LastQuests_Text_Clyde1:
	.string "CLYDE: …It's so quiet.\p"
	.string "Do I have to listen to myself now?$"

LastQuests_Text_Clyde2:
	.string "EDDY: That's how it is for everybody,\n"
	.string "pal. You get used to it.\p"
	.string "The police are at the top of the ladder.\n"
	.string "I called them before I called you. I'm\l"
	.string "brave, but I'm not STUPID.$"

LastQuests_Text_Drop1:
	.string "Something small and black is climbing\n"
	.string "out of the lake. It stops at EDDY's\l"
	.string "shoe.\p"
	.string "“…EDDY?”$"

LastQuests_Text_Drop2:
	.string "EDDY: … … …\p"
	.string "You smell like a drain.$"

LastQuests_Text_Drop3:
	.string "“COLD, EDDY.”\p"
	.string "EDDY: I know. I know it is. Come here. I\n"
	.string "bought food for two again, like an\l"
	.string "idiot.$"

LastQuests_Text_Drop4:
	.string "VENOM: The red one had our LAUGH, EDDY.\p"
	.string "EDDY: It had your laugh. I don't laugh\n"
	.string "like that.\p"
	.string "VENOM: …We are a TERRIBLE father.\p"
	.string "EDDY: We're going to talk about it at\n"
	.string "home.$"

LastQuests_Text_Drop5:
	.string "EDDY: {PLAYER}, this was left in his\n"
	.string "boot. It's asleep. It drinks a little\l"
	.string "from whatever you hit, so it's…\l"
	.string "honestly, it's pretty well behaved.\p"
	.string "Just don't hum near it.$"

LastQuests_Text_Drop6:
	.string "VENOM: Goodbye, small loud one. You may\n"
	.string "visit. Bring CHOCOLATE.\p"
	.string "EDDY: He means thank you.$"

LastQuests_Text_DropFull:
	.string "EDDY: Your BAG's full! Make some room,\n"
	.string "I'm not holding this!$"

LastQuests_Text_EddyHome:
	.string "EDDY: We're fine. We're doing FINE. He\n"
	.string "does the dishes now. He eats some of\l"
	.string "them.\p"
	.string "VENOM: THE BLUE ONES WERE BEST.$"
