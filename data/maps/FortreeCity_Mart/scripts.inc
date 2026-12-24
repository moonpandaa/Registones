FortreeCity_Mart_MapScripts::
	.byte 0

FortreeCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart FortreeCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
FortreeCity_Mart_Pokemart:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_REVIVE
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_WOOD_MAIL
	pokemartlistend

FortreeCity_Mart_EventScript_Woman::
	msgbox FortreeCity_Mart_Text_SuperRepelBetter, MSGBOX_NPC
	end

FortreeCity_Mart_EventScript_Girl::
	msgbox FortreeCity_Mart_Text_StockUpOnItems, MSGBOX_NPC
	end

FortreeCity_Mart_EventScript_Boy::
	msgbox FortreeCity_Mart_Text_RareCandyMakesMonGrow, MSGBOX_NPC
	end

FortreeCity_Mart_Text_SuperRepelBetter:
	.string "I said “excuse me” to an empty aisle.\p"
	.string "The empty aisle said, “Oh, no, dear,\n"
	.string "you go ahead.” Lovely voice.$"

FortreeCity_Mart_Text_StockUpOnItems:
	.string "If you could bring back everyone in\n"
	.string "ZANDAHR, would you? What if it cost\l"
	.string "you something you love?\p"
	.string "My teacher asked us that. We were\n"
	.string "supposed to be building birdhouses.$"

FortreeCity_Mart_Text_RareCandyMakesMonGrow:
	.string "My mom has a song about the six\n"
	.string "stones. POWER, SPACE, TIME, MIND,\l"
	.string "SOUL, and…\p"
	.string "Huh. I always forget the last one.\n"
	.string "It's like it keeps changing.$"

