OldaleTown_House2_MapScripts::
	.byte 0

OldaleTown_House2_EventScript_Woman::
	msgbox OldaleTown_House2_Text_PokemonLevelUp, MSGBOX_NPC
	end

OldaleTown_House2_EventScript_Man::
	msgbox OldaleTown_House2_Text_YoullGoFurtherWithStrongPokemon, MSGBOX_NPC
	end

OldaleTown_House2_Text_PokemonLevelUp:
	.string "Wait, {PLAYER}? You're back in town?\p"
	.string "You and that JAMES used to get into\n"
	.string "scraps right behind my house!\p"
	.string "You'd start them. He'd finish them. I\n"
	.string "still have the broken fence.$"

OldaleTown_House2_Text_YoullGoFurtherWithStrongPokemon:
	.string "My grandpa used to tell me about six\n"
	.string "stones. POWER, SPACE, TIME… one for\l"
	.string "everything that matters.\p"
	.string "He swore they were real. He also\n"
	.string "swore he could talk to ZIGZAGOON, so…$"

