FortreeCity_House1_MapScripts::
	.byte 0

FortreeCity_House1_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_FORTREE_NPC_TRADE_COMPLETED, FortreeCity_House1_EventScript_TradeCompleted
	ingame_trade INGAME_TRADE_PLUSLE, FortreeCity_House1_Text_YouWillTradeWontYou, FortreeCity_House1_EventScript_DeclineTrade, FortreeCity_House1_EventScript_NotRequestedMon, FortreeCity_House1_Text_MonYouTakeCare
	setflag FLAG_FORTREE_NPC_TRADE_COMPLETED
	release
	end

FortreeCity_House1_EventScript_DeclineTrade::
	msgbox FortreeCity_House1_Text_YouWontTradeMe, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox FortreeCity_House1_Text_ThisIsntAMon, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_TradeCompleted::
	msgbox FortreeCity_House1_Text_GoingToMakeVolbeatStrong, MSGBOX_DEFAULT
	release
	end

FortreeCity_House1_EventScript_ExpertF::
	msgbox FortreeCity_House1_Text_TradingMemoriesWithOthers, MSGBOX_NPC
	end

FortreeCity_House1_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox FortreeCity_House1_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FortreeCity_House1_Text_YouWillTradeWontYou:
	.string "Guten Tag! I am KURT. Please excuse\n"
	.string "the smoke. That's just my {STR_VAR_2}.\p"
	.string "He is here, and then, BAMF! He is\n"
	.string "there. I can't keep up with him!\p"
	.string "I'd love a calmer friend. Would you\n"
	.string "trade me a {STR_VAR_1} for him?$"

FortreeCity_House1_Text_MonYouTakeCare:
	.string "Danke! Welcome, my new friend!\p"
	.string "And you, little one, no teleporting\n"
	.string "at bedtime!$"

FortreeCity_House1_Text_ThisIsntAMon:
	.string "What a lovely POKéMON! But it isn't a\n"
	.string "{STR_VAR_1}, I'm afraid.$"

FortreeCity_House1_Text_YouWontTradeMe:
	.string "No? That's all right. He's already up\n"
	.string "on the roof again.$"

FortreeCity_House1_Text_GoingToMakeVolbeatStrong:
	.string "TROPIUS brought me bananas this\n"
	.string "morning. Such peace!\p"
	.string "People used to stare at me, you know.\n"
	.string "Up here in the trees, nobody does.$"

FortreeCity_House1_Text_TradingMemoriesWithOthers:
	.string "When you trade a POKéMON, you give\n"
	.string "away a little piece of your life.\p"
	.string "So choose somebody who'll take care of\n"
	.string "it.$"

FortreeCity_House1_Text_Zigzagoon:
	.string "ZIGZAGOON: Gumomoh?$"

