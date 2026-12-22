RustboroCity_House1_MapScripts::
	.byte 0

RustboroCity_House1_EventScript_Trader::
	lock
	faceplayer
	goto_if_set FLAG_RUSTBORO_NPC_TRADE_COMPLETED, RustboroCity_House1_EventScript_TradeCompleted
	ingame_trade INGAME_TRADE_SEEDOT, RustboroCity_House1_Text_IllTradeIfYouWant, RustboroCity_House1_EventScript_DeclineTrade, RustboroCity_House1_EventScript_NotRequestedMon, RustboroCity_House1_Text_PleaseBeGoodToMyPokemon
	setflag FLAG_RUSTBORO_NPC_TRADE_COMPLETED
	release
	end

RustboroCity_House1_EventScript_DeclineTrade::
	msgbox RustboroCity_House1_Text_YouDontWantToThatsOkay, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_NotRequestedMon::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox RustboroCity_House1_Text_DoesntLookLikeMonToMe, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_TradeCompleted::
	msgbox RustboroCity_House1_Text_AnyPokemonCanBeCute, MSGBOX_DEFAULT
	release
	end

RustboroCity_House1_EventScript_Hiker::
	msgbox RustboroCity_House1_Text_AllSortsOfPlaces, MSGBOX_NPC
	end

RustboroCity_House1_Text_IllTradeIfYouWant:
	.string "Huh? Sorry, I had my music on. Name's\n"
	.string "QUILL.\p"
	.string "See my {STR_VAR_2} here? He only knows\n"
	.string "one sentence. He's been saying it for\l"
	.string "weeks.\p"
	.string "I'll trade him to you for a {STR_VAR_1}.\n"
	.string "Don't ask why I need one. It's a long\l"
	.string "story.$"

RustboroCity_House1_Text_PleaseBeGoodToMyPokemon:
	.string "Water him every day. And if he tells\n"
	.string "you his name, act surprised.$"

RustboroCity_House1_Text_DoesntLookLikeMonToMe:
	.string "That's not a {STR_VAR_1}. Trust me, I've\n"
	.string "been bitten by one.$"

RustboroCity_House1_Text_YouDontWantToThatsOkay:
	.string "That's fair. He'd miss me anyway.\n"
	.string "Right, buddy?\p"
	.string "…He says he's TWIG.$"

RustboroCity_House1_Text_AnyPokemonCanBeCute:
	.string "My ZIGZAGOON already took my music\n"
	.string "player apart. Then he put it back\l"
	.string "together, and now it flies.\p"
	.string "How's TWIG? Still TWIG?$"

RustboroCity_House1_Text_AllSortsOfPlaces:
	.string "QUILL says he's been to space. He\n"
	.string "also says his dad is a planet.\p"
	.string "I just nod.$"

