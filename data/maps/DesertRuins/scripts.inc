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
	special PutRegiToSleep
	call_if_ge VAR_UNUSED_0x40B8, 1, DesertRuins_EventScript_HideCorbys
	call_if_ge VAR_UNUSED_0x40B8, 2, DesertRuins_EventScript_HideRegitime
	call DesertRuins_EventScript_SetUpRegiHome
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
	goto_if_ge VAR_POST_GAME_STATE, 1, DesertRuins_EventScript_RegiHome
	msgbox DesertRuins_Text_TickTock, MSGBOX_DEFAULT
	closemessage
	@ It ticks slower and slower. And then it doesn't
	playse SE_CLICK
	delay 20
	playse SE_CLICK
	delay 28
	playse SE_CLICK
	delay 40
	playse SE_CLICK
	delay 56
	playse SE_CLICK
	delay 90
	msgbox DesertRuins_Text_ItStopped, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PIN
	call RegiWakes_EventScript_StepBack
	fadeoutbgm 1
	delay 30
	setvar VAR_0x8005, SPECIES_REGITIME
	special ShowRegiTrueForm
	waitstate
	waitmoncry
	msgbox DesertRuins_Text_RegiChallenge, MSGBOX_DEFAULT
	closemessage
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

DesertRuins_Text_TickTock:
	.string "It's dark. Something small and green\n"
	.string "is swinging in front of you.\p"
	.string "Tick… tock… tick… tock…$"

DesertRuins_Text_ItStopped:
	.string "…It stopped.$"

DesertRuins_Text_RegiChallenge:
	.string "It was already old when the first\n"
	.string "clock was built, and it has counted\l"
	.string "every second since.\p"
	.string "REGITIME has counted yours!$"

DesertRuins_Text_RegiStillAwake:
	.string "The green stone keeps ticking.\n"
	.string "REGITIME is still waiting…$"

DesertRuins_Text_RegiCrumbled:
	.string "The cloak fell. There was nothing\n"
	.string "inside it but sand…\p"
	.string "Something green and glowing was\n"
	.string "left behind.$"

DesertRuins_Text_TimeStoneTicks:
	.string "The TIME REGISTONE ticks softly, in\n"
	.string "time with your heartbeat.\p"
	.string "Two stones down.$"

@ ------------------------------------------------------------------ after the story: the REGI is back, and this time it can be caught
DesertRuins_EventScript_SetUpRegiHome::
	goto_if_eq VAR_POST_GAME_STATE, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_REGITIME, Common_EventScript_NopReturn
	clearflag FLAG_UNUSED_0x02E
	return

@ VAR_REGITIME_REWINDS: how often it has turned the hourglass over. The third time it gives up
DesertRuins_EventScript_RegiHome::
	goto_if_ge VAR_REGITIME_REWINDS, 3, DesertRuins_EventScript_RegiHomeAgain
	switch VAR_REGITIME_REWINDS
	case 0, DesertRuins_EventScript_FirstTime
	case 1, DesertRuins_EventScript_SecondTime
	msgbox DesertRuins_Text_Home_ThirdTime, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox DesertRuins_Text_Home_AllDay, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	setvar VAR_REGITIME_REWINDS, 3
	delay 30
	goto DesertRuins_EventScript_RegiHomeFight
	end

DesertRuins_EventScript_RegiHomeAgain::
	msgbox DesertRuins_Text_Home_Again, MSGBOX_DEFAULT
	closemessage
	goto DesertRuins_EventScript_RegiHomeFight
	end

DesertRuins_EventScript_FirstTime::
	msgbox DesertRuins_Text_Home_FirstTime, MSGBOX_DEFAULT
	goto DesertRuins_EventScript_Rewind
	end

DesertRuins_EventScript_SecondTime::
	msgbox DesertRuins_Text_Home_SecondTime, MSGBOX_DEFAULT
	goto DesertRuins_EventScript_Rewind
	end

@ Everything you just did runs backwards, all the way to the door
DesertRuins_EventScript_Rewind::
	msgbox DesertRuins_Text_Home_TurnsItOver, MSGBOX_DEFAULT
	closemessage
	addvar VAR_REGITIME_REWINDS, 1
	playse SE_CLICK
	delay 16
	playse SE_CLICK
	delay 16
	playse SE_CLICK
	delay 16
	setvar VAR_0x8004, STONE_GLOW_TIME
	setvar VAR_0x8005, LOCALID_DESERT_RUINS_REGITIME
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	playse SE_M_TELEPORT
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8009, 8, DesertRuins_EventScript_RewindFromBelow
	call_if_eq VAR_0x8009, 6, DesertRuins_EventScript_RewindFromBehind
	call_if_eq VAR_0x8008, 7, DesertRuins_EventScript_RewindFromTheLeft
	call_if_eq VAR_0x8008, 9, DesertRuins_EventScript_RewindFromTheRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_DESERT_RUINS_REGITIME, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	msgbox DesertRuins_Text_Home_YouJustGotHere, MSGBOX_DEFAULT
	releaseall
	end

