WadesStory_Maze_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WadesStory_Maze_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, WadesStory_Maze_OnFrame
	.byte 0

WadesStory_Maze_OnTransition:
	setflashlevel 4
	end

WadesStory_Maze_OnFrame:
	map_script_2 VAR_TEMP_3, 0, WadesStory_EventScript_MazeBegins
	.2byte 0
