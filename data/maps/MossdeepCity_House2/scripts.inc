MossdeepCity_House2_MapScripts::
	.byte 0

MossdeepCity_House2_EventScript_Man::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_House2_EventScript_ManInColor
	msgbox MossdeepCity_House2_Text_LettersShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House2_EventScript_ManInColor::
	msgbox MossdeepCity_House2_Text_LettersInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House2_EventScript_Twin::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_House2_EventScript_TwinInColor
	msgbox MossdeepCity_House2_Text_MailShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House2_EventScript_TwinInColor::
	msgbox MossdeepCity_House2_Text_MailInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_House2_EventScript_Wingull::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE07_GET, MossdeepCity_House2_EventScript_WingullStuck
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox MossdeepCity_House2_Text_Wingull, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	setflag FLAG_WINGULL_DELIVERED_MAIL
	clearflag FLAG_HIDE_FORTREE_CITY_HOUSE_4_WINGULL
	call_if_eq VAR_FACING, DIR_NORTH, MossdeepCity_House2_EventScript_WingullExitNorth
	call_if_eq VAR_FACING, DIR_WEST, MossdeepCity_House2_EventScript_WingullExitWest
	removeobject LOCALID_MOSSDEEP_HOUSE_WINGULL
	release
	end

MossdeepCity_House2_EventScript_WingullStuck::
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_WEAK
	msgbox MossdeepCity_House2_Text_WingullStuck, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MossdeepCity_House2_EventScript_WingullExitNorth::
	applymovement LOCALID_MOSSDEEP_HOUSE_WINGULL, MossdeepCity_House2_Movement_WingullExitNorth
	waitmovement 0
	return

MossdeepCity_House2_EventScript_WingullExitWest::
	applymovement LOCALID_MOSSDEEP_HOUSE_WINGULL, MossdeepCity_House2_Movement_WingullExitEast
	waitmovement 0
	return

MossdeepCity_House2_Movement_WingullExitNorth:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	delay_8
	step_end

MossdeepCity_House2_Movement_WingullExitEast:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	delay_8
	step_end

MossdeepCity_House2_Text_Wingull:
	.string "WINGULL: Pihyoh!$"

MossdeepCity_House2_Text_LettersShow:
	.string "My little sister writes letters to her\n"
	.string "boyfriend in ALPENWALD.\p"
	.string "They all come back with a stamp on\n"
	.string "them: “NO SUCH TOWN.”$"

MossdeepCity_House2_Text_LettersInColor:
	.string "My little sister's letters are getting\n"
	.string "through again.\p"
	.string "Her boyfriend wrote back. He says\n"
	.string "WESTVILLE was gone from every map!$"

MossdeepCity_House2_Text_MailShow:
	.string "WINGULL takes my letters and flies out\n"
	.string "the window.\p"
	.string "Then it comes in through the back door.$"

MossdeepCity_House2_Text_MailInColor:
	.string "Even though I can't see my friend in\n"
	.string "ALPENWALD, WINGULL carries letters back\l"
	.string "and forth for us!\p"
	.string "It can leave now. It checked twice.$"

MossdeepCity_House2_Text_WingullStuck:
	.string "WINGULL: Pihyoh…\p"
	.string "{NARRATOR}It won't go anywhere near the door.$"
