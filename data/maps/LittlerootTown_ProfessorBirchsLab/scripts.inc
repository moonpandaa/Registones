LittlerootTown_ProfessorBirchsLab_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LittlerootTown_ProfessorBirchsLab_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_ProfessorBirchsLab_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, LittlerootTown_ProfessorBirchsLab_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_ProfessorBirchsLab_OnFrame
	.byte 0

	@ State descriptions for VAR_DEX_UPGRADE_JOHTO_STARTER_STATE
	@ 1: Beat Elite Four, Dex upgrade ready
	@ 2: Received National Dex
	@ 3: Left lab after receiving National Dex
	@ 4: Entered lab after catching all Hoenn mons
	@ 5: Birch told player to choose Johto starter
	@ 6: Chose Johto starter

	@ State descriptions for VAR_BIRCH_LAB_STATE
	@ 1: Never occurs
	@ 2: Chose starter
	@ 3: Received starter in lab
	@ 4: Defeated rival on Route 103
	@ 5: Received pokedex

LittlerootTown_ProfessorBirchsLab_OnLoad:
	goto_if_eq VAR_POST_GAME_SCENE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_ReadyForTheFloor
	call_if_ge VAR_POST_GAME_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_HatchIsOpen
	end

@ Only the floor for now. JAMES opens it
LittlerootTown_ProfessorBirchsLab_EventScript_ReadyForTheFloor::
	end

LittlerootTown_ProfessorBirchsLab_EventScript_HatchIsOpen::
	setmetatile 10, 8, METATILE_Lab_Hatch, FALSE
	return

LittlerootTown_ProfessorBirchsLab_OnTransition:
	@ TEMP_12 the visitor, 13 the mask, 14 the gauntlet, 15 to 1A the six REGIS, 1B the gym guide, 1C FRANKLIN
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	setflag FLAG_TEMP_1C
	special LeaveCompanionBehind
	call Conqueror_EventScript_SetUpLab
	setflag FLAG_TEMP_6
	setflag FLAG_TEMP_7
	setflag FLAG_TEMP_8
	goto_if_eq VAR_AFTER_CREDITS, 1, LittlerootTown_ProfessorBirchsLab_EventScript_NobodyHome
	call_if_set FLAG_DINNER_DONE, DinnerAtLast_EventScript_PlaceFranklin
	call Common_EventScript_SetupRivalGfxId
	call ProfBirch_EventScript_UpdateLocation
	call LittlerootTown_ProfessorBirchsLab_EventScript_IsBruseAway
	call_if_ge VAR_POST_GAME_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_GauntletOnTheDesk
	goto_if_eq VAR_POST_GAME_STATE, 27, Conqueror_EventScript_SetUpLabPeople
	goto_if_eq VAR_POST_GAME_STATE, 29, Victor_EventScript_SetUpLab
	goto_if_eq VAR_POST_GAME_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetUpAllSix
	goto_if_eq VAR_POST_GAME_SCENE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_SetUpTheFloor
	goto_if_eq VAR_POST_GAME_STATE, 7, LittlerootTown_ProfessorBirchsLab_EventScript_SetUpTheList
	call_if_ge VAR_POST_GAME_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_JamesWaits
	call_if_ge VAR_POST_GAME_STATE, 30, Victor_EventScript_SetUpLabAfter
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_SetAfterJohtoStarterLayout
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_CheckReadyForJohtoStarter
	end

LittlerootTown_ProfessorBirchsLab_EventScript_NobodyHome::
	setflag FLAG_TEMP_11
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CYNDAQUIL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_TOTODILE
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CHIKORITA
	clearflag FLAG_TEMP_13
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CheckReadyForJohtoStarter::
	specialvar VAR_RESULT, HasAllHoennMons
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ProfessorBirchsLab_EventScript_SetReadyForJohtoStarter
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_WANDER_UP_AND_DOWN
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 10
	call_if_ge VAR_POST_GAME_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_JamesWaits
	call_if_ge VAR_POST_GAME_STATE, 30, Victor_EventScript_SetUpLabAfter
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetReadyForJohtoStarter::
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4
	goto LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout

LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout::
	setmaplayoutindex LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_WITH_TABLE
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetAfterJohtoStarterLayout::
	setmaplayoutindex LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_WITH_TABLE
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_WANDER_UP_AND_DOWN
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 10
	call_if_ge VAR_POST_GAME_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_JamesWaits
	call_if_ge VAR_POST_GAME_STATE, 30, Victor_EventScript_SetUpLabAfter
	end

LittlerootTown_ProfessorBirchsLab_OnWarp:
	map_script_2 VAR_AFTER_CREDITS, 1, LittlerootTown_ProfessorBirchsLab_EventScript_NothingYet
	map_script_2 VAR_POST_GAME_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter
	map_script_2 VAR_POST_GAME_SCENE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_FaceTheFloor
	map_script_2 VAR_POST_GAME_STATE, 7, LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter
	map_script_2 VAR_POST_GAME_STATE, 27, LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter
	map_script_2 VAR_BIRCH_LAB_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters
	.2byte 0

LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade::
	turnobject LOCALID_PLAYER, DIR_NORTH
	addobject LOCALID_BIRCHS_LAB_BIRCH
	addobject LOCALID_BIRCHS_LAB_RIVAL
	turnobject LOCALID_BIRCHS_LAB_RIVAL, DIR_NORTH
	setobjectxy LOCALID_BIRCHS_LAB_RIVAL, 5, 5
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	turnobject LOCALID_BIRCHS_LAB_AIDE, DIR_EAST
	setobjectxy LOCALID_BIRCHS_LAB_AIDE, 10, 10
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject::
	addobject LOCALID_BIRCHS_LAB_RIVAL
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters::
	addobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL
	addobject LOCALID_BIRCHS_LAB_TOTODILE_BALL
	addobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL
	addobject LOCALID_BIRCHS_LAB_RIVAL
	turnobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL, 8, 4
	turnobject LOCALID_BIRCHS_LAB_TOTODILE_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_TOTODILE_BALL, 9, 4
	turnobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_CHIKORITA_BALL, 10, 4
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	turnobject LOCALID_BIRCHS_LAB_RIVAL, DIR_EAST
	setobjectxy LOCALID_BIRCHS_LAB_RIVAL, 5, 5
	end

LittlerootTown_ProfessorBirchsLab_OnFrame:
	map_script_2 VAR_AFTER_CREDITS, 1, LittlerootTown_ProfessorBirchsLab_EventScript_NothingYet
	map_script_2 VAR_POST_GAME_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_AllSixInTheLab
	map_script_2 VAR_POST_GAME_SCENE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_LiftTheFloor
	map_script_2 VAR_POST_GAME_STATE, 7, LittlerootTown_ProfessorBirchsLab_EventScript_TheList
	map_script_2 VAR_POST_GAME_STATE, 27, Conqueror_EventScript_Grandson
	map_script_2 VAR_POST_GAME_STATE, 29, Victor_EventScript_NewBruse
	map_script_2 VAR_TEMP_5, 1, VictorsCastle_EventScript_LabFinished
	map_script_2 VAR_BIRCH_LAB_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_GiveStarterEvent
	map_script_2 VAR_BIRCH_LAB_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedexEvent
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_UpgradeToNationalDex
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_ChooseJohtoStarter
	.2byte 0

@ The starter is technically given prior to this on Route 101 by special ChooseStarter
@ This is just where the game tells you its yours and lets you nickname it
LittlerootTown_ProfessorBirchsLab_EventScript_GiveStarterEvent::
	lockall
	bufferleadmonspeciesname STR_VAR_1
	message LittlerootTown_ProfessorBirchsLab_Text_LikeYouToHavePokemon
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhyNotGiveNicknameToMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_NicknameStarter
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_NicknameStarter::
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MightBeGoodIdeaToGoSeeRival, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival::
	call Playtest_EventScript_BoostTeam
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GetRivalToTeachYou, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_ROUTE_101_BOY
	setvar VAR_BIRCH_LAB_STATE, 3
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_DontBeThatWay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedexEvent::
	lockall
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForPokedex
	waitmovement 0
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedex
	end

LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForPokedex:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_UpgradeToNationalDex::
	lockall
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OtherRegionsUpgradeToNational, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchRetrievePokedexes
	waitmovement 0
	delay 20
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayUpgradeComment
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanUpgradeComment
	playse SE_PC_ON
	waitse
	delay 20
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchReturnPokedex
	waitmovement 0
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OkayAllDone, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_PokedexUpgradedToNational
	waitmessage
	waitfanfare
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhereIsMyMask, MSGBOX_DEFAULT
	closemessage
	call LittlerootTown_ProfessorBirchsLab_EventScript_ShowHimTheGlove
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_RIVAL
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2
	setvar VAR_SCOTT_BF_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_BATTLE_FRONTIER
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayUpgradeComment::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayUpgradeSoCool, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanUpgradeComment::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanYouCanThankMe, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_Movement_BirchRetrievePokedexes:
	walk_left
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_right
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_BirchReturnPokedex:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_in_place_faster_down
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_ChooseJohtoStarter::
	lockall
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForJohtoStarter
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CompletedDexChoosePokemon, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForJohtoStarter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ Registones: DR. BRUSE is busy in SALEM CITY, EISEN CITY and the CAVE OF ORIGIN from gym 6 until the end of the story
LittlerootTown_ProfessorBirchsLab_EventScript_IsBruseAway::
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_set FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	setflag FLAG_TEMP_11
	return

