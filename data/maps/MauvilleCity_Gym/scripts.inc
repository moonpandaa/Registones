MauvilleCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, Tomb_EventScript_HideoutFacing
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Tomb_EventScript_HideoutOnFrame
	map_script MAP_SCRIPT_ON_LOAD, MauvilleCity_Gym_OnLoad
	.byte 0

@ Registones: before FLINT has shown himself, only a COMMUTER stands on the platform.
MauvilleCity_Gym_OnTransition:
	setflag FLAG_TEMP_13
	call MauvilleCity_Gym_EventScript_WhoStandsThere
	goto Tomb_EventScript_SetUpHideout

MauvilleCity_Gym_EventScript_WhoStandsThere:
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, Common_EventScript_NopReturn
	goto_if_set FLAG_FLINT_ROSE, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_13
	setobjectmovementtype LOCALID_QUEEN_GYM_FLINT, MOVEMENT_TYPE_INVISIBLE
	return

MauvilleCity_Gym_OnLoad:
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, MauvilleCity_Gym_EventScript_DeactivatePuzzle
	switch VAR_MAUVILLE_GYM_STATE
	case 0, MauvilleCity_Gym_EventScript_UpdateBarriers
	case 1, MauvilleCity_Gym_EventScript_Switch1Pressed
	case 2, MauvilleCity_Gym_EventScript_Switch2Pressed
	case 3, MauvilleCity_Gym_EventScript_Switch3Pressed
	case 4, MauvilleCity_Gym_EventScript_Switch4Pressed
	end

MauvilleCity_Gym_EventScript_UpdateBarriers::
	goto_if_set FLAG_MAUVILLE_GYM_BARRIERS_STATE, MauvilleCity_Gym_EventScript_SetAltBarriers
	end

MauvilleCity_Gym_EventScript_SetAltBarriers::
	setmetatile 3, 11, METATILE_MauvilleGym_RedBeamV1_On, TRUE
	setmetatile 3, 12, METATILE_MauvilleGym_RedBeamV2_On, TRUE
	setmetatile 3, 13, METATILE_MauvilleGym_PoleTop_On, TRUE
	setmetatile 4, 10, METATILE_MauvilleGym_RedBeamH1_On, FALSE
	setmetatile 5, 10, METATILE_MauvilleGym_RedBeamH2_On, FALSE
	setmetatile 4, 11, METATILE_MauvilleGym_RedBeamH3_On, TRUE
	setmetatile 5, 11, METATILE_MauvilleGym_RedBeamH4_On, TRUE
	setmetatile 7, 10, METATILE_MauvilleGym_RedBeamH1_On, FALSE
	setmetatile 8, 10, METATILE_MauvilleGym_RedBeamH2_On, FALSE
	setmetatile 7, 11, METATILE_MauvilleGym_RedBeamH3_On, TRUE
	setmetatile 8, 11, METATILE_MauvilleGym_RedBeamH4_On, TRUE
	setmetatile 4, 13, METATILE_MauvilleGym_GreenBeamH1_Off, FALSE
	setmetatile 5, 13, METATILE_MauvilleGym_GreenBeamH2_Off, FALSE
	setmetatile 4, 14, METATILE_MauvilleGym_GreenBeamH3_Off, FALSE
	setmetatile 5, 14, METATILE_MauvilleGym_GreenBeamH4_Off, FALSE
	setmetatile 1, 10, METATILE_MauvilleGym_GreenBeamH1_Off, FALSE
	setmetatile 2, 10, METATILE_MauvilleGym_GreenBeamH2_Off, FALSE
	setmetatile 1, 11, METATILE_MauvilleGym_GreenBeamH3_Off, FALSE
	setmetatile 2, 11, METATILE_MauvilleGym_GreenBeamH4_Off, FALSE
	setmetatile 6, 8, METATILE_MauvilleGym_PoleBottom_On, TRUE
	setmetatile 6, 9, METATILE_MauvilleGym_FloorTile, FALSE
	setmetatile 6, 10, METATILE_MauvilleGym_PoleTop_Off, FALSE
	setmetatile 4, 6, METATILE_MauvilleGym_GreenBeamH1_Off, FALSE
	setmetatile 5, 6, METATILE_MauvilleGym_GreenBeamH2_Off, FALSE
	setmetatile 4, 7, METATILE_MauvilleGym_GreenBeamH3_Off, FALSE
	setmetatile 5, 7, METATILE_MauvilleGym_GreenBeamH4_Off, FALSE
	end

