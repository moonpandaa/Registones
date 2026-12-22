DewfordTown_House1_MapScripts::
	.byte 0

DewfordTown_House1_EventScript_Man::
	msgbox DewfordTown_House1_Text_LotToBeSaidForLivingOnIsland, MSGBOX_NPC
	end

DewfordTown_House1_EventScript_Woman::
	msgbox DewfordTown_House1_Text_LifeGoesSlowlyOnIsland, MSGBOX_NPC
	end

DewfordTown_House1_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox DewfordTown_House1_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

DewfordTown_House1_Text_LotToBeSaidForLivingOnIsland:
	.string "A big fella came through once. Hat\n"
	.string "and long coat, in this heat! Hands\l"
	.string "like boulders.\p"
	.string "He fixed our roof, ate nine fish, and\n"
	.string "cried at our wedding video. Said to\l"
	.string "call him BEN.$"

DewfordTown_House1_Text_LifeGoesSlowlyOnIsland:
	.string "BEN told us he used to have a face\n"
	.string "people could recognize.\p"
	.string "Then he laughed, so we'd know it was\n"
	.string "okay to laugh too.\p"
	.string "I hope he's somewhere people are\n"
	.string "kind.$"

DewfordTown_House1_Text_Zigzagoon:
	.string "ZIGZAGOON: Guguuh!$"

