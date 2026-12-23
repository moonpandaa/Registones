LittlerootTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, LittlerootTown_OnWarp
	.byte 0

	@ State descriptions for VAR_LITTLEROOT_TOWN_STATE
	@ 1: Met Rival
	@ 2: Saving Birch
	@ 3: Received Pokedex
	@ 4: Received Running Shoes

	@ State descriptions for VAR_LITTLEROOT_INTRO_STATE
	@ 1: In truck male
	@ 2: In truck female
	@ 3: Entered house
	@ 4: Told to go set clock
	@ 5: Entered 2F to set clock
	@ 6: Set clock
	@ 7: Told to go meet rival

	@ State descriptions for VAR_LITTLEROOT_HOUSES_STATE_MAY
	@                    and VAR_LITTLEROOT_HOUSES_STATE_BRENDAN
	@ 1: On Truck (and is corresponding gender)
	@ 2: Met Rival's Mom (and is corresponding gender)
	@ 3: Entered Hall of Fame
	@ 4: Completed Lati TV / SS Ticket event
	@ 5: Exited house after above event

	@ State descriptions for VAR_LITTLEROOT_RIVAL_STATE
	@ 1: Never occurs
	@ 2: Entered Rival's bedroom
	@ 3: Met Rival
	@ 4: Received Pokedex


LittlerootTown_OnTransition:
	call Friends_EventScript_SetUpHome
	call Homecoming_EventScript_SetUp
	call Victor_EventScript_SetUpTown
	call Kaiser_EventScript_SetUpTown
	setflag FLAG_VISITED_LITTLEROOT_TOWN
	call Common_EventScript_SetupRivalGfxId
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 2, LittlerootTown_EventScript_MoveMomToMaysDoor
	call_if_unset FLAG_RESCUED_BIRCH, LittlerootTown_EventScript_SetTwinPos
	call_if_eq VAR_LITTLEROOT_TOWN_STATE, 3, LittlerootTown_EventScript_SetMomStandingInFrontOfDoorPos
	call_if_eq VAR_LITTLEROOT_HOUSES_STATE_MAY, 4, LittlerootTown_EventScript_SetExitedHouseAfterLatiSSTicketEvent
	call_if_eq VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 4, LittlerootTown_EventScript_SetExitedHouseAfterLatiSSTicketEvent
	call_if_eq VAR_OLDALE_RIVAL_STATE, 1, LittlerootTown_EventScript_MoveRivalFromOldale
	call_if_eq VAR_LITTLEROOT_RIVAL_STATE, 3, LittlerootTown_EventScript_SetRivalLeftForRoute103
	call_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_EventScript_HideMapNamePopup
	call_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_EventScript_LeftLabAfterDexUpgrade
	end

LittlerootTown_EventScript_LeftLabAfterDexUpgrade::
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3
	return

LittlerootTown_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

LittlerootTown_EventScript_SetRivalLeftForRoute103::
	setflag FLAG_RIVAL_LEFT_FOR_ROUTE103
	return

LittlerootTown_EventScript_MoveRivalFromOldale::
	setvar VAR_OLDALE_RIVAL_STATE, 2
	setflag FLAG_HIDE_OLDALE_TOWN_RIVAL
	return

LittlerootTown_EventScript_SetExitedHouseAfterLatiSSTicketEvent::
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 5
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 5
	return

LittlerootTown_EventScript_MoveMomToMaysDoor::
	setobjectxyperm LOCALID_LITTLEROOT_MOM, 14, 8
	return

LittlerootTown_EventScript_SetTwinPos::
	goto_if_eq VAR_LITTLEROOT_TOWN_STATE, 0, LittlerootTown_EventScript_SetTwinGuardingRoutePos
	setobjectxyperm LOCALID_LITTLEROOT_TWIN, 10, 1
	setobjectmovementtype LOCALID_LITTLEROOT_TWIN, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_EventScript_SetTwinGuardingRoutePos::
	setobjectxyperm LOCALID_LITTLEROOT_TWIN, 7, 2
	setobjectmovementtype LOCALID_LITTLEROOT_TWIN, MOVEMENT_TYPE_FACE_DOWN
	return

LittlerootTown_EventScript_SetMomStandingInFrontOfDoorPos::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setobjectmovementtype LOCALID_LITTLEROOT_MOM, MOVEMENT_TYPE_FACE_DOWN
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_SetMomInFrontOfDoorMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_SetMomInFrontOfDoorFemale
	return

LittlerootTown_EventScript_SetMomInFrontOfDoorMale::
	setobjectxyperm LOCALID_LITTLEROOT_MOM, 5, 9
	return

LittlerootTown_EventScript_SetMomInFrontOfDoorFemale::
	setobjectxyperm LOCALID_LITTLEROOT_MOM, 14, 9
	return

LittlerootTown_OnFrame:
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 1, LittlerootTown_EventScript_StepOffTruckMale
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 2, LittlerootTown_EventScript_StepOffTruckFemale
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_EventScript_BeginDexUpgradeScene
	map_script_2 VAR_POST_GAME_STATE, 15, Homecoming_EventScript_TheyHeard
	map_script_2 VAR_POST_GAME_STATE, 23, Void_EventScript_Call
	map_script_2 VAR_TEMP_5, 1, Victor_EventScript_Thud
	map_script_2 VAR_TEMP_5, 5, Piper_EventScript_Call
	map_script_2 VAR_TEMP_5, 2, Kaiser_EventScript_FirstLook
	map_script_2 VAR_TEMP_5, 3, Kaiser_EventScript_TownNews
	map_script_2 VAR_TEMP_5, 4, Kaiser_EventScript_Supper
	.2byte 0

