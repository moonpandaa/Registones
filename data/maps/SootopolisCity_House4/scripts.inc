SootopolisCity_House4_MapScripts::
	.byte 0

SootopolisCity_House4_EventScript_Man::
	msgbox SootopolisCity_House4_Text_AncientTreasuresWaitingInSea, MSGBOX_NPC
	end

SootopolisCity_House4_EventScript_Woman::
	msgbox SootopolisCity_House4_Text_StrollUnderwaterWithPokemon, MSGBOX_NPC
	end

SootopolisCity_House4_EventScript_Azumarill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZUMARILL, CRY_MODE_NORMAL
	msgbox SootopolisCity_House4_Text_Azumarill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SootopolisCity_House4_Text_AncientTreasuresWaitingInSea:
	.string "Come closer, I'll tell you a secret.\n"
	.string "There are ruins under the sea near\l"
	.string "here!\p"
	.string "There could be treasure!\n"
	.string "There could also be a king with a\l"
	.string "trident. People tell it both ways.$"

SootopolisCity_House4_Text_StrollUnderwaterWithPokemon:
	.string "I don't need treasure. I'd just like to\n"
	.string "walk along the bottom of the sea with\l"
	.string "my POKéMON, where it's quiet.$"

SootopolisCity_House4_Text_Azumarill:
	.string "AZUMARILL: Marurii.$"

