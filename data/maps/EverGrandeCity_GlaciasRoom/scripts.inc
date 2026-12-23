EverGrandeCity_GlaciasRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_GlaciasRoom_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, EverGrandeCity_GlaciasRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_GlaciasRoom_OnWarp
	.byte 0

EverGrandeCity_GlaciasRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_GlaciasRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_GlaciasRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_GlaciasRoom_OnFrame:
	map_script_2 VAR_ELITE_4_STATE, 2, EverGrandeCity_GlaciasRoom_EventScript_WalkInCloseDoor
	.2byte 0

EverGrandeCity_GlaciasRoom_EventScript_WalkInCloseDoor::
	lockall
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
	setvar VAR_ELITE_4_STATE, 3
	releaseall
	end

EverGrandeCity_GlaciasRoom_OnLoad:
	call_if_set FLAG_DEFEATED_ELITE_4_GLACIA, EverGrandeCity_GlaciasRoom_EventScript_ResetAdvanceToNextRoom
	call_if_eq VAR_ELITE_4_STATE, 3, EverGrandeCity_GlaciasRoom_EventScript_CloseDoor
	end

EverGrandeCity_GlaciasRoom_EventScript_ResetAdvanceToNextRoom::
	call PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	return

EverGrandeCity_GlaciasRoom_EventScript_CloseDoor::
	call PokemonLeague_EliteFour_EventScript_CloseDoor
	return

EverGrandeCity_GlaciasRoom_EventScript_Glacia::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ELITE_4_GLACIA, EverGrandeCity_GlaciasRoom_EventScript_PostBattleSpeech
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_GlaciasRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GLACIA, EverGrandeCity_GlaciasRoom_Text_Defeat
	goto EverGrandeCity_GlaciasRoom_EventScript_Defeated
	end

EverGrandeCity_GlaciasRoom_EventScript_PostBattleSpeech::
	msgbox EverGrandeCity_GlaciasRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_GlaciasRoom_EventScript_Defeated::
	setflag FLAG_DEFEATED_ELITE_4_GLACIA
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox EverGrandeCity_GlaciasRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_GlaciasRoom_Text_IntroSpeech:
	.string "ARMAGEDDON: I am older than this\n"
	.string "mountain. I am older than the WORD\l"
	.string "mountain.\p"
	.string "ARMAGEDDON: I am ARMAGEDDON. For five\n"
	.string "thousand years I have asked everyone\l"
	.string "the same question. Are you strong\l"
	.string "enough to stay standing?\p"
	.string "ARMAGEDDON: Nobody ever is. It's been a\n"
	.string "very quiet five thousand years.\p"
	.string "ARMAGEDDON: Behind me stand my four\n"
	.string "horsemen!\p"
	.string "…\p"
	.string "ARMAGEDDON: Three. My three horsemen.\n"
	.string "One of them works in accounting now.\p"
	.string "ARMAGEDDON: Now show me who's still\n"
	.string "standing at the end!$"

EverGrandeCity_GlaciasRoom_Text_Defeat:
	.string "Strong. You are STRONG!\p"
	.string "Five thousand years I've waited to say\n"
	.string "that, and you're wearing SNEAKERS.$"

EverGrandeCity_GlaciasRoom_Text_PostBattleSpeech:
	.string "ARMAGEDDON: Go on. The strong keep\n"
	.string "walking.\p"
	.string "ARMAGEDDON: I'm going to sit down now.\n"
	.string "Don't tell anybody.$"

EverGrandeCity_GlaciasRoom_EventScript_War::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MUDSDALE, CRY_MODE_NORMAL
	msgbox EverGrandeCity_GlaciasRoom_Text_War, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EverGrandeCity_GlaciasRoom_Text_War:
	.string "MUDSDALE: {HUGE}Hrrrnk!\p"
	.string "{NARRATOR}The name tag says WAR. Somebody drew a\n"
	.string "heart next to it.$"


EverGrandeCity_GlaciasRoom_EventScript_Famine::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RAPIDASH, CRY_MODE_NORMAL
	msgbox EverGrandeCity_GlaciasRoom_Text_Famine, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EverGrandeCity_GlaciasRoom_Text_Famine:
	.string "RAPIDASH: Priiih!\p"
	.string "{NARRATOR}The name tag says FAMINE. It's eating\n"
	.string "your shoelace.$"


EverGrandeCity_GlaciasRoom_EventScript_Death::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SPECTRIER, CRY_MODE_NORMAL
	msgbox EverGrandeCity_GlaciasRoom_Text_Death, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EverGrandeCity_GlaciasRoom_Text_Death:
	.string "SPECTRIER: …\p"
	.string "{NARRATOR}The name tag says DEATH. It has never\n"
	.string "missed a day of work.$"


EverGrandeCity_GlaciasRoom_EventScript_Pestilence::
	msgbox EverGrandeCity_GlaciasRoom_Text_Pestilence, MSGBOX_SIGN
	end

EverGrandeCity_GlaciasRoom_Text_Pestilence:
	.string "There's an empty spot with a name tag\n"
	.string "on the floor.\p"
	.string "“PESTILENCE. Moved to ACCOUNTING.\n"
	.string "Same job, better chair.”$"