LittlerootTown_EventScript_StepOffTruckMale::
	lockall
	setvar VAR_0x8004, 5
	setvar VAR_0x8005, 8
	call LittlerootTown_EventScript_GoInsideWithMom
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	warpsilent MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 8, 8
	waitstate
	releaseall
	end

LittlerootTown_EventScript_StepOffTruckFemale::
	lockall
	setvar VAR_0x8004, 14
	setvar VAR_0x8005, 8
	call LittlerootTown_EventScript_GoInsideWithMom
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	warpsilent MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, 2, 8
	waitstate
	releaseall
	end

LittlerootTown_EventScript_GoInsideWithMom::
	delay 15
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, LittlerootTown_Movement_PlayerStepOffTruck
	waitmovement 0
	opendoor VAR_0x8004, VAR_0x8005
	waitdooranim
	addobject LOCALID_LITTLEROOT_MOM
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitHouse
	waitmovement 0
	closedoor VAR_0x8004, VAR_0x8005
	waitdooranim
	delay 10
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerAtTruck
	waitmovement 0
	msgbox LittlerootTown_Text_OurNewHomeLetsGoInside, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachDoor
	applymovement LOCALID_PLAYER, LittlerootTown_Movement_PlayerApproachDoor
	waitmovement 0
	opendoor VAR_0x8004, VAR_0x8005
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomEnterHouse
	applymovement LOCALID_PLAYER, LittlerootTown_Movement_PlayerEnterHouse
	waitmovement 0
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	setvar VAR_LITTLEROOT_INTRO_STATE, 3
	hideplayer
	closedoor VAR_0x8004, VAR_0x8005
	waitdooranim
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	return

LittlerootTown_Movement_MomExitHouse:
	walk_down
	step_end

LittlerootTown_Movement_MomApproachPlayerAtTruck:
	walk_down
	walk_in_place_faster_left
	step_end

LittlerootTown_Movement_MomApproachDoor:
	delay_16
	delay_8
	walk_up
	step_end

LittlerootTown_Movement_MomEnterHouse:
	walk_up
	set_invisible
	step_end

LittlerootTown_Movement_PlayerApproachDoor:
	delay_16
	delay_8
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_PlayerEnterHouse:
	walk_up
	walk_up
	step_end

LittlerootTown_Movement_PlayerStepOffTruck:
	jump_right
	delay_16
	delay_16
	delay_16
	step_end

LittlerootTown_EventScript_BeginDexUpgradeScene::
	lockall
	playse SE_PIN
	applymovement LOCALID_LITTLEROOT_BIRCH, Common_Movement_ExclamationMark
	waitmovement 0
	delay 80
	msgbox LittlerootTown_Text_BirchSomethingToShowYouAtLab, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_RIVAL
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCH
	delay 20
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	releaseall
	end

LittlerootTown_OnWarp:
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_EventScript_SetRivalBirchPosForDexUpgrade
	.2byte 0

LittlerootTown_EventScript_SetRivalBirchPosForDexUpgrade::
	addobject LOCALID_LITTLEROOT_BIRCH
	addobject LOCALID_LITTLEROOT_RIVAL
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_SetRivalBirchPosForDexUpgradeMale
	goto LittlerootTown_EventScript_SetRivalBirchPosForDexUpgradeFemale
	end

LittlerootTown_EventScript_SetRivalBirchPosForDexUpgradeMale::
	setobjectxy LOCALID_LITTLEROOT_RIVAL, 6, 10
	setobjectxy LOCALID_LITTLEROOT_BIRCH, 5, 10
	end

LittlerootTown_EventScript_SetRivalBirchPosForDexUpgradeFemale::
	setobjectxy LOCALID_LITTLEROOT_RIVAL, 13, 10
	setobjectxy LOCALID_LITTLEROOT_BIRCH, 14, 10
	end

LittlerootTown_EventScript_FatMan::
	goto_if_ge VAR_POST_GAME_STATE, 13, Homecoming_EventScript_FatMan
	msgbox LittlerootTown_Text_CanUsePCToStoreItems, MSGBOX_NPC
	end

LittlerootTown_EventScript_Boy::
	goto_if_ge VAR_POST_GAME_STATE, 13, Homecoming_EventScript_Boy
	msgbox LittlerootTown_Text_BirchSpendsDaysInLab, MSGBOX_NPC
	end

LittlerootTown_EventScript_Twin::
	goto_if_ge VAR_POST_GAME_STATE, 13, Homecoming_EventScript_Twin
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, LittlerootTown_EventScript_GoodLuck
	goto_if_set FLAG_RESCUED_BIRCH, LittlerootTown_EventScript_YouSavedBirch
	goto_if_ne VAR_LITTLEROOT_TOWN_STATE, 0, LittlerootTown_EventScript_GoSaveBirch
	msgbox LittlerootTown_Text_IfYouGoInGrassPokemonWillJumpOut, MSGBOX_DEFAULT
	release
	end

LittlerootTown_EventScript_GoSaveBirch::
	special GetPlayerBigGuyGirlString
	msgbox LittlerootTown_Text_CanYouGoSeeWhatsHappening, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LITTLEROOT_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setvar VAR_LITTLEROOT_TOWN_STATE, 2
	release
	end

LittlerootTown_EventScript_YouSavedBirch::
	special GetPlayerBigGuyGirlString
	msgbox LittlerootTown_Text_YouSavedBirch, MSGBOX_DEFAULT
	release
	end

LittlerootTown_EventScript_GoodLuck::
	msgbox LittlerootTown_Text_GoodLuckCatchingPokemon, MSGBOX_DEFAULT
	release
	end

