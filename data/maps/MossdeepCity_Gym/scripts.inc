MossdeepCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_Gym_OnLoad
	.byte 0

@ NOTE: Mossdeep Gym was redesigned between R/S and E. Leftover (and now functionally unused) scripts are commented below

MossdeepCity_Gym_OnTransition:
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower since it can collide with moving statues
	setflag FLAG_TEMP_3 @ SCARLET's husband
	call_if_unset FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_HideTwins
	call_if_ge VAR_POST_GAME_STATE, 30, Victor_EventScript_TwinsAreOut
	end

MossdeepCity_Gym_EventScript_HideTwins::
	setflag FLAG_TEMP_2
	return

@ All the below checks are leftover from RS. FLAG_MOSSDEEP_GYM_SWITCH_X is never set
MossdeepCity_Gym_OnLoad:
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_1, MossdeepCity_Gym_EventScript_SetSwitch1Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch2
	end

MossdeepCity_Gym_EventScript_CheckSwitch2::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_2, MossdeepCity_Gym_EventScript_SetSwitch2Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch3
	end

MossdeepCity_Gym_EventScript_CheckSwitch3::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_3, MossdeepCity_Gym_EventScript_SetSwitch3Metatiles
	goto MossdeepCity_Gym_EventScript_CheckSwitch4
	end

MossdeepCity_Gym_EventScript_CheckSwitch4::
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_4, MossdeepCity_Gym_EventScript_SetSwitch4Metatiles
	end

@ All the below set metatile scripts are leftover from RS and are functionally unused
MossdeepCity_Gym_EventScript_SetSwitch1Metatiles::
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch2
	end

MossdeepCity_Gym_EventScript_SetSwitch2Metatiles::
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch3
	end

MossdeepCity_Gym_EventScript_SetSwitch3Metatiles::
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_CheckSwitch4
	end

MossdeepCity_Gym_EventScript_SetSwitch4Metatiles::
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Up, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Down, TRUE
	end

@ Registones: SCARLET (Scarlet Witch). The whole town is her black and white
@ TV show until FLAG_BADGE07_GET is set (see src/westville.c).
MossdeepCity_Gym_EventScript_Scarlet::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MOSSDEEP_GYM, MossdeepCity_Gym_EventScript_ScarletPostBattle
	call_if_unset FLAG_MET_SCARLETS_HUSBAND, MossdeepCity_Gym_EventScript_HusbandFlickers
	msgbox MossdeepCity_Gym_Text_ScarletIntro, MSGBOX_DEFAULT
	@ Registones gym rule: you can only use as many Pokémon as the leader has.
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_le VAR_RESULT, 5, MossdeepCity_Gym_EventScript_ScarletBattleFull
	msgbox MossdeepCity_Gym_Text_GymRule, MSGBOX_DEFAULT
	closemessage
	bringxpicky BXPY_BATTLE_SINGLE, 6, 5, TRAINER_TATE_AND_LIZA_1, MossdeepCity_Gym_Text_ScarletDefeat
	goto MossdeepCity_Gym_EventScript_ScarletDefeated

MossdeepCity_Gym_EventScript_ScarletBattleFull::
	trainerbattle_no_intro TRAINER_TATE_AND_LIZA_1, MossdeepCity_Gym_Text_ScarletDefeat
	goto MossdeepCity_Gym_EventScript_ScarletDefeated

@ The screen blinks and a man in full colour flickers in next to her. He can't stay.
MossdeepCity_Gym_EventScript_HusbandFlickers::
	msgbox MossdeepCity_Gym_Text_ScarletDinner, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_MET_SCARLETS_HUSBAND
	getplayerxy VAR_0x8005, VAR_0x8006
	setobjectxyperm LOCALID_WESTVILLE_HUSBAND, 23, 7
	call_if_eq VAR_0x8005, 23, MossdeepCity_Gym_EventScript_HusbandCheckSpot
	delay 20
	playse SE_M_THUNDER_WAVE
	fadescreenspeed FADE_TO_BLACK, 0
	addobject LOCALID_WESTVILLE_HUSBAND
	setvar VAR_0x8004, LOCALID_WESTVILLE_HUSBAND
	special KeepObjectInColor
	fadescreenspeed FADE_FROM_BLACK, 0
	delay 4
	call MossdeepCity_Gym_EventScript_HusbandBlink
	call MossdeepCity_Gym_EventScript_HusbandBlink
	delay 50
	msgbox MossdeepCity_Gym_Text_HusbandAppears, MSGBOX_DEFAULT
	msgbox MossdeepCity_Gym_Text_HusbandHelpHer, MSGBOX_DEFAULT
	closemessage
	call MossdeepCity_Gym_EventScript_HusbandBlink
	playse SE_M_THUNDER_WAVE
	fadescreenspeed FADE_TO_BLACK, 0
	removeobject LOCALID_WESTVILLE_HUSBAND
	fadescreenspeed FADE_FROM_BLACK, 0
	delay 40
	msgbox MossdeepCity_Gym_Text_ScarletNobodyThere, MSGBOX_DEFAULT
	return

