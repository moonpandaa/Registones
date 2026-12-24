FortreeCity_House5_MapScripts::
	.byte 0

FortreeCity_House5_EventScript_PokefanF::
	msgbox FortreeCity_House5_Text_TreeHousesAreGreat, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Man::
	msgbox FortreeCity_House5_Text_AdaptedToNature, MSGBOX_NPC
	end

FortreeCity_House5_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House5_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FortreeCity_House5_Text_TreeHousesAreGreat:
	.string "My grandfather hid up here from\n"
	.string "soldiers with a red skull on their\l"
	.string "caps.\p"
	.string "He carved a star in the trunk, so the\n"
	.string "good ones could find him. It's still\l"
	.string "there.$"

FortreeCity_House5_Text_AdaptedToNature:
	.string "We don't bend nature. We bend with it.\p"
	.string "People who try to bend the whole world\n"
	.string "to their will always break something.\l"
	.string "Usually themselves.$"

FortreeCity_House5_Text_Zigzagoon:
	.string "ZIGZAGOON: Bufuu!$"