LittlerootTown_ProfessorBirchsLab_EventScript_Aide::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 8, LittlerootTown_ProfessorBirchsLab_EventScript_BruseKeepsCalling
	goto_if_ge VAR_POST_GAME_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_BruseUpstairs
	goto_if_set FLAG_RECEIVED_REGIMON, Regimon_EventScript_AskBruse
	goto_if_ge VAR_BIRCH_LAB_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_AideReceivedStarter
	goto_if_set FLAG_BIRCH_AIDE_MET, LittlerootTown_ProfessorBirchsLab_EventScript_AideAlreadyMet
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchAwayOnFieldwork, MSGBOX_DEFAULT
	setflag FLAG_BIRCH_AIDE_MET
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AideAlreadyMet::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchIsntOneForDeskWork, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AideReceivedStarter::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchEnjoysRivalsHelpToo, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Cyndaquil::
	release
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_AlreadyChoseJohtoStarter
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	showmonpic SPECIES_CYNDAQUIL, 10, 3
	msgbox LittlerootTown_ProfessorBirchsLab_Text_YoullTakeCyndaquil, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_TakeYourTime
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GiveCyndaquil
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Totodile::
	release
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_AlreadyChoseJohtoStarter
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	showmonpic SPECIES_TOTODILE, 10, 3
	msgbox LittlerootTown_ProfessorBirchsLab_Text_YoullTakeTotodile, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_TakeYourTime
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GiveTotodile
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Chikorita::
	release
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_AlreadyChoseJohtoStarter
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	showmonpic SPECIES_CHIKORITA, 10, 3
	msgbox LittlerootTown_ProfessorBirchsLab_Text_YoullTakeChikorita, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_TakeYourTime
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GiveChikorita
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AlreadyChoseJohtoStarter::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BetterLeaveOthersAlone, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TakeYourTime::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_TakeYourTimeAllInvaluable, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GiveCyndaquil::
	bufferspeciesname STR_VAR_1, SPECIES_CYNDAQUIL
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CYNDAQUIL
	givemon SPECIES_CYNDAQUIL, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToPC
	hidemonpic
	goto Common_EventScript_NoMoreRoomForPokemon
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToParty::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToPC::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_CyndaquilTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_CyndaquilTransferredToPC
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CyndaquilTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GiveTotodile::
	bufferspeciesname STR_VAR_1, SPECIES_TOTODILE
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TOTODILE
	givemon SPECIES_TOTODILE, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToPC
	hidemonpic
	goto Common_EventScript_NoMoreRoomForPokemon
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToParty::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_TOTODILE_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToPC::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_TOTODILE_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_TotodileTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_TotodileTransferredToPC
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TotodileTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GiveChikorita::
	bufferspeciesname STR_VAR_1, SPECIES_CHIKORITA
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIKORITA
	givemon SPECIES_CHIKORITA, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToPC
	hidemonpic
	goto Common_EventScript_NoMoreRoomForPokemon
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToParty::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToPC::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ChikoritaTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ChikoritaTransferredToPC
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ChikoritaTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter::
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_ReceivedJohtoStarter
	waitmessage
	waitfanfare
	return

LittlerootTown_ProfessorBirchsLab_EventScript_Birch::
	lock
	goto_if_ge VAR_POST_GAME_STATE, 30, Victor_EventScript_LabRichards
	faceplayer
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_CanHaveAnyOneOfRarePokemon
	call DinnerAtLast_EventScript_TryDinner
	goto_if_ge VAR_POST_GAME_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_RichardsAfterTheStory
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_GrassyPatchWaiting
	goto_if_unset FLAG_HAS_MATCH_CALL, LittlerootTown_ProfessorBirchsLab_EventScript_TryRatePokedexOrRegister
	goto_if_unset FLAG_ENABLE_PROF_BIRCH_MATCH_CALL, EventScript_RegisterProfBirch
	goto LittlerootTown_ProfessorBirchsLab_EventScript_TryRatePokedexOrRegister
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CanHaveAnyOneOfRarePokemon::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CanHaveAnyOneOfRarePokemon, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GrassyPatchWaiting::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting2, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TryRatePokedexOrRegister::
	goto_if_unset FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_UNKNOWN_0x380, ProfBirch_EventScript_RatePokedexOrRegister
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, ProfBirch_EventScript_RatePokedexOrRegister
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, ProfBirch_EventScript_RatePokedexOrRegister
	goto_if_eq VAR_BIRCH_LAB_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_PokemonAwait
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchRivalGoneHome, MSGBOX_DEFAULT
	release
	end

EventScript_RegisterProfBirch::
	msgbox MatchCall_Text_BirchRegisterCall, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MatchCall_Text_RegisteredBirch, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_PROF_BIRCH_MATCH_CALL
	setvar VAR_REGISTER_BIRCH_STATE, 2
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedex::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_HeardYouBeatRivalTakePokedex, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PC_ON
	setvar VAR_0x8004, FALSE
	special ShowSignalMap
	delay 40
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ThisIsTitan, MSGBOX_DEFAULT
	closemessage
	delay 20
	call LittlerootTown_ProfessorBirchsLab_EventScript_LightTwoSignals
	call LittlerootTown_ProfessorBirchsLab_EventScript_LightTwoSignals
	call LittlerootTown_ProfessorBirchsLab_EventScript_LightTwoSignals
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SixSignals, MSGBOX_DEFAULT
	special RingLoudestSignal
	delay 60
	msgbox LittlerootTown_ProfessorBirchsLab_Text_TheLoudest, MSGBOX_DEFAULT
	closemessage
	special HideSignalMap
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SoYoureGoingRight, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 50
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ThreePeopleILove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ISeeSomethingInYou, MSGBOX_YESNO
	call_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_NotSure
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_JamesIsComing, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhereToGo, MSGBOX_DEFAULT
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ExplainPokedex, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, LittlerootTown_ProfessorBirchsLab_Movement_RivalApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayGivePokeBalls
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanGivePokeBalls
	setvar VAR_BIRCH_LAB_STATE, 5
	setflag FLAG_ADVENTURE_STARTED
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	setvar VAR_LITTLEROOT_TOWN_STATE, 3
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_LightTwoSignals::
	special LightNextSignal
	delay 24
	special LightNextSignal
	delay 24
	return

LittlerootTown_ProfessorBirchsLab_EventScript_NotSure::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_NotSure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_NotSure
	return

LittlerootTown_ProfessorBirchsLab_EventScript_MayGivePokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayGotPokedexTooTakeThese, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	call_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_MayNoRoomForPokeBalls
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CatchCutePokemonWithPokeBalls, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanGivePokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanGotPokedexTooTakeThese, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	call_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanNoRoomForPokeBalls
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CatchCoolPokemonWithPokeBalls, MSGBOX_DEFAULT
	setvar VAR_RESULT, 1
	return

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex::
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_ReceivedPokedex
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	@ Registones: wild Pokemon come from every generation, so the full dex is on from the start
	special EnableNationalPokedex
	setflag FLAG_UNUSED_0x021 @ Registones: DexNav (DN_FLAG_DEXNAV_GET) comes with the Pokedex
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BruseCandy, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BruseGearHint, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
	return

LittlerootTown_ProfessorBirchsLab_EventScript_PokemonAwait::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CountlessPokemonAwait, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayNoRoomForPokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanNoRoomForPokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_HeyYourBagsFull, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_Movement_RivalApproachPlayer:
	walk_down
	walk_in_place_faster_left
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_Machine::
	goto_if_ge VAR_POST_GAME_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_RegiTracker
	goto_if_set FLAG_RECEIVED_POKEDEX_FROM_BIRCH, LittlerootTown_ProfessorBirchsLab_EventScript_LookAtSignals
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_LookAtSignals::
	lockall
	playse SE_PC_ON
	setvar VAR_0x8004, TRUE
	specialvar VAR_RESULT, ShowSignalMap
	delay 30
	buffernumberstring STR_VAR_1, VAR_RESULT
	call_if_eq VAR_RESULT, 0, LittlerootTown_ProfessorBirchsLab_EventScript_NoSignals
	call_if_eq VAR_RESULT, 1, LittlerootTown_ProfessorBirchsLab_EventScript_OneSignal
	call_if_ge VAR_RESULT, 2, LittlerootTown_ProfessorBirchsLab_EventScript_ManySignals
	closemessage
	special HideSignalMap
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_NoSignals::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_NoSignals, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_OneSignal::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OneSignal, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_ManySignals::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ManySignals, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_Rival::
	lock
	goto_if_ge VAR_POST_GAME_STATE, 30, Victor_EventScript_LabJames
	faceplayer
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_RivalFuturePlans
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_RivalHaveYouGoneToBattleFrontier
	goto_if_ge VAR_POST_GAME_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_JamesAfterTheStory
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_RivalTakeBreakFromFieldwork
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayWhereShouldIGoNext
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanWhereShouldIGoNext
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayWhereShouldIGoNext::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayWhereShouldIGoNext, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanWhereShouldIGoNext::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanWhereShouldIGoNext, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_RivalFuturePlans::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayWhatNextImStayingHere
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanPreferCollectingSlowly
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayWhatNextImStayingHere::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayWhatNextImStayingHere, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanPreferCollectingSlowly:
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanPreferCollectingSlowly, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_RivalHaveYouGoneToBattleFrontier::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayHaveYouGoneToBattleFrontier
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanHaveYouGoneToBattleFrontier
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayHaveYouGoneToBattleFrontier::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayHaveYouGoneToBattleFrontier, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanHaveYouGoneToBattleFrontier::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanHaveYouGoneToBattleFrontier, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_RivalTakeBreakFromFieldwork::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayTakeBreakFromFieldwork
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanTakeBreakFromFieldwork
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayTakeBreakFromFieldwork::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayTakeBreakFromFieldwork, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanTakeBreakFromFieldwork::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanTakeBreakFromFieldwork, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_PC::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Bookshelf::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CrewPhoto::
	lockall
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CrewPhoto, MSGBOX_DEFAULT
	call_if_set FLAG_DINNER_DONE, DinnerAtLast_EventScript_TheNewPhoto
	goto_if_set FLAG_GOT_CREW_OUTFIT, LittlerootTown_ProfessorBirchsLab_EventScript_CrewPhotoEnd
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SpareSuit, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_GotCrewOutfit
	waitfanfare
	waitmessage
	setflag FLAG_GOT_CREW_OUTFIT
