ShoalCave_LowTideIceRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ShoalCave_LowTideIceRoom_OnTransition
	.byte 0

ShoalCave_LowTideIceRoom_OnTransition:
	call ShoalCave_EventScript_SetBlackHand
	end

ShoalCave_LowTideIceRoom_EventScript_IvorySceneUpper::
	lockall
	applymovement LOCALID_PLAYER, ShoalCave_LowTideIceRoom_Movement_PlayerToIvoryUpper
	goto ShoalCave_LowTideIceRoom_EventScript_IvoryScene
	end

ShoalCave_LowTideIceRoom_EventScript_IvorySceneLower::
	lockall
	applymovement LOCALID_PLAYER, ShoalCave_LowTideIceRoom_Movement_PlayerToIvoryLower
	goto ShoalCave_LowTideIceRoom_EventScript_IvoryScene
	end

ShoalCave_LowTideIceRoom_EventScript_IvoryScene::
	waitmovement 0
	msgbox ShoalCave_LowTideIceRoom_Text_IvoryListening, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_REGIMIND, CRY_MODE_ENCOUNTER
	special DoSealedChamberShakingEffect_Long
	waitmoncry
	applymovement LOCALID_SHOAL_CAVE_JAMES, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 40
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	applymovement LOCALID_SHOAL_CAVE_IVORY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox ShoalCave_LowTideIceRoom_Text_IvoryIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MAXIE_MOSSDEEP, ShoalCave_LowTideIceRoom_Text_IvoryDefeat
	delay 20
	msgbox ShoalCave_LowTideIceRoom_Text_IvoryOrders, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SHOAL_CAVE_IVORY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 60
	msgbox ShoalCave_LowTideIceRoom_Text_JamesDots, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox ShoalCave_LowTideIceRoom_Text_JamesNo, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_SHOAL_CAVE_IVORY, Common_Movement_ExclamationMark
	waitmovement 0
	delay 40
	msgbox ShoalCave_LowTideIceRoom_Text_IvoryHowCurious, MSGBOX_DEFAULT
	closemessage
	playse SE_M_CONFUSE_RAY
	applymovement LOCALID_SHOAL_CAVE_JAMES, ShoalCave_LowTideIceRoom_Movement_JamesShakes
	waitmovement 0
	delay 30
	msgbox ShoalCave_LowTideIceRoom_Text_JamesRun, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SHOAL_CAVE_IVORY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox ShoalCave_LowTideIceRoom_Text_IvoryKeepIt, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_TELEPORT
	removeobject LOCALID_SHOAL_CAVE_IVORY
	removeobject LOCALID_SHOAL_CAVE_JAMES
	setflag FLAG_HIDE_SHOAL_CAVE_BLACK_HAND
	setvar VAR_MIND_STONE_STATE, 1
	setvar VAR_TEMP_1, 0
	fadedefaultbgm
	delay 40
	fadescreen FADE_FROM_BLACK
	msgbox ShoalCave_LowTideIceRoom_Text_Humming, MSGBOX_DEFAULT
	releaseall
	end

ShoalCave_LowTideIceRoom_Movement_PlayerToIvoryUpper:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

ShoalCave_LowTideIceRoom_Movement_PlayerToIvoryLower:
	walk_right
	walk_right
	walk_up
	step_end

ShoalCave_LowTideIceRoom_Movement_JamesShakes:
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_right
	face_down
	step_end

ShoalCave_LowTideIceRoom_EventScript_Regimind::
	lock
	faceplayer
	setvar VAR_0x8004, STONE_GLOW_MIND
	setvar VAR_0x8005, LOCALID_SHOAL_CAVE_REGIMIND
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox ShoalCave_LowTideIceRoom_Text_RegiChallenge, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_REGIMIND, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_REGIMIND, 45
	@ Its own moves: no Destiny Bond or crit setups in a boss fight
	createmon 1, 0, SPECIES_REGIMIND, 45, abilityNum=0, hpIv=15, atkIv=15, defIv=15, speedIv=15, spAtkIv=15, spDefIv=15, move1=MOVE_EXTRASENSORY, move2=MOVE_DAZZLING_GLEAM, move3=MOVE_POWER_GEM, move4=MOVE_CONFUSE_RAY
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, ShoalCave_LowTideIceRoom_EventScript_DefeatedRegimind
	msgbox ShoalCave_LowTideIceRoom_Text_RegiStillAwake, MSGBOX_DEFAULT
	release
	end

