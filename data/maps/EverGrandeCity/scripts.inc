EverGrandeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_OnTransition
	.byte 0

EverGrandeCity_OnTransition:
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	end

@ ------------------------------------------------------------------ the stone door with six dots. Only REGIMON can open it
EverGrandeCity_EventScript_SixDotDoor::
	lockall
	msgbox EverGrandeCity_Text_SixDotDoor, MSGBOX_DEFAULT
	goto_if_unset FLAG_RECEIVED_REGIMON, EverGrandeCity_EventScript_DoorStaysShut
	setvar VAR_0x8009, 0
	checkspecies SPECIES_REGIMON
	call_if_eq VAR_RESULT, TRUE, EverGrandeCity_EventScript_BringRegimon
	checkspecies SPECIES_REGIPOWER
	call_if_eq VAR_RESULT, TRUE, EverGrandeCity_EventScript_BringRegipower
	checkspecies SPECIES_REGISPACE
	call_if_eq VAR_RESULT, TRUE, EverGrandeCity_EventScript_BringRegispace
	checkspecies SPECIES_REGITIME
	call_if_eq VAR_RESULT, TRUE, EverGrandeCity_EventScript_BringRegitime
	checkspecies SPECIES_REGIMIND
	call_if_eq VAR_RESULT, TRUE, EverGrandeCity_EventScript_BringRegimind
	checkspecies SPECIES_REGISOUL
	call_if_eq VAR_RESULT, TRUE, EverGrandeCity_EventScript_BringRegisoul
	checkspecies SPECIES_REGIREAL
	call_if_eq VAR_RESULT, TRUE, EverGrandeCity_EventScript_BringRegireal
	goto_if_eq VAR_0x8009, 0, EverGrandeCity_EventScript_WhereIsRegimon
	msgbox EverGrandeCity_Text_BallShakes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, EverGrandeCity_Movement_StepBack
	waitmovement 0
	playse SE_BALL_OPEN
	addobject LOCALID_ROAD_REGIMON
	delay 40
	playmoncry VAR_0x8009, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_ROAD_REGIMON, EverGrandeCity_Movement_PushesDoor
	waitmovement 0
	msgbox EverGrandeCity_Text_HandOnTheDoor, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 4
	applymovement LOCALID_ROAD_REGIMON, EverGrandeCity_Movement_StepsBack
	waitmovement 0
	delay 30
	playse SE_PIN
	turnobject LOCALID_SIX_DOT_DOOR_A, DIR_WEST
	delay 40
	playse SE_PIN
	turnobject LOCALID_SIX_DOT_DOOR_A, DIR_EAST
	delay 34
	playse SE_PIN
	turnobject LOCALID_SIX_DOT_DOOR_A, DIR_NORTH
	delay 28
	playse SE_PIN
	addobject LOCALID_SIX_DOT_DOOR_B
	delay 2
	setflag FLAG_OPENED_SIX_DOT_DOOR
	removeobject LOCALID_SIX_DOT_DOOR_A
	delay 22
	playse SE_PIN
	turnobject LOCALID_SIX_DOT_DOOR_B, DIR_WEST
	delay 80
	msgbox EverGrandeCity_Text_FiveDots, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROAD_REGIMON, EverGrandeCity_Movement_LooksAtLastDot
	waitmovement 0
	msgbox EverGrandeCity_Text_PushesAnyway, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROAD_REGIMON, EverGrandeCity_Movement_PushesDoor
	waitmovement 0
	applymovement LOCALID_ROAD_REGIMON, EverGrandeCity_Movement_StepsBack
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 3
	special ShakeCamera
	delay 24
	turnobject LOCALID_SIX_DOT_DOOR_B, DIR_EAST
	delay 24
	turnobject LOCALID_SIX_DOT_DOOR_B, DIR_NORTH
	waitstate
	setflag FLAG_TEMP_11
	removeobject LOCALID_SIX_DOT_DOOR_B
	playse SE_BANG
	delay 40
	msgbox EverGrandeCity_Text_ClockTicks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROAD_REGIMON, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playmoncry VAR_0x8009, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	playse SE_BALL_OPEN
	setflag FLAG_TEMP_12
	removeobject LOCALID_ROAD_REGIMON
	fadedefaultbgm
	releaseall
	end

EverGrandeCity_EventScript_BringRegimon::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGIMON)
	setvar VAR_0x8009, SPECIES_REGIMON
	return

EverGrandeCity_EventScript_BringRegipower::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGIPOWER)
	setvar VAR_0x8009, SPECIES_REGIPOWER
	return

EverGrandeCity_EventScript_BringRegispace::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGISPACE)
	setvar VAR_0x8009, SPECIES_REGISPACE
	return