MauvilleCity_Gym_EventScript_Switch1Pressed::
	setvar VAR_0x8004, 0
	special MauvilleGymPressSwitch
	goto MauvilleCity_Gym_EventScript_UpdateBarriers
	end

MauvilleCity_Gym_EventScript_Switch2Pressed::
	setvar VAR_0x8004, 1
	special MauvilleGymPressSwitch
	goto MauvilleCity_Gym_EventScript_UpdateBarriers
	end

MauvilleCity_Gym_EventScript_Switch3Pressed::
	setvar VAR_0x8004, 2
	special MauvilleGymPressSwitch
	goto MauvilleCity_Gym_EventScript_UpdateBarriers
	end

MauvilleCity_Gym_EventScript_Switch4Pressed::
	setvar VAR_0x8004, 3
	special MauvilleGymPressSwitch
	goto MauvilleCity_Gym_EventScript_UpdateBarriers
	end

MauvilleCity_Gym_EventScript_DeactivatePuzzle::
	special MauvilleGymDeactivatePuzzle
	end

MauvilleCity_Gym_EventScript_Wattson::
	call_if_ge VAR_POST_GAME_STATE, 20, Tomb_EventScript_Sandal
	call_if_unset FLAG_TEMP_13, MauvilleCity_Gym_EventScript_SandScene
	@ Registones gym rule: you can only use as many Pokémon as the leader has.
	goto_if_defeated TRAINER_WATTSON_1, MauvilleCity_Gym_EventScript_WattsonBattle
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_le VAR_RESULT, 4, MauvilleCity_Gym_EventScript_WattsonBattle
	lock
	faceplayer
	msgbox MauvilleCity_Gym_Text_WattsonIntro, MSGBOX_DEFAULT
	msgbox MauvilleCity_Gym_Text_GymRule, MSGBOX_DEFAULT
	closemessage
	bringxpicky BXPY_BATTLE_SINGLE, 6, 4, TRAINER_WATTSON_1, MauvilleCity_Gym_Text_WattsonDefeat
	goto MauvilleCity_Gym_EventScript_WattsonDefeated

MauvilleCity_Gym_EventScript_SandScene::
	lockall
	applymovement LOCALID_COMMUTER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Gym_Text_CommuterWaits, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement LOCALID_COMMUTER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_COMMUTER, Common_Movement_FaceDown
	waitmovement 0
	msgbox MauvilleCity_Gym_Text_CommuterShoes, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_COMMUTER
	special SandSwallow
	waitstate
	removeobject LOCALID_COMMUTER
	applymovement LOCALID_QUEEN_GYM_FLINT, MauvilleCity_Gym_Movement_FlintIsThere
	waitmovement 0
	delay 24
	special SandLetsGo
	waitstate
	setflag FLAG_FLINT_ROSE
	setflag FLAG_TEMP_13
	delay 30
	fadeinbgm 0
	msgbox MauvilleCity_Gym_Text_FlintStored, MSGBOX_DEFAULT
	closemessage
	return

MauvilleCity_Gym_Movement_FlintIsThere:
	set_visible
	face_down
	step_end

@ After the fight he gives the COMMUTER back.
MauvilleCity_Gym_EventScript_CommuterReturns:
	msgbox MauvilleCity_Gym_Text_FlintAlmostForgot, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_COMMUTER, 4, 3
	playse SE_M_DIG
	delay 16
	addobject LOCALID_COMMUTER
	applymovement LOCALID_COMMUTER, MauvilleCity_Gym_Movement_CommuterPopsOut
	waitmovement 0
	msgbox MauvilleCity_Gym_Text_CommuterBus, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_COMMUTER, MauvilleCity_Gym_Movement_CommuterLeaves
	waitmovement 0
	removeobject LOCALID_COMMUTER
	return

