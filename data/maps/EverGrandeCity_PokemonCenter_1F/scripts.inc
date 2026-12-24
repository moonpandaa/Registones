EverGrandeCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

EverGrandeCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_EVER_GRANDE_CITY
	call_if_unset FLAG_MET_SCOTT_IN_EVERGRANDE, EverGrandeCity_PokemonCenter_1F_EventScript_TryShowScott
	end

EverGrandeCity_PokemonCenter_1F_EventScript_TryShowScott::
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_EVER_GRANDE_POKEMON_CENTER_1F_SCOTT
	return

EverGrandeCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_EVER_GRANDE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

EverGrandeCity_PokemonCenter_1F_EventScript_Woman::
	msgbox EverGrandeCity_PokemonCenter_1F_Text_LeagueAfterVictoryRoad, MSGBOX_NPC
	end

EverGrandeCity_PokemonCenter_1F_EventScript_ExpertM::
	msgbox EverGrandeCity_PokemonCenter_1F_Text_BelieveInYourPokemon, MSGBOX_NPC
	end

Citadel_PokemonCenter_1F_EventScript_Kamala::
	lock
	faceplayer
	goto_if_set FLAG_GOT_KAMALA_GIFT, Citadel_PokemonCenter_1F_EventScript_KamalaAfter
	msgbox Citadel_PokemonCenter_1F_Text_KamalaFan, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_KAMALA_GIFT
Citadel_PokemonCenter_1F_EventScript_KamalaAfter::
	msgbox Citadel_PokemonCenter_1F_Text_KamalaSequel, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PokemonCenter_1F_EventScript_Scott::
	lock
	faceplayer
	msgbox EverGrandeCity_PokemonCenter_1F_Text_ScottHappyForYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, EverGrandeCity_PokemonCenter_1F_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, EverGrandeCity_PokemonCenter_1F_EventScript_ScottExit
	call_if_eq VAR_FACING, DIR_WEST, EverGrandeCity_PokemonCenter_1F_EventScript_ScottExit
	addvar VAR_SCOTT_STATE, 1
	setflag FLAG_MET_SCOTT_IN_EVERGRANDE
	playse SE_EXIT
	waitse
	removeobject LOCALID_EVER_GRANDE_SCOTT
	release
	end

EverGrandeCity_PokemonCenter_1F_EventScript_ScottExitNorth::
	applymovement LOCALID_EVER_GRANDE_SCOTT, EverGrandeCity_PokemonCenter_1F_Movement_ScottExitNorth
	waitmovement 0
	return

EverGrandeCity_PokemonCenter_1F_EventScript_ScottExit::
	applymovement LOCALID_EVER_GRANDE_SCOTT, EverGrandeCity_PokemonCenter_1F_Movement_ScottExit
	waitmovement 0
	return

EverGrandeCity_PokemonCenter_1F_Movement_ScottExitNorth:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_down
	walk_down
	step_end

EverGrandeCity_PokemonCenter_1F_Movement_ScottExit:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

EverGrandeCity_PokemonCenter_1F_Text_LeagueAfterVictoryRoad:
	.string "Every clock in CITADEL shows a\n"
	.string "different time.\p"
	.string "We asked the CHAMPION to fix it.\p"
	.string "He said they're all correct.$"

EverGrandeCity_PokemonCenter_1F_Text_BelieveInYourPokemon:
	.string "I was lost in VICTORY ROAD for\n"
	.string "forty years.\p"
	.string "My wife says it was one afternoon.\p"
	.string "Rest up here. The doors up at the\n"
	.string "LEAGUE only open one way.$"

EverGrandeCity_PokemonCenter_1F_Text_ScottHappyForYou:
	.string "SCOTT: {PLAYER}! You made it! All the way\n"
	.string "from the bottom of the list to the\l"
	.string "POKéMON LEAGUE!\p"
	.string "I've told everybody I knew you first.\p"
	.string "Listen… When you get to the end, don't\n"
	.string "believe the clock.\l"
	.string "I don't know why I said that. It just\l"
	.string "popped into my head.\p"
	.string "Go on. Go for greatness!$"

Citadel_PokemonCenter_1F_Text_KamalaFan:
	.string "Oh my gosh. Oh my GOSH.\n"
	.string "You're {PLAYER}!\p"
	.string "KAMALA: I run your fan club!\n"
	.string "It's me and my mom so far.\p"
	.string "I wrote a story about you.\n"
	.string "It's eighty pages.\p"
	.string "You save the world, and then there's\n"
	.string "a dance number.\p"
	.string "Here. For good luck.$"

Citadel_PokemonCenter_1F_Text_KamalaSequel:
	.string "KAMALA: If you win, I have to write\n"
	.string "a sequel.\p"
	.string "Please win. I already have a title.$"