LittlerootTown_ProfessorBirchsLab_EventScript_CrewPhotoEnd::
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CrackedMask::
	goto_if_ge VAR_MT_VOR_STATE, 7, LittlerootTown_ProfessorBirchsLab_EventScript_MaskIsGone
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CrackedMask, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Book::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BookTooHardToRead, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ScottAboardSSTidalCall::
	lockall
	pokenavcall LittlerootTown_ProfessorBirchsLab_Text_ScottAboardSSTidalCall
	waitmessage
	clearflag FLAG_SCOTT_CALL_BATTLE_FRONTIER
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_Text_BirchAwayOnFieldwork:
	.string "DR. BRUSE: Oh! Hi there. I'm DR. BRUSE,\n"
	.string "DR. RICHARDS' assistant.\p"
	.string "He's out on fieldwork right now.\n"
	.string "He'll be back soon, I promise.\p"
	.string "Sorry the lab's such a mess.\n"
	.string "Our scanners keep picking up strange\l"
	.string "energy all over TITAN.\p"
	.string "Me? I study gamma rays.\n"
	.string "Nice, calm, relaxing work.\p"
	.string "I try to keep everything calm.\n"
	.string "Trust me, it's better that way.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchIsntOneForDeskWork:
	.string "DR. BRUSE: Don't mind the dents\n"
	.string "in the wall. Long story.\p"
	.string "…Okay, it's not that long.\n"
	.string "I just really don't like talking\l"
	.string "about it.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchEnjoysRivalsHelpToo:
	.string "DR. BRUSE: DR. RICHARDS is studying\n"
	.string "the strange energy waking up\l"
	.string "POKéMON all over TITAN.\p"
	.string "Take good care of your partner.\n"
	.string "And stay calm out there. I do.$"

LittlerootTown_ProfessorBirchsLab_Text_LikeYouToHavePokemon:
	.string "DR. RICHARDS: Come in! Mind the wires.\n"
	.string "And the books. And the other wires.\p"
	.string "For nine days, every wild POKéMON in\n"
	.string "TITAN has been like that ZIGZAGOON.\l"
	.string "Dizzy. Scared. Lost.\p"
	.string "The three in my BAG haven't slept\n"
	.string "either. They cried all night, every\l"
	.string "night.\p"
	.string "Then you picked up {STR_VAR_1}, and\n"
	.string "it went quiet. All by itself.\p"
	.string "I can't explain it. You have no idea\n"
	.string "how much I hate saying that.\p"
	.string "But I know what it looks like when a\n"
	.string "POKéMON makes up its mind. That one\l"
	.string "picked YOU.\p"
	.string "{NARRATOR}{PLAYER} received the {STR_VAR_1}!$"

LittlerootTown_ProfessorBirchsLab_Text_WhyNotGiveNicknameToMon:
	.string "DR. RICHARDS: While you're at it,\n"
	.string "why not nickname that {STR_VAR_1}?$"

LittlerootTown_ProfessorBirchsLab_Text_MightBeGoodIdeaToGoSeeRival:
	.string "DR. RICHARDS: There's something I have\n"
	.string "to show you. But JAMES should see it,\l"
	.string "too.\p"
	.string "He's on ROUTE 103 for me, counting how\n"
	.string "many POKéMON are confused.\p"
	.string "Would you go and get him?$"

LittlerootTown_ProfessorBirchsLab_Text_GetRivalToTeachYou:
	.string "DR. RICHARDS: Thank you!\p"
	.string "The wild ones out there will all be\n"
	.string "confused. Be kind. They're having a\l"
	.string "worse week than we are.$"

LittlerootTown_ProfessorBirchsLab_Text_DontBeThatWay:
	.string "DR. RICHARDS: I'd go myself, but I was\n"
	.string "just chased around a field by a\l"
	.string "ZIGZAGOON.\p"
	.string "I need to sit down. Please?$"

LittlerootTown_ProfessorBirchsLab_Text_BirchRivalGoneHome:
	.string "DR. RICHARDS: {RIVAL}?\n"
	.string "Gone home, I think.\p"
	.string "Or maybe he's scrabbling around\n"
	.string "in tall grass again somewhere…\p"
	.string "If you or your POKéMON get tired,\n"
	.string "you should get some rest at home.$"

LittlerootTown_ProfessorBirchsLab_Text_HeardYouBeatRivalTakePokedex:
	.string "DR. RICHARDS: You're back! Both of you,\n"
	.string "and nobody's been bitten.\p"
	.string "JAMES: I counted thirty-one confused\n"
	.string "POKéMON. Thirty-two, if you count me.\p"
	.string "DR. RICHARDS: Then it's getting worse.\n"
	.string "Look at this.$"

LittlerootTown_ProfessorBirchsLab_Text_ReceivedPokedex:
	.string "{PLAYER} received the POKéDEX!$"

LittlerootTown_ProfessorBirchsLab_Text_ExplainPokedex:
	.string "DR. RICHARDS: The POKéDEX is a\n"
	.string "high-tech tool that records\l"
	.string "any POKéMON you meet or catch.\p"
	.string "I upgraded it myself. It can track\n"
	.string "POKéMON from all over the world!\p"
	.string "I added a DEXNAV, too. Open it from\n"
	.string "the menu to see which POKéMON live\l"
	.string "in the area you're in.\p"
	.string "{RIVAL} carries one everywhere.\p"
	.string "Whenever he catches a rare POKéMON,\n"
	.string "he comes running to show me,\l"
	.string "even when I'm out on fieldwork.$"

LittlerootTown_ProfessorBirchsLab_Text_CountlessPokemonAwait:
	.string "DR. RICHARDS: The loudest signal is\n"
	.string "near OAKTOWN. Start with EXPO CITY,\l"
	.string "and get strong.\p"
	.string "And {PLAYER}? If it gets too strange\n"
	.string "out there, come home. Nobody will\l"
	.string "think less of you.$"

LittlerootTown_ProfessorBirchsLab_Text_MayGotPokedexTooTakeThese:
	.string "JAMES: And you'll need these. Don't\n"
	.string "throw them all at the first ZIGZAGOON\l"
	.string "you see.\p"
	.string "…I'm not saying I did that.$"

LittlerootTown_ProfessorBirchsLab_Text_CatchCutePokemonWithPokeBalls:
	.string "JAMES: I'll take the long way around\n"
	.string "and see how far this confused stuff\l"
	.string "goes.\p"
	.string "See you out there, hero!$"

LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull:
	.string "JAMES: Oh? Your BAG's full.$"

LittlerootTown_ProfessorBirchsLab_Text_MayWhereShouldIGoNext:
	.string "JAMES: I wonder where I should go look\n"
	.string "for POKéMON next?$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanGotPokedexTooTakeThese:
	.string "JAMES: And you'll need these. Don't\n"
	.string "throw them all at the first ZIGZAGOON\l"
	.string "you see.\p"
	.string "…I'm not saying I did that.$"

LittlerootTown_ProfessorBirchsLab_Text_CatchCoolPokemonWithPokeBalls:
	.string "JAMES: I'll take the long way around\n"
	.string "and see how far this confused stuff\l"
	.string "goes.\p"
	.string "See you out there, hero!$"

LittlerootTown_ProfessorBirchsLab_Text_HeyYourBagsFull:
	.string "JAMES: Hey, your BAG's full.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanWhereShouldIGoNext:
	.string "JAMES: Where should I look for\n"
	.string "POKéMON next…$"

LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine:
	.string "It's a serious-looking machine.\n"
	.string "The PROF must use this for research.$"

LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch:
	.string "It's a PC used for research.\n"
	.string "Better not mess around with it.$"

LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon:
	.string "It's crammed with books on POKéMON.$"

LittlerootTown_ProfessorBirchsLab_Text_CrewPhoto:
	.string "There's a framed photo between the\n"
	.string "books. Four people in blue suits,\l"
	.string "standing in front of a rocket.\p"
	.string "DR. RICHARDS is on the left, with a\n"
	.string "lot less grey in his hair.\p"
	.string "On the back, someone wrote: “Me,\n"
	.string "SUSAN, JONNY and BEN. Back in time\l"
	.string "for dinner!”$"

LittlerootTown_ProfessorBirchsLab_Text_SpareSuit:
	.string "A spare blue suit is folded up behind\n"
	.string "the frame. There's a note pinned to\l"
	.string "it.\p"
	.string "“{PLAYER}, take it. It never did fit\n"
	.string "JONNY. - R.”$"