MossdeepCity_Gym_EventScript_HusbandCheckSpot::
	goto_if_ne VAR_0x8006, 7, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_WESTVILLE_HUSBAND, 25, 7
	return

MossdeepCity_Gym_EventScript_HusbandBlink::
	playse SE_M_THUNDER_WAVE
	hideobjectat LOCALID_WESTVILLE_HUSBAND, MAP_MOSSDEEP_CITY_GYM
	delay 6
	showobjectat LOCALID_WESTVILLE_HUSBAND, MAP_MOSSDEEP_CITY_GYM
	delay 3
	hideobjectat LOCALID_WESTVILLE_HUSBAND, MAP_MOSSDEEP_CITY_GYM
	delay 9
	showobjectat LOCALID_WESTVILLE_HUSBAND, MAP_MOSSDEEP_CITY_GYM
	delay 14
	return

MossdeepCity_Gym_EventScript_ScarletDefeated::
	fadeoutbgm 4
	msgbox MossdeepCity_Gym_Text_ScarletLetsGo, MSGBOX_DEFAULT
	closemessage
	delay 40
	setflag FLAG_DEFEATED_MOSSDEEP_GYM
	setflag FLAG_BADGE07_GET
	playse SE_M_MORNING_SUN
	special BringColorsBack
	waitstate
	delay 40
	fadeinbgm 4
	msgbox MossdeepCity_Gym_Text_ColorsAreBack, MSGBOX_DEFAULT
	setflag FLAG_HIDE_AQUA_HIDEOUT_GRUNTS
	clearflag FLAG_HIDE_SLATEPORT_CITY_STERNS_SHIPYARD_MR_BRINEY
	clearflag FLAG_UNKNOWN_0x393
	setvar VAR_0x8008, 7
	call Common_EventScript_SetGymTrainers
	clearflag FLAG_HIDE_SLATEPORT_CITY_HARBOR_PATRONS
	clearflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA
	clearflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN
	setvar VAR_MOSSDEEP_CITY_STATE, 1
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_STEVEN
	setvar VAR_MOSSDEEP_SPACE_CENTER_STATE, 1
	msgbox MossdeepCity_Gym_Text_ScarletTellsAboutIvory, MSGBOX_DEFAULT
	closemessage
	call MossdeepCity_Gym_EventScript_TwinsComeHome
	additem ITEM_TOMMYS_SNEAKERS
	message MossdeepCity_Gym_Text_ReceivedSneakers
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox MossdeepCity_Gym_Text_ExplainSneakers, MSGBOX_DEFAULT
	call MossdeepCity_Gym_EventScript_GiveCalmMind
	msgbox MossdeepCity_Gym_Text_ScarletMeetMeThere, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_WESTVILLE_GYM_SCARLET
	removeobject LOCALID_WESTVILLE_SCARLET
	delay 20
	fadescreen FADE_FROM_BLACK
	release
	end

@ She thought her boys were only part of the show. They weren't.
MossdeepCity_Gym_EventScript_TwinsComeHome::
	setobjectxyperm LOCALID_WESTVILLE_TOMMY, 21, 10
	setobjectxyperm LOCALID_WESTVILLE_BILLY, 21, 10
	clearflag FLAG_TEMP_2
	playse SE_FLEE
	addobject LOCALID_WESTVILLE_TOMMY
	applymovement LOCALID_WESTVILLE_TOMMY, MossdeepCity_Gym_Movement_TommyComesHome
	waitmovement LOCALID_WESTVILLE_TOMMY
	addobject LOCALID_WESTVILLE_BILLY
	applymovement LOCALID_WESTVILLE_BILLY, MossdeepCity_Gym_Movement_BillyComesHome
	waitmovement LOCALID_WESTVILLE_BILLY
	copyobjectxytoperm LOCALID_WESTVILLE_TOMMY
	copyobjectxytoperm LOCALID_WESTVILLE_BILLY
	msgbox MossdeepCity_Gym_Text_TwinsComeHome, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WESTVILLE_SCARLET, MossdeepCity_Gym_Movement_ScarletSeesTwins
	waitmovement 0
	msgbox MossdeepCity_Gym_Text_ScarletStillHere, MSGBOX_DEFAULT
	msgbox MossdeepCity_Gym_Text_TommyGivesSneakers, MSGBOX_DEFAULT
	return

MossdeepCity_Gym_Movement_TommyComesHome:
	walk_faster_up
	walk_faster_right
	walk_faster_right
	walk_in_place_faster_up
	step_end

