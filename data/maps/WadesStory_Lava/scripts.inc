WadesStory_Lava_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WadesStory_Lava_OnTransition
	.byte 0

WadesStory_Lava_OnTransition:
	call_if_set FLAG_WADES_BLUE_RULE, WadesStory_EventScript_KnowsBlueRule
	end