MauvilleCity_Gym_Movement_CommuterPopsOut:
	jump_in_place_down
	delay_8
	face_left
	delay_4
	face_right
	delay_4
	face_left
	delay_4
	face_right
	delay_4
	face_down
	step_end

MauvilleCity_Gym_Movement_CommuterLeaves:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

MauvilleCity_Gym_EventScript_WattsonBattle::
	trainerbattle_single TRAINER_WATTSON_1, MauvilleCity_Gym_Text_WattsonIntro, MauvilleCity_Gym_Text_WattsonDefeat, MauvilleCity_Gym_EventScript_WattsonDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_Gym_EventScript_WattsonRematch
	goto_if_unset FLAG_RECEIVED_TM_SHOCK_WAVE, MauvilleCity_Gym_EventScript_GiveShockWave2
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, MauvilleCity_Gym_EventScript_CompletedNewMauville
	call_if_unset FLAG_BADGE04_GET, MauvilleCity_Gym_EventScript_NextStop
	msgbox MauvilleCity_Gym_Text_WattsonPostBattle, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Gym_EventScript_WattsonDefeated::
	additem ITEM_SAND_JAR
	message MauvilleCity_Gym_Text_ReceivedDynamoBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox MauvilleCity_Gym_Text_ExplainSandJar, MSGBOX_DEFAULT
	msgbox MauvilleCity_Gym_Text_ExplainDynamoBadgeTakeThis, MSGBOX_DEFAULT
	setvar VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 3
	clearflag FLAG_HIDE_VERDANTURF_TOWN_SCOTT
	setflag FLAG_DEFEATED_MAUVILLE_GYM
	setflag FLAG_BADGE03_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 3
	call Common_EventScript_SetGymTrainers
	special MauvilleGymDeactivatePuzzle
	special DrawWholeMapView
	playse SE_UNLOCK
	call MauvilleCity_Gym_EventScript_GiveShockWave
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Gym_Text_RegisteredWattson, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WATTSON_MATCH_CALL
	msgbox MauvilleCity_Gym_Text_NextStop, MSGBOX_DEFAULT
	closemessage
	call MauvilleCity_Gym_EventScript_CommuterReturns
	release
	end

MauvilleCity_Gym_EventScript_GiveShockWave2::
	giveitem ITEM_TM_DIG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox MauvilleCity_Gym_Text_ExplainShockWave, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_SHOCK_WAVE
	release
	end

MauvilleCity_Gym_EventScript_GiveShockWave::
	giveitem ITEM_TM_DIG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox MauvilleCity_Gym_Text_ExplainShockWave, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_SHOCK_WAVE
	return

MauvilleCity_Gym_EventScript_NextStop:
	msgbox MauvilleCity_Gym_Text_NextStop, MSGBOX_DEFAULT
	return

MauvilleCity_Gym_EventScript_CompletedNewMauville::
	call_if_unset FLAG_BADGE04_GET, MauvilleCity_Gym_EventScript_NextStop
	msgbox MauvilleCity_Gym_Text_WattsonGoForthAndEndeavor, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Gym_EventScript_WattsonRematch::
	trainerbattle_rematch_double TRAINER_WATTSON_1, MauvilleCity_Gym_Text_WattsonPreRematch, MauvilleCity_Gym_Text_WattsonRematchDefeat, MauvilleCity_Gym_Text_WattsonRematchNeedTwoMons
	msgbox MauvilleCity_Gym_Text_WattsonPostRematch, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_Switch1::
	lockall
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, MauvilleCity_Gym_EventScript_SwitchDoNothing
	goto_if_eq VAR_MAUVILLE_GYM_STATE, 1, MauvilleCity_Gym_EventScript_SwitchDoNothing
	setvar VAR_MAUVILLE_GYM_STATE, 1
	setvar VAR_0x8004, 0
	goto MauvilleCity_Gym_EventScript_PressFloorSwitch
	end

