GraniteCave_StevensRoom_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, GraniteCave_StevensRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, GraniteCave_StevensRoom_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, GraniteCave_StevensRoom_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GraniteCave_StevensRoom_OnFrame
	.byte 0

@ A caught REGI is gone before the screen comes back
GraniteCave_StevensRoom_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, GraniteCave_StevensRoom_EventScript_TryRemoveRegi
	end

GraniteCave_StevensRoom_EventScript_TryRemoveRegi::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_GRANITE_CAVE_REGIPOWER
	return

@ Registones: VAR_UNUSED_0x408B = Granite Cave state
@ 0 = Onyx is here, 1 = Onyx beaten (Regipower waiting), 2 = Power Stone won
GraniteCave_StevensRoom_OnTransition:
	special PutRegiToSleep
	call_if_ge VAR_UNUSED_0x408B, 2, GraniteCave_StevensRoom_EventScript_NoPile
	call_if_lt VAR_UNUSED_0x408B, 2, GraniteCave_StevensRoom_EventScript_OnlyPile
	call_if_lt VAR_UNUSED_0x408B, 2, GraniteCave_StevensRoom_EventScript_HideSteven
	call_if_eq VAR_UNUSED_0x408B, 2, GraniteCave_StevensRoom_EventScript_TryShowSteven
	call GraniteCave_StevensRoom_EventScript_SetUpRegiHome
	call_if_eq VAR_UNUSED_0x408B, 0, GraniteCave_StevensRoom_EventScript_StartOnyxSoon
	end

@ The door itself walks you onto the tile below it, and that step sets off no scene,
@ so ONYX's starts by itself. The tile's own scene is only for a game saved in here before
GraniteCave_StevensRoom_EventScript_StartOnyxSoon::
	setvar VAR_TEMP_1, 1
	return

GraniteCave_StevensRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 1, GraniteCave_StevensRoom_EventScript_OnyxScene
	.2byte 0

@ Until it's beaten, REGIPOWER is a pile of stones. After the story it sits here itself
GraniteCave_StevensRoom_EventScript_NoPile::
	setflag FLAG_TEMP_11
	return

GraniteCave_StevensRoom_EventScript_OnlyPile::
	setflag FLAG_UNUSED_0x026
	return

GraniteCave_StevensRoom_OnLoad:
	call_if_lt VAR_UNUSED_0x408B, 2, GraniteCave_StevensRoom_EventScript_BlockSidesOfPile
	end

GraniteCave_StevensRoom_EventScript_BlockSidesOfPile::
	setvar VAR_0x8004, TRUE
	special BlockSidesOfPile
	return

GraniteCave_StevensRoom_EventScript_HideSteven::
	setflag FLAG_HIDE_GRANITE_CAVE_STEVEN
	return

GraniteCave_StevensRoom_EventScript_TryShowSteven::
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_GRANITE_CAVE_STEVEN
	return

GraniteCave_StevensRoom_EventScript_OnyxScene::
	lockall
	setvar VAR_TEMP_1, 0
	@ It's dark. All you can see is a pile of stones that glows, and somebody big who stands in that light
	delay 50
	applymovement LOCALID_PLAYER, GraniteCave_StevensRoom_Movement_PlayerApproach
	waitmovement 0
	delay 40
	msgbox GraniteCave_StevensRoom_Text_OnyxWakeUp, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 0
	special WakeRegi
	playmoncry SPECIES_REGIPOWER, CRY_MODE_WEAK
	special DoSealedChamberShakingEffect_Long
	waitmoncry
	delay 30
	playse SE_PIN
	applymovement LOCALID_GRANITE_CAVE_ONYX, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	@ Slowly
	applymovement LOCALID_GRANITE_CAVE_ONYX, Common_Movement_FaceUp
	waitmovement 0
	delay 40
	msgbox GraniteCave_StevensRoom_Text_OnyxIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_UNUSED, GraniteCave_StevensRoom_Text_OnyxDefeat
	msgbox GraniteCave_StevensRoom_Text_OnyxFlees, MSGBOX_DEFAULT
	closemessage
	delay 10
	applymovement LOCALID_GRANITE_CAVE_ONYX, GraniteCave_StevensRoom_Movement_OnyxRuns
	applymovement LOCALID_PLAYER, GraniteCave_StevensRoom_Movement_PlayerWatchesOnyxRun
	waitmovement LOCALID_GRANITE_CAVE_ONYX
	playse SE_EXIT
	removeobject LOCALID_GRANITE_CAVE_ONYX
	waitmovement LOCALID_PLAYER
	setvar VAR_UNUSED_0x408B, 1
	delay 40
	msgbox GraniteCave_StevensRoom_Text_StonesStillGlow, MSGBOX_DEFAULT
	releaseall
	end