MossdeepCity_Gym_Movement_BillyComesHome:
	walk_fast_up
	walk_fast_right
	walk_in_place_faster_up
	step_end

MossdeepCity_Gym_Movement_ScarletSeesTwins:
	walk_in_place_faster_left
	emote_exclamation_mark
	delay_16
	delay_16
	step_end

MossdeepCity_Gym_EventScript_ScarletPostBattle::
	goto_if_unset FLAG_RECEIVED_TM_CALM_MIND, MossdeepCity_Gym_EventScript_GiveCalmMind2
	msgbox MossdeepCity_Gym_Text_ScarletPostBattle, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Gym_EventScript_Tommy::
	msgbox MossdeepCity_Gym_Text_Tommy, MSGBOX_NPC
	end

MossdeepCity_Gym_EventScript_Billy::
	msgbox MossdeepCity_Gym_Text_Billy, MSGBOX_NPC
	end

MossdeepCity_Gym_EventScript_GiveCalmMind2::
	giveitem ITEM_TM_CALM_MIND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox MossdeepCity_Gym_Text_ExplainCalmMind, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_CALM_MIND
	release
	end

MossdeepCity_Gym_EventScript_GiveCalmMind::
	giveitem ITEM_TM_CALM_MIND
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox MossdeepCity_Gym_Text_ExplainCalmMind, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_CALM_MIND
	return

@ The twins run past you after your first and second trainer battles.
@ Where they run depends on which room of the gym you are in.
MossdeepCity_Gym_EventScript_AfterTrainer::
	goto_if_ge VAR_WESTVILLE_TWINS_STATE, 2, MossdeepCity_Gym_EventScript_AfterTrainerEnd
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_AfterTrainerEnd
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	delay 16
	playse SE_FLEE
	call MossdeepCity_Gym_EventScript_TwinsRun
	addvar VAR_WESTVILLE_TWINS_STATE, 1
	call_if_eq VAR_WESTVILLE_TWINS_STATE, 1, MossdeepCity_Gym_EventScript_TwinsFirstTime
	call_if_eq VAR_WESTVILLE_TWINS_STATE, 2, MossdeepCity_Gym_EventScript_TwinsSecondTime
MossdeepCity_Gym_EventScript_AfterTrainerEnd::
	releaseall
	end

MossdeepCity_Gym_EventScript_TwinsFirstTime::
	msgbox MossdeepCity_Gym_Text_TwinsFirstTime, MSGBOX_DEFAULT
	return

MossdeepCity_Gym_EventScript_TwinsSecondTime::
	msgbox MossdeepCity_Gym_Text_TwinsSecondTime, MSGBOX_DEFAULT
	return

MossdeepCity_Gym_EventScript_TwinsRun::
	goto_if_ge VAR_0x8004, 20, MossdeepCity_Gym_EventScript_TwinsRunLastRoom
	goto_if_ge VAR_0x8005, 28, MossdeepCity_Gym_EventScript_TwinsRunFirstRoom
	goto_if_ge VAR_0x8005, 17, MossdeepCity_Gym_EventScript_TwinsRunSecondRoom
	setobjectxyperm LOCALID_WESTVILLE_TOMMY, 4, 4
	setobjectxyperm LOCALID_WESTVILLE_BILLY, 4, 4
	addobject LOCALID_WESTVILLE_TOMMY
	applymovement LOCALID_WESTVILLE_TOMMY, MossdeepCity_Gym_Movement_TommyRunsDown
	delay 14
	addobject LOCALID_WESTVILLE_BILLY
	applymovement LOCALID_WESTVILLE_BILLY, MossdeepCity_Gym_Movement_BillyRunsDown
	goto MossdeepCity_Gym_EventScript_TwinsAreGone

MossdeepCity_Gym_EventScript_TwinsRunFirstRoom::
	setobjectxyperm LOCALID_WESTVILLE_TOMMY, 9, 32
	setobjectxyperm LOCALID_WESTVILLE_BILLY, 9, 32
	addobject LOCALID_WESTVILLE_TOMMY
	applymovement LOCALID_WESTVILLE_TOMMY, MossdeepCity_Gym_Movement_TommyRunsLeft
	delay 14
	addobject LOCALID_WESTVILLE_BILLY
	applymovement LOCALID_WESTVILLE_BILLY, MossdeepCity_Gym_Movement_BillyRunsLeft
	goto MossdeepCity_Gym_EventScript_TwinsAreGone

MossdeepCity_Gym_EventScript_TwinsRunSecondRoom::
	goto_if_eq VAR_0x8005, 20, MossdeepCity_Gym_EventScript_TwinsRunSecondRoomBelow
	setobjectxyperm LOCALID_WESTVILLE_TOMMY, 8, 18
	setobjectxyperm LOCALID_WESTVILLE_BILLY, 8, 18
	addobject LOCALID_WESTVILLE_TOMMY
	applymovement LOCALID_WESTVILLE_TOMMY, MossdeepCity_Gym_Movement_TommyRunsAroundCorner
	delay 14
	addobject LOCALID_WESTVILLE_BILLY
	applymovement LOCALID_WESTVILLE_BILLY, MossdeepCity_Gym_Movement_BillyRunsAroundCorner
	goto MossdeepCity_Gym_EventScript_TwinsAreGone

