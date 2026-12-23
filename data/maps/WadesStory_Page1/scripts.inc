WadesStory_Page1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WadesStory_Page1_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, WadesStory_Page1_OnFrame
	.byte 0

WadesStory_Page1_OnTransition:
	end

WadesStory_Page1_OnFrame:
	map_script_2 VAR_TEMP_3, 0, WadesStory_EventScript_Page1Begins
	.2byte 0
