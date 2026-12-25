@ Registones: the hall of doors in DR. ODD's sanctum. Written by scripts/missions/cape/hunt.py
CapeTown_SanctumDoors_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CapeTown_SanctumDoors_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CapeTown_SanctumDoors_OnWarp
	.byte 0

CapeTown_SanctumDoors_OnWarp:
	map_script_2 VAR_TEMP_0, 0, CapeTown_SanctumDoors_EventScript_Turn
	.2byte 0

CapeTown_SanctumDoors_EventScript_Turn::
	getplayerxy VAR_0x8008, VAR_0x8009
	turnobject LOCALID_PLAYER, DIR_NORTH
	goto_if_gt VAR_0x8009, 8, CapeTown_SanctumDoors_EventScript_Turned
	turnobject LOCALID_PLAYER, DIR_SOUTH
CapeTown_SanctumDoors_EventScript_Turned::
	end

CapeTown_SanctumDoors_OnFrame:
	map_script_2 VAR_TEMP_0, 0, CapeTown_SanctumDoors_EventScript_Start
	.2byte 0

CapeTown_SanctumDoors_EventScript_Start::
	setvar VAR_TEMP_0, 1
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_gt VAR_0x8009, 8, CapeTown_SanctumDoors_EventScript_ComeIn
	end

@ far enough in to see all the doors
CapeTown_SanctumDoors_EventScript_ComeIn::
	lockall
	applymovement LOCALID_PLAYER, CapeTown_SanctumDoors_Movement_ComeIn
	waitmovement 0
	releaseall
	end

CapeTown_SanctumDoors_Movement_ComeIn:
	walk_up
	walk_up
	walk_up
	step_end

CapeTown_SanctumDoors_EventScript_Back::
	lockall
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_CAPE_TOWN_SANCTUM_HALL, 2, 4
	waitstate
	releaseall
	end

CapeTown_SanctumDoors_EventScript_No::
	releaseall
	end

CapeTown_SanctumDoors_EventScript_Mountain::
	goto_if_set FLAG_SYS_GAME_CLEAR, CapeTown_SanctumDoors_EventScript_MountainAfter
	msgbox CapeTown_SanctumDoors_Text_Mountain, MSGBOX_SIGN
	end

CapeTown_SanctumDoors_EventScript_MountainAfter::
	msgbox CapeTown_SanctumDoors_Text_MountainAfter, MSGBOX_SIGN
	end

CapeTown_SanctumDoors_EventScript_Forest::
	lockall
	msgbox CapeTown_SanctumDoors_Text_Forest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CapeTown_SanctumDoors_EventScript_No
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	setflag FLAG_CAME_THROUGH_ODD_DOOR
	warpsilent MAP_PETALBURG_WOODS, 15, 9
	waitstate
	releaseall
	end

CapeTown_SanctumDoors_EventScript_Beach::
	lockall
	msgbox CapeTown_SanctumDoors_Text_Beach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CapeTown_SanctumDoors_EventScript_No
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	setflag FLAG_CAME_THROUGH_ODD_DOOR
	warpsilent MAP_ROUTE106, 56, 14
	waitstate
	releaseall
	end

CapeTown_SanctumDoors_EventScript_Ash::
	lockall
	msgbox CapeTown_SanctumDoors_Text_Ash, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CapeTown_SanctumDoors_EventScript_No
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	setflag FLAG_CAME_THROUGH_ODD_DOOR
	warpsilent MAP_ROUTE113, 14, 12
	waitstate
	releaseall
	end

CapeTown_SanctumDoors_Text_Forest:
	.string "Behind the glass there's a forest. You\n"
	.string "can smell wet leaves.\p"
	.string "Step through?$"

CapeTown_SanctumDoors_Text_Beach:
	.string "Behind the glass there's a beach.\n"
	.string "There's sand on this side, too.\p"
	.string "Step through?$"

CapeTown_SanctumDoors_Text_Ash:
	.string "Behind the glass, gray ash is falling on\n"
	.string "a field.\p"
	.string "Step through?$"

CapeTown_SanctumDoors_Text_Mountain:
	.string "Behind the glass there's a mountain, all\n"
	.string "in snow. Something at the top is glowing\l"
	.string "orange.\p"
	.string "A golden seal turns slowly in front of\n"
	.string "it. The label says, “NOT YET.”$"

CapeTown_SanctumDoors_Text_MountainAfter:
	.string "The mountain is quiet. The seal has\n"
	.string "stopped turning.\p"
	.string "Someone has changed the label. It says,\n"
	.string "“WELL DONE.”$"
