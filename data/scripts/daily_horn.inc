@ Registones: THE DAILY HORN as a key item. What it prints is in daily_horn_text.inc, how it picks a page in src/front_page.c
DailyHorn_EventScript_Read::
	lockall
	special ShowTodaysNews
	msgbox gStringVar4, MSGBOX_DEFAULT
	special ShowTodaysQuest
	msgbox gStringVar4, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	releaseall
	end

@ The paperboy in EXPO CITY
DailyHorn_EventScript_Paperboy::
	lock
	faceplayer
	checkitem ITEM_DAILY_HORN
	goto_if_eq VAR_RESULT, TRUE, DailyHorn_EventScript_PaperboyAfter
	msgbox DailyHorn_Text_Extra, MSGBOX_DEFAULT
	giveitem ITEM_DAILY_HORN
	msgbox DailyHorn_Text_PageTwo, MSGBOX_DEFAULT
	release
	end

DailyHorn_EventScript_PaperboyAfter::
	msgbox DailyHorn_Text_ReadIt, MSGBOX_DEFAULT
	release
	end

@ J.J. gives one to anybody who hasn't got it
DailyHorn_EventScript_JJsCopy::
	checkitem ITEM_DAILY_HORN
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_NopReturn
	msgbox DailyHorn_Text_JJsCopy, MSGBOX_DEFAULT
	giveitem ITEM_DAILY_HORN
	return

DailyHorn_Text_Extra:
	.string "PAPERBOY: EXTRA! EXTRA! Read all\n"
	.string "about it!\p"
	.string "PAPERBOY: What's it about? No idea. I\n"
	.string "can't read that fast.\p"
	.string "PAPERBOY: Here, have one! It prints\n"
	.string "itself again whenever something\l"
	.string "happens. Don't ask me how.$"

DailyHorn_Text_PageTwo:
	.string "PAPERBOY: Everybody looks at the front.\n"
	.string "But page TWO is the good one!\p"
	.string "PAPERBOY: That's where they put the\n"
	.string "odd stuff. If you've got nothing to\l"
	.string "do, go and look at the odd stuff!$"

DailyHorn_Text_ReadIt:
	.string "PAPERBOY: EXTRA! EXTRA! Buy a… oh,\n"
	.string "it's you. You've got one.\p"
	.string "PAPERBOY: It's in your KEY ITEMS! Page\n"
	.string "two, remember!$"

DailyHorn_Text_JJsCopy:
	.string "J.J.: And WHY haven't you got my PAPER?\n"
	.string "Everybody's got my PAPER! Here!$"
