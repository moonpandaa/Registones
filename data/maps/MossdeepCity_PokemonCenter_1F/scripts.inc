MossdeepCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

MossdeepCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_MOSSDEEP_CITY
	end

MossdeepCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_MOSSDEEP_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

MossdeepCity_PokemonCenter_1F_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_PokemonCenter_1F_EventScript_WomanInColor
	msgbox MossdeepCity_PokemonCenter_1F_Text_ScarletShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_PokemonCenter_1F_EventScript_WomanInColor::
	msgbox MossdeepCity_PokemonCenter_1F_Text_ScarletInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_PokemonCenter_1F_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_PokemonCenter_1F_EventScript_GirlInColor
	msgbox MossdeepCity_PokemonCenter_1F_Text_TerrainShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_PokemonCenter_1F_EventScript_GirlInColor::
	msgbox MossdeepCity_PokemonCenter_1F_Text_TerrainInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_PokemonCenter_1F_Text_ScarletShow:
	.string "Everybody just adores SCARLET!\p"
	.string "When she smiles, we smile.\p"
	.string "We don't get to pick.$"

MossdeepCity_PokemonCenter_1F_Text_ScarletInColor:
	.string "SCARLET went from door to door to say\n"
	.string "she was sorry. To every single one\l"
	.string "of us.\p"
	.string "I'm still mad at her.\p"
	.string "…She did bring soup, though. Not\n"
	.string "a casserole. Smart.$"

MossdeepCity_PokemonCenter_1F_Text_TerrainShow:
	.string "The floor in the HIDEOUT goes all\n"
	.string "tingly!\p"
	.string "Then the quick moves just don't work!\n"
	.string "QUICK ATTACK, FAKE OUT, none of them!\p"
	.string "And then the audience goes “Ohhh!”$"

MossdeepCity_PokemonCenter_1F_Text_TerrainInColor:
	.string "When SCARLET's INDEEDEE comes out, the\n"
	.string "whole floor turns into PSYCHIC TERRAIN.\p"
	.string "Moves that always strike first don't\n"
	.string "work on it!$"
