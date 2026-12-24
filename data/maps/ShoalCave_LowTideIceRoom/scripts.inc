ShoalCave_LowTideIceRoom_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, ShoalCave_LowTideIceRoom_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, ShoalCave_LowTideIceRoom_OnTransition
	.byte 0

@ A caught REGI is gone before the screen comes back
ShoalCave_LowTideIceRoom_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, ShoalCave_LowTideIceRoom_EventScript_TryRemoveRegi
	end

ShoalCave_LowTideIceRoom_EventScript_TryRemoveRegi::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_SHOAL_CAVE_REGIMIND
	return

ShoalCave_LowTideIceRoom_OnTransition:
	special PutRegiToSleep
	call ShoalCave_EventScript_SetBlackHand
	call ShoalCave_LowTideIceRoom_EventScript_SetUpRegiHome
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
	call BossMemory_EventScript_IvoryReadsYou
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
	special DarkenRegiRoom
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
	goto_if_ge VAR_POST_GAME_STATE, 1, ShoalCave_LowTideIceRoom_EventScript_RegiHome
	msgbox ShoalCave_LowTideIceRoom_Text_ItThinksForYou, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PIN
	call RegiWakes_EventScript_StepBack
	fadeoutbgm 1
	delay 30
	setvar VAR_0x8005, SPECIES_REGIMIND
	special ShowRegiTrueForm
	waitstate
	waitmoncry
	msgbox ShoalCave_LowTideIceRoom_Text_RegiChallenge, MSGBOX_DEFAULT
	closemessage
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
	goto_if_eq VAR_POST_GAME_STATE, 0, ShoalCave_LowTideIceRoom_EventScript_GoldenIceInTheStory
	goto_if_unset FLAG_CAUGHT_REGIMIND, ShoalCave_LowTideIceRoom_EventScript_GoldenAgain
ShoalCave_LowTideIceRoom_EventScript_GoldenIceInTheStory::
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
	.string "Do you know what this stone does,\n"
	.string "child? People think it breaks minds.\p"
	.string "It doesn't. It asks them. So nicely\n"
	.string "that nobody ever says no.\p"
	.string "This boy took me months. With that\n"
	.string "stone, I could do a whole world\l"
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
	.string "IVORY: Take the stone, child, if it\n"
	.string "lets you. Put it with the others.\p"
	.string "HE has waited a very long time. HE\n"
	.string "can wait a little longer…\p"
	.string "…for you to carry them all to HIM.$"

ShoalCave_LowTideIceRoom_Text_Humming:
	.string "They're gone.\p"
	.string "Behind the ice, something is humming\n"
	.string "a song you were just thinking of…$"

ShoalCave_LowTideIceRoom_Text_ItThinksForYou:
	.string "It's dark, and you think: don't touch\n"
	.string "it.\p"
	.string "You think: I should go back.\p"
	.string "You think: hello, {PLAYER}.\p"
	.string "…That last one wasn't you.$"

ShoalCave_LowTideIceRoom_Text_RegiChallenge:
	.string "REGIMIND sees you.\p"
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
	.string "The stone is warm. When you hold\n"
	.string "it, you hear a lot of voices at once.\p"
	.string "One of them is JAMES. He's far away,\n"
	.string "and he's counting to stay awake.\p"
	.string "Four stones down.$"

ShoalCave_LowTideIceRoom_Text_GoldenIce:
	.string "The ice is warm here. A golden light\n"
	.string "is humming, deep inside.$"

ShoalCave_LowTideIceRoom_Text_JustIce:
	.string "It's just ice now.$"

@ ------------------------------------------------------------------ after the story: the REGI is back, and this time it can be caught
ShoalCave_LowTideIceRoom_EventScript_SetUpRegiHome::
	goto_if_eq VAR_POST_GAME_STATE, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_REGIMIND, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_SHOAL_CAVE_REGIMIND
	return

ShoalCave_LowTideIceRoom_EventScript_GoldenAgain::
	msgbox ShoalCave_LowTideIceRoom_Text_Home_GoldenAgain, MSGBOX_DEFAULT
	releaseall
	end

ShoalCave_LowTideIceRoom_EventScript_RegiHome::
	setvar VAR_0x8004, STONE_GLOW_MIND
	setvar VAR_0x8005, LOCALID_SHOAL_CAVE_REGIMIND
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	bufferpartymonnick STR_VAR_1, 0
	msgbox ShoalCave_LowTideIceRoom_Text_Home_TurnsThePages, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox ShoalCave_LowTideIceRoom_Text_Home_LockMeUp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, ShoalCave_LowTideIceRoom_EventScript_Honest
	msgbox ShoalCave_LowTideIceRoom_Text_Home_YouMeanThat, MSGBOX_DEFAULT
	closemessage
	goto ShoalCave_LowTideIceRoom_EventScript_RegiHomeFight
	end

