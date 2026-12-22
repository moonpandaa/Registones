GraniteCave_StevensRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GraniteCave_StevensRoom_OnTransition
	.byte 0

@ Registones: VAR_UNUSED_0x408B = Granite Cave state
@ 0 = Onyx is here, 1 = Onyx beaten (Regipower waiting), 2 = Power Stone won
GraniteCave_StevensRoom_OnTransition:
	call_if_lt VAR_UNUSED_0x408B, 2, GraniteCave_StevensRoom_EventScript_HideSteven
	call_if_eq VAR_UNUSED_0x408B, 2, GraniteCave_StevensRoom_EventScript_TryShowSteven
	end

GraniteCave_StevensRoom_EventScript_HideSteven::
	setflag FLAG_HIDE_GRANITE_CAVE_STEVEN
	return

GraniteCave_StevensRoom_EventScript_TryShowSteven::
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_GRANITE_CAVE_STEVEN
	return

GraniteCave_StevensRoom_EventScript_OnyxScene::
	lockall
	msgbox GraniteCave_StevensRoom_Text_OnyxWakeUp, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_REGIPOWER, CRY_MODE_ENCOUNTER
	special DoSealedChamberShakingEffect_Long
	waitmoncry
	applymovement LOCALID_GRANITE_CAVE_ONYX, Common_Movement_FaceUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_GRANITE_CAVE_ONYX, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, GraniteCave_StevensRoom_Movement_PlayerApproach
	waitmovement 0
	msgbox GraniteCave_StevensRoom_Text_OnyxIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_UNUSED, GraniteCave_StevensRoom_Text_OnyxDefeat
	msgbox GraniteCave_StevensRoom_Text_OnyxFlees, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_GRANITE_CAVE_ONYX
	setvar VAR_UNUSED_0x408B, 1
	fadescreen FADE_FROM_BLACK
	msgbox GraniteCave_StevensRoom_Text_RegiStillAwake, MSGBOX_DEFAULT
	releaseall
	end

GraniteCave_StevensRoom_EventScript_OnyxTalk::
	end

GraniteCave_StevensRoom_EventScript_Regipower::
	lock
	faceplayer
	goto_if_eq VAR_UNUSED_0x408B, 0, GraniteCave_StevensRoom_EventScript_RegiAsleep
	setvar VAR_0x8004, STONE_GLOW_POWER
	setvar VAR_0x8005, LOCALID_GRANITE_CAVE_REGIPOWER
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox GraniteCave_StevensRoom_Text_RegiChallenge, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_REGIPOWER, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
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
	msgbox GraniteCave_StevensRoom_Text_RegiStillAwake, MSGBOX_DEFAULT
	release
	end

GraniteCave_StevensRoom_EventScript_DefeatedRegipower::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_GRANITE_CAVE_REGIPOWER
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
	release
	end

GraniteCave_StevensRoom_EventScript_RegiAsleep::
	release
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

GraniteCave_StevensRoom_Movement_PlayerApproach:
	walk_down
	step_end

GraniteCave_StevensRoom_Text_ImStevenLetterForMe:
	.string "Incredible… I heard the whole\n"
	.string "cave shaking from outside.\p"
	.string "My name is STEVEN.\n"
	.string "I study rare stones.\p"
	.string "That stone you're holding…\n"
	.string "I've never seen energy like it.\p"
	.string "Keep it safe. Those hooded\n"
	.string "creatures will want it back.\p"
	.string "Oh?\n"
	.string "A LETTER for me?$"

GraniteCave_StevensRoom_Text_ThankYouTakeThis:
	.string "STEVEN: Okay, thank you.\p"
	.string "You went through all this trouble to\n"
	.string "deliver that. I need to thank you.\p"
	.string "Let me see…\n"
	.string "I'll give you this TM.\p"
	.string "It contains my favorite move,\n"
	.string "STEEL WING.$"

GraniteCave_StevensRoom_Text_CouldBecomeChampionLetsRegister:
	.string "STEVEN: Your POKéMON appear quite\n"
	.string "capable.\p"
	.string "If you keep training, you could even\n"
	.string "become the CHAMPION of the POKéMON\l"
	.string "LEAGUE one day. That's what I think.\p"
	.string "I know, since we've gotten to know each\n"
	.string "other, let's register one another in\l"
	.string "our POKéNAVS.\p"
	.string "… … … … … …$"

GraniteCave_StevensRoom_Text_RegisteredSteven:
	.string "Registered STEVEN\n"
	.string "in the POKéNAV.$"

GraniteCave_StevensRoom_Text_IveGotToHurryAlong:
	.string "Now, I've got to hurry along.$"

GraniteCave_StevensRoom_Text_OhBagIsFull:
	.string "Oh, your BAG is full…\n"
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

GraniteCave_StevensRoom_Text_RegiStillAwake:
	.string "The ancient POKéMON is awake.\n"
	.string "It's glaring at you…$"

GraniteCave_StevensRoom_Text_RegiChallenge:
	.string "The ancient POKéMON's eyes are\n"
	.string "glowing purple!\p"
	.string "Something in its chest is\n"
	.string "pulsing with power…\p"
	.string "It's attacking!$"

GraniteCave_StevensRoom_Text_RegiCrumbled:
	.string "REGIPOWER crumbled into dust…\p"
	.string "Something purple is glowing\n"
	.string "in the rubble!$"

GraniteCave_StevensRoom_Text_PowerStoneHums:
	.string "The POWER STONE is humming.\n"
	.string "It feels warm in your hand.\p"
	.string "This must be what the BLACK HAND\n"
	.string "is after…$"