LittlerootTown_EventScript_NeedPokemonTriggerLeft::
	lockall
	applymovement LOCALID_LITTLEROOT_TWIN, LittlerootTown_Movement_TwinApproachPlayerLeft
	waitmovement 0
	call LittlerootTown_EventScript_DangerousWithoutPokemon
	applymovement LOCALID_LITTLEROOT_TWIN, LittlerootTown_Movement_TwinReturnLeft
	waitmovement 0
	releaseall
	end

LittlerootTown_EventScript_DangerousWithoutPokemon::
	msgbox LittlerootTown_Text_IfYouGoInGrassPokemonWillJumpOut, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LITTLEROOT_TWIN, LittlerootTown_Movement_TwinPushPlayerFromRoute
	applymovement LOCALID_PLAYER, LittlerootTown_Movement_PushPlayerBackFromRoute
	waitmovement 0
	msgbox LittlerootTown_Text_DangerousIfYouDontHavePokemon, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_Movement_TwinApproachPlayerLeft:
	face_right
	delay_8
	disable_jump_landing_ground_effect
	jump_in_place_right
	delay_8
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_left
	face_down
	step_end

LittlerootTown_Movement_TwinPushPlayerFromRoute:
	walk_down
	step_end

LittlerootTown_Movement_TwinReturnLeft:
	walk_right
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_down
	step_end

LittlerootTown_Movement_PushPlayerBackFromRoute:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

LittlerootTown_EventScript_NeedPokemonTriggerRight::
	lockall
	applymovement LOCALID_LITTLEROOT_TWIN, LittlerootTown_Movement_TwinApproachPlayerRight
	waitmovement 0
	call LittlerootTown_EventScript_DangerousWithoutPokemon
	applymovement LOCALID_LITTLEROOT_TWIN, LittlerootTown_Movement_TwinReturnRight
	waitmovement 0
	releaseall
	end

LittlerootTown_Movement_TwinApproachPlayerRight:
	face_right
	delay_8
	disable_jump_landing_ground_effect
	jump_in_place_right
	delay_8
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_right
	face_down
	step_end

LittlerootTown_Movement_TwinReturnRight:
	walk_left
	walk_down
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

LittlerootTown_EventScript_GoSaveBirchTrigger::
	lockall
	applymovement LOCALID_LITTLEROOT_TWIN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	special GetPlayerBigGuyGirlString
	msgbox LittlerootTown_Text_CanYouGoSeeWhatsHappening, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LITTLEROOT_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setvar VAR_LITTLEROOT_TOWN_STATE, 2
	releaseall
	end

LittlerootTown_EventScript_TownSign::
	msgbox LittlerootTown_Text_TownSign, MSGBOX_SIGN
	end

LittlerootTown_EventScript_BirchsLabSign::
	msgbox LittlerootTown_Text_ProfBirchsLab, MSGBOX_SIGN
	end

LittlerootTown_EventScript_BrendansHouseSign::
	lockall
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_PlayersHouseSignMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_BirchsHouseSignFemale
	releaseall
	end

LittlerootTown_EventScript_PlayersHouseSignMale::
	msgbox LittlerootTown_Text_PlayersHouse, MSGBOX_DEFAULT
	return

LittlerootTown_EventScript_BirchsHouseSignFemale::
	msgbox LittlerootTown_Text_ProfBirchsHouse, MSGBOX_DEFAULT
	return

LittlerootTown_EventScript_MaysHouseSign::
	lockall
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_BirchsHouseSignMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_PlayersHouseSignFemale
	releaseall
	end

LittlerootTown_EventScript_BirchsHouseSignMale::
	msgbox LittlerootTown_Text_ProfBirchsHouse, MSGBOX_DEFAULT
	return

LittlerootTown_EventScript_PlayersHouseSignFemale::
	msgbox LittlerootTown_Text_PlayersHouse, MSGBOX_DEFAULT
	return

LittlerootTown_EventScript_GiveRunningShoesTrigger0::
	lockall
	setvar VAR_0x8008, 0
	setobjectxy LOCALID_LITTLEROOT_MOM, 10, 9
	goto LittlerootTown_EventScript_GiveRunningShoesTrigger
	end

LittlerootTown_EventScript_GiveRunningShoesTrigger1::
	lockall
	setvar VAR_0x8008, 1
	setobjectxy LOCALID_LITTLEROOT_MOM, 11, 9
	goto LittlerootTown_EventScript_GiveRunningShoesTrigger
	end

LittlerootTown_EventScript_GiveRunningShoesTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto LittlerootTown_EventScript_GiveRunningShoesTrigger
	end

LittlerootTown_EventScript_GiveRunningShoesTrigger3::
	lockall
	setvar VAR_0x8008, 3
	goto LittlerootTown_EventScript_GiveRunningShoesTrigger
	end

LittlerootTown_EventScript_GiveRunningShoesTrigger4::
	lockall
	setvar VAR_0x8008, 4
	goto LittlerootTown_EventScript_GiveRunningShoesTrigger
	end

LittlerootTown_EventScript_GiveRunningShoesTrigger5::
	lockall
	setvar VAR_0x8008, 5
	goto LittlerootTown_EventScript_GiveRunningShoesTrigger
	end

LittlerootTown_EventScript_GiveRunningShoesTrigger::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_MomNoticePlayerMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_MomNoticePlayerFemale
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_SetHomeDoorCoordsMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_SetHomeDoorCoordsFemale
	msgbox LittlerootTown_Text_WaitPlayer, MSGBOX_DEFAULT
	closemessage
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_MomApproachPlayerMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_MomApproachPlayerFemale
	call LittlerootTown_EventScript_GiveRunningShoes
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_MomReturnHomeMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_MomReturnHomeFemale
	goto LittlerootTown_EventScript_SetReceivedRunningShoes
	end