@ Straight past you and out of the door
GraniteCave_StevensRoom_Movement_OnyxRuns:
	walk_fast_up
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	set_invisible
	step_end

GraniteCave_StevensRoom_Movement_PlayerWatchesOnyxRun:
	delay_8
	face_left
	delay_16
	delay_8
	face_up
	step_end

GraniteCave_StevensRoom_EventScript_OnyxTalk::
	end

GraniteCave_StevensRoom_EventScript_Regipower::
	lock
	faceplayer
	goto GraniteCave_StevensRoom_EventScript_RegiHome
	end

GraniteCave_StevensRoom_EventScript_Pile::
	lockall
	goto_if_eq VAR_UNUSED_0x408B, 0, GraniteCave_StevensRoom_EventScript_RegiAsleep
	msgbox GraniteCave_StevensRoom_Text_PileIsWarm, MSGBOX_DEFAULT
	closemessage
	@ You touch it
	playse SE_ORB
	setvar VAR_0x8004, 0
	special WakeRegi
	delay 24
	playse SE_PIN
	applymovement LOCALID_PLAYER, GraniteCave_StevensRoom_Movement_PlayerStepsBack
	waitmovement 0
	delay 30
	msgbox GraniteCave_StevensRoom_Text_Woah, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	setvar VAR_0x8005, SPECIES_REGIPOWER
	setvar VAR_0x8004, 1
	special WakeRegi
	waitstate
	setvar VAR_0x8004, 2
	special WakeRegi
	waitstate
	waitmoncry
	msgbox GraniteCave_StevensRoom_Text_RegiRoars, MSGBOX_DEFAULT
	closemessage
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_REGIPOWER, 17
	@ Its own moves: no Destiny Bond or crit setups in a boss fight
	createmon 1, 0, SPECIES_REGIPOWER, 17, abilityNum=0, hpIv=15, atkIv=15, defIv=15, speedIv=15, spAtkIv=15, spDefIv=15, move1=MOVE_DRAGON_BREATH, move2=MOVE_ROCK_THROW, move3=MOVE_BITE, move4=MOVE_LEER
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, GraniteCave_StevensRoom_EventScript_DefeatedRegipower
	msgbox GraniteCave_StevensRoom_Text_StonesStillGlow, MSGBOX_DEFAULT
	releaseall
	end

GraniteCave_StevensRoom_EventScript_DefeatedRegipower::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_GRANITE_CAVE_PILE
	setvar VAR_0x8004, FALSE
	special BlockSidesOfPile
	setvar VAR_UNUSED_0x408B, 2
	fadescreen FADE_FROM_WHITE
	msgbox GraniteCave_StevensRoom_Text_RegiCrumbled, MSGBOX_DEFAULT
	giveitem ITEM_POWER_STONE
	closemessage
	@ The stone's colour runs out of the cave
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox GraniteCave_StevensRoom_Text_PowerStoneHums, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_EXIT
	clearflag FLAG_HIDE_GRANITE_CAVE_STEVEN
	addobject LOCALID_GRANITE_CAVE_STEVEN
	releaseall
	end

GraniteCave_StevensRoom_EventScript_RegiAsleep::
	releaseall
	end

GraniteCave_StevensRoom_EventScript_Steven::
	lock
	faceplayer
	msgbox GraniteCave_StevensRoom_Text_ImStevenLetterForMe, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_LETTER
	call Common_EventScript_PlayerHandedOverTheItem
	setflag FLAG_DELIVERED_STEVEN_LETTER
	msgbox GraniteCave_StevensRoom_Text_ThankYouTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_STEEL_WING
	call_if_eq VAR_RESULT, FALSE, GraniteCave_StevensRoom_EventScript_BagFull
	msgbox GraniteCave_StevensRoom_Text_CouldBecomeChampionLetsRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox GraniteCave_StevensRoom_Text_RegisteredSteven, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_REGISTERED_STEVEN_POKENAV
	msgbox GraniteCave_StevensRoom_Text_IveGotToHurryAlong, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject LOCALID_GRANITE_CAVE_STEVEN
	fadescreen FADE_FROM_BLACK
	release
	end

