WadesStory_WrongWay_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WadesStory_WrongWay_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, WadesStory_WrongWay_OnFrame
	.byte 0

WadesStory_WrongWay_OnTransition:
	setflag FLAG_HOLDING_IT_WRONG @ Every step goes the other way (src/overworld.c)
	end

WadesStory_WrongWay_OnFrame:
	map_script_2 VAR_TEMP_3, 0, WadesStory_EventScript_WrongWayBegins
	.2byte 0
