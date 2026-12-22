DesertRuins_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, DesertRuins_OnResume
	map_script MAP_SCRIPT_ON_LOAD, DesertRuins_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, DesertRuins_OnTransition
	.byte 0

DesertRuins_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, DesertRuins_EventScript_TryRemoveRegirock
	end

DesertRuins_EventScript_TryRemoveRegirock::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

@ Registones: CORBYS already blasted the inner wall open, so it never hides.
DesertRuins_OnLoad:
	end

DesertRuins_EventScript_HideRegiEntrance::
	setmetatile 7, 19, METATILE_Cave_EntranceCover, TRUE
	setmetatile 8, 19, METATILE_Cave_EntranceCover, TRUE
	setmetatile 9, 19, METATILE_Cave_EntranceCover, TRUE
	setmetatile 7, 20, METATILE_Cave_SealedChamberBraille_Mid, TRUE
	setmetatile 8, 20, METATILE_Cave_SealedChamberBraille_Mid, TRUE
	setmetatile 9, 20, METATILE_Cave_SealedChamberBraille_Mid, TRUE
	return

@ Registones: VAR_UNUSED_0x40B8 = desert ruins state
@ 0 = CORBYS is here, 1 = CORBYS beaten (Regitime waiting), 2 = Time Stone won
@ FLAG_UNUSED_0x02D hides CORBYS, FLAG_UNUSED_0x02E hides Regitime
DesertRuins_OnTransition:
	setflag FLAG_LANDMARK_DESERT_RUINS
	call_if_ge VAR_UNUSED_0x40B8, 1, DesertRuins_EventScript_HideCorbys
	call_if_ge VAR_UNUSED_0x40B8, 2, DesertRuins_EventScript_HideRegitime
	end

DesertRuins_EventScript_HideCorbys::
	setflag FLAG_UNUSED_0x02D
	return

DesertRuins_EventScript_HideRegitime::
	setflag FLAG_UNUSED_0x02E
	return

DesertRuins_EventScript_CorbysScene::
	lockall
	msgbox DesertRuins_Text_CorbysMuttering, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_REGITIME, CRY_MODE_ENCOUNTER
	special DoSealedChamberShakingEffect_Long
	waitmoncry
	applymovement LOCALID_DESERT_RUINS_CORBYS, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_DESERT_RUINS_CORBYS, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox DesertRuins_Text_CorbysIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_TERRY, DesertRuins_Text_CorbysDefeat
	msgbox DesertRuins_Text_CorbysFlees, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_DESERT_RUINS_CORBYS
	setflag FLAG_UNUSED_0x02D
	setvar VAR_UNUSED_0x40B8, 1
	fadescreen FADE_FROM_BLACK
	msgbox DesertRuins_Text_SomethingTicking, MSGBOX_DEFAULT
	releaseall
	end

DesertRuins_EventScript_CorbysTalk::
	end

DesertRuins_EventScript_Regitime::
	lock
	faceplayer
	setvar VAR_0x8004, STONE_GLOW_TIME
	setvar VAR_0x8005, LOCALID_DESERT_RUINS_REGITIME
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox DesertRuins_Text_RegiChallenge, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_REGITIME, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_REGITIME, 30
	@ Its own moves: no Destiny Bond or crit setups in a boss fight
	createmon 1, 0, SPECIES_REGITIME, 30, abilityNum=0, hpIv=15, atkIv=15, defIv=15, speedIv=15, spAtkIv=15, spDefIv=15, move1=MOVE_SNARL, move2=MOVE_HEX, move3=MOVE_ANCIENT_POWER, move4=MOVE_CONFUSE_RAY
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, DesertRuins_EventScript_DefeatedRegitime
	msgbox DesertRuins_Text_RegiStillAwake, MSGBOX_DEFAULT
	release
	end

