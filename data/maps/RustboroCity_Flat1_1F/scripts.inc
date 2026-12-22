RustboroCity_Flat1_1F_MapScripts::
	.byte 0

RustboroCity_Flat1_1F_EventScript_Man::
	msgbox RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_EventScript_Woman::
	msgbox RustboroCity_Flat1_1F_Text_PokemonStrange, MSGBOX_NPC
	end

RustboroCity_Flat1_1F_Text_EveryPokemonHasAbility:
	.string "Somebody in a hood offered my\n"
	.string "neighbor gold for a map of GRANITE\l"
	.string "CAVE.$"

RustboroCity_Flat1_1F_Text_PokemonStrange:
	.string "I took the gold. It had a face\n"
	.string "stamped on it.\p"
	.string "I put it down facing the wall. In the\n"
	.string "morning, it was facing me.$"