MossdeepCity_Gym_EventScript_TwinsRunSecondRoomBelow::
	setobjectxyperm LOCALID_WESTVILLE_TOMMY, 5, 22
	setobjectxyperm LOCALID_WESTVILLE_BILLY, 5, 22
	addobject LOCALID_WESTVILLE_TOMMY
	applymovement LOCALID_WESTVILLE_TOMMY, MossdeepCity_Gym_Movement_TommyRunsLeftShort
	delay 14
	addobject LOCALID_WESTVILLE_BILLY
	applymovement LOCALID_WESTVILLE_BILLY, MossdeepCity_Gym_Movement_BillyRunsLeftShort
	goto MossdeepCity_Gym_EventScript_TwinsAreGone

MossdeepCity_Gym_EventScript_TwinsRunLastRoom::
	goto_if_eq VAR_0x8005, 24, MossdeepCity_Gym_EventScript_TwinsRunLastRoomHall
	setobjectxyperm LOCALID_WESTVILLE_TOMMY, 24, 24
	setobjectxyperm LOCALID_WESTVILLE_BILLY, 24, 24
	addobject LOCALID_WESTVILLE_TOMMY
	applymovement LOCALID_WESTVILLE_TOMMY, MossdeepCity_Gym_Movement_TommyRunsLeftShort
	delay 14
	addobject LOCALID_WESTVILLE_BILLY
	applymovement LOCALID_WESTVILLE_BILLY, MossdeepCity_Gym_Movement_BillyRunsLeftShort
	goto MossdeepCity_Gym_EventScript_TwinsAreGone

MossdeepCity_Gym_EventScript_TwinsRunLastRoomHall::
	setobjectxyperm LOCALID_WESTVILLE_TOMMY, 24, 25
	setobjectxyperm LOCALID_WESTVILLE_BILLY, 24, 25
	addobject LOCALID_WESTVILLE_TOMMY
	applymovement LOCALID_WESTVILLE_TOMMY, MossdeepCity_Gym_Movement_TommyRunsDown
	delay 14
	addobject LOCALID_WESTVILLE_BILLY
	applymovement LOCALID_WESTVILLE_BILLY, MossdeepCity_Gym_Movement_BillyRunsDown
MossdeepCity_Gym_EventScript_TwinsAreGone::
	waitmovement LOCALID_WESTVILLE_TOMMY
	waitmovement LOCALID_WESTVILLE_BILLY
	removeobject LOCALID_WESTVILLE_TOMMY
	removeobject LOCALID_WESTVILLE_BILLY
	delay 30
	return

MossdeepCity_Gym_Movement_TommyRunsLeft:
	walk_faster_left
	walk_faster_left
MossdeepCity_Gym_Movement_TommyRunsLeftShort:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	set_invisible
	step_end

MossdeepCity_Gym_Movement_BillyRunsLeft:
	walk_fast_left
	walk_fast_left
MossdeepCity_Gym_Movement_BillyRunsLeftShort:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	set_invisible
	step_end

MossdeepCity_Gym_Movement_TommyRunsDown:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	set_invisible
	step_end

MossdeepCity_Gym_Movement_BillyRunsDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	set_invisible
	step_end

MossdeepCity_Gym_Movement_TommyRunsAroundCorner:
	walk_faster_down
	walk_faster_down
	walk_faster_left
	walk_faster_left
	set_invisible
	step_end

MossdeepCity_Gym_Movement_BillyRunsAroundCorner:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	set_invisible
	step_end

@ All the below switch scripts are leftover from RS and are functionally unused
MossdeepCity_Gym_EventScript_Switch1::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_1, MossdeepCity_Gym_EventScript_ClearSwitch1
	setflag FLAG_MOSSDEEP_GYM_SWITCH_1
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed::
	special DrawWholeMapView
	playse SE_CLICK
	releaseall
	end