GraniteCave_StevensRoom_EventScript_BagFull::
	msgbox GraniteCave_StevensRoom_Text_OhBagIsFull, MSGBOX_DEFAULT
	return

GraniteCave_StevensRoom_Movement_PlayerStepsBack:
	lock_facing_direction
	jump_down
	unlock_facing_direction
	step_end

GraniteCave_StevensRoom_Movement_PlayerApproach:
	walk_slow_down
	step_end

GraniteCave_StevensRoom_Text_ImStevenLetterForMe:
	.string "There it goes. The whole cave shook.\n"
	.string "Right on time.\p"
	.string "Hello, {PLAYER}. No, we haven't met. Not\n"
	.string "in that order.\p"
	.string "MR. TIMELY. I study stones, and the\n"
	.string "trouble that comes looking for them.\p"
	.string "You're holding the POWER REGISTONE.\n"
	.string "Keep it close. Those creatures will\l"
	.string "want it back.\p"
	.string "And you have a LETTER for me.$"

GraniteCave_StevensRoom_Text_ThankYouTakeThis:
	.string "MR. TIMELY: “How did you know about the\n"
	.string "robbery?” Ha! He underlined it four\l"
	.string "times.\p"
	.string "Tell him he'll work it out in about six\n"
	.string "years. He'll be furious.\p"
	.string "And this is for you. It's a TM for STEEL\n"
	.string "WING.$"

GraniteCave_StevensRoom_Text_CouldBecomeChampionLetsRegister:
	.string "MR. TIMELY: You know, you could stand in\n"
	.string "front of the CHAMPION one day.\p"
	.string "I have a very good feeling about it.\p"
	.string "Let's register each other in our\n"
	.string "POKéNAVS. You'll need to call me… twice,\l"
	.string "I think.\p"
	.string "… … … … … …$"

GraniteCave_StevensRoom_Text_RegisteredSteven:
	.string "Registered MR. TIMELY in the POKéNAV.$"

GraniteCave_StevensRoom_Text_IveGotToHurryAlong:
	.string "MR. TIMELY: I have to run. I'm late for something\n"
	.string "that happened yesterday.\p"
	.string "MR. BRINEY is waiting at his boat.\n"
	.string "HARBOURTON is next. It always is.$"

GraniteCave_StevensRoom_Text_OhBagIsFull:
	.string "MR. TIMELY: Oh, your BAG is full…\n"
	.string "That's too bad, then.$"

GraniteCave_StevensRoom_Text_OnyxWakeUp:
	.string "Wake up, ancient one.\p"
	.string "HE has waited long enough.\n"
	.string "Give me your stone.$"

GraniteCave_StevensRoom_Text_OnyxIntro:
	.string "…A native child. Here.\p"
	.string "So you are the one my soldiers\n"
	.string "keep whining about.\p"
	.string "I am ONYX, a general of\n"
	.string "the BLACK HAND.\p"
	.string "I have crushed armies on a\n"
	.string "hundred worlds for HIM.\p"
	.string "You are only one more pebble.$"

GraniteCave_StevensRoom_Text_OnyxDefeat:
	.string "Grrraaahh!\n"
	.string "A pebble… broke me?!$"

GraniteCave_StevensRoom_Text_OnyxFlees:
	.string "Hmph. Keep the stone, child.\n"
	.string "For now.\p"
	.string "There are five more.\n"
	.string "And HE does not lose.$"

GraniteCave_StevensRoom_Text_StonesStillGlow:
	.string "The stones on the ground are still\n"
	.string "glowing in the dark…$"

GraniteCave_StevensRoom_Text_PileIsWarm:
	.string "A pile of old stones, glowing purple.\p"
	.string "They're warm. And they're… breathing?$"

GraniteCave_StevensRoom_Text_Woah:
	.string "{PLAYER}: Woah…$"

GraniteCave_StevensRoom_Text_RegiRoars:
	.string "{NARRATOR}{HUGE}GRRRAAAAH!$"

