MossdeepCity_Mart_MapScripts::
	.byte 0

MossdeepCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart MossdeepCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
MossdeepCity_Mart_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	pokemartlistend

MossdeepCity_Mart_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Mart_EventScript_WomanInColor
	msgbox MossdeepCity_Mart_Text_ReviveShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_EventScript_WomanInColor::
	msgbox MossdeepCity_Mart_Text_ReviveInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Mart_EventScript_BoyInColor
	msgbox MossdeepCity_Mart_Text_ToasterShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_EventScript_BoyInColor::
	msgbox MossdeepCity_Mart_Text_ToasterInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_EventScript_Sailor::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_Mart_EventScript_SailorInColor
	msgbox MossdeepCity_Mart_Text_BallsShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_EventScript_SailorInColor::
	msgbox MossdeepCity_Mart_Text_BallsInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_Text_ReviveShow:
	.string "Is your POKéMON down? Is it OUT?\n"
	.string "Then you need REVIVE!\p"
	.string "REVIVE! It's REVIVE-tastic!\p"
	.string "…\p"
	.string "Who am I talking to?$"

MossdeepCity_Mart_Text_ReviveInColor:
	.string "I spent six weeks selling REVIVE to\n"
	.string "a wall.\p"
	.string "It really does bring a fainted POKéMON\n"
	.string "back, though.$"

MossdeepCity_Mart_Text_ToasterShow:
	.string "Oh no, Mom! The toast is burning!\p"
	.string "Never fear, son! It's the new toaster\n"
	.string "from MR. TONY's company!\p"
	.string "It blinks. It blinks faster.\n"
	.string "It blinks faster.$"

MossdeepCity_Mart_Text_ToasterInColor:
	.string "I was in a commercial for a toaster.\p"
	.string "I don't know what that thing was, but it\n"
	.string "was NOT a toaster.$"

MossdeepCity_Mart_Text_BallsShow:
	.string "NET BALL! For the BUG in your life!\p"
	.string "DIVE BALL! For the fish of your dreams!\p"
	.string "Only at WESTVILLE MART! Buy two, get\n"
	.string "clapped at!$"

MossdeepCity_Mart_Text_BallsInColor:
	.string "NET BALLS and DIVE BALLS are only made\n"
	.string "here in WESTVILLE.\p"
	.string "A NET BALL works best on BUG and WATER\n"
	.string "types. A DIVE BALL works best on\l"
	.string "POKéMON deep down in the sea.\p"
	.string "Nobody claps when you buy one anymore.\n"
	.string "I sort of miss it.$"