DesertRuins_EventScript_DefeatedRegitime::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_DESERT_RUINS_REGITIME
	setflag FLAG_UNUSED_0x02E
	setvar VAR_UNUSED_0x40B8, 2
	fadescreen FADE_FROM_WHITE
	msgbox DesertRuins_Text_RegiCrumbled, MSGBOX_DEFAULT
	giveitem ITEM_TIME_STONE
	closemessage
	@ The stone's colour runs out of the cave
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox DesertRuins_Text_TimeStoneTicks, MSGBOX_DEFAULT
	release
	end

DesertRuins_EventScript_ShowRegirock::
	clearflag FLAG_HIDE_REGIROCK
	return

DesertRuins_EventScript_CaveEntranceMiddle::
	lockall
	goto_if_set FLAG_SYS_REGIROCK_PUZZLE_COMPLETED, DesertRuins_EventScript_BigHoleInWall
	braillemsgbox DesertRuins_Braille_UseRockSmash
	releaseall
	end

DesertRuins_EventScript_BigHoleInWall::
	msgbox gText_BigHoleInTheWall, MSGBOX_DEFAULT
	releaseall
	end

DesertRuins_EventScript_CaveEntranceSide::
	lockall
	braillemsgbox DesertRuins_Braille_UseRockSmash
	releaseall
	end

DesertRuins_EventScript_Regirock::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_REGIROCK, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIROCK, 40
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, DesertRuins_EventScript_DefeatedRegirock
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, DesertRuins_EventScript_RanFromRegirock
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, DesertRuins_EventScript_RanFromRegirock
	setflag FLAG_DEFEATED_REGIROCK
	release
	end

DesertRuins_EventScript_DefeatedRegirock::
	setflag FLAG_DEFEATED_REGIROCK
	goto Common_EventScript_RemoveStaticPokemon
	end

DesertRuins_EventScript_RanFromRegirock::
	setvar VAR_0x8004, SPECIES_REGIROCK
	goto Common_EventScript_LegendaryFlewAway
	end

DesertRuins_Text_CorbysMuttering:
	.string "…Yes. It is here. I can hear it\n"
	.string "ticking behind the stone.\p"
	.string "PROXY found it. But it will be MY\n"
	.string "name HE remembers.$"

DesertRuins_Text_CorbysIntro:
	.string "CORBYS: …A child.\p"
	.string "The one who humbled PROXY on her\n"
	.string "precious mountain. Ha!\p"
	.string "I am CORBYS. I have cut down kings\n"
	.string "on a hundred worlds.\p"
	.string "You are not a king. You are a pest.\n"
	.string "And I know what to do with pests!$"

DesertRuins_Text_CorbysDefeat:
	.string "This… cannot happen. Not to me.$"

DesertRuins_Text_CorbysFlees:
	.string "CORBYS: Enjoy your little victory.\p"
	.string "The thing in there has slept for\n"
	.string "longer than your world has turned.\p"
	.string "Let it tear you apart. I will\n"
	.string "collect the stone from your bones.$"

DesertRuins_Text_SomethingTicking:
	.string "Something deep in the ruins is\n"
	.string "ticking…\p"
	.string "Tick… tock… tick… tock…$"

DesertRuins_Text_RegiChallenge:
	.string "A hooded figure floats in the dark.\n"
	.string "A green stone swings from its hands\l"
	.string "like the pendulum of a clock.\p"
	.string "It turns to face you!$"

DesertRuins_Text_RegiStillAwake:
	.string "The green stone keeps ticking.\n"
	.string "REGITIME is still waiting…$"

DesertRuins_Text_RegiCrumbled:
	.string "The cloak fell. There was nothing\n"
	.string "inside it but sand…\p"
	.string "Something green and glowing was\n"
	.string "left behind.$"

DesertRuins_Text_TimeStoneTicks:
	.string "The TIME STONE ticks softly, in\n"
	.string "time with your heartbeat.\p"
	.string "Two stones down.$"