MossdeepCity_Gym_EventScript_ClearSwitch1::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_1
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 5, 5, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 2, 7, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch2::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_2, MossdeepCity_Gym_EventScript_ClearSwitch2
	setflag FLAG_MOSSDEEP_GYM_SWITCH_2
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch2::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_2
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 8, 14, METATILE_RSMossdeepGym_RedArrow_Down, FALSE
	setmetatile 8, 10, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch3::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_3, MossdeepCity_Gym_EventScript_ClearSwitch3
	setflag FLAG_MOSSDEEP_GYM_SWITCH_3
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Left, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch3::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_3
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 15, 17, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 17, 15, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_Switch4::
	lockall
	goto_if_set FLAG_MOSSDEEP_GYM_SWITCH_4, MossdeepCity_Gym_EventScript_ClearSwitch4
	setflag FLAG_MOSSDEEP_GYM_SWITCH_4
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Up, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Down, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_ClearSwitch4::
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_4
	applymovement LOCALID_PLAYER, MossdeepCity_Gym_Movement_WaitAfterSwitchUse
	waitmovement 0
	setmetatile 1, 23, METATILE_RSMossdeepGym_RedArrow_Right, FALSE
	setmetatile 5, 24, METATILE_RSMossdeepGym_Switch_Up, TRUE
	goto MossdeepCity_Gym_EventScript_DrawMapAfterSwitchUsed
	end

MossdeepCity_Gym_EventScript_WarpToEntrance::
	lockall
	warpmossdeepgym MAP_MOSSDEEP_CITY_GYM, 7, 30
	waitstate
	releaseall
	end

MossdeepCity_Gym_EventScript_Preston::
	trainerbattle_single TRAINER_PRESTON, MossdeepCity_Gym_Text_PrestonIntro, MossdeepCity_Gym_Text_PrestonDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_PrestonPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Virgil::
	trainerbattle_single TRAINER_VIRGIL, MossdeepCity_Gym_Text_VirgilIntro, MossdeepCity_Gym_Text_VirgilDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_VirgilPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Blake::
	trainerbattle_single TRAINER_BLAKE, MossdeepCity_Gym_Text_BlakeIntro, MossdeepCity_Gym_Text_BlakeDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_BlakePostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Hannah::
	trainerbattle_single TRAINER_HANNAH, MossdeepCity_Gym_Text_HannahIntro, MossdeepCity_Gym_Text_HannahDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_HannahPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Samantha::
	trainerbattle_single TRAINER_SAMANTHA, MossdeepCity_Gym_Text_SamanthaIntro, MossdeepCity_Gym_Text_SamanthaDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_SamanthaPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Maura::
	trainerbattle_single TRAINER_MAURA, MossdeepCity_Gym_Text_MauraIntro, MossdeepCity_Gym_Text_MauraDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_MauraPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Sylvia::
	trainerbattle_single TRAINER_SYLVIA, MossdeepCity_Gym_Text_SylviaIntro, MossdeepCity_Gym_Text_SylviaDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_SylviaPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Nate::
	trainerbattle_single TRAINER_NATE, MossdeepCity_Gym_Text_NateIntro, MossdeepCity_Gym_Text_NateDefeat
	msgbox MossdeepCity_Gym_Text_NatePostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Macey::
	trainerbattle_single TRAINER_MACEY, MossdeepCity_Gym_Text_MaceyIntro, MossdeepCity_Gym_Text_MaceyDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_MaceyPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Clifford::
	trainerbattle_single TRAINER_CLIFFORD, MossdeepCity_Gym_Text_CliffordIntro, MossdeepCity_Gym_Text_CliffordDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_CliffordPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Nicholas::
	trainerbattle_single TRAINER_NICHOLAS, MossdeepCity_Gym_Text_NicholasIntro, MossdeepCity_Gym_Text_NicholasDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_NicholasPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_Kathleen::
	trainerbattle_single TRAINER_KATHLEEN, MossdeepCity_Gym_Text_KathleenIntro, MossdeepCity_Gym_Text_KathleenDefeat, MossdeepCity_Gym_EventScript_AfterTrainer
	msgbox MossdeepCity_Gym_Text_KathleenPostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_MOSSDEEP_GYM, MossdeepCity_Gym_EventScript_GymGuidePostVictory
	msgbox MossdeepCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Gym_EventScript_GymGuidePostVictory::
	msgbox MossdeepCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

@ Leftover from RS, functionally unused
MossdeepCity_Gym_Movement_WaitAfterSwitchUse:
	delay_16
	delay_16
	step_end

MossdeepCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_GymStatueCertified
	goto MossdeepCity_Gym_EventScript_GymStatue
	end

MossdeepCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Gym_EventScript_GymStatueCertified
	goto MossdeepCity_Gym_EventScript_GymStatue
	end

MossdeepCity_Gym_EventScript_GymStatueCertified::
	msgbox MossdeepCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_Gym_EventScript_GymStatue::
	msgbox MossdeepCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_Gym_EventScript_YellowFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 0
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_BlueFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 1
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_GreenFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 2
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_PurpleFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 3
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_EventScript_RedFloorSwitch::
	playse SE_SWITCH
	waitse
	playse SE_REPEL
	initrotatingtilepuzzle FALSE
	moverotatingtileobjects 4
	waitmovement 0
	turnrotatingtileobjects
	waitmovement 0
	freerotatingtilepuzzle
	end