LittlerootTown_ProfessorBirchsLab_Text_GotCrewOutfit:
	.string "{PLAYER} got the CREW outfit!$"

LittlerootTown_ProfessorBirchsLab_Text_CrackedMask:
	.string "A metal mask is hidden behind the\n"
	.string "books. It's cracked down the middle.\p"
	.string "It feels like it's looking at you.\p"
	.string "A tag on it says “V. Do not touch.”$"

LittlerootTown_ProfessorBirchsLab_Text_BookTooHardToRead:
	.string "It's a book that's too hard to read.$"

LittlerootTown_ProfessorBirchsLab_Text_OtherRegionsUpgradeToNational:
	.string "DR. RICHARDS: There you both are! Come\n"
	.string "in, come in.\p"
	.string "DR. RICHARDS: Mind the wires. I've been\n"
	.string "up all night. When something bothers\l"
	.string "me, I upgrade things.\p"
	.string "DR. RICHARDS: So now your POKéDEX has a\n"
	.string "NATIONAL Mode! Give them here, both of\l"
	.string "you.$"

LittlerootTown_ProfessorBirchsLab_Text_MayUpgradeSoCool:
	.string "JAMES: So I'm the second person in\n"
	.string "TITAN to get one?\p"
	.string "JAMES: …That's basically first.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanYouCanThankMe:
	.string "JAMES: So I'm the second person in\n"
	.string "TITAN to get one?\p"
	.string "JAMES: …That's basically first.$"

LittlerootTown_ProfessorBirchsLab_Text_OkayAllDone:
	.string "DR. RICHARDS: Okay, all done!$"

LittlerootTown_ProfessorBirchsLab_Text_PokedexUpgradedToNational:
	.string "{PLAYER}'s POKéDEX was upgraded\n"
	.string "to the NATIONAL Mode!$"

LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting2:
	.string "DR. RICHARDS: But listen.\n"
	.string "You've become the CHAMPION,\l"
	.string "but your POKéMON journey isn't over.\p"
	.string "There is no end to the road\n"
	.string "that is POKéMON.\p"
	.string "Somewhere, there is a grassy patch\n"
	.string "that's waiting for you!$"

LittlerootTown_ProfessorBirchsLab_Text_MayTakeBreakFromFieldwork:
	.string "JAMES: I think I'll take a short break\n"
	.string "from fieldwork.\p"
	.string "I think I'll help the PROF here for\n"
	.string "a while.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanTakeBreakFromFieldwork:
	.string "JAMES: For the time being,\n"
	.string "I'm taking a break from fieldwork.\p"
	.string "I'll be helping out the PROF here\n"
	.string "for a while.$"

LittlerootTown_ProfessorBirchsLab_Text_CompletedDexChoosePokemon:
	.string "DR. RICHARDS: Oh, {PLAYER}{KUN}!\n"
	.string "Let's have a look at your POKéDEX.\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Yes, there's no doubt about it.\p"
	.string "You really have completed the TITAN\n"
	.string "region's POKéDEX.\p"
	.string "That's more than just impressive.\p"
	.string "I have a gift for you.\p"
	.string "Consider it my show of appreciation\n"
	.string "for the fantastic work you've done.\p"
	.string "My gift is a rare POKéMON only found\n"
	.string "in another region!\p"
	.string "You can have any one of these\n"
	.string "three POKéMON!$"

LittlerootTown_ProfessorBirchsLab_Text_CanHaveAnyOneOfRarePokemon:
	.string "DR. RICHARDS: These are rare POKéMON\n"
	.string "only found in another region!\p"
	.string "You can have any one of these\n"
	.string "three POKéMON!$"

LittlerootTown_ProfessorBirchsLab_Text_YoullTakeCyndaquil:
	.string "DR. RICHARDS: The FIRE POKéMON\n"
	.string "CYNDAQUIL caught your eye!\p"
	.string "You're as sharp as ever!\p"
	.string "So the CYNDAQUIL is your choice?$"

LittlerootTown_ProfessorBirchsLab_Text_YoullTakeTotodile:
	.string "DR. RICHARDS: The WATER POKéMON\n"
	.string "TOTODILE is your choice!\p"
	.string "You know how to pick a good one.\p"
	.string "So, you'll take the TOTODILE?$"

LittlerootTown_ProfessorBirchsLab_Text_YoullTakeChikorita:
	.string "DR. RICHARDS: The GRASS POKéMON\n"
	.string "CHIKORITA is your choice!\p"
	.string "You sure know what you're doing.\p"
	.string "So, you'll take the CHIKORITA?$"

LittlerootTown_ProfessorBirchsLab_Text_TakeYourTimeAllInvaluable:
	.string "DR. RICHARDS: Take your time before\n"
	.string "you decide.\p"
	.string "They're all invaluable POKéMON.$"

@ Unused
LittlerootTown_ProfessorBirchsLab_Text_PickedFinePokemon:
	.string "DR. RICHARDS: I see!\n"
	.string "You picked a fine POKéMON!$"

LittlerootTown_ProfessorBirchsLab_Text_ReceivedJohtoStarter:
	.string "{PLAYER} received the {STR_VAR_1}\n"
	.string "from DR. RICHARDS!$"

@ Unused
LittlerootTown_ProfessorBirchsLab_Text_NicknameJohtoStarter:
	.string "Want to give a nickname to\n"
	.string "the {STR_VAR_1} you received?$"

LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting:
	.string "DR. RICHARDS: Listen, {PLAYER}{KUN}.\n"
	.string "You've completed the TITAN POKéDEX,\l"
	.string "but your POKéMON journey isn't over.\p"
	.string "There is no end to the road\n"
	.string "that is POKéMON.\p"
	.string "Somewhere, there is a grassy patch\n"
	.string "that's waiting for you!$"

LittlerootTown_ProfessorBirchsLab_Text_BetterLeaveOthersAlone:
	.string "You received the promised POKéMON.\n"
	.string "Better leave the others alone.$"

@ Unused
LittlerootTown_ProfessorBirchsLab_Text_DontHaveAnyRoomForPokemon:
	.string "Oh, you don't have any room for\n"
	.string "this POKéMON.$"

LittlerootTown_ProfessorBirchsLab_Text_MayWhatNextImStayingHere:
	.string "JAMES: {PLAYER}{KUN}, after this…\n"
	.string "What are you going to do?\p"
	.string "Are you going to keep battling\n"
	.string "and sharpening your skills?\p"
	.string "Or are you going to try filling\n"
	.string "the NATIONAL POKéDEX?\p"
	.string "I'm staying here to help the PROF.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanPreferCollectingSlowly:
	.string "JAMES: Rather than collecting\n"
	.string "POKéMON, I prefer slowly and \l"
	.string "steadily raising the one I chose.$"

LittlerootTown_ProfessorBirchsLab_Text_MayHaveYouGoneToBattleFrontier:
	.string "JAMES: Oh, hi, {PLAYER}{KUN}!\n"
	.string "Have you gone to that place,\l"
	.string "the BATTLE FRONTIER?$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanHaveYouGoneToBattleFrontier:
	.string "JAMES: Hey, {PLAYER}!\n"
	.string "Have you gone out to that place,\l"
	.string "the BATTLE FRONTIER?$"

LittlerootTown_ProfessorBirchsLab_Text_ScottAboardSSTidalCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "SCOTT: Hi, hi, {PLAYER}!\n"
	.string "It's me, SCOTT.\p"
	.string "I'm aboard the S.S. TIDAL now.\n"
	.string "It feels great to be on the sea!\p"
	.string "By the way…\p"
	.string "There's this place that I'd like to\n"
	.string "invite you to for a visit.\p"
	.string "If you're interested, board a ferry\n"
	.string "at either HARBOURTON or SALEM CITY.\p"
	.string "I'll fill you in on the details when\n"
	.string "we meet. I'll be waiting!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

LittlerootTown_ProfessorBirchsLab_Text_BruseCandy:
	.string "DR. BRUSE: Oh! And take this, too.\p"
	.string "It's a RARE CANDY I made in the LAB.\n"
	.string "It regrows itself, so it never\l"
	.string "runs out!\p"
	.string "It only works up to your level cap,\n"
	.string "though. Beat LEADERS to raise it.$"

LittlerootTown_ProfessorBirchsLab_Text_BruseGearHint:
	.string "DR. BRUSE: One more thing.\p"
	.string "Your partner is going to get strong,\n"
	.string "fast. Someday it'll need special gear\l"
	.string "to reach its final form.\p"
	.string "I'll start building it right away.\n"
	.string "Find me after your sixth TROPHY!$"

@ ------------------------------------------------------------------ after the credits. src/mt_vor.c starts this one, and the screen is still black
@ It has to do something, or the game skips it and goes on to the next line of the table
LittlerootTown_ProfessorBirchsLab_EventScript_NothingYet::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AfterCredits::
	lockall
	fadeoutbgm 0
	delay 90
	fadescreenspeed FADE_FROM_BLACK, 4
	delay 60
	playse SE_DOOR
	clearflag FLAG_TEMP_12
	addobject LOCALID_BIRCHS_LAB_VISITOR
	delay 40
	applymovement LOCALID_BIRCHS_LAB_VISITOR, LittlerootTown_ProfessorBirchsLab_Movement_VisitorComesIn
	waitmovement 0
	delay 40
	playbgm MUS_RG_POKE_TOWER, FALSE
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SameCarpet, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_VISITOR, LittlerootTown_ProfessorBirchsLab_Movement_VisitorLooksAround
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_FoldedPhotograph, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_BIRCHS_LAB_VISITOR, LittlerootTown_ProfessorBirchsLab_Movement_VisitorGoesToMask
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_LikeBirds, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox LittlerootTown_ProfessorBirchsLab_Text_KeptIt, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_CLICK
	removeobject LOCALID_BIRCHS_LAB_MASK
	delay 60
	playse SE_VEND
	delay 60
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MaskFits, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_BIRCHS_LAB_VISITOR, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 60
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhosInCharge, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_BIRCHS_LAB_VISITOR
	delay 80
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WillReturn, MSGBOX_DEFAULT
	closemessage
	delay 60
	special EndAfterCreditsScene
	waitstate
	end

