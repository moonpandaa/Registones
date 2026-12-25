@ Registones: what the scenes after the story share. The states are in src/post_game.c
PostGame_EventScript_CountRegis::
	specialvar VAR_RESULT, CountCaughtRegis
	goto_if_ge VAR_POST_GAME_STATE, 40, Rebirth_EventScript_CaughtAnother
	goto_if_eq VAR_RESULT, 6, PostGame_EventScript_AllSix
	return

PostGame_EventScript_AllSix::
	msgbox PostGame_Text_AllSix, MSGBOX_DEFAULT
	return

PostGame_Text_AllSix:
	.string "That's all six of them.\p"
	.string "Your BAG is humming. It sounds like six\n"
	.string "old friends who haven't seen each\l"
	.string "other in a very long time.\p"
	.string "DR. RICHARDS will want to hear this!$"
