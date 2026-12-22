SootopolisCity_Mart_MapScripts::
	.byte 0

SootopolisCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart SootopolisCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
SootopolisCity_Mart_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_SHADOW_MAIL
	pokemartlistend

SootopolisCity_Mart_EventScript_FatMan::
	lock
	faceplayer
	goto_if_between VAR_EISEN_CITY_STATE, 4, 5, SootopolisCity_Mart_EventScript_FatManSkyOpen
	msgbox SootopolisCity_Mart_Text_PPUpIsGreat, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_EventScript_Gentleman::
	lock
	faceplayer
	goto_if_between VAR_EISEN_CITY_STATE, 4, 5, SootopolisCity_Mart_EventScript_GentlemanSkyOpen
	msgbox SootopolisCity_Mart_Text_FullRestoreItemOfDreams, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_EventScript_FatManSkyOpen::
	msgbox SootopolisCity_Mart_Text_FatManSkyOpen, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_EventScript_GentlemanSkyOpen::
	msgbox SootopolisCity_Mart_Text_GentlemanSkyOpen, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_Text_FatManSkyOpen:
	.string "If the world is ending, are these half\n"
	.string "price?\p"
	.string "He says no.$"

SootopolisCity_Mart_Text_GentlemanSkyOpen:
	.string "The sky opened up, and the clerk hasn't\n"
	.string "even looked out of the window.\p"
	.string "“Twenty minutes until my break,” he\n"
	.string "said.$"

SootopolisCity_Mart_Text_PPUpIsGreat:
	.string "PP UP is great!\p"
	.string "It raises the POWER POINTS, the PP,\n"
	.string "of a POKéMON move.$"

SootopolisCity_Mart_Text_FullRestoreItemOfDreams:
	.string "Do you know FULL RESTORE?\p"
	.string "Full restoration of HP!\n"
	.string "Eradication of all status problems!\p"
	.string "It's truly an item of your dreams!$"