LittlerootTown_EventScript_SetHomeDoorCoordsMale::
	setvar VAR_0x8009, 5
	setvar VAR_0x800A, 8
	return

LittlerootTown_EventScript_SetHomeDoorCoordsFemale::
	setvar VAR_0x8009, 14
	setvar VAR_0x800A, 8
	return

LittlerootTown_EventScript_MomNoticePlayerMale::
	applymovement LOCALID_LITTLEROOT_MOM, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

LittlerootTown_EventScript_MomNoticePlayerFemale::
	applymovement LOCALID_LITTLEROOT_MOM, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerMale::
	call_if_eq VAR_0x8008, 0, LittlerootTown_EventScript_MomApproachPlayer0
	call_if_eq VAR_0x8008, 1, LittlerootTown_EventScript_MomApproachPlayer1
	call_if_eq VAR_0x8008, 2, LittlerootTown_EventScript_MomApproachPlayerMale2
	call_if_eq VAR_0x8008, 3, LittlerootTown_EventScript_MomApproachPlayerMale3
	call_if_eq VAR_0x8008, 4, LittlerootTown_EventScript_MomApproachPlayerMale4
	call_if_eq VAR_0x8008, 5, LittlerootTown_EventScript_MomApproachPlayerMale5
	return

LittlerootTown_EventScript_MomApproachPlayerFemale::
	call_if_eq VAR_0x8008, 0, LittlerootTown_EventScript_MomApproachPlayer0
	call_if_eq VAR_0x8008, 1, LittlerootTown_EventScript_MomApproachPlayer1
	call_if_eq VAR_0x8008, 2, LittlerootTown_EventScript_MomApproachPlayerFemale2
	call_if_eq VAR_0x8008, 3, LittlerootTown_EventScript_MomApproachPlayerFemale3
	call_if_eq VAR_0x8008, 4, LittlerootTown_EventScript_MomApproachPlayerFemale4
	call_if_eq VAR_0x8008, 5, LittlerootTown_EventScript_MomApproachPlayerFemale5
	return

LittlerootTown_EventScript_MomApproachPlayer0::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayer0
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayer1::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayer1
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerMale2::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerMale2
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerMale3::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerMale3
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerMale4::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerMale4
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerMale5::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerMale5
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerFemale2::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerFemale2
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerFemale3::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerFemale3
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerFemale4::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerFemale4
	waitmovement 0
	return

LittlerootTown_EventScript_MomApproachPlayerFemale5::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomApproachPlayerFemale5
	waitmovement 0
	return

LittlerootTown_EventScript_MomReturnHomeMale::
	call_if_eq VAR_0x8008, 0, LittlerootTown_EventScript_MomReturnHome0
	call_if_eq VAR_0x8008, 1, LittlerootTown_EventScript_MomReturnHome1
	call_if_eq VAR_0x8008, 2, LittlerootTown_EventScript_MomReturnHomeMale2
	call_if_eq VAR_0x8008, 3, LittlerootTown_EventScript_MomReturnHomeMale3
	call_if_eq VAR_0x8008, 4, LittlerootTown_EventScript_MomReturnHomeMale4
	call_if_eq VAR_0x8008, 5, LittlerootTown_EventScript_MomReturnHomeMale5
	return

LittlerootTown_EventScript_MomReturnHomeFemale::
	call_if_eq VAR_0x8008, 0, LittlerootTown_EventScript_MomReturnHome0
	call_if_eq VAR_0x8008, 1, LittlerootTown_EventScript_MomReturnHome1
	call_if_eq VAR_0x8008, 2, LittlerootTown_EventScript_MomReturnHomeFemale2
	call_if_eq VAR_0x8008, 3, LittlerootTown_EventScript_MomReturnHomeFemale3
	call_if_eq VAR_0x8008, 4, LittlerootTown_EventScript_MomReturnHomeFemale4
	call_if_eq VAR_0x8008, 5, LittlerootTown_EventScript_MomReturnHomeFemale5
	return

LittlerootTown_EventScript_MomReturnHome0::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHome0
	waitmovement 0
	return

LittlerootTown_EventScript_MomReturnHome1::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHome1
	waitmovement 0
	return

LittlerootTown_EventScript_MomReturnHomeMale2::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeMale2
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_EventScript_MomReturnHomeMale3::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeMale3
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_EventScript_MomReturnHomeMale4::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeMale4
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_EventScript_MomReturnHomeMale5::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeMale5
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_EventScript_MomReturnHomeFemale2::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeFemale2
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_EventScript_MomReturnHomeFemale3::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeFemale3
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_EventScript_MomReturnHomeFemale4::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeFemale4
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_EventScript_MomReturnHomeFemale5::
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomReturnHomeFemale5
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	return

LittlerootTown_Movement_MomApproachPlayer0:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_Movement_MomApproachPlayer1:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_Movement_MomApproachPlayerMale2:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

LittlerootTown_Movement_MomApproachPlayerMale3:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

LittlerootTown_Movement_MomApproachPlayerMale4:
	walk_right
	walk_right
	step_end

LittlerootTown_Movement_MomApproachPlayerMale5:
	walk_right
	walk_right
	walk_right
	step_end

LittlerootTown_Movement_MomApproachPlayerFemale2:
	walk_left
	walk_left
	walk_left
	step_end

LittlerootTown_Movement_MomApproachPlayerFemale3:
	walk_left
	walk_left
	step_end

LittlerootTown_Movement_MomApproachPlayerFemale4:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

LittlerootTown_Movement_MomApproachPlayerFemale5:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

