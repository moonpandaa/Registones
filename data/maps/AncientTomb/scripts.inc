AncientTomb_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AncientTomb_OnTransition
	.byte 0

@ Registones: the SPACE STONE. NUCLEA got here first with the WEATHER
@ INSTITUTE's readings and blasted the inner wall open.
@ VAR_UNUSED_0x4091 = ancient tomb state
@ 0 = NUCLEA is here, 1 = NUCLEA beaten (Regispace waiting), 2 = Space Stone won
@ FLAG_UNUSED_0x02F hides NUCLEA, FLAG_UNUSED_0x030 hides Regispace
AncientTomb_OnTransition:
	setflag FLAG_LANDMARK_ANCIENT_TOMB
	call_if_ge VAR_UNUSED_0x4091, 1, AncientTomb_EventScript_HideNuclea
	call_if_ge VAR_UNUSED_0x4091, 2, AncientTomb_EventScript_HideRegispace
	end

AncientTomb_EventScript_HideNuclea::
	setflag FLAG_UNUSED_0x02F
	return

AncientTomb_EventScript_HideRegispace::
	setflag FLAG_UNUSED_0x030
	return

AncientTomb_EventScript_NucleaScene::
	lockall
	msgbox AncientTomb_Text_NucleaMuttering, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	special DoSealedChamberShakingEffect_Long
	waitmoncry
	applymovement LOCALID_ANCIENT_TOMB_NUCLEA, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_ANCIENT_TOMB_NUCLEA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AncientTomb_Text_NucleaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KAYLEE, AncientTomb_Text_NucleaDefeat
	msgbox AncientTomb_Text_NucleaRetreats, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ANCIENT_TOMB_NUCLEA
	setflag FLAG_UNUSED_0x02F
	setvar VAR_UNUSED_0x4091, 1
	fadescreen FADE_FROM_BLACK
	msgbox AncientTomb_Text_AirBending, MSGBOX_DEFAULT
	releaseall
	end

AncientTomb_EventScript_NucleaTalk::
	end

AncientTomb_EventScript_Regispace::
	lock
	faceplayer
	setvar VAR_0x8004, STONE_GLOW_SPACE
	setvar VAR_0x8005, LOCALID_ANCIENT_TOMB_REGISPACE
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox AncientTomb_Text_RegiChallenge, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_REGIELEKI, 35
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AncientTomb_EventScript_DefeatedRegispace
	msgbox AncientTomb_Text_RegiStillAwake, MSGBOX_DEFAULT
	release
	end

AncientTomb_EventScript_DefeatedRegispace::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_ANCIENT_TOMB_REGISPACE
	setflag FLAG_UNUSED_0x030
	setvar VAR_UNUSED_0x4091, 2
	fadescreen FADE_FROM_WHITE
	msgbox AncientTomb_Text_RegiFolded, MSGBOX_DEFAULT
	giveitem ITEM_SPACE_STONE
	msgbox AncientTomb_Text_SpaceStoneHums, MSGBOX_DEFAULT
	release
	end

AncientTomb_EventScript_CaveEntranceMiddle::
	lockall
	msgbox gText_BigHoleInTheWall, MSGBOX_DEFAULT
	releaseall
	end

AncientTomb_EventScript_CaveEntranceSide::
	lockall
	braillemsgbox AncientTomb_Braille_ShineInTheMiddle
	releaseall
	end

AncientTomb_Text_NucleaMuttering:
	.string "…Coordinates confirmed.\p"
	.string "The INSTITUTE's sensors were right.\n"
	.string "Space folds here like a crumpled map.\p"
	.string "This time, HE will have no reason\n"
	.string "to take me apart.$"

AncientTomb_Text_NucleaIntro:
	.string "NUCLEA: You.\p"
	.string "The child from the museum. My\n"
	.string "sensors flagged you at the door.\p"
	.string "I have been rebuilt eleven times.\n"
	.string "Every failure, another piece of me\l"
	.string "replaced with metal.\p"
	.string "I am done failing.\p"
	.string "Calculating your odds of survival…\p"
	.string "… … …\n"
	.string "Zero.$"

AncientTomb_Text_NucleaDefeat:
	.string "Error… Error… Recalculating…$"

AncientTomb_Text_NucleaRetreats:
	.string "NUCLEA: …Damage at forty percent.\n"
	.string "Retreat is the only logical choice.\p"
	.string "But understand this, child.\p"
	.string "Every time you break me, HE builds\n"
	.string "me back stronger.\p"
	.string "Next time, I will not be the one\n"
	.string "who breaks.$"

AncientTomb_Text_AirBending:
	.string "Past the broken wall, the air is\n"
	.string "bending… like heat over a road.\p"
	.string "Something in there is humming.$"

AncientTomb_Text_RegiChallenge:
	.string "A huge figure floats in the dark.\n"
	.string "A blue light hums in its chest.\p"
	.string "The walls around it stretch and bend,\n"
	.string "like the room is breathing.\p"
	.string "It turns to face you!$"

AncientTomb_Text_RegiStillAwake:
	.string "The giant's blue light keeps\n"
	.string "humming. It's still waiting…$"

AncientTomb_Text_RegiFolded:
	.string "The giant folded in on itself and\n"
	.string "vanished…\p"
	.string "Something blue and glowing was\n"
	.string "left behind.$"

AncientTomb_Text_SpaceStoneHums:
	.string "The SPACE STONE hums. Everything\n"
	.string "around it feels a little farther away.\p"
	.string "Three stones down.$"
