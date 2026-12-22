Underwater_SeafloorCavern_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Underwater_SeafloorCavern_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Underwater_SeafloorCavern_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Underwater_SeafloorCavern_OnLoad
	.byte 0

Underwater_SeafloorCavern_OnTransition:
	setflag FLAG_LANDMARK_SEAFLOOR_CAVERN
	goto_if_ge VAR_EISEN_CITY_STATE, 2, Underwater_SeafloorCavern_EventScript_HideSubmarine @ MAGNUS pulled it out
	end

Underwater_SeafloorCavern_EventScript_HideSubmarine::
	setflag FLAG_HIDE_UNDERWATER_SEA_FLOOR_CAVERN_STOLEN_SUBMARINE
	end

Underwater_SeafloorCavern_OnLoad:
	call_if_ge VAR_EISEN_CITY_STATE, 2, Underwater_SeafloorCavern_EventScript_SetSubmarineGoneMetatiles
	end

Underwater_SeafloorCavern_EventScript_SetSubmarineGoneMetatiles::
	setmetatile 5, 3, METATILE_Underwater_RockWall, TRUE
	setmetatile 6, 3, METATILE_Underwater_RockWall, TRUE
	setmetatile 7, 3, METATILE_Underwater_RockWall, TRUE
	setmetatile 8, 3, METATILE_Underwater_RockWall, TRUE
	setmetatile 5, 4, METATILE_Underwater_FloorShadow, FALSE
	setmetatile 6, 4, METATILE_Underwater_FloorShadow, FALSE
	setmetatile 7, 4, METATILE_Underwater_FloorShadow, FALSE
	setmetatile 8, 4, METATILE_Underwater_FloorShadow, FALSE
	setmetatile 5, 5, METATILE_Underwater_FloorShadow, FALSE
	setmetatile 6, 5, METATILE_Underwater_FloorShadow, FALSE
	setmetatile 7, 5, METATILE_Underwater_FloorShadow, FALSE
	setmetatile 8, 5, METATILE_Underwater_FloorShadow, FALSE
	return

@ The submarine is parked in the only way up until MAGNUS moves it
Underwater_SeafloorCavern_OnResume:
	goto_if_lt VAR_EISEN_CITY_STATE, 2, Underwater_SeafloorCavern_EventScript_NoWayUp
	setdivewarp MAP_SEAFLOOR_CAVERN_ENTRANCE, 10, 17
	end

Underwater_SeafloorCavern_EventScript_CheckStolenSub::
	msgbox Underwater_SeafloorCavern_Text_SubExplorer1, MSGBOX_SIGN
	end

Underwater_SeafloorCavern_EventScript_NoWayUp::
	end

Underwater_SeafloorCavern_EventScript_TornRock::
	msgbox Underwater_SeafloorCavern_Text_TornRock, MSGBOX_SIGN
	end

Underwater_SeafloorCavern_Text_SubExplorer1:
	.string "“SUBMARINE EXPLORER 1”\n"
	.string "is painted on the hull.\p"
	.string "Under that, somebody scratched\n"
	.string "“PROPERTY OF STRIKE” with something\l"
	.string "sharp.\p"
	.string "It's jammed into the only way up.\n"
	.string "There's no getting past it.$"

Underwater_SeafloorCavern_Text_TornRock:
	.string "The rock is torn open in the shape of a\n"
	.string "submarine.\p"
	.string "Somebody pulled it out from the other\n"
	.string "side of the sea.\p"
	.string "The way up is clear.$"