MauvilleCity_Gym_EventScript_Switch2::
	lockall
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, MauvilleCity_Gym_EventScript_SwitchDoNothing
	goto_if_eq VAR_MAUVILLE_GYM_STATE, 2, MauvilleCity_Gym_EventScript_SwitchDoNothing
	setvar VAR_MAUVILLE_GYM_STATE, 2
	setvar VAR_0x8004, 1
	goto MauvilleCity_Gym_EventScript_PressFloorSwitch
	end

MauvilleCity_Gym_EventScript_Switch3::
	lockall
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, MauvilleCity_Gym_EventScript_SwitchDoNothing
	goto_if_eq VAR_MAUVILLE_GYM_STATE, 3, MauvilleCity_Gym_EventScript_SwitchDoNothing
	setvar VAR_MAUVILLE_GYM_STATE, 3
	setvar VAR_0x8004, 2
	goto MauvilleCity_Gym_EventScript_PressFloorSwitch
	end

MauvilleCity_Gym_EventScript_Switch4::
	lockall
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, MauvilleCity_Gym_EventScript_SwitchDoNothing
	goto_if_eq VAR_MAUVILLE_GYM_STATE, 4, MauvilleCity_Gym_EventScript_SwitchDoNothing
	setvar VAR_MAUVILLE_GYM_STATE, 4
	setvar VAR_0x8004, 3
	goto MauvilleCity_Gym_EventScript_PressFloorSwitch
	end

MauvilleCity_Gym_EventScript_PressFloorSwitch::
	special MauvilleGymSetDefaultBarriers
	special MauvilleGymPressSwitch
	special DrawWholeMapView
	playse SE_UNLOCK
	goto_if_set FLAG_MAUVILLE_GYM_BARRIERS_STATE, MauvilleCity_Gym_EventScript_ClearBarriersAltState
	goto_if_unset FLAG_MAUVILLE_GYM_BARRIERS_STATE, MauvilleCity_Gym_EventScript_SetBarriersAltState
	releaseall
	end

MauvilleCity_Gym_EventScript_SwitchDoNothing::
	releaseall
	end

MauvilleCity_Gym_EventScript_SetBarriersAltState::
	setflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	releaseall
	end

MauvilleCity_Gym_EventScript_ClearBarriersAltState::
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	releaseall
	end

MauvilleCity_Gym_EventScript_Kirk::
	trainerbattle_single TRAINER_KIRK, MauvilleCity_Gym_Text_KirkIntro, MauvilleCity_Gym_Text_KirkDefeat
	msgbox MauvilleCity_Gym_Text_KirkPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_Shawn::
	trainerbattle_single TRAINER_SHAWN, MauvilleCity_Gym_Text_ShawnIntro, MauvilleCity_Gym_Text_ShawnDefeat
	msgbox MauvilleCity_Gym_Text_ShawnPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_Ben::
	trainerbattle_single TRAINER_BEN, MauvilleCity_Gym_Text_BenIntro, MauvilleCity_Gym_Text_BenDefeat
	msgbox MauvilleCity_Gym_Text_BenPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_Vivian::
	trainerbattle_single TRAINER_VIVIAN, MauvilleCity_Gym_Text_VivianIntro, MauvilleCity_Gym_Text_VivianDefeat
	msgbox MauvilleCity_Gym_Text_VivianPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_Angelo::
	trainerbattle_single TRAINER_ANGELO, MauvilleCity_Gym_Text_AngeloIntro, MauvilleCity_Gym_Text_AngeloDefeat
	msgbox MauvilleCity_Gym_Text_AngeloPostBattle, MSGBOX_AUTOCLOSE
	end

MauvilleCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, MauvilleCity_Gym_EventScript_GymGuidePostVictory
	msgbox MauvilleCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Gym_EventScript_GymGuidePostVictory::
	msgbox MauvilleCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE03_GET, MauvilleCity_Gym_EventScript_GymStatueCertified
	goto MauvilleCity_Gym_EventScript_GymStatue
	end

MauvilleCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE03_GET, MauvilleCity_Gym_EventScript_GymStatueCertified
	goto MauvilleCity_Gym_EventScript_GymStatue
	end

MauvilleCity_Gym_EventScript_GymStatueCertified::
	msgbox MauvilleCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