EverGrandeCity_EventScript_BringRegitime::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGITIME)
	setvar VAR_0x8009, SPECIES_REGITIME
	return

EverGrandeCity_EventScript_BringRegimind::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGIMIND)
	setvar VAR_0x8009, SPECIES_REGIMIND
	return

EverGrandeCity_EventScript_BringRegisoul::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGISOUL)
	setvar VAR_0x8009, SPECIES_REGISOUL
	return

EverGrandeCity_EventScript_BringRegireal::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGIREAL)
	setvar VAR_0x8009, SPECIES_REGIREAL
	return

EverGrandeCity_EventScript_DoorStaysShut::
	msgbox EverGrandeCity_Text_DoorStaysShut, MSGBOX_DEFAULT
	releaseall
	end

EverGrandeCity_EventScript_WhereIsRegimon::
	msgbox EverGrandeCity_Text_SomebodyWithSixEyes, MSGBOX_DEFAULT
	releaseall
	end

EverGrandeCity_Movement_StepBack:
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

EverGrandeCity_Movement_PushesDoor:
	delay_16
	walk_slow_up
	walk_in_place_slow_up
	delay_16
	step_end

EverGrandeCity_Movement_StepsBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

EverGrandeCity_Movement_LooksAtLastDot:
	emote_question_mark
	delay_16
	delay_16
	delay_16
	step_end

@ WES has been looking at that door for thirty years. He was eating when it opened
EverGrandeCity_EventScript_Wes::
	lock
	faceplayer
	goto_if_set FLAG_OPENED_SIX_DOT_DOOR, EverGrandeCity_EventScript_WesMissedIt
	msgbox EverGrandeCity_Text_WesThirtyYears, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_EventScript_WesMissedIt::
	msgbox EverGrandeCity_Text_WesMissedIt, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_EventScript_VictoryRoadSign::
	msgbox EverGrandeCity_Text_EnteringVictoryRoad, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_CitySign::
	msgbox EverGrandeCity_Text_CitySign, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_PokemonLeagueSign::
	msgbox EverGrandeCity_Text_EnteringPokemonLeague, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_SetVisitedEverGrande::
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setvar VAR_TEMP_1, 1
	end

EverGrandeCity_Text_SixDotDoor:
	.string "A slab of solid stone is standing in\n"
	.string "front of the cave. It has six dots on\l"
	.string "it.$"

EverGrandeCity_Text_DoorStaysShut:
	.string "There's no handle, no lock and no\n"
	.string "keyhole.\p"
	.string "It feels like it's waiting for somebody.\n"
	.string "Not you.$"

EverGrandeCity_Text_SomebodyWithSixEyes:
	.string "You push. Nothing happens.\p"
	.string "It has six dots. Maybe it wants to see\n"
	.string "somebody with six eyes.$"

EverGrandeCity_Text_BallShakes:
	.string "One of your POKé BALLS is shaking.$"

EverGrandeCity_Text_HandOnTheDoor:
	.string "REGIMON puts one hand flat on the\n"
	.string "door.$"

EverGrandeCity_Text_FiveDots:
	.string "POWER. TIME. SPACE. MIND. REALITY.\p"
	.string "Five dots are lit. The last one stays\n"
	.string "dark.$"

EverGrandeCity_Text_PushesAnyway:
	.string "REGIMON looks at the last dot for a\n"
	.string "long time.\p"
	.string "Then it pushes anyway.$"

EverGrandeCity_Text_ClockTicks:
	.string "Cold air comes out of the dark.\p"
	.string "Somewhere far behind the mountain, a\n"
	.string "clock is ticking.$"

EverGrandeCity_Text_WesThirtyYears:
	.string "My granddad tried to open that door\n"
	.string "with a hammer. My dad tried with a\l"
	.string "MACHAMP.\p"
	.string "I've been here for thirty years, and I'm\n"
	.string "trying it with patience.\p"
	.string "I'm going to see it open one day. I'm not\n"
	.string "moving from this spot.\p"
	.string "…Is it lunch yet?$"

EverGrandeCity_Text_WesMissedIt:
	.string "Thirty years. THIRTY YEARS I've been\n"
	.string "looking at that door!\p"
	.string "I look down at my sandwich for ONE\n"
	.string "second!\p"
	.string "…Was it cool? Don't tell me. …Okay, tell\n"
	.string "me.$"

EverGrandeCity_Text_EnteringVictoryRoad:
	.string "ENTERING VICTORY ROAD$"

EverGrandeCity_Text_EnteringPokemonLeague:
	.string "ENTERING POKéMON LEAGUE\n"
	.string "CENTER GATE$"

EverGrandeCity_Text_CitySign:
	.string "CITADEL\p"
	.string "“Everyone's timeline ends up here.\n"
	.string "Please don't walk on the flowers.”$"