MossdeepCity_Gym_Text_GymGuideAdvice:
	.string "Yo, how's it going, CHAMPION-bound\n"
	.string "{PLAYER}?\p"
	.string "Is it just me, or did my shirt use to\n"
	.string "have a color?\p"
	.string "Anyway! SCARLET uses PSYCHIC-type\n"
	.string "POKéMON. BUG, GHOST and DARK moves\l"
	.string "hurt most of them.\p"
	.string "Her first POKéMON covers the floor in\n"
	.string "PSYCHIC TERRAIN. PSYCHIC moves hit\l"
	.string "harder, and moves that always go first\l"
	.string "won't work.\p"
	.string "And watch those colored tiles. Step on\n"
	.string "a switch and everybody on that color\l"
	.string "gets moved around!$"

MossdeepCity_Gym_Text_GymGuidePostVictory:
	.string "Whoa! My pants are BLUE?\p"
	.string "{PLAYER}, you didn't just win a TROPHY,\n"
	.string "you fixed the picture!$"

MossdeepCity_Gym_Text_PrestonIntro:
	.string "Honey, I'm home!\p"
	.string "…You're not Honey.$"

MossdeepCity_Gym_Text_PrestonDefeat:
	.string "What a day at the office!$"

MossdeepCity_Gym_Text_PrestonPostBattle:
	.string "I walk through that door and say “Honey,\n"
	.string "I'm home” forty times a day.\p"
	.string "I don't have a wife. I'm not sure I have\n"
	.string "a home.$"

MossdeepCity_Gym_Text_VirgilIntro:
	.string "Special delivery! It's a battle, and\n"
	.string "it's addressed to you!$"

MossdeepCity_Gym_Text_VirgilDefeat:
	.string "Return to sender!$"

MossdeepCity_Gym_Text_VirgilPostBattle:
	.string "I deliver the same letter to the same\n"
	.string "house every morning.\p"
	.string "I opened it once. It said “Is anybody\n"
	.string "out there?”\p"
	.string "Oh well! Rain or shine!$"

MossdeepCity_Gym_Text_BlakeIntro:
	.string "For my next trick, this POKé BALL will\n"
	.string "float in the air! Behold!\p"
	.string "… … … … … …\p"
	.string "Please don't look at the string.$"

MossdeepCity_Gym_Text_BlakeDefeat:
	.string "And now my chances of winning have\n"
	.string "vanished!$"

MossdeepCity_Gym_Text_BlakePostBattle:
	.string "It's not a string. It's a… magic hair.\p"
	.string "A very long magic hair.$"

MossdeepCity_Gym_Text_HannahIntro:
	.string "I'm head of the neighborhood committee,\n"
	.string "and nobody on this street loses to a\l"
	.string "stranger!\p"
	.string "It's for the children!$"

MossdeepCity_Gym_Text_HannahDefeat:
	.string "For… the children…$"

MossdeepCity_Gym_Text_HannahPostBattle:
	.string "Why does everybody keep saying that?\n"
	.string "There are only two children in this\l"
	.string "whole town.$"

MossdeepCity_Gym_Text_SamanthaIntro:
	.string "When I wiggle my nose, the whole room\n"
	.string "spins around!\p"
	.string "Watch closely. Wiggle, wiggle!$"

MossdeepCity_Gym_Text_SamanthaDefeat:
	.string "Achoo!$"

MossdeepCity_Gym_Text_SamanthaPostBattle:
	.string "All right, all right. It's the switches\n"
	.string "on the floor that do it.$"

MossdeepCity_Gym_Text_MauraIntro:
	.string "We'll be right back after this message!\p"
	.string "Are you tired? Are you losing battles?\n"
	.string "Then you haven't tried… ME!$"

MossdeepCity_Gym_Text_MauraDefeat:
	.string "Side effects may include losing!$"

MossdeepCity_Gym_Text_MauraPostBattle:
	.string "Every commercial is about something\n"
	.string "SCARLET wishes had never happened.\p"
	.string "Didn't you notice?$"

MossdeepCity_Gym_Text_SylviaIntro:
	.string "Yoo-hoo! It's only me, AGNES, your nosy\n"
	.string "next-door neighbor!\p"
	.string "Could I borrow a cup of sugar, dear?\n"
	.string "And your POKéMON?$"

MossdeepCity_Gym_Text_SylviaDefeat:
	.string "Oh, you are GOOD!$"

MossdeepCity_Gym_Text_SylviaPostBattle:
	.string "Nothing happens on this street without\n"
	.string "me knowing, dear.\p"
	.string "AGNES winks. She isn't winking at you.\n"
	.string "She's winking at the wall.$"

MossdeepCity_Gym_Text_NateIntro:
	.string "Hohoho! I'm the boss, and I was promised\n"
	.string "DINNER at eight o'clock sharp!\p"
	.string "Four courses, or you're fired!$"