LittlerootTown_ProfessorBirchsLab_Movement_VisitorComesIn:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_VisitorLooksAround:
	walk_in_place_faster_left
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_VisitorGoesToMask:
	walk_in_place_faster_up
	delay_16
	walk_slow_up
	walk_slow_up
	step_end

LittlerootTown_ProfessorBirchsLab_Text_SameCarpet:
	.string "???: The same carpet. Twenty years, and\n"
	.string "it's the same CARPET.$"

LittlerootTown_ProfessorBirchsLab_Text_FoldedPhotograph:
	.string "???: And our photograph. He cut me out\n"
	.string "of it.\p"
	.string "???: …No. He only folded it. How\n"
	.string "sentimental.$"

LittlerootTown_ProfessorBirchsLab_Text_LikeBirds:
	.string "???: Six gems. The six most powerful\n"
	.string "objects there are. And RICHARDS stood\l"
	.string "there, and he let them fly away. Like\l"
	.string "PIGEONS.\p"
	.string "???: I would have caught them.$"

LittlerootTown_ProfessorBirchsLab_Text_KeptIt:
	.string "???: He kept this, too. I wondered.\p"
	.string "???: He never understood it. He thought\n"
	.string "it was for hiding my face.$"

LittlerootTown_ProfessorBirchsLab_Text_MaskFits:
	.string "The man in the green cloak puts on the\n"
	.string "metal mask.\p"
	.string "It fits him perfectly. He's the one who\n"
	.string "made it.$"

LittlerootTown_ProfessorBirchsLab_Text_WhosInCharge:
	.string "???: Now, then.\p"
	.string "???: Who's in charge of this region?\p"
	.string "???: … … …\p"
	.string "???: Nobody? Nobody at ALL?\p"
	.string "???: How convenient.$"

LittlerootTown_ProfessorBirchsLab_Text_WillReturn:
	.string "VICTOR will return.\p"
	.string "He asked us to write it bigger.\p"
	.string "VICTOR WILL RETURN.$"

LittlerootTown_ProfessorBirchsLab_Text_WhereIsMyMask:
	.string "DR. RICHARDS: The gems are home, the\n"
	.string "sky's the right color, and you're the\l"
	.string "CHAMPION. You could sit down for a\l"
	.string "while, you know.\p"
	.string "DR. RICHARDS: …You're not going to, are\n"
	.string "you? Good. TITAN's still full of POKéMON\l"
	.string "you haven't met.\p"
	.string "DR. RICHARDS: Oh, and one more thing.\n"
	.string "Neither of you has touched the old\l"
	.string "metal mask behind my books, have you?\p"
	.string "JAMES: No?\p"
	.string "DR. RICHARDS: No. No, of course not.$"


LittlerootTown_ProfessorBirchsLab_EventScript_MaskIsGone::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MaskIsGone, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_Text_MaskIsGone:
	.string "There's an empty place behind the\n"
	.string "books. The metal mask is gone.\p"
	.string "Somebody left a note there, in very\n"
	.string "neat handwriting.\p"
	.string "“R. You may keep the photograph. - V.”$"

@ ------------------------------------------------------------------ after the story, part 1: bring the REGIS home. The states are in src/post_game.c
LittlerootTown_ProfessorBirchsLab_EventScript_GauntletOnTheDesk::
	clearflag FLAG_TEMP_14
	goto_if_lt VAR_POST_GAME_STATE, 3, Common_EventScript_NopReturn
	setobjectmovementtype LOCALID_BIRCHS_LAB_GAUNTLET, MOVEMENT_TYPE_FACE_UP @ all six stones shine
	return

LittlerootTown_ProfessorBirchsLab_EventScript_ShowHimTheGlove::
	delay 30
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_TheGlove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	playse SE_SELECT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_YouHandItOver, MSGBOX_DEFAULT
	removeitem ITEM_BROKEN_GAUNTLET
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_RichardsToDesk
	waitmovement 0
	playse SE_BALL_BOUNCE_1
	clearflag FLAG_TEMP_14
	addobject LOCALID_BIRCHS_LAB_GAUNTLET
	delay 70
	msgbox LittlerootTown_ProfessorBirchsLab_Text_Interesting, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_RichardsFromDesk
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_TheStonesFlewHome, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AskThem, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BruseThrowsYouSomething, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_THROW
	delay 30
	giveitem ITEM_CATCHING_CHARM
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WorksOnMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_IllStartOnTheGlove, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 1
	return

LittlerootTown_ProfessorBirchsLab_EventScript_Gauntlet::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_GauntletShines
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GauntletNotes, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GauntletShines::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GauntletLooksUp, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_RegiTracker::
	lockall
	playse SE_PC_ON
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MachineListens, MSGBOX_DEFAULT
	special BufferRegiTracker
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto_if_eq VAR_POST_GAME_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_SeventhLight
	playse SE_PC_OFF
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SeventhLight::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SeventhLight, MSGBOX_DEFAULT
	goto LittlerootTown_ProfessorBirchsLab_EventScript_LookUnderTheFloor
	end

LittlerootTown_ProfessorBirchsLab_EventScript_JamesAfterTheStory::
	goto_if_ge VAR_POST_GAME_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_JamesListens
	msgbox LittlerootTown_ProfessorBirchsLab_Text_JamesHoldsTheScrewdriver, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_JamesListens::
	goto_if_ge VAR_POST_GAME_STATE, 8, LittlerootTown_ProfessorBirchsLab_EventScript_JamesHasABase
	goto_if_ge VAR_POST_GAME_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_JamesIsReady
	msgbox LittlerootTown_ProfessorBirchsLab_Text_JamesListens, MSGBOX_DEFAULT
	goto LittlerootTown_ProfessorBirchsLab_EventScript_LookUnderTheFloor
	end

LittlerootTown_ProfessorBirchsLab_EventScript_JamesHasABase::
	goto_if_ge VAR_POST_GAME_STATE, 13, LittlerootTown_ProfessorBirchsLab_EventScript_JamesHeardAboutWade
	msgbox LittlerootTown_ProfessorBirchsLab_Text_JamesHasABase, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_JamesHeardAboutWade::
	goto_if_ge VAR_POST_GAME_STATE, 16, Crest_EventScript_James
	goto_if_ge VAR_ABYSS_ACT, 1, Abyss_EventScript_Lab_James
	msgbox LittlerootTown_ProfessorBirchsLab_Text_JamesHeardAboutWade, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_JamesIsReady::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_JamesIsReady, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	release
	end

@ ------------------------------------------------------------------ part 2: the bunker under the lab
LittlerootTown_ProfessorBirchsLab_EventScript_LookUnderTheFloor::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_LookUnderTheFloor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_NotYet
	closemessage
	setvar VAR_POST_GAME_SCENE, 1
	fadescreen FADE_TO_BLACK
	msgbox LittlerootTown_ProfessorBirchsLab_Text_HandsAndKnees, MSGBOX_DEFAULT
	closemessage
	warpsilent MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 10, 9
	waitstate
	end

LittlerootTown_ProfessorBirchsLab_EventScript_NotYet::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_NotYet, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetUpTheFloor::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	clearflag FLAG_TEMP_11
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 8, 7
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 9, 8
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 8, 9
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_BIRCHS_LAB_AIDE, MOVEMENT_TYPE_FACE_RIGHT
	end

LittlerootTown_ProfessorBirchsLab_EventScript_FaceTheFloor::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

LittlerootTown_ProfessorBirchsLab_EventScript_LiftTheFloor::
	lockall
	delay 50
	msgbox LittlerootTown_ProfessorBirchsLab_Text_RightHere, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, LittlerootTown_ProfessorBirchsLab_Movement_JamesLifts
	waitmovement 0
	playse SE_BANG
	setmetatile 10, 8, METATILE_Lab_Hatch, FALSE
	special DrawWholeMapView
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	delay 40
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AlreadyBroken, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ALadder, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BruseStaysUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_YouFirst, MSGBOX_DEFAULT
	setvar VAR_POST_GAME_SCENE, 0
	setvar VAR_POST_GAME_STATE, 4
	releaseall
	end

@ Beside the hatch, until the bunker is yours
LittlerootTown_ProfessorBirchsLab_EventScript_JamesWaits::
	call_if_eq VAR_POST_GAME_STATE, 13, Abyss_EventScript_Lab_WhereIsJames
	call_if_eq VAR_POST_GAME_STATE, 14, Crest_EventScript_JamesIsOutside
	call_if_ge VAR_POST_GAME_STATE, 16, Crest_EventScript_JamesIsBack
	goto_if_ge VAR_POST_GAME_STATE, 7, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 9, 8
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 5, 10
	return

