GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you. It gets awfully dark ahead.\n"
	.string "It'll be tough trying to explore.\p"
	.string "A man with a pocket watch came by\n"
	.string "earlier. MR. TIMELY, he said.\p"
	.string "He walked in without a light, like he\n"
	.string "knew where every rock was.\p"
	.string "Well, us HIKERS help out anybody we\n"
	.string "meet. Here you go, I'll pass this on to\l"
	.string "you.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "You don't even have to teach it.\p"
	.string "Once you've beaten ERIK, pick a POKéMON\n"
	.string "in your party and choose FLASH.\p"
	.string "Not every POKéMON can do it, but the\n"
	.string "WOOBAT in here can.\p"
	.string "And the way to the back? Take the\n"
	.string "ladder on the left, and keep going.$"

