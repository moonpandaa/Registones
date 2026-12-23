EverGrandeCity_PhoebesRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, EverGrandeCity_PhoebesRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_PhoebesRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_PhoebesRoom_OnFrame
	.byte 0

EverGrandeCity_PhoebesRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_PhoebesRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_PhoebesRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_PhoebesRoom_OnFrame:
	map_script_2 VAR_ELITE_4_STATE, 1, EverGrandeCity_PhoebesRoom_EventScript_WalkInCloseDoor
	.2byte 0

EverGrandeCity_PhoebesRoom_EventScript_WalkInCloseDoor::
	lockall
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
	setvar VAR_ELITE_4_STATE, 2
	releaseall
	end

EverGrandeCity_PhoebesRoom_OnLoad:
	call_if_set FLAG_DEFEATED_ELITE_4_PHOEBE, EverGrandeCity_PhoebesRoom_EventScript_ResetAdvanceToNextRoom
	call_if_eq VAR_ELITE_4_STATE, 2, EverGrandeCity_PhoebesRoom_EventScript_CloseDoor
	end

EverGrandeCity_PhoebesRoom_EventScript_ResetAdvanceToNextRoom::
	call PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	return

EverGrandeCity_PhoebesRoom_EventScript_CloseDoor::
	call PokemonLeague_EliteFour_EventScript_CloseDoor
	return

EverGrandeCity_PhoebesRoom_EventScript_Phoebe::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ELITE_4_PHOEBE, EverGrandeCity_PhoebesRoom_EventScript_PostBattleSpeech
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_PhoebesRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_PHOEBE, EverGrandeCity_PhoebesRoom_Text_Defeat
	goto EverGrandeCity_PhoebesRoom_EventScript_Defeated
	end

EverGrandeCity_PhoebesRoom_EventScript_PostBattleSpeech::
	msgbox EverGrandeCity_PhoebesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PhoebesRoom_EventScript_Defeated::
	setflag FLAG_DEFEATED_ELITE_4_PHOEBE
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox EverGrandeCity_PhoebesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PhoebesRoom_Text_IntroSpeech:
	.string "HELA: Kneel.\p"
	.string "…\p"
	.string "HELA: No? They never do the first time.\p"
	.string "HELA: I am HELA. I helped build this\n"
	.string "POKéMON LEAGUE. I was in the painting\l"
	.string "on the ceiling. Right in the middle.\p"
	.string "HELA: They painted over me. With\n"
	.string "CLOUDS.\p"
	.string "HELA: Do you know how that feels? To be\n"
	.string "replaced by WEATHER?\p"
	.string "HELA: Every TRAINER meets me in the\n"
	.string "end, little one. You're only early.$"

EverGrandeCity_PhoebesRoom_Text_Defeat:
	.string "The CHAMPION told me I'd lose today.\p"
	.string "He told me at BREAKFAST. I threw a\n"
	.string "spoon at him. He ducked before I picked\l"
	.string "it up.$"

EverGrandeCity_PhoebesRoom_Text_PostBattleSpeech:
	.string "HELA: Go on, then. When you reach his\n"
	.string "room, look up and tell me what's on the\l"
	.string "ceiling. He won't let me see.\p"
	.string "HELA: One more thing. The graves on MT.\n"
	.string "VOR are restless tonight. HE is on that\l"
	.string "mountain.\p"
	.string "HELA: HE used to send me flowers. I\n"
	.string "never wrote back.$"

EverGrandeCity_PhoebesRoom_EventScript_Houndstone::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HOUNDSTONE, CRY_MODE_NORMAL
	msgbox EverGrandeCity_PhoebesRoom_Text_Houndstone, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EverGrandeCity_PhoebesRoom_Text_Houndstone:
	.string "HOUNDSTONE: Hrrrf.\p"
	.string "{NARRATOR}She's been gone for four hundred years,\n"
	.string "and she still sits better than most\l"
	.string "dogs.$"