ShoalCave_LowTideIceRoom_EventScript_Honest::
	msgbox ShoalCave_LowTideIceRoom_Text_Home_Honest, MSGBOX_DEFAULT
	closemessage
	goto ShoalCave_LowTideIceRoom_EventScript_RegiHomeFight
	end

ShoalCave_LowTideIceRoom_Text_Home_GoldenAgain:
	.string "The ice is warm again. The golden light\n"
	.string "underneath it blinks at you.$"


ShoalCave_LowTideIceRoom_Text_Home_TurnsThePages:
	.string "The eye opens. It looks at you for a\n"
	.string "very long time.\p"
	.string "It's reading your memories. You can\n"
	.string "feel it turn the pages.\p"
	.string "It found {STR_VAR_1}. It likes\n"
	.string "{STR_VAR_1}.\p"
	.string "It found two kids with newspaper in\n"
	.string "their shoes. It stays on that page for\l"
	.string "a while.$"


ShoalCave_LowTideIceRoom_Text_Home_LockMeUp:
	.string "Then there's a voice in your head. It's\n"
	.string "a lot smaller than you expected.\p"
	.string "“ARE YOU GOING TO LOCK ME UP, TOO?”$"


ShoalCave_LowTideIceRoom_Text_Home_YouMeanThat:
	.string "“……”\p"
	.string "“YOU MEAN THAT.”\p"
	.string "“THEN SHOW ME WHO I'D BE GOING WITH.”$"


ShoalCave_LowTideIceRoom_Text_Home_Honest:
	.string "“……”\p"
	.string "“THAT WAS A JOKE. I CAN SEE THAT IT WAS\n"
	.string "A JOKE.”\p"
	.string "“IT WASN'T A GOOD ONE. SHOW ME WHO I'D\n"
	.string "BE GOING WITH.”$"


ShoalCave_LowTideIceRoom_EventScript_RegiHomeFight::
	waitse
	setvar VAR_0x8004, SPECIES_REGIMIND
	special RegiRoars
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIMIND, 65
	@ Its own signature move, and nothing that takes you down with it
	createmon 1, 0, SPECIES_REGIMIND, 65, move1=MOVE_MIND_STARE, move2=MOVE_DAZZLING_GLEAM, move3=MOVE_POWER_GEM, move4=MOVE_CONFUSE_RAY
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, ShoalCave_LowTideIceRoom_EventScript_CaughtRegi
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, ShoalCave_LowTideIceRoom_EventScript_RegiFainted
	msgbox ShoalCave_LowTideIceRoom_Text_Home_RegiStays, MSGBOX_DEFAULT
	releaseall
	end

ShoalCave_LowTideIceRoom_EventScript_CaughtRegi::
	setflag FLAG_CAUGHT_REGIMIND
	setflag FLAG_HIDE_SHOAL_CAVE_REGIMIND
	@ The stone's colour goes with it
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox ShoalCave_LowTideIceRoom_Text_Home_CaughtRegi, MSGBOX_DEFAULT
	call PostGame_EventScript_CountRegis
	releaseall
	end

@ It isn't gone. It is back the next time you come in
ShoalCave_LowTideIceRoom_EventScript_RegiFainted::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_SHOAL_CAVE_REGIMIND
	fadescreen FADE_FROM_WHITE
	msgbox ShoalCave_LowTideIceRoom_Text_Home_RegiFainted, MSGBOX_DEFAULT
	releaseall
	end

ShoalCave_LowTideIceRoom_Text_Home_CaughtRegi:
	.string "The golden light goes out, gently, like\n"
	.string "somebody closing a book.\p"
	.string "“I KNEW YOU'D CATCH ME,” says the\n"
	.string "voice. “I LET YOU HAVE THE SURPRISE.”$"


ShoalCave_LowTideIceRoom_Text_Home_RegiFainted:
	.string "The eye closed. It's dreaming.\p"
	.string "You're in the dream, and you win in it,\n"
	.string "too. It'll be back.$"


ShoalCave_LowTideIceRoom_Text_Home_RegiStays:
	.string "The eye watches you.\p"
	.string "It knows you're coming back.$"
