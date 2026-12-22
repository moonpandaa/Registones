PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles::
	applymovement LOCALID_PLAYER, Common_Movement_Delay32
	waitmovement 0
	playse SE_DOOR
	setmetatile 5, 0, METATILE_League_DoorOpen + 0, TRUE
	setmetatile 6, 0, METATILE_League_DoorOpen + 1, TRUE
	setmetatile 7, 0, METATILE_League_DoorOpen + 2, TRUE
	setmetatile 5, 1, METATILE_League_DoorOpen + 3, TRUE
	setmetatile 6, 1, METATILE_League_DoorOpen + 4, TRUE
	setmetatile 7, 1, METATILE_League_DoorOpen + 5, TRUE
	setmetatile 5, 2, METATILE_League_DoorOpen + 6, TRUE
	setmetatile 6, 2, METATILE_League_DoorOpen + 7, FALSE
	setmetatile 7, 2, METATILE_League_DoorOpen + 8, TRUE
	special DrawWholeMapView
	return

PokemonLeague_EliteFour_EventScript_WalkInCloseDoor::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp6
	waitmovement 0
	playse SE_TRUCK_DOOR
	setmetatile 4, 12, METATILE_League_EntryShut + 0, TRUE
	setmetatile 5, 12, METATILE_League_EntryShut + 1, TRUE
	setmetatile 6, 12, METATILE_League_EntryShut + 2, TRUE
	setmetatile 7, 12, METATILE_League_EntryShut + 3, TRUE
	setmetatile 8, 12, METATILE_League_EntryShut + 4, TRUE
	setmetatile 4, 13, METATILE_League_EntryShut + 5, TRUE
	setmetatile 5, 13, METATILE_League_EntryShut + 6, TRUE
	setmetatile 6, 13, METATILE_League_EntryShut + 7, TRUE
	setmetatile 7, 13, METATILE_League_EntryShut + 8, TRUE
	setmetatile 8, 13, METATILE_League_EntryShut + 9, TRUE
	special DrawWholeMapView
	return

@ Essentially unused, only necessary when re-entering an Elite Four room after defeating the member, which isnt normally possible
PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom::
	setmetatile 5, 0, METATILE_League_DoorOpen + 0, TRUE
	setmetatile 6, 0, METATILE_League_DoorOpen + 1, TRUE
	setmetatile 7, 0, METATILE_League_DoorOpen + 2, TRUE
	setmetatile 5, 1, METATILE_League_DoorOpen + 3, TRUE
	setmetatile 6, 1, METATILE_League_DoorOpen + 4, TRUE
	setmetatile 7, 1, METATILE_League_DoorOpen + 5, TRUE
	setmetatile 5, 2, METATILE_League_DoorOpen + 6, TRUE
	setmetatile 6, 2, METATILE_League_DoorOpen + 7, FALSE
	setmetatile 7, 2, METATILE_League_DoorOpen + 8, TRUE
	setmetatile 4, 12, METATILE_League_EntryShut + 0, TRUE
	setmetatile 5, 12, METATILE_League_EntryShut + 1, TRUE
	setmetatile 6, 12, METATILE_League_EntryShut + 2, TRUE
	setmetatile 7, 12, METATILE_League_EntryShut + 3, TRUE
	setmetatile 8, 12, METATILE_League_EntryShut + 4, TRUE
	setmetatile 4, 13, METATILE_League_EntryShut + 5, TRUE
	setmetatile 5, 13, METATILE_League_EntryShut + 6, TRUE
	setmetatile 6, 13, METATILE_League_EntryShut + 7, TRUE
	setmetatile 7, 13, METATILE_League_EntryShut + 8, TRUE
	setmetatile 8, 13, METATILE_League_EntryShut + 9, TRUE
	return

PokemonLeague_EliteFour_EventScript_CloseDoor::
	setmetatile 4, 12, METATILE_League_EntryShut + 0, TRUE
	setmetatile 5, 12, METATILE_League_EntryShut + 1, TRUE
	setmetatile 6, 12, METATILE_League_EntryShut + 2, TRUE
	setmetatile 7, 12, METATILE_League_EntryShut + 3, TRUE
	setmetatile 8, 12, METATILE_League_EntryShut + 4, TRUE
	setmetatile 4, 13, METATILE_League_EntryShut + 5, TRUE
	setmetatile 5, 13, METATILE_League_EntryShut + 6, TRUE
	setmetatile 6, 13, METATILE_League_EntryShut + 7, TRUE
	setmetatile 7, 13, METATILE_League_EntryShut + 8, TRUE
	setmetatile 8, 13, METATILE_League_EntryShut + 9, TRUE
	return