MossdeepCity_Gym_Text_NateDefeat:
	.string "And not even a dessert!$"

MossdeepCity_Gym_Text_NatePostBattle:
	.string "I've been coming to dinner every night\n"
	.string "for weeks. Nobody ever brings the food.\p"
	.string "I'm so hungry.$"

MossdeepCity_Gym_Text_KathleenIntro:
	.string "Ha! Ha ha ha! Ha ha ha ha!\p"
	.string "What? Somebody has to be the audience!$"

MossdeepCity_Gym_Text_KathleenDefeat:
	.string "Awwwwwwwww!$"

MossdeepCity_Gym_Text_KathleenPostBattle:
	.string "I laugh, I clap, and I go “Awwww” when\n"
	.string "somebody hugs.\p"
	.string "It's a living.$"

MossdeepCity_Gym_Text_CliffordIntro:
	.string "In MY day, pictures didn't even have\n"
	.string "sound! You had to read everything in\l"
	.string "little boxes!\p"
	.string "…Wait a minute.$"

MossdeepCity_Gym_Text_CliffordDefeat:
	.string "The end!$"

MossdeepCity_Gym_Text_CliffordPostBattle:
	.string "Black and white, and little boxes with\n"
	.string "words in them.\p"
	.string "You know, I think I like it this way.$"

MossdeepCity_Gym_Text_MaceyIntro:
	.string "I only have one scene in this episode,\n"
	.string "and I'm going to make it count!$"

MossdeepCity_Gym_Text_MaceyDefeat:
	.string "Was that my big moment?$"

MossdeepCity_Gym_Text_MaceyPostBattle:
	.string "They never told me my character's name.\p"
	.string "I've been “GIRL BY THE DOOR” for weeks.$"

MossdeepCity_Gym_Text_NicholasIntro:
	.string "Cut! CUT!\n"
	.string "You're standing on the wrong mark!\p"
	.string "Let's take it again, and this time you\n"
	.string "LOSE. Places, everybody!$"

MossdeepCity_Gym_Text_NicholasDefeat:
	.string "And… scene.$"

MossdeepCity_Gym_Text_NicholasPostBattle:
	.string "I looked at the next page of the script.\p"
	.string "It's blank. It's been blank ever since\n"
	.string "you walked in.$"

MossdeepCity_Gym_Text_ScarletDinner:
	.string "SCARLET: Boys? Is that you? Wash your\n"
	.string "hands! Dinner is almost…\p"
	.string "Oh. A guest star.\p"
	.string "Come in, come in! My husband will be\n"
	.string "home any second now. He's never late.$"

MossdeepCity_Gym_Text_HusbandAppears:
	.string "A man flickers into the room.\p"
	.string "In a town of black and white, he is\n"
	.string "the only one in full color.$"

MossdeepCity_Gym_Text_HusbandHelpHer:
	.string "???: …She can't hear me anymore.\p"
	.string "???: You there. You don't belong in\n"
	.string "this show, do you?\p"
	.string "Then please…\n"
	.string "Help my wife wake up.$"

MossdeepCity_Gym_Text_ScarletNobodyThere:
	.string "SCARLET: …Did you say something?\p"
	.string "{NARRATOR}There's nobody there. There has never\n"
	.string "been anybody there.\p"
	.string "… … … … … …\p"
	.string "Where were we?$"

MossdeepCity_Gym_Text_ScarletIntro:
	.string "SCARLET: Welcome to my show!\p"
	.string "I'm the star, I'm the director, and I'm\n"
	.string "the LEADER of WESTVILLE.\p"
	.string "Every episode ends happily here.\n"
	.string "That's how I write them.\p"
	.string "But you keep walking off the set and\n"
	.string "asking questions that aren't in the\l"
	.string "script.\p"
	.string "I can't have that. So this week, a very\n"
	.string "special battle episode!$"

MossdeepCity_Gym_Text_GymRule:
	.string "SCARLET: One rule on my set! I cast\n"
	.string "five POKéMON, so you cast five too.\l"
	.string "Pick your stars!$"

MossdeepCity_Gym_Text_ScarletDefeat:
	.string "SCARLET: No, no, no…\n"
	.string "This isn't how the episode ends!$"

MossdeepCity_Gym_Text_ScarletLetsGo:
	.string "SCARLET: Stop. Please.\p"
	.string "If the show ends, then he…\p"
	.string "… … … … … …\p"
	.string "I know.\n"
	.string "I think I always knew.\p"
	.string "Goodbye, my love.$"

MossdeepCity_Gym_Text_ColorsAreBack:
	.string "SCARLET: It's so bright.\p"
	.string "I had forgotten my own sleeves were\n"
	.string "red.$"