LittlerootTown_Movement_MomReturnHome0:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

LittlerootTown_Movement_MomReturnHome1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

LittlerootTown_Movement_MomReturnHomeMale2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomReturnHomeMale3:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomReturnHomeMale4:
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomReturnHomeMale5:
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomReturnHomeFemale2:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomReturnHomeFemale3:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomReturnHomeFemale4:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomReturnHomeFemale5:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_Movement_MomExitThroughDoor:
	walk_up
	step_end

LittlerootTown_EventScript_Mom::
	lock
	faceplayer
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_EventScript_SetHomeDoorCoordsMale
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_EventScript_SetHomeDoorCoordsFemale
	call LittlerootTown_EventScript_GiveRunningShoes
	applymovement LOCALID_LITTLEROOT_MOM, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	opendoor VAR_0x8009, VAR_0x800A
	waitdooranim
	applymovement LOCALID_LITTLEROOT_MOM, LittlerootTown_Movement_MomExitThroughDoor
	waitmovement 0
	hideobjectat LOCALID_LITTLEROOT_MOM, MAP_LITTLEROOT_TOWN
	closedoor VAR_0x8009, VAR_0x800A
	waitdooranim
	goto LittlerootTown_EventScript_SetReceivedRunningShoes
	end

LittlerootTown_EventScript_SetReceivedRunningShoes::
	removeobject LOCALID_LITTLEROOT_MOM
	setflag FLAG_SYS_B_DASH
	setvar VAR_LITTLEROOT_TOWN_STATE, 4
	release
	end

LittlerootTown_EventScript_GiveRunningShoes::
	@ Registones: you wear the RUNNING SHOES from the first minute, so all she brings is the SUITCASE
	msgbox LittlerootTown_Text_WearTheseRunningShoes, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_RUNNING_SHOES
	msgbox LittlerootTown_Text_PackedSuitcase, MSGBOX_DEFAULT
	giveitem ITEM_SUITCASE
	msgbox LittlerootTown_Text_ComeHomeIfAnythingHappens, MSGBOX_DEFAULT
	closemessage
	delay 30
	return

LittlerootTown_Text_OurNewHomeLetsGoInside:
	.string "MOM: {PLAYER}, we're here, honey!\p"
	.string "It must be tiring riding with our things\n"
	.string "in the moving truck.\p"
	.string "Well, this is BROOKLET TOWN.\p"
	.string "How do you like it?\n"
	.string "This is our new home!\p"
	.string "It has a quaint feel, but it seems to be\n"
	.string "an easy place to live, don't you think?\p"
	.string "And, you get your own room, {PLAYER}!\n"
	.string "Let's go inside.$"

LittlerootTown_Text_WaitPlayer:
	.string "MOM: Wait, {PLAYER}!$"

LittlerootTown_Text_WearTheseRunningShoes:
	.string "MOM: {PLAYER}! {PLAYER}! Did you\n"
	.string "introduce yourself to DR. RICHARDS?\p"
	.string "Oh! What an adorable POKéMON!\n"
	.string "From DR. RICHARDS? How nice!\p"
	.string "You're your father's child, all right.\n"
	.string "You look good together with POKéMON!\p"
	.string "And I see you've got your RUNNING SHOES\n"
	.string "on already. That's my kid.$"

LittlerootTown_Text_PackedSuitcase:
	.string "MOM: Here, take this! I packed all your\n"
	.string "outfits in a SUITCASE.\p"
	.string "You always did like dressing up as\n"
	.string "heroes, you and JAMES.\p"
	.string "It's with the KEY ITEMS in your BAG.\n"
	.string "USE it whenever you want to change!$"

LittlerootTown_Text_ComeHomeIfAnythingHappens:
	.string "MOM: … … … … … … … …\n"
	.string "… … … … … … … …\p"
	.string "To think that you have your very own\n"
	.string "POKéMON now…\l"
	.string "Your father will be overjoyed.\p"
	.string "…But please be careful.\n"
	.string "If anything happens, you can come home.\p"
	.string "Go on, go get them, honey!$"

LittlerootTown_Text_CanUsePCToStoreItems:
	.string "My grandson says he saw DR. RICHARDS\n"
	.string "get a book off the top shelf without\l"
	.string "standing up.\p"
	.string "From across the room! I told him to\n"
	.string "stop making up stories.$"

LittlerootTown_Text_BirchSpendsDaysInLab:
	.string "DR. RICHARDS is the smartest man in\n"
	.string "TITAN. Just ask him!\p"
	.string "He had a roommate in college who was\n"
	.string "almost as smart. Something went wrong\l"
	.string "between those two.\p"
	.string "Don't say that name in the LAB. He\n"
	.string "goes very quiet.$"

LittlerootTown_Text_IfYouGoInGrassPokemonWillJumpOut:
	.string "Um, um, um!\p"
	.string "If you go outside and go in the grass,\n"
	.string "wild POKéMON will jump out!$"

LittlerootTown_Text_DangerousIfYouDontHavePokemon:
	.string "It's dangerous if you don't have\n"
	.string "your own POKéMON.$"

LittlerootTown_Text_CanYouGoSeeWhatsHappening:
	.string "Um, hi!\p"
	.string "There's a POKéMON out there, and it\n"
	.string "sounds all mixed up!\p"
	.string "And somebody's yelling! I think it's\n"
	.string "DR. RICHARDS!\p"
	.string "I want to go see what's going on,\n"
	.string "but I don't have any POKéMON…\p"
	.string "Can you go see what's happening\n"
	.string "for me?$"

LittlerootTown_Text_YouSavedBirch:
	.string "You saved DR. RICHARDS!\n"
	.string "I'm so glad!$"

