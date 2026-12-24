Route119_House_MapScripts::
	.byte 0

Route119_House_EventScript_Woman::
	msgbox Route119_House_Text_RumorAboutCaveOfOrigin, MSGBOX_NPC
	end

Route119_House_EventScript_Wingull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox Route119_House_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route119_House_Text_RumorAboutCaveOfOrigin:
	.string "There's a place called the CAVE OF\n"
	.string "ORIGIN.\l"
	.string "They say POKéMON that have passed on\l"
	.string "can find their way back there.\p"
	.string "I had one, once. I think about that\n"
	.string "cave a lot.$"

Route119_House_Text_Wingull:
	.string "WINGULL: Pihyoh!$"

