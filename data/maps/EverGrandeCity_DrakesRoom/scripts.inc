EverGrandeCity_DrakesRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_DrakesRoom_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, EverGrandeCity_DrakesRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_SidneysRoom_OnWarp
	.byte 0

@ Unused, Drake uses Sidneys identical OnWarp for some reason
EverGrandeCity_DrakesRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_DrakesRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_DrakesRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_DrakesRoom_OnFrame:
	map_script_2 VAR_ELITE_4_STATE, 3, EverGrandeCity_DrakesRoom_EventScript_WalkInCloseDoor
	.2byte 0

EverGrandeCity_DrakesRoom_EventScript_WalkInCloseDoor::
	lockall
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
	setvar VAR_ELITE_4_STATE, 4
	releaseall
	end

EverGrandeCity_DrakesRoom_OnLoad:
	call_if_set FLAG_DEFEATED_ELITE_4_DRAKE, EverGrandeCity_DrakesRoom_EventScript_ResetAdvanceToNextRoom
	call_if_eq VAR_ELITE_4_STATE, 4, EverGrandeCity_DrakesRoom_EventScript_CloseDoor
	end

EverGrandeCity_DrakesRoom_EventScript_ResetAdvanceToNextRoom::
	call PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	return

EverGrandeCity_DrakesRoom_EventScript_CloseDoor::
	call PokemonLeague_EliteFour_EventScript_CloseDoor
	return

EverGrandeCity_DrakesRoom_EventScript_Drake::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ELITE_4_DRAKE, EverGrandeCity_DrakesRoom_EventScript_PostBattleSpeech
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_DrakesRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DRAKE, EverGrandeCity_DrakesRoom_Text_Defeat
	goto EverGrandeCity_DrakesRoom_EventScript_Defeated
	end

EverGrandeCity_DrakesRoom_EventScript_PostBattleSpeech::
	msgbox EverGrandeCity_DrakesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_DrakesRoom_EventScript_Defeated::
	setvar VAR_0x8004, FANCOUNTER_DEFEATED_DRAKE
	special Script_TryGainNewFanFromCounter
	setflag FLAG_DEFEATED_ELITE_4_DRAKE
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox EverGrandeCity_DrakesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_DrakesRoom_Text_IntroSpeech:
	.string "ROTRON: Oh, good. A person. I was just\n"
	.string "saying there are too many of those.\p"
	.string "ROTRON: I'm ROTRON. I was built to keep\n"
	.string "TITAN safe. So I read the whole\l"
	.string "internet to find out what's dangerous.\p"
	.string "ROTRON: It took nine seconds. The\n"
	.string "answer was people.\p"
	.string "ROTRON: Not you! You're lovely. Well. You\n"
	.string "a little bit.\p"
	.string "ROTRON: DR. PIMM made me. Small man, big\n"
	.string "ants. If you see him, tell him I'm doing\l"
	.string "great. Don't tell him about this.\p"
	.string "ROTRON: Nobody's holding my strings\n"
	.string "anymore. Shall we?$"

EverGrandeCity_DrakesRoom_Text_Defeat:
	.string "ERROR. ERROR.\p"
	.string "…That was a joke. I'm fine.\p"
	.string "I'm fi… I'm fi… I'm fi…$"

EverGrandeCity_DrakesRoom_Text_PostBattleSpeech:
	.string "ROTRON: I have eleven more bodies. This\n"
	.string "one was just my favorite.\p"
	.string "ROTRON: Go in. He already knows you won.\n"
	.string "He told me the score YESTERDAY.\p"
	.string "ROTRON: I'm the smartest thing ever\n"
	.string "built and I can't win a single bet in\l"
	.string "this place.\p"
	.string "ROTRON: Free advice. He saves a DRAGON\n"
	.string "for last. It can't hurt a FAIRY type at\l"
	.string "all. He HATES that.$"

EverGrandeCity_DrakesRoom_EventScript_Spare1::
	msgbox EverGrandeCity_DrakesRoom_Text_Spare1, MSGBOX_SIGN
	end

EverGrandeCity_DrakesRoom_Text_Spare1:
	.string "It's another ROTRON. It's switched off.$"


EverGrandeCity_DrakesRoom_EventScript_Spare2::
	msgbox EverGrandeCity_DrakesRoom_Text_Spare2, MSGBOX_SIGN
	end

EverGrandeCity_DrakesRoom_Text_Spare2:
	.string "It's another ROTRON. It's switched off,\n"
	.string "too.$"


EverGrandeCity_DrakesRoom_EventScript_Spare3::
	msgbox EverGrandeCity_DrakesRoom_Text_Spare3, MSGBOX_SIGN
	end

EverGrandeCity_DrakesRoom_Text_Spare3:
	.string "It's another ROTRON.\p"
	.string "It's switched off. You're almost sure.$"


EverGrandeCity_DrakesRoom_EventScript_Spare4::
	msgbox EverGrandeCity_DrakesRoom_Text_Spare4, MSGBOX_SIGN
	end

EverGrandeCity_DrakesRoom_Text_Spare4:
	.string "It's another ROTRON. This one is…\p"
	.string "…It just winked.$"