ShoalCave_LowTideIceRoom_EventScript_DefeatedRegimind::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_SHOAL_CAVE_REGIMIND
	setflag FLAG_HIDE_SHOAL_CAVE_REGIMIND
	setvar VAR_MIND_STONE_STATE, 2
	setvar VAR_STEVENS_HOUSE_STATE, 1
	fadescreen FADE_FROM_WHITE
	msgbox ShoalCave_LowTideIceRoom_Text_RegiClosed, MSGBOX_DEFAULT
	giveitem ITEM_MIND_STONE
	closemessage
	@ The stone's colour runs out of the cave
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox ShoalCave_LowTideIceRoom_Text_MindStoneHums, MSGBOX_DEFAULT
	release
	end

ShoalCave_LowTideIceRoom_EventScript_GoldenIce::
	lockall
	goto_if_ge VAR_MIND_STONE_STATE, 2, ShoalCave_LowTideIceRoom_EventScript_JustIce
	msgbox ShoalCave_LowTideIceRoom_Text_GoldenIce, MSGBOX_DEFAULT
	releaseall
	end

ShoalCave_LowTideIceRoom_EventScript_JustIce::
	msgbox ShoalCave_LowTideIceRoom_Text_JustIce, MSGBOX_DEFAULT
	releaseall
	end

ShoalCave_LowTideIceRoom_Text_IvoryListening:
	.string "IVORY: Listen to it, soldier. Asleep\n"
	.string "for a thousand years, and it never\l"
	.string "once stopped thinking.$"

ShoalCave_LowTideIceRoom_Text_IvoryIntro:
	.string "IVORY: Ah. The loud one.\p"
	.string "Do you know what the MIND STONE does,\n"
	.string "child? People think it breaks minds.\p"
	.string "It doesn't. It asks them. So nicely\n"
	.string "that nobody ever says no.\p"
	.string "This boy took me months. With that\n"
	.string "STONE, I could do a whole world\l"
	.string "before supper.\p"
	.string "HE will finally have some quiet.\n"
	.string "Let's start with you.$"

ShoalCave_LowTideIceRoom_Text_IvoryDefeat:
	.string "No, no. That isn't how it goes…$"

ShoalCave_LowTideIceRoom_Text_IvoryOrders:
	.string "IVORY: … … …\p"
	.string "Soldier. Make that child be quiet.$"

ShoalCave_LowTideIceRoom_Text_JamesDots:
	.string "JAMES: … … …$"

ShoalCave_LowTideIceRoom_Text_JamesNo:
	.string "JAMES: …No.$"

ShoalCave_LowTideIceRoom_Text_IvoryHowCurious:
	.string "IVORY: No?\p"
	.string "How curious. I took that word away\n"
	.string "from you myself.\p"
	.string "Then we'll have to start again, won't\n"
	.string "we? From the very beginning.$"

ShoalCave_LowTideIceRoom_Text_JamesRun:
	.string "JAMES: {PLAYER}… run…$"

ShoalCave_LowTideIceRoom_Text_IvoryKeepIt:
	.string "IVORY: Take the STONE, child, if it\n"
	.string "lets you. Put it with the others.\p"
	.string "HE has waited a very long time. HE\n"
	.string "can wait a little longer…\p"
	.string "…for you to carry them all to HIM.$"

ShoalCave_LowTideIceRoom_Text_Humming:
	.string "They're gone.\p"
	.string "Behind the ice, something is humming\n"
	.string "a song you were just thinking of…$"

ShoalCave_LowTideIceRoom_Text_RegiChallenge:
	.string "An eye opens in the empty air.\p"
	.string "It knows your name. It knows what you\n"
	.string "had for breakfast.\p"
	.string "It knows you're about to fight it!$"

ShoalCave_LowTideIceRoom_Text_RegiStillAwake:
	.string "The eye is still open.\n"
	.string "REGIMIND is still watching…$"

ShoalCave_LowTideIceRoom_Text_RegiClosed:
	.string "The eye closed, slowly, like somebody\n"
	.string "falling asleep after a long day.\p"
	.string "Something small and golden dropped\n"
	.string "onto the ice.$"

ShoalCave_LowTideIceRoom_Text_MindStoneHums:
	.string "The MIND STONE is warm. When you hold\n"
	.string "it, you hear a lot of voices at once.\p"
	.string "One of them is JAMES. He's far away,\n"
	.string "and he's counting to stay awake.\p"
	.string "Four stones down.$"

ShoalCave_LowTideIceRoom_Text_GoldenIce:
	.string "The ice is warm here. A golden light\n"
	.string "is humming, deep inside.$"

ShoalCave_LowTideIceRoom_Text_JustIce:
	.string "It's just ice now.$"
