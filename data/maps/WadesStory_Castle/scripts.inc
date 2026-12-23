WadesStory_Castle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WadesStory_Castle_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, WadesStory_Castle_OnFrame
	.byte 0

WadesStory_Castle_OnTransition:
	setflag FLAG_TEMP_11 @ WADE
	end

WadesStory_Castle_OnFrame:
	map_script_2 VAR_TEMP_3, 0, WadesStory_EventScript_CastleBegins
	.2byte 0