MauvilleCity_Gym_EventScript_GymStatue::
	msgbox MauvilleCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

MauvilleCity_Gym_Text_GymGuideAdvice:
	.string "Hey, how's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "This is FLINT's HIDEOUT. He uses\n"
	.string "GROUND-type POKéMON.\p"
	.string "ELECTRIC moves do nothing to them, so\n"
	.string "bring WATER or GRASS instead!\p"
	.string "He put walls of sand all over this old\n"
	.string "station, too. The floor switches make\l"
	.string "them rise and fall. Watch your step!\p"
	.string "Hey, go for it!$"

MauvilleCity_Gym_Text_GymGuidePostVictory:
	.string "Whoa, you blew FLINT away!\n"
	.string "All his walls fell down!$"

MauvilleCity_Gym_Text_KirkIntro:
	.string "I'll bury you in sand,\n"
	.string "whoa-yeahah!$"

MauvilleCity_Gym_Text_KirkDefeat:
	.string "Ground into dust…\n"
	.string "Not me, man!$"

MauvilleCity_Gym_Text_KirkPostBattle:
	.string "POKéMON and rock, it's all about\n"
	.string "heart. And sand. Whoa-yeah!$"

MauvilleCity_Gym_Text_ShawnIntro:
	.string "I trained under FLINT!\n"
	.string "There ain't no way I'll lose easily!$"

MauvilleCity_Gym_Text_ShawnDefeat:
	.string "Washed away…$"

MauvilleCity_Gym_Text_ShawnPostBattle:
	.string "FLINT can turn his whole body into\n"
	.string "sand. Okay, not really.\p"
	.string "But it feels like he can!$"

MauvilleCity_Gym_Text_BenIntro:
	.string "This HIDEOUT's got puzzles! Isn't it\n"
	.string "fun?$"

MauvilleCity_Gym_Text_BenDefeat:
	.string "It's no fun to lose…$"

MauvilleCity_Gym_Text_BenPostBattle:
	.string "FLINT never stops talking about his\n"
	.string "big brother CAIN.\p"
	.string "He says CAIN is in the ELITE FOUR!$"

MauvilleCity_Gym_Text_VivianIntro:
	.string "With my charm and my POKéMON's moves,\n"
	.string "you'll be buried!$"

MauvilleCity_Gym_Text_VivianDefeat:
	.string "I'm the one who's buried…$"

MauvilleCity_Gym_Text_VivianPostBattle:
	.string "FLINT grew up on the streets of\n"
	.string "QUEEN CITY.\p"
	.string "He's rough, but he'd never hurt\n"
	.string "a kid. He just wants a fair fight.$"

MauvilleCity_Gym_Text_AngeloIntro:
	.string "I love shiny sand!$"

MauvilleCity_Gym_Text_AngeloDefeat:
	.string "Oh…\n"
	.string "My eyes are frazzled…$"

MauvilleCity_Gym_Text_AngeloPostBattle:
	.string "FLINT keeps sand in his pockets.\n"
	.string "All of them.$"

MauvilleCity_Gym_Text_CommuterWaits:
	.string "COMMUTER: Oh, finally! Are you with the\n"
	.string "subway?\p"
	.string "COMMUTER: I've been standing here since\n"
	.string "Tuesday. That's my train. It's full of\l"
	.string "sand.\p"
	.string "COMMUTER: And don't laugh, but I think\n"
	.string "the floor just moved.$"

MauvilleCity_Gym_Text_CommuterShoes:
	.string "COMMUTER: It's in my shoes.\n"
	.string "Why is it climbing up my SHOES?!$"

MauvilleCity_Gym_Text_FlintStored:
	.string "FLINT: Relax. He's fine.\n"
	.string "I'm just holding on to him for a bit.$"

MauvilleCity_Gym_Text_FlintAlmostForgot:
	.string "FLINT: Oh. Right.\n"
	.string "Almost forgot I had a guy in here.$"

MauvilleCity_Gym_Text_CommuterBus:
	.string "COMMUTER: PFAH! It's in my EARS!\p"
	.string "COMMUTER: I'm taking the bus.$"