MossdeepCity_Gym_Text_ScarletTellsAboutIvory:
	.string "SCARLET: {PLAYER}, listen to me. I lost\n"
	.string "somebody, and I couldn't stand it.\p"
	.string "Then a man came. Pale face, long\n"
	.string "fingers, a very soft voice.\p"
	.string "He said he could make the hurt stop.\n"
	.string "He only had to open one little door in\l"
	.string "my head.\p"
	.string "His name is IVORY. He's with the BLACK\n"
	.string "HAND.\p"
	.string "While the whole town was busy acting in\n"
	.string "my show, nobody saw them walk into the\l"
	.string "SPACE CENTER.\p"
	.string "He had a boy with him. The boy never\n"
	.string "blinked. IVORY wiped his mind again\l"
	.string "and again.\p"
	.string "And every time, the boy whispered the\n"
	.string "same name.\p"
	.string "It was yours.\p"
	.string "… … … … … …\p"
	.string "JAMES. That's your friend, isn't it?$"

MossdeepCity_Gym_Text_TwinsComeHome:
	.string "TOMMY: MOM! MOM! The sky is BLUE!\p"
	.string "BILLY: And my shirt is RED!\n"
	.string "Did you know my shirt was red?$"

MossdeepCity_Gym_Text_ScarletStillHere:
	.string "SCARLET: Boys? You're… You're still\n"
	.string "here?\p"
	.string "BILLY: Where else would we be?\p"
	.string "SCARLET: I thought I had made you up,\n"
	.string "too.\p"
	.string "TOMMY: You can't make up somebody this\n"
	.string "fast, MOM.\p"
	.string "{NARRATOR}SCARLET is crying, but she can't stop\n"
	.string "smiling.$"

MossdeepCity_Gym_Text_TommyGivesSneakers:
	.string "TOMMY: Hey, you're the one who beat MOM!\n"
	.string "NOBODY beats MOM!\p"
	.string "You can have my old sneakers. They're\n"
	.string "way too small for you, but a POKéMON\l"
	.string "can hold them!$"

MossdeepCity_Gym_Text_ReceivedSneakers:
	.string "{PLAYER} won the TROPHY of SCARLET,\n"
	.string "TOMMY's SNEAKERS!$"

MossdeepCity_Gym_Text_ExplainSneakers:
	.string "BILLY: They're lucky! A POKéMON that\n"
	.string "holds them moves first about three\l"
	.string "times out of ten.\p"
	.string "TOMMY: They're not lucky. They're FAST.$"

MossdeepCity_Gym_Text_ExplainCalmMind:
	.string "SCARLET: That's CALM MIND. It raises\n"
	.string "SP. ATK and SP. DEF together.\p"
	.string "I could have used some of that myself.$"

MossdeepCity_Gym_Text_ScarletMeetMeThere:
	.string "SCARLET: The SPACE CENTER is on the east\n"
	.string "side of town. I'll get everybody home\l"
	.string "safe, then I'll meet you inside.\p"
	.string "IVORY went into my head. Let's see how\n"
	.string "he likes it when I go into his.$"

MossdeepCity_Gym_Text_ScarletPostBattle:
	.string "SCARLET: The town forgave me. I'm still\n"
	.string "working on forgiving myself.\p"
	.string "When you get to EISEN CITY, you'll meet\n"
	.string "the last LEADER, MAGNUS.\p"
	.string "He's my father. We haven't spoken in\n"
	.string "years.\p"
	.string "Tell him I'm awake now. And tell him\n"
	.string "he has two grandsons who break\l"
	.string "everything they touch.$"

MossdeepCity_Gym_Text_Tommy:
	.string "TOMMY: I ran around the whole island\n"
	.string "before you finished saying hi!$"

MossdeepCity_Gym_Text_Billy:
	.string "BILLY: I can make things float if I say\n"
	.string "it three times.\p"
	.string "Float, float, float… See? It moved!\n"
	.string "Kind of!$"

MossdeepCity_Gym_Text_TwinsFirstTime:
	.string "“TOMMY! No fair! You're not allowed to\n"
	.string "use your powers in the house!”\p"
	.string "“You're just slow, BILLY!”\p"
	.string "Somewhere, an audience laughs.\n"
	.string "…What audience?$"

MossdeepCity_Gym_Text_TwinsSecondTime:
	.string "“Hurry up, BILLY! If MOM finds out\n"
	.string "we're up, we're grounded for a year!”\p"
	.string "“They saw us! Hey, you! You never saw\n"
	.string "us, okay?”\p"
	.string "The audience says “Awwww.”\n"
	.string "There is still no audience.$"

MossdeepCity_Gym_Text_GymStatue:
	.string "SCARLET's HIDEOUT$"

MossdeepCity_Gym_Text_GymStatueCertified:
	.string "SCARLET's HIDEOUT\p"
	.string "SCARLET'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"