LittlerootTown_Text_GoodLuckCatchingPokemon:
	.string "Are you going to catch POKéMON?\n"
	.string "Good luck!$"

LittlerootTown_Text_TownSign:
	.string "BROOKLET TOWN\n"
	.string "“A town that can't be shaded any hue.”$"

LittlerootTown_Text_ProfBirchsLab:
	.string "DR. RICHARDS'S POKéMON LAB$"

LittlerootTown_Text_PlayersHouse:
	.string "{PLAYER}'s HOUSE$"

LittlerootTown_Text_ProfBirchsHouse:
	.string "DR. RICHARDS'S HOUSE$"

LittlerootTown_Text_BirchSomethingToShowYouAtLab:
	.string "DR. RICHARDS: Well, well, {PLAYER}{KUN}!\n"
	.string "That was good work out there!\p"
	.string "I knew there was something special\n"
	.string "about you when I first saw you,\l"
	.string "but I never expected this.\p"
	.string "Oh, yes. Do you still have the POKéDEX\n"
	.string "I gave you?\p"
	.string "I have something to show you.\n"
	.string "Let's go to my LAB.$"

@ ==== THE CAPTAIN: everything from here on is written by scripts/post/part4/install.py
@ TEMP_13 the CAPTAIN and the gym guide, 14 MOM and JAMES outside, 15 LOGAN, 16 the CAPTAIN without his shield
Homecoming_EventScript_SetUp::
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	goto_if_lt VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 16, Common_EventScript_NopReturn
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Abyss_EventScript_Home_SetUp
	clearflag FLAG_TEMP_14
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Homecoming_EventScript_MomLeavesBrendans
	call_if_eq VAR_RESULT, FEMALE, Homecoming_EventScript_MomLeavesMays
	goto_if_eq VAR_POST_GAME_STATE, 15, Homecoming_EventScript_SetUpNobodySmiles
	savebgm MUS_RS_HOMECOMING
	setobjectxyperm LOCALID_LITTLEROOT_TWIN, 13, 12
	setobjectmovementtype LOCALID_LITTLEROOT_TWIN, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_PARTY_FAT_MAN, 11, 13
	setobjectmovementtype LOCALID_PARTY_FAT_MAN, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_PARTY_BOY, 10, 12
	setobjectmovementtype LOCALID_PARTY_BOY, MOVEMENT_TYPE_FACE_RIGHT
	call_if_eq VAR_POST_GAME_STATE, 13, Homecoming_EventScript_HeIsHere
	call_if_eq VAR_POST_GAME_STATE, 14, Homecoming_EventScript_JamesIsDownThere
	return

Homecoming_EventScript_HeIsHere::
	clearflag FLAG_TEMP_13
	return

Homecoming_EventScript_JamesIsDownThere::
	setobjectxyperm LOCALID_PARTY_JAMES, 0, 0
	setobjectmovementtype LOCALID_PARTY_JAMES, MOVEMENT_TYPE_FACE_DOWN
	return

Homecoming_EventScript_SetUpNobodySmiles::
	clearflag FLAG_TEMP_16
	savebgm MUS_NONE
	setobjectxyperm LOCALID_PARTY_MOM, 11, 17
	setobjectmovementtype LOCALID_PARTY_MOM, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_LITTLEROOT_TWIN, 11, 18
	setobjectmovementtype LOCALID_LITTLEROOT_TWIN, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_PARTY_FAT_MAN, 11, 16
	setobjectmovementtype LOCALID_PARTY_FAT_MAN, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_PARTY_BOY, 12, 17
	setobjectmovementtype LOCALID_PARTY_BOY, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_PARTY_JAMES, 8, 17
	setobjectmovementtype LOCALID_PARTY_JAMES, MOVEMENT_TYPE_FACE_RIGHT
	return

Homecoming_EventScript_MomLeavesBrendans::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	return

Homecoming_EventScript_MomLeavesMays::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	return

Homecoming_EventScript_MomReturnsBrendans::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	return

Homecoming_EventScript_MomReturnsMays::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	return

Homecoming_EventScript_Twin::
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Abyss_EventScript_Home_Twin
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 16, Homecoming_EventScript_TwinAfter
	msgbox Homecoming_Text_Twin, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_TwinAfter::
	msgbox Homecoming_Text_TwinAfter, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_FatMan::
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Abyss_EventScript_Home_FatMan
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 16, Homecoming_EventScript_FatManAfter
	msgbox Homecoming_Text_FatMan, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_FatManAfter::
	msgbox Homecoming_Text_FatManAfter, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_Boy::
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Abyss_EventScript_Home_Boy
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 16, Homecoming_EventScript_BoyAfter
	msgbox Homecoming_Text_Boy, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_BoyAfter::
	msgbox Homecoming_Text_BoyAfter, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_Mom::
	lock
	faceplayer
	msgbox Homecoming_Text_Mom, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_James::
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Abyss_EventScript_Home_James
	lock
	faceplayer
	msgbox Homecoming_Text_James, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_Guide::
	lock
	faceplayer
	msgbox Homecoming_Text_Guide, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_Captain::
	call Abyss_EventScript_IsItTheParty
	goto_if_eq VAR_RESULT, FALSE, Abyss_EventScript_Home_Captain
	lock
	faceplayer
	goto_if_set FLAG_TEMP_17, Homecoming_EventScript_CaptainAgain
	setflag FLAG_TEMP_17
	msgbox Homecoming_Text_Cap, MSGBOX_YESNO
	goto Homecoming_EventScript_WalkAnOldMan
	end

Homecoming_EventScript_CaptainAgain::
	msgbox Homecoming_Text_CapAgain, MSGBOX_YESNO
