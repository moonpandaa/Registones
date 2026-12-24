CaveOfOrigin_1F_MapScripts::
	.byte 0

@ Registones: four slabs tell the story of REGIMON
CaveOfOrigin_1F_EventScript_SlabOne::
	msgbox CaveOfOrigin_1F_Text_SlabOne, MSGBOX_SIGN
	end

CaveOfOrigin_1F_EventScript_SlabSix::
	msgbox CaveOfOrigin_1F_Text_SlabSix, MSGBOX_SIGN
	end

CaveOfOrigin_1F_EventScript_SlabHim::
	msgbox CaveOfOrigin_1F_Text_SlabHim, MSGBOX_SIGN
	end

CaveOfOrigin_1F_EventScript_SlabYou::
	msgbox CaveOfOrigin_1F_Text_SlabYou, MSGBOX_SIGN
	end

CaveOfOrigin_1F_Text_SlabOne:
	.string "A giant is carved in the stone. There's\n"
	.string "a hole in the middle of its chest.\p"
	.string "“I CAN HOLD ONE.”$"

CaveOfOrigin_1F_Text_SlabSix:
	.string "Six stones in a circle. No two are cut\n"
	.string "the same way.\p"
	.string "“SIX WAYS TO BE FULL.\n"
	.string "CHOOSE ONCE.”$"

CaveOfOrigin_1F_Text_SlabHim:
	.string "Another giant holds up its fist. Under\n"
	.string "it, half of the people are only carved\l"
	.string "in halfway.\p"
	.string "Somebody scratched out the giant's\n"
	.string "face. They took their time.\p"
	.string "“HE WANTED TO HOLD THEM ALL.”$"

CaveOfOrigin_1F_Text_SlabYou:
	.string "There's nothing carved here. The stone\n"
	.string "is polished until it shines.\p"
	.string "You can see your own face in it.\p"
	.string "“THERE YOU ARE.”$"

