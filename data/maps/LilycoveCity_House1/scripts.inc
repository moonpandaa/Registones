LilycoveCity_House1_MapScripts::
	.byte 0

LilycoveCity_House1_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 13, LilycoveCity_House1_EventScript_KittyIsHome
	goto_if_ge VAR_POST_GAME_STATE, 10, LilycoveCity_House1_EventScript_YouSawKitty
	goto_if_ge VAR_POST_GAME_STATE, 8, LilycoveCity_House1_EventScript_WhereIsKitty
	msgbox LilycoveCity_House1_Text_PokemonPartnersNotTools, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House1_EventScript_WhereIsKitty::
	msgbox LilycoveCity_House1_Text_WhereIsKitty, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House1_EventScript_YouSawKitty::
	msgbox LilycoveCity_House1_Text_YouSawKitty, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House1_EventScript_KittyIsHome::
	msgbox LilycoveCity_House1_Text_KittyIsHome, MSGBOX_DEFAULT
	release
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


LilycoveCity_House1_Text_WhereIsKitty:
	.string "KITTY always waves from the classroom\n"
	.string "window at noon.\p"
	.string "I waited until two.$"


LilycoveCity_House1_Text_YouSawKitty:
	.string "You saw her? In a WALL?\p"
	.string "…That's my girl. She always did hide in\n"
	.string "the best places. She just forgets to\l"
	.string "come out.$"


LilycoveCity_House1_Text_KittyIsHome:
	.string "She came home through the front door!\n"
	.string "Not through it. She OPENED it. She was\l"
	.string "very proud.\p"
	.string "I'd like to say thank you. I don't have a\n"
	.string "word that's big enough. Would you like\l"
	.string "some soup?$"