Homecoming_EventScript_WalkAnOldMan::
	goto_if_eq VAR_RESULT, YES, Homecoming_EventScript_DownWeGo
	msgbox Homecoming_Text_CapWait, MSGBOX_DEFAULT
	release
	end

Homecoming_EventScript_DownWeGo::
	msgbox Homecoming_Text_CapYes, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	fadescreen FADE_TO_BLACK
	setvar VAR_POST_GAME_STATE, 14
	setflag FLAG_FACING_THE_CAPTAIN
	delay 30
	playse SE_EXIT
	delay 30
	warpsilent MAP_BROOKLET_BUNKER_B1F, 18, 5
	waitstate
	end

Homecoming_EventScript_TheyHeard::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	delay 60
	msgbox Homecoming_Text_Folks, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox Homecoming_Text_Nobody, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Homecoming_Text_Cake, MSGBOX_DEFAULT
	closemessage
	delay 50
	playse SE_LEDGE
	applymovement LOCALID_PARTY_MOM, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PARTY_MOM
	delay 14
	delay 20
	msgbox Homecoming_Text_OnShield, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PARTY_CAPTAIN_BARE, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PARTY_CAPTAIN_BARE
	msgbox Homecoming_Text_Sweetheart, MSGBOX_DEFAULT
	closemessage
	playse SE_LEDGE
	applymovement LOCALID_LITTLEROOT_TWIN, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_LITTLEROOT_TWIN
	delay 14
	playse SE_LEDGE
	applymovement LOCALID_PARTY_FAT_MAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PARTY_FAT_MAN
	delay 14
	playse SE_LEDGE
	applymovement LOCALID_PARTY_BOY, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PARTY_BOY
	delay 14
	delay 60
	msgbox Homecoming_Text_FolksTwo, MSGBOX_DEFAULT
	closemessage
	delay 70
	msgbox Homecoming_Text_NobodyLeft, MSGBOX_DEFAULT
	closemessage
	delay 40
	clearflag FLAG_TEMP_15
	addobject LOCALID_PARTY_LOGAN
	applymovement LOCALID_PARTY_LOGAN, Homecoming_EventScript_M_LoganComes
	waitmovement LOCALID_PARTY_LOGAN
	applymovement LOCALID_PARTY_CAPTAIN_BARE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PARTY_CAPTAIN_BARE
	msgbox Homecoming_Text_Logan, MSGBOX_DEFAULT
	msgbox Homecoming_Text_LoganEar, MSGBOX_DEFAULT
	closemessage
	delay 50
	applymovement LOCALID_PARTY_CAPTAIN_BARE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PARTY_CAPTAIN_BARE
	msgbox Homecoming_Text_CapV, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Homecoming_Text_LoganGo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PARTY_LOGAN, Homecoming_EventScript_M_LoganLeads
	applymovement LOCALID_PARTY_CAPTAIN_BARE, Homecoming_EventScript_M_CaptainFollows
	waitmovement LOCALID_PARTY_LOGAN
	waitmovement LOCALID_PARTY_CAPTAIN_BARE
	removeobject LOCALID_PARTY_LOGAN
	removeobject LOCALID_PARTY_CAPTAIN_BARE
	delay 50
	applymovement LOCALID_PARTY_MOM, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_LITTLEROOT_TWIN, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PARTY_FAT_MAN, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PARTY_BOY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PARTY_MOM
	waitmovement LOCALID_LITTLEROOT_TWIN
	waitmovement LOCALID_PARTY_FAT_MAN
	waitmovement LOCALID_PARTY_BOY
	delay 20
	msgbox Homecoming_Text_JamesTray, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PARTY_MOM, Homecoming_EventScript_M_MomComes
	waitmovement LOCALID_PARTY_MOM
	msgbox Homecoming_Text_MomTray, MSGBOX_DEFAULT
	msgbox Homecoming_Text_JamesLooks, MSGBOX_DEFAULT
	closemessage
	delay 50
	playbgm MUS_RS_HEROES, TRUE
	msgbox Homecoming_Text_MomCake, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Homecoming_Text_JamesHome, MSGBOX_DEFAULT
	closemessage
	delay 40
	fadescreen FADE_TO_BLACK
	delay 60
	msgbox Homecoming_Text_CakeIsGood, MSGBOX_DEFAULT
	closemessage
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Homecoming_EventScript_MomReturnsBrendans
	call_if_eq VAR_RESULT, FEMALE, Homecoming_EventScript_MomReturnsMays
	setvar VAR_POST_GAME_STATE, 16
	delay 30
	warpsilent MAP_LITTLEROOT_TOWN, 11, 14
	waitstate
	end

Homecoming_EventScript_M_LoganComes:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

Homecoming_EventScript_M_LoganLeads:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Homecoming_EventScript_M_CaptainFollows:
	delay_16
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Homecoming_EventScript_M_MomComes:
	walk_left
	walk_left
	step_end

Homecoming_Text_Mom:
	.string "MOM: He's come HOME, {PLAYER}! CAPTAIN\n"
	.string "GRANT! In MY town!\p"
	.string "MOM: You're SOAKED. Have you been in\n"
	.string "the sea? He was just asking whether\l"
	.string "you'd been in the sea.$"

Homecoming_Text_Twin:
	.string "He carried me round the WHOLE TOWN! On\n"
	.string "his SHIELD! TWICE!$"

Homecoming_Text_FatMan:
	.string "He shook my hand. I'm never washing it.\n"
	.string "Well. Not until THURSDAY.\p"
	.string "He wanted to know where the DOCTOR\n"
	.string "keeps that gauntlet of yours. I said,\l"
	.string "what gauntlet? He laughed. He's got a\l"
	.string "LOVELY laugh.$"