@ ---- what came out of the machine
LittlerootTown_ProfessorBirchsLab_EventScript_SetUpTheList::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_1B
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 6, 6
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 8
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 8, 6
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_BIRCHS_LAB_AIDE, MOVEMENT_TYPE_FACE_LEFT
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TheList::
	lockall
	delay 60
	msgbox LittlerootTown_ProfessorBirchsLab_Text_NoPaperInIt, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ItsAList, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhatTheyCanDo, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ImCalling, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_POKENAV_CALL
	waitse
	delay 40
	playse SE_POKENAV_CALL
	waitse
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ItsRinging, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_POKENAV_HANG_UP
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ItsASchool, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_FriendWithClaws, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SomebodyShouldGo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_GYM_GUIDE, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_LookAfterIt, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox LittlerootTown_ProfessorBirchsLab_Text_IHaveABasement, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_Level80, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_GYM_GUIDE, LittlerootTown_ProfessorBirchsLab_Movement_GuideGoesDown
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_BIRCHS_LAB_GYM_GUIDE
	setvar VAR_POST_GAME_STATE, 8
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_RichardsAfterTheStory::
	goto_if_ge VAR_POST_GAME_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_AskRichards
	specialvar VAR_RESULT, CountCaughtRegis
	goto_if_eq VAR_RESULT, 6, LittlerootTown_ProfessorBirchsLab_EventScript_LetThemOut
LittlerootTown_ProfessorBirchsLab_EventScript_AskRichards::
	message LittlerootTown_ProfessorBirchsLab_Text_WhatDoYouNeed
	waitmessage
	dynmultichoice 18, 4, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, LittlerootTown_ProfessorBirchsLab_Text_OptionRegis, LittlerootTown_ProfessorBirchsLab_Text_OptionPokedex, LittlerootTown_ProfessorBirchsLab_Text_OptionNothing
	switch VAR_RESULT
	case 0, LittlerootTown_ProfessorBirchsLab_EventScript_AskAboutRegis
	case 1, ProfBirch_EventScript_AskRatePokedex
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MindTheWires, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AskAboutRegis::
	goto_if_ge VAR_POST_GAME_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_HeIsWorkingOnIt
	specialvar VAR_RESULT, CountCaughtRegis
	switch VAR_RESULT
	case 0, LittlerootTown_ProfessorBirchsLab_EventScript_WhereTheyAre
	case 1, LittlerootTown_ProfessorBirchsLab_EventScript_TheFirstOne
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SomeOfThem, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_WhereTheyAre::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhereTheyAre, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TheFirstOne::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_TheFirstOne, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_HeIsWorkingOnIt::
	goto_if_ge VAR_POST_GAME_STATE, 8, LittlerootTown_ProfessorBirchsLab_EventScript_ShelvesPutIn
	goto_if_ge VAR_POST_GAME_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_NineYears
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WorkingOnIt, MSGBOX_DEFAULT
	release
	end

@ ---- all six at once
LittlerootTown_ProfessorBirchsLab_EventScript_LetThemOut::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_LetThemOut, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 2
	playse SE_BALL_OPEN
	fadescreen FADE_TO_WHITE
	warpsilent MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 8
	waitstate
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetUpAllSix::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_15
	clearflag FLAG_TEMP_16
	clearflag FLAG_TEMP_17
	clearflag FLAG_TEMP_18
	clearflag FLAG_TEMP_19
	clearflag FLAG_TEMP_1A
	setobjectxyperm LOCALID_BIRCHS_LAB_GAUNTLET, 6, 6
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 8
	setobjectxyperm LOCALID_BIRCHS_LAB_AIDE, 8, 8
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_BIRCHS_LAB_AIDE, MOVEMENT_TYPE_FACE_UP
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AllSixInTheLab::
	lockall
	delay 60
	msgbox LittlerootTown_ProfessorBirchsLab_Text_VeryFull, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_HoldingMyHand, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_LookAtTheGauntlet, MSGBOX_DEFAULT
	closemessage
	delay 30
	setvar VAR_0x8004, STONE_GLOW_POWER
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_REGIPOWER
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_GAUNTLET
	special SetGauntletStones
	playse SE_CLICK
	delay 16
	setvar VAR_0x8004, STONE_GLOW_TIME
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_REGITIME
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_GAUNTLET
	special SetGauntletStones
	playse SE_CLICK
	delay 16
	setvar VAR_0x8004, STONE_GLOW_SPACE
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_REGISPACE
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_GAUNTLET
	special SetGauntletStones
	playse SE_CLICK
	delay 16
	setvar VAR_0x8004, STONE_GLOW_MIND
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_REGIMIND
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, 4
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_GAUNTLET
	special SetGauntletStones
	playse SE_CLICK
	delay 16
	setvar VAR_0x8004, STONE_GLOW_REALITY
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_REGIREAL
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, 5
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_GAUNTLET
	special SetGauntletStones
	playse SE_CLICK
	delay 16
	setvar VAR_0x8004, STONE_GLOW_SOUL
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_REGISOUL
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, 6
	setvar VAR_0x8005, LOCALID_BIRCHS_LAB_GAUNTLET
	special SetGauntletStones
	playse SE_CLICK
	delay 16
	delay 40
	playse SE_M_MOONLIGHT
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitse
	msgbox LittlerootTown_ProfessorBirchsLab_Text_TheCrackCloses, MSGBOX_DEFAULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_NobodyEverAsked, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_InYourPocket, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_CHARM
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SixColors, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_BIRCHS_LAB_REGIPOWER
	removeobject LOCALID_BIRCHS_LAB_REGITIME
	removeobject LOCALID_BIRCHS_LAB_REGISPACE
	removeobject LOCALID_BIRCHS_LAB_REGIMIND
	removeobject LOCALID_BIRCHS_LAB_REGIREAL
	removeobject LOCALID_BIRCHS_LAB_REGISOUL
	setobjectxyperm LOCALID_BIRCHS_LAB_GAUNTLET, 6, 1
	setobjectxy LOCALID_BIRCHS_LAB_GAUNTLET, 6, 1
	setvar VAR_POST_GAME_STATE, 3
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BackToSleep, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreen FADE_FROM_BLACK
	delay 50
	@ Something under the floor
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 18
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	fadescreenspeed FADE_TO_BLACK, 0
	delay 50
	fadescreenspeed FADE_FROM_BLACK, 0
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_ExclamationMark
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhatWasThat, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox LittlerootTown_ProfessorBirchsLab_Text_IDont, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_Movement_RichardsToDesk:
	walk_up
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_RichardsFromDesk:
	walk_down
	walk_down
	step_end

LittlerootTown_ProfessorBirchsLab_Text_TheGlove:
	.string "JAMES: {PLAYER}! The GLOVE! Show him\n"
	.string "the GLOVE!$"


LittlerootTown_ProfessorBirchsLab_Text_YouHandItOver:
	.string "You give DR. RICHARDS the BROKEN\n"
	.string "GAUNTLET.$"


LittlerootTown_ProfessorBirchsLab_Text_Interesting:
	.string "DR. RICHARDS: Oh, dear. It's cracked\n"
	.string "right through. And there are six holes\l"
	.string "in it, with nothing in them.\p"
	.string "JAMES: Can you fix it?\p"
	.string "DR. RICHARDS: JAMES. The last person\n"
	.string "who wore this tore a hole in the SKY.\p"
	.string "JAMES: So that's a no?\p"
	.string "DR. RICHARDS: …It's just such an\n"
	.string "INTERESTING glove.$"


LittlerootTown_ProfessorBirchsLab_Text_TheStonesFlewHome:
	.string "DR. RICHARDS: Now, here's what kept me\n"
	.string "up all night. The gems flew home.\p"
	.string "DR. RICHARDS: And a gem is never\n"
	.string "alone for long. The REGIS will be waking\l"
	.string "up, right where you first met them.\p"
	.string "DR. RICHARDS: The last thing they\n"
	.string "remember is HIM. They'll be scared. And\l"
	.string "somebody ELSE might find them first.$"


LittlerootTown_ProfessorBirchsLab_Text_AskThem:
	.string "DR. RICHARDS: So go and find all six. But\n"
	.string "don't just beat them this time. Ask\l"
	.string "them to come WITH you.\p"
	.string "DR. RICHARDS: The first time, they were\n"
	.string "guarding their gems, and no BALL\l"
	.string "would have held them. I think they'd\l"
	.string "like some company now.\p"
	.string "DR. RICHARDS: They've had a good long\n"
	.string "rest, though. Expect them around LEVEL\l"
	.string "65!$"


LittlerootTown_ProfessorBirchsLab_Text_BruseThrowsYouSomething:
	.string "DR. BRUSE: {PLAYER}! Catch!$"


LittlerootTown_ProfessorBirchsLab_Text_WorksOnMe:
	.string "DR. BRUSE: Hold on to it when you throw\n"
	.string "a BALL. It helps things stay calm.\p"
	.string "DR. BRUSE: I've got nine more.$"


LittlerootTown_ProfessorBirchsLab_Text_IllStartOnTheGlove:
	.string "DR. RICHARDS: And I'll start on the\n"
	.string "glove.\p"
	.string "JAMES: You said that was a no!\p"
	.string "DR. RICHARDS: I said it was\n"
	.string "INTERESTING.$"


LittlerootTown_ProfessorBirchsLab_Text_GauntletNotes:
	.string "The BROKEN GAUNTLET. DR. RICHARDS drew\n"
	.string "a circle around every hole, and a number\l"
	.string "next to every circle.\p"
	.string "Next to the crack, he wrote: “Why did it\n"
	.string "let go?”$"