DesertRuins_EventScript_RewindFromBelow::
	applymovement LOCALID_PLAYER, DesertRuins_Movement_RewindFromBelow
	waitmovement 0
	return

DesertRuins_Movement_RewindFromBelow:
	lock_facing_direction
	walk_fast_down
	walk_fast_down
	unlock_facing_direction
	step_end

DesertRuins_EventScript_RewindFromBehind::
	applymovement LOCALID_PLAYER, DesertRuins_Movement_RewindFromBehind
	waitmovement 0
	return

DesertRuins_Movement_RewindFromBehind:
	lock_facing_direction
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	unlock_facing_direction
	step_end

DesertRuins_EventScript_RewindFromTheLeft::
	applymovement LOCALID_PLAYER, DesertRuins_Movement_RewindFromTheLeft
	waitmovement 0
	return

DesertRuins_Movement_RewindFromTheLeft:
	lock_facing_direction
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	unlock_facing_direction
	step_end

DesertRuins_EventScript_RewindFromTheRight::
	applymovement LOCALID_PLAYER, DesertRuins_Movement_RewindFromTheRight
	waitmovement 0
	return

DesertRuins_Movement_RewindFromTheRight:
	lock_facing_direction
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	unlock_facing_direction
	step_end

DesertRuins_Text_Home_FirstTime:
	.string "REGITIME is waiting for you. It was\n"
	.string "always going to be.\p"
	.string "You tell REGITIME that you've come to\n"
	.string "catch it.$"


DesertRuins_Text_Home_SecondTime:
	.string "You tell REGITIME that you've come to\n"
	.string "catch it.\p"
	.string "…Haven't you said that before?$"


DesertRuins_Text_Home_TurnsItOver:
	.string "REGITIME turns its hourglass over.$"


DesertRuins_Text_Home_YouJustGotHere:
	.string "You just walked into the room.\n"
	.string "REGITIME is waiting for you.$"


DesertRuins_Text_Home_ThirdTime:
	.string "You tell REGITIME that you've come to\n"
	.string "catch it. Again.\p"
	.string "REGITIME looks at its hourglass. Then\n"
	.string "it looks at you.$"


DesertRuins_Text_Home_AllDay:
	.string "You could do this all day. It can tell.\p"
	.string "REGITIME puts the hourglass down. All\n"
	.string "right. FINE.$"


DesertRuins_Text_Home_Again:
	.string "REGITIME reaches for its hourglass.\p"
	.string "…No. It remembers how that went.$"


DesertRuins_EventScript_RegiHomeFight::
	waitse
	setvar VAR_0x8004, SPECIES_REGITIME
	special RegiRoars
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGITIME, 65
	@ Its own signature move, and nothing that takes you down with it
	createmon 1, 0, SPECIES_REGITIME, 65, move1=MOVE_STOLEN_TIME, move2=MOVE_SHADOW_BALL, move3=MOVE_EARTH_POWER, move4=MOVE_ANCIENT_POWER
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, DesertRuins_EventScript_CaughtRegi
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, DesertRuins_EventScript_RegiFainted
	msgbox DesertRuins_Text_Home_RegiStays, MSGBOX_DEFAULT
	releaseall
	end

DesertRuins_EventScript_CaughtRegi::
	setflag FLAG_CAUGHT_REGITIME
	setflag FLAG_UNUSED_0x02E
	@ The stone's colour goes with it
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox DesertRuins_Text_Home_CaughtRegi, MSGBOX_DEFAULT
	call PostGame_EventScript_CountRegis
	releaseall
	end

@ It isn't gone. It is back the next time you come in
DesertRuins_EventScript_RegiFainted::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_DESERT_RUINS_REGITIME
	fadescreen FADE_FROM_WHITE
	msgbox DesertRuins_Text_Home_RegiFainted, MSGBOX_DEFAULT
	releaseall
	end

DesertRuins_Text_Home_CaughtRegi:
	.string "The green light runs out of the ruins\n"
	.string "like sand.\p"
	.string "Your watch stops. Then it starts again,\n"
	.string "one second early.$"


DesertRuins_Text_Home_RegiFainted:
	.string "REGITIME sinks into the sand, very\n"
	.string "slowly.\p"
	.string "It'll be back. It already knows when.$"


DesertRuins_Text_Home_RegiStays:
	.string "REGITIME sits down to wait.\p"
	.string "It's the best there is at waiting.$"