Homecoming_Text_Boy:
	.string "He slept in the ice for FIFTY-ONE\n"
	.string "YEARS! And then he did forty PUSH-UPS!$"

Homecoming_Text_James:
	.string "JAMES: Is this about the phone? I'm not\n"
	.string "cross. You were cold and tired, and it\l"
	.string "was dark.\p"
	.string "JAMES: {PLAYER}, he called me SON.\p"
	.string "… … …\p"
	.string "JAMES: My arm's humming. It must be the\n"
	.string "party.$"

Homecoming_Text_Guide:
	.string "GUIDE: Yo! How's it going, CHAMPION\n"
	.string "{PLAYER}? What a day!\p"
	.string "GUIDE: You know those old speakers in\n"
	.string "the bunker? I've wired them up to the\l"
	.string "whole town. We'll have MUSIC! I've just\l"
	.string "got to find the right button.$"

Homecoming_Text_Cap:
	.string "CAPTAIN: {PLAYER}! There you are.\p"
	.string "{NARRATOR}He looks at your shoes. They're still\n"
	.string "wet.\p"
	.string "CAPTAIN: Fifty-one years, and they\n"
	.string "baked me a CAKE. I've shaken every hand\l"
	.string "in town. And do you know what they all\l"
	.string "say? “You should ask {PLAYER}.”\p"
	.string "CAPTAIN: So you ask me, {PLAYER}.\n"
	.string "Anything you like. But not up here. It's\l"
	.string "such a nice party.\p"
	.string "CAPTAIN: They tell me that there's an\n"
	.string "old bunker under the lab. Would you walk\l"
	.string "an old man down there?$"

Homecoming_Text_CapWait:
	.string "CAPTAIN: Take your time. Feed your\n"
	.string "POKéMON. I've got nowhere else to be.$"

Homecoming_Text_CapAgain:
	.string "CAPTAIN: Ready to walk an old man down\n"
	.string "to that bunker?$"

Homecoming_Text_CapYes:
	.string "CAPTAIN: That's the spirit. You come\n"
	.string "along too, son.\p"
	.string "JAMES: Me? Yes! Yes, SIR!\p"
	.string "CAPTAIN: Down we go.$"

Homecoming_Text_Folks:
	.string "CAPTAIN: Folks! What a DAY! Now, I don't\n"
	.string "know what you think you've heard…$"

Homecoming_Text_Nobody:
	.string "Nobody says anything.$"

Homecoming_Text_Cake:
	.string "MOM: I baked you a CAKE.$"

Homecoming_Text_OnShield:
	.string "TWIN: You put me on your shield.$"

Homecoming_Text_Sweetheart:
	.string "CAPTAIN: Now, sweetheart…$"

Homecoming_Text_FolksTwo:
	.string "CAPTAIN: …Folks?$"

Homecoming_Text_NobodyLeft:
	.string "There's nobody left to smile at.$"

Homecoming_Text_Logan:
	.string "LOGAN: I said that I knew you. It's been\n"
	.string "bothering me all day.\p"
	.string "LOGAN: It was the cereal. I HATED that\n"
	.string "cereal.$"

Homecoming_Text_LoganEar:
	.string "LOGAN: You can take that thing out\n"
	.string "from behind your ear. It's the same tin\l"
	.string "as the helmets. CHUCK wants to hear\l"
	.string "you think.\p"
	.string "LOGAN: We found STRIKE, too. He was in\n"
	.string "the boot of your car. He can't talk, so\l"
	.string "he's written it all down. It's eleven\l"
	.string "pages. You're in ALL of them.\p"
	.string "LOGAN: And a wet kid called PIP turned\n"
	.string "up at my door. He's written nine.$"

Homecoming_Text_CapV:
	.string "CAPTAIN: …You'll want to know who paid\n"
	.string "for it, {PLAYER}. The school. The map. All\l"
	.string "those masks.\p"
	.string "CAPTAIN: I never met him. Nobody has.\n"
	.string "He signs with one letter.\p"
	.string "{NARRATOR}“V.”\p"
	.string "CAPTAIN: I was only ever the smile. HE\n"
	.string "doesn't even show his face.$"

Homecoming_Text_LoganGo:
	.string "LOGAN: Walk.$"

Homecoming_Text_JamesTray:
	.string "JAMES: …What do I do with THIS?$"

Homecoming_Text_MomTray:
	.string "MOM: That's a TRAY, love.$"

Homecoming_Text_JamesLooks:
	.string "JAMES turns it over. It says “DO NOT\n"
	.string "PUT IN THE OVEN”.$"

Homecoming_Text_MomCake:
	.string "MOM: Well. There's a lot of cake left. It\n"
	.string "says WELCOME HOME on it, and I'm not\l"
	.string "scraping that off.\p"
	.string "… … …\p"
	.string "MOM: JAMES, love. You'd better come and\n"
	.string "cut it.$"

Homecoming_Text_JamesHome:
	.string "JAMES: …Me?\p"
	.string "MOM: Well, SOMEBODY'S come home.$"

Homecoming_Text_CakeIsGood:
	.string "It's a very good cake.$"

Homecoming_Text_TwinAfter:
	.string "JAMES let me have the shield! It's a\n"
	.string "SLEDGE now!$"

Homecoming_Text_FatManAfter:
	.string "I ate that cereal every day for forty\n"
	.string "years.\p"
	.string "It wasn't even NICE.$"

Homecoming_Text_BoyAfter:
	.string "I can do SIX push-ups. And they're\n"
	.string "REAL.$"