LittlerootTown_ProfessorBirchsLab_Text_GauntletLooksUp:
	.string "Six little lights are shining in the\n"
	.string "gauntlet.\p"
	.string "They get brighter when you come closer.\n"
	.string "It's like being recognized.$"


LittlerootTown_ProfessorBirchsLab_Text_MachineListens:
	.string "The big machine is listening for the six\n"
	.string "gems.$"


LittlerootTown_ProfessorBirchsLab_Text_SeventhLight:
	.string "…There's a seventh light on the screen.\n"
	.string "It isn't a gem.\p"
	.string "It's right under your feet.$"


LittlerootTown_ProfessorBirchsLab_Text_JamesHoldsTheScrewdriver:
	.string "JAMES: I'm helping! I'm holding the\n"
	.string "screwdriver.\p"
	.string "JAMES: He hasn't asked for the\n"
	.string "screwdriver yet. It's been four hours.$"


LittlerootTown_ProfessorBirchsLab_Text_JamesListens:
	.string "JAMES: Shh! I've got my ear on the\n"
	.string "floor.\p"
	.string "JAMES: Something down there is\n"
	.string "HUMMING. It's not even a good song.$"


LittlerootTown_ProfessorBirchsLab_Text_WhatDoYouNeed:
	.string "DR. RICHARDS: {PLAYER}! What do you\n"
	.string "need?$"


LittlerootTown_ProfessorBirchsLab_Text_MindTheWires:
	.string "DR. RICHARDS: Mind the wires on your\n"
	.string "way out!$"


LittlerootTown_ProfessorBirchsLab_Text_WhereTheyAre:
	.string "DR. RICHARDS: They'll be right where you\n"
	.string "first met them.\p"
	.string "DR. RICHARDS: MORROW CAVE, the\n"
	.string "HOURGLASS RUINS, the ANCIENT TOMB,\l"
	.string "SHOAL CAVE, the SEAFLOOR CAVERN, and\l"
	.string "the very top of MT. VOR.\p"
	.string "DR. RICHARDS: If you lose track, ask\n"
	.string "the big machine. It can hear them.$"


LittlerootTown_ProfessorBirchsLab_Text_TheFirstOne:
	.string "DR. RICHARDS: One of them came with\n"
	.string "you? Of its own free will? How IS it? Is\l"
	.string "it eating?\p"
	.string "DR. RICHARDS: Five to go! If you lose\n"
	.string "track, ask the big machine.$"


LittlerootTown_ProfessorBirchsLab_Text_SomeOfThem:
	.string "DR. RICHARDS: {STR_VAR_1} of them are\n"
	.string "with you! That leaves {STR_VAR_2}.\p"
	.string "DR. RICHARDS: If you lose track, ask\n"
	.string "the big machine. It can hear them.$"


LittlerootTown_ProfessorBirchsLab_Text_WorkingOnIt:
	.string "DR. RICHARDS: The gauntlet? I've\n"
	.string "started. It needs better metal than\l"
	.string "anything in this room.\p"
	.string "DR. RICHARDS: And the floor keeps\n"
	.string "humming at me. It's very hard to\l"
	.string "concentrate.$"


LittlerootTown_ProfessorBirchsLab_Text_LetThemOut:
	.string "DR. RICHARDS: …You've got all SIX? All\n"
	.string "six of them came WITH you?\p"
	.string "DR. RICHARDS: Let them out! Let them\n"
	.string "ALL out!\p"
	.string "JAMES: In HERE?\p"
	.string "DR. RICHARDS: Yes, in here! DR. BRUSE,\n"
	.string "move the chair!$"


LittlerootTown_ProfessorBirchsLab_Text_VeryFull:
	.string "The lab is very, very full.$"


LittlerootTown_ProfessorBirchsLab_Text_HoldingMyHand:
	.string "JAMES: Uh. REGIREAL is holding my hand.\p"
	.string "JAMES: …It's kind of nice, actually.$"


LittlerootTown_ProfessorBirchsLab_Text_LookAtTheGauntlet:
	.string "DR. RICHARDS: Shh, everybody. Look at\n"
	.string "them. They're all looking at the\l"
	.string "gauntlet.$"


LittlerootTown_ProfessorBirchsLab_Text_TheCrackCloses:
	.string "The crack in the gauntlet closes. Only\n"
	.string "a little.$"


LittlerootTown_ProfessorBirchsLab_Text_NobodyEverAsked:
	.string "DR. RICHARDS: HE tore the gems out of\n"
	.string "them, and HE got a glove that broke.\p"
	.string "DR. RICHARDS: And you just let them\n"
	.string "share. Nobody ever ASKED them before.\p"
	.string "DR. BRUSE: So it's fixed?\p"
	.string "DR. RICHARDS: No. But it doesn't want to\n"
	.string "be broken anymore. That's the hard\l"
	.string "part.$"


LittlerootTown_ProfessorBirchsLab_Text_InYourPocket:
	.string "REGIMIND is staring at your pocket.\n"
	.string "There's something in there that wasn't\l"
	.string "there before.$"


LittlerootTown_ProfessorBirchsLab_Text_SixColors:
	.string "DR. RICHARDS: It shines in all six of\n"
	.string "their colors! It's a thank-you, I think.\p"
	.string "DR. RICHARDS: Carry it with you, and\n"
	.string "you'll meet more POKéMON in colors\l"
	.string "nobody has ever seen.$"


LittlerootTown_ProfessorBirchsLab_Text_BackToSleep:
	.string "All six of them went back to sleep in\n"
	.string "their BALLS.\p"
	.string "It took a while until REGIREAL let go of\n"
	.string "JAMES.$"


LittlerootTown_ProfessorBirchsLab_Text_WhatWasThat:
	.string "JAMES: What was THAT?\p"
	.string "DR. RICHARDS: That came from the\n"
	.string "basement.\p"
	.string "JAMES: You never told me you had a\n"
	.string "BASEMENT!$"


LittlerootTown_ProfessorBirchsLab_Text_IDont:
	.string "DR. RICHARDS: …I don't.$"


LittlerootTown_ProfessorBirchsLab_Text_OptionRegis:
	.string "THE REGIS$"

LittlerootTown_ProfessorBirchsLab_Text_OptionPokedex:
	.string "POKéDEX$"

LittlerootTown_ProfessorBirchsLab_Text_OptionNothing:
	.string "NOTHING$"

LittlerootTown_ProfessorBirchsLab_EventScript_ShelvesPutIn::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ShelvesPutIn, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_NineYears::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_NineYears, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BruseKeepsCalling::
	goto_if_ge VAR_POST_GAME_STATE, 13, LittlerootTown_ProfessorBirchsLab_EventScript_BrusePickedUp
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BruseKeepsCalling, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_REGIMON, Regimon_EventScript_AskBruse
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BrusePickedUp::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrusePickedUp, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_REGIMON, Regimon_EventScript_AskBruse
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BruseUpstairs::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BruseUpstairs, MSGBOX_DEFAULT
	goto_if_set FLAG_RECEIVED_REGIMON, Regimon_EventScript_AskBruse
	release
	end

LittlerootTown_ProfessorBirchsLab_Movement_JamesLifts:
	walk_in_place_right
	delay_16
	walk_in_place_right
	delay_16
	jump_in_place_right
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_GuideGoesDown:
	walk_right
	walk_right
	walk_right
	step_end

LittlerootTown_ProfessorBirchsLab_Text_LookUnderTheFloor:
	.string "JAMES: It's coming from right HERE.\n"
	.string "Under this one tile.\p"
	.string "JAMES: Want to see what it is?$"


LittlerootTown_ProfessorBirchsLab_Text_NotYet:
	.string "JAMES: Okay. But I'm not sleeping until\n"
	.string "I know.$"


LittlerootTown_ProfessorBirchsLab_Text_HandsAndKnees:
	.string "JAMES crawls all over the lab with his\n"
	.string "ear on the floor. It takes a while.$"


LittlerootTown_ProfessorBirchsLab_Text_RightHere:
	.string "JAMES: Right here! This one! It's LOUD!\p"
	.string "DR. RICHARDS: Careful, JAMES. That's\n"
	.string "the original flo$"


LittlerootTown_ProfessorBirchsLab_Text_AlreadyBroken:
	.string "JAMES: It was already broken.$"


LittlerootTown_ProfessorBirchsLab_Text_ALadder:
	.string "DR. RICHARDS: …There's a LADDER.\p"
	.string "DR. RICHARDS: I've worked in this room\n"
	.string "for nine years, and there's a LADDER.$"


LittlerootTown_ProfessorBirchsLab_Text_BruseStaysUp:
	.string "DR. BRUSE: I'll stay up here. Small dark\n"
	.string "rooms and I don't mix.\p"
	.string "DR. BRUSE: Well. We mix. That's the\n"
	.string "problem.$"


LittlerootTown_ProfessorBirchsLab_Text_YouFirst:
	.string "JAMES: You go first. You're the\n"
	.string "CHAMPION.\p"
	.string "JAMES: I'll be right behind you. And I\n"
	.string "brought POTIONS! Talk to me if you need\l"
	.string "a breather.$"


LittlerootTown_ProfessorBirchsLab_Text_JamesIsReady:
	.string "JAMES: I'm ready when you are! You go\n"
	.string "first, and I'll be right behind you.$"


LittlerootTown_ProfessorBirchsLab_Text_JamesHasABase:
	.string "JAMES: I told my mom that we have a\n"
	.string "secret base now.\p"
	.string "JAMES: …I know. I KNOW.$"