MauvilleCity_Gym_Text_WattsonIntro:
	.string "FLINT: Hey, kid. Name's FLINT.\n"
	.string "This hole in the ground is my HIDEOUT.\p"
	.string "You made it through my maze, huh?\n"
	.string "Not bad.\p"
	.string "Let me tell you something. My big\n"
	.string "brother CAIN is in the ELITE FOUR.\p"
	.string "Everybody says he's the strong one.\n"
	.string "Unstoppable, they call him.\p"
	.string "Well, I'm no pushover either. Let's see\n"
	.string "you get through a sandstorm!$"

MauvilleCity_Gym_Text_WattsonDefeat:
	.string "Huh…\n"
	.string "You slipped right through my fingers.\p"
	.string "Like sand, kid. Like sand.\p"
	.string "Fine. Take it. My favorite jar.$"

MauvilleCity_Gym_Text_ReceivedDynamoBadge:
	.string "{PLAYER} won the TROPHY of FLINT,\n"
	.string "the SAND JAR!$"

MauvilleCity_Gym_Text_ExplainDynamoBadgeTakeThis:
	.string "FLINT: Carry that, and POKéMON can use\n"
	.string "ROCK SMASH out of battle.\p"
	.string "It makes your POKéMON a little\n"
	.string "faster, too.\p"
	.string "Here, take this, too.$"

MauvilleCity_Gym_Text_ExplainShockWave:
	.string "FLINT: That TM28 has DIG in it.\p"
	.string "Your POKéMON burrows underground,\n"
	.string "then pops up and hits hard.\p"
	.string "Works for getting out of caves,\n"
	.string "too. Trust me.$"

MauvilleCity_Gym_Text_RegisteredWattson:
	.string "Registered LEADER FLINT in the\n"
	.string "POKéNAV.$"

MauvilleCity_Gym_Text_NextStop:
	.string "FLINT: You want the next one? EDDY.\n"
	.string "FRISCO SPRINGS, up in the mountains.\p"
	.string "Take the north road out of town and\n"
	.string "smash the rocks. Then FIERY PATH, and\l"
	.string "past ZANDAHR to ULKA HOLLOW.\p"
	.string "The cable car's shut. PROXY's people\n"
	.string "are sitting on it.$"

MauvilleCity_Gym_Text_WattsonPostBattle:
	.string "FLINT: Next time you see CAIN, tell him\n"
	.string "his little brother says hi.\p"
	.string "…And that I'm catching up.$"

MauvilleCity_Gym_Text_WattsonGoForthAndEndeavor:
	.string "FLINT: Go on, kid.\n"
	.string "Don't get stuck in the sand.$"

MauvilleCity_Gym_Text_GymStatue:
	.string "FLINT's HIDEOUT$"

MauvilleCity_Gym_Text_GymStatueCertified:
	.string "FLINT's HIDEOUT\p"
	.string "FLINT'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

MauvilleCity_Gym_Text_WattsonPreRematch:
	.string "FLINT: You're back!\p"
	.string "I've been sanding down my\n"
	.string "weak spots since last time.\p"
	.string "Let's go!$"

MauvilleCity_Gym_Text_WattsonRematchDefeat:
	.string "Ugh…\n"
	.string "Blown away again…$"

MauvilleCity_Gym_Text_WattsonPostRematch:
	.string "FLINT: I'll get stronger.\n"
	.string "Come back again sometime, kid.$"

MauvilleCity_Gym_Text_WattsonRematchNeedTwoMons:
	.string "FLINT: You're back!\p"
	.string "Hold on. You've only got one\n"
	.string "POKéMON with you.\p"
	.string "Come back with two or more, kid.$"

MauvilleCity_Gym_Text_ExplainSandJar:
	.string "FLINT: Sand from the beach where I first\n"
	.string "caught my SANDSHREW.\p"
	.string "Hold it, and GROUND moves hit\n"
	.string "20% harder.$"

MauvilleCity_Gym_Text_GymRule:
	.string "FLINT: House rule. I've got FOUR\n"
	.string "POKéMON, so you get FOUR too.\p"
	.string "Pick the four you trust most.$"