GraniteCave_StevensRoom_Text_RegiCrumbled:
	.string "REGIPOWER crumbled into dust…\p"
	.string "Something purple is glowing\n"
	.string "in the rubble!$"

GraniteCave_StevensRoom_Text_PowerStoneHums:
	.string "The stone is humming.\n"
	.string "It feels warm in your hand.\p"
	.string "And the cave is… quiet. Somewhere in\n"
	.string "the dark, a POKéMON yawns.\p"
	.string "This is what was making them all so\n"
	.string "confused! It's over!\p"
	.string "This must be what the BLACK HAND\n"
	.string "is after…$"

@ ------------------------------------------------------------------ after the story: the REGI is back, and this time it can be caught
GraniteCave_StevensRoom_EventScript_SetUpRegiHome::
	goto_if_eq VAR_POST_GAME_STATE, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_REGIPOWER, Common_EventScript_NopReturn
	clearflag FLAG_UNUSED_0x026
	return

GraniteCave_StevensRoom_EventScript_RegiHome::
	setvar VAR_0x8004, STONE_GLOW_POWER
	setvar VAR_0x8005, LOCALID_GRANITE_CAVE_REGIPOWER
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox GraniteCave_StevensRoom_Text_Home_Remembers, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitse
	msgbox GraniteCave_StevensRoom_Text_Home_ShowMe, MSGBOX_DEFAULT
	closemessage
	goto GraniteCave_StevensRoom_EventScript_RegiHomeFight
	end

GraniteCave_StevensRoom_Text_Home_Remembers:
	.string "REGIPOWER is sitting in the dark, with\n"
	.string "its tail around its feet. The stone in\l"
	.string "its chest is back where it belongs.\p"
	.string "It looks for you up here. Then it looks\n"
	.string "a little lower.\p"
	.string "…It remembers you! You were so SMALL!$"


GraniteCave_StevensRoom_Text_Home_ShowMe:
	.string "It flexes. The whole cave flexes with\n"
	.string "it.\p"
	.string "It wants to see how strong you got!$"


GraniteCave_StevensRoom_EventScript_RegiHomeFight::
	waitse
	setvar VAR_0x8004, SPECIES_REGIPOWER
	special RegiRoars
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIPOWER, 65
	@ Its own signature move, and nothing that takes you down with it
	createmon 1, 0, SPECIES_REGIPOWER, 65, move1=MOVE_OVERLOAD, move2=MOVE_EARTHQUAKE, move3=MOVE_STONE_EDGE, move4=MOVE_CRUNCH
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, GraniteCave_StevensRoom_EventScript_CaughtRegi
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, GraniteCave_StevensRoom_EventScript_RegiFainted
	msgbox GraniteCave_StevensRoom_Text_Home_RegiStays, MSGBOX_DEFAULT
	releaseall
	end

GraniteCave_StevensRoom_EventScript_CaughtRegi::
	setflag FLAG_CAUGHT_REGIPOWER
	setflag FLAG_UNUSED_0x026
	@ The stone's colour goes with it
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox GraniteCave_StevensRoom_Text_Home_CaughtRegi, MSGBOX_DEFAULT
	call PostGame_EventScript_CountRegis
	releaseall
	end

@ It isn't gone. It is back the next time you come in
GraniteCave_StevensRoom_EventScript_RegiFainted::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_GRANITE_CAVE_REGIPOWER
	fadescreen FADE_FROM_WHITE
	msgbox GraniteCave_StevensRoom_Text_Home_RegiFainted, MSGBOX_DEFAULT
	releaseall
	end

GraniteCave_StevensRoom_Text_Home_CaughtRegi:
	.string "The purple light runs out of the cave,\n"
	.string "right behind REGIPOWER.\p"
	.string "It feels heavy in your hand. Heavy, and\n"
	.string "very, very proud of you.$"


GraniteCave_StevensRoom_Text_Home_RegiFainted:
	.string "REGIPOWER fell apart into a pile of\n"
	.string "rocks.\p"
	.string "…One of the rocks is snoring. It'll be\n"
	.string "back.$"


GraniteCave_StevensRoom_Text_Home_RegiStays:
	.string "REGIPOWER shrugs, and sits back down.\p"
	.string "It has all day. It has ALL the days.$"