LittlerootTown_ProfessorBirchsLab_Text_NineYears:
	.string "DR. RICHARDS: The gauntlet can wait.\n"
	.string "Nine YEARS, {PLAYER}! I put a rug on it\l"
	.string "once!$"


LittlerootTown_ProfessorBirchsLab_Text_ShelvesPutIn:
	.string "DR. RICHARDS: The gauntlet needs\n"
	.string "better metal than this. I'll keep\l"
	.string "looking.\p"
	.string "DR. RICHARDS: But I'm having shelves\n"
	.string "put in! In my BASEMENT!$"


LittlerootTown_ProfessorBirchsLab_Text_BruseUpstairs:
	.string "DR. BRUSE: If you find anything green\n"
	.string "down there, please leave it down there.$"


LittlerootTown_ProfessorBirchsLab_Text_BruseKeepsCalling:
	.string "DR. BRUSE: I keep calling the school. It\n"
	.string "just rings.$"


LittlerootTown_ProfessorBirchsLab_Text_NoPaperInIt:
	.string "DR. RICHARDS: {PLAYER}! The humming\n"
	.string "stopped, and then THIS came out of the\l"
	.string "big machine.\p"
	.string "DR. RICHARDS: It doesn't have a\n"
	.string "PRINTER.$"


LittlerootTown_ProfessorBirchsLab_Text_ItsAList:
	.string "DR. RICHARDS: It's a list. Names, and\n"
	.string "towns, and next to every name, what\l"
	.string "they can do.\p"
	.string "JAMES: What do you mean, what they can\n"
	.string "DO?$"


LittlerootTown_ProfessorBirchsLab_Text_WhatTheyCanDo:
	.string "DR. RICHARDS: “Walks through doors. Age\n"
	.string "eight.” “Makes it snow. Age nine.”\l"
	.string "“Always knows what's for lunch. Age\l"
	.string "six.”\p"
	.string "DR. RICHARDS: These are the GIFTED\n"
	.string "kids. From the school in SALEM CITY.$"


LittlerootTown_ProfessorBirchsLab_Text_ImCalling:
	.string "DR. BRUSE: I'm calling the school.$"


LittlerootTown_ProfessorBirchsLab_Text_ItsRinging:
	.string "DR. BRUSE: It's ringing.$"


LittlerootTown_ProfessorBirchsLab_Text_ItsASchool:
	.string "DR. BRUSE: …It's still ringing.\p"
	.string "DR. BRUSE: There are forty kids in\n"
	.string "there. SOMEBODY always picks up.$"


LittlerootTown_ProfessorBirchsLab_Text_FriendWithClaws:
	.string "GUIDE: The face said that the list went\n"
	.string "to an old friend. One whose claws come\l"
	.string "off at night.\p"
	.string "DR. BRUSE: STRIKE.\p"
	.string "DR. BRUSE: …I'm calm. I'm very calm.$"


LittlerootTown_ProfessorBirchsLab_Text_SomebodyShouldGo:
	.string "DR. RICHARDS: Then somebody should go\n"
	.string "to SALEM CITY. Somebody with six very\l"
	.string "good POKéMON.$"


LittlerootTown_ProfessorBirchsLab_Text_LookAfterIt:
	.string "GUIDE: Yo! And somebody should look\n"
	.string "after that basement!\p"
	.string "GUIDE: It's got beds. It's got a map.\n"
	.string "It's got a really weird smell. It's\l"
	.string "PERFECT!\p"
	.string "GUIDE: I'll put up a board. Whenever\n"
	.string "somebody in TITAN needs you, I'll pin it\l"
	.string "on there.$"


LittlerootTown_ProfessorBirchsLab_Text_IHaveABasement:
	.string "DR. RICHARDS: …I have a BASEMENT!$"


LittlerootTown_ProfessorBirchsLab_Text_Level80:
	.string "GUIDE: One more tip, CHAMPION! You know\n"
	.string "so much more now. Your POKéMON can\l"
	.string "grow up to LEVEL 80!$"

LittlerootTown_ProfessorBirchsLab_Text_BrusePickedUp:
	.string "DR. BRUSE: I called the school.\n"
	.string "Somebody picked up before it even\l"
	.string "rang.\p"
	.string "DR. BRUSE: She said “It's for me, he's\n"
	.string "going to cry.”\p"
	.string "DR. BRUSE: …She was right.$"


LittlerootTown_ProfessorBirchsLab_Text_JamesHeardAboutWade:
	.string "JAMES: You took WADE? Instead of ME?\p"
	.string "JAMES: …Was he funny?\p"
	.string "JAMES: Don't answer that.$"



LittlerootTown_ProfessorBirchsLab_Text_ThisIsTitan:
	.string "DR. RICHARDS: This is TITAN. And this\n"
	.string "is what woke up, nine nights ago.$"

LittlerootTown_ProfessorBirchsLab_Text_SixSignals:
	.string "DR. RICHARDS: Six signals. Six places.\n"
	.string "All in the same minute.\p"
	.string "JAMES: So what are they?\p"
	.string "DR. RICHARDS: Old. Older than TITAN.\p"
	.string "…That's it. That's all I have. I've\n"
	.string "checked it four hundred times.\p"
	.string "But the POKéMON can hear them. That's\n"
	.string "what's making them so confused.\p"
	.string "And one of them is much, much louder\n"
	.string "than the rest.$"

LittlerootTown_ProfessorBirchsLab_Text_TheLoudest:
	.string "DR. RICHARDS: There. Near OAKTOWN,\n"
	.string "across the water.\p"
	.string "If somebody can make that one stop, I\n"
	.string "think the POKéMON will calm down.$"

LittlerootTown_ProfessorBirchsLab_Text_SoYoureGoingRight:
	.string "JAMES: Great! So when are you leaving?$"

LittlerootTown_ProfessorBirchsLab_Text_ThreePeopleILove:
	.string "DR. RICHARDS: …I'm not.\p"
	.string "The last time I chased a signal I\n"
	.string "didn't understand, I was in a rocket.\p"
	.string "I took three people I love with me. We\n"
	.string "all came home. But we didn't come home\l"
	.string "the same.\p"
	.string "So I made a promise. Never again.$"

LittlerootTown_ProfessorBirchsLab_Text_ISeeSomethingInYou:
	.string "DR. RICHARDS: Besides, they run from\n"
	.string "me. They don't run from you, {PLAYER}.\p"
	.string "I've met a lot of gifted people. I've\n"
	.string "never seen a frightened POKéMON calm\l"
	.string "down just because someone was there.\p"
	.string "I don't know what that is. But I'd bet\n"
	.string "all of TITAN on it.\p"
	.string "I can't tell you to go. I can only ask.\n"
	.string "Will you?$"

LittlerootTown_ProfessorBirchsLab_Text_NotSure:
	.string "JAMES: Come on, {PLAYER}! You ALWAYS\n"
	.string "wanted to be the hero. You never let\l"
	.string "me have a turn!\p"
	.string "DR. RICHARDS: Take your time. It's a\n"
	.string "big thing to ask.\p"
	.string "…Will you go?$"

LittlerootTown_ProfessorBirchsLab_Text_JamesIsComing:
	.string "JAMES: Then I'm going, too!\p"
	.string "{PLAYER} starts the fights. I finish\n"
	.string "them. That's how it works.$"

LittlerootTown_ProfessorBirchsLab_Text_WhereToGo:
	.string "DR. RICHARDS: Then listen, both of you.\n"
	.string "Go through OCTAVIA to EXPO CITY, and\l"
	.string "win a TROPHY there.\p"
	.string "I don't know what's making that noise.\n"
	.string "Whatever it is, I want your POKéMON to\l"
	.string "be strong when you meet it.\p"
	.string "And you'll need this.$"

LittlerootTown_ProfessorBirchsLab_Text_NoSignals:
	.string "The map of TITAN is on the screen.\n"
	.string "There isn't a single light on it.\p"
	.string "It's quiet.$"

LittlerootTown_ProfessorBirchsLab_Text_OneSignal:
	.string "The map of TITAN is on the screen.\n"
	.string "One last signal is glowing on it.$"

LittlerootTown_ProfessorBirchsLab_Text_ManySignals:
	.string "The map of TITAN is on the screen.\n"
	.string "{STR_VAR_1} signals are glowing on it.$"

@ ==== THE CAPTAIN: everything from here on is written by scripts/post/part4/install.py
Crest_EventScript_JamesIsOutside::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	return

Crest_EventScript_JamesIsBack::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	return

Crest_EventScript_James::
	goto_if_set FLAG_GOT_LEADERS_CREST, Crest_EventScript_JamesAfter
	msgbox Crest_Text_JamesCrest, MSGBOX_DEFAULT
	giveitem ITEM_LEADERS_CREST
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_LEADERS_CREST
Crest_EventScript_JamesAfter::
	call_if_lt VAR_POST_GAME_STATE, 18, Wilson_EventScript_JamesCity
	msgbox Crest_Text_JamesAfter, MSGBOX_DEFAULT
	release
	end

Crest_Text_JamesCrest:
	.string "JAMES: This fell off his coat. I don't\n"
	.string "want it in the house.$"

Crest_Text_JamesAfter:
	.string "JAMES: Your MOM keeps giving me cake.\n"
	.string "It's been DAYS. Where does she keep it\l"
	.string "all?\p"
	.string "JAMES: …I took the poster down. There\n"
	.string "was another one under it. It's me and\l"
	.string "you, in the yard.$"
