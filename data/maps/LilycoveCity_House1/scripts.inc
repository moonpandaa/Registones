LilycoveCity_House1_MapScripts::
	.byte 0

LilycoveCity_House1_EventScript_ExpertM::
	msgbox LilycoveCity_House1_Text_PokemonPartnersNotTools, MSGBOX_NPC
	end

LilycoveCity_House1_EventScript_Kecleon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_NORMAL
	msgbox LilycoveCity_House1_Text_Kecleon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

LilycoveCity_House1_Text_PokemonPartnersNotTools:
	.string "My daughter is GIFTED. That's the\n"
	.string "word they use here. Our last town had\l"
	.string "other words.\p"
	.string "The school on the hill took her in.\n"
	.string "She says it's the first place where\l"
	.string "nobody stares.$"

LilycoveCity_House1_Text_Kecleon:
	.string "KECLEON: Ruroro?$"

