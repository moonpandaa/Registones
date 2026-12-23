@ Registones: bosses who know something about you. Written by scripts/missions/memory/install.py. The counting is in src/boss_memory.c
@ ------------------------------------------------------------------ the VOID keeps whoever fainted to him
BossMemory_EventScript_WhoIsMissing::
	clearflag FLAG_VOID_TOOK_SOMEBODY
	specialvar VAR_RESULT, BufferWhoTheVoidHolds
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	delay 30
	msgbox BossMemory_Text_Missing, MSGBOX_DEFAULT
	return

BossMemory_EventScript_VoidHoldsThem::
	specialvar VAR_RESULT, BufferWhoTheVoidHolds
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	msgbox BossMemory_Text_InThere, MSGBOX_DEFAULT
	return

BossMemory_EventScript_TheyComeHome::
	specialvar VAR_RESULT, BufferWhoTheVoidHolds
	goto_if_eq VAR_RESULT, 0, Common_EventScript_NopReturn
	msgbox BossMemory_Text_LetsGo, MSGBOX_DEFAULT
	specialvar VAR_RESULT, TheVoidLetsGo
	playfanfare MUS_OBTAIN_ITEM
	copyvar VAR_0x8009, VAR_RESULT
	call_if_eq VAR_0x8009, 1, BossMemory_EventScript_AllWithYou
	call_if_eq VAR_0x8009, 2, BossMemory_EventScript_SomeInABox
	waitfanfare
	closemessage
	delay 30
	return

BossMemory_EventScript_AllWithYou::
	msgbox BossMemory_Text_Home, MSGBOX_DEFAULT
	return

BossMemory_EventScript_SomeInABox::
	msgbox BossMemory_Text_HomeBox, MSGBOX_DEFAULT
	return

@ ------------------------------------------------------------------ NATHANIEL has been counting

BossMemory_EventScript_NathanielCounts::
	goto_if_eq VAR_NATHANIEL_WINS, 0, Common_EventScript_NopReturn
	buffernumberstring STR_VAR_1, VAR_NATHANIEL_WINS
	goto_if_eq VAR_NATHANIEL_WINS, 1, BossMemory_EventScript_NathanielOne
	goto_if_lt VAR_NATHANIEL_WINS, 5, BossMemory_EventScript_NathanielFew
	goto_if_lt VAR_NATHANIEL_WINS, 10, BossMemory_EventScript_NathanielMany
	msgbox BossMemory_Text_NathanielLots, MSGBOX_DEFAULT
	return

BossMemory_EventScript_NathanielOne::
	msgbox BossMemory_Text_NathanielOne, MSGBOX_DEFAULT
	return

BossMemory_EventScript_NathanielFew::
	msgbox BossMemory_Text_NathanielFew, MSGBOX_DEFAULT
	return

BossMemory_EventScript_NathanielMany::
	msgbox BossMemory_Text_NathanielMany, MSGBOX_DEFAULT
	return

BossMemory_EventScript_ImmortalCounts::
	goto_if_eq VAR_NATHANIEL_WINS, 0, Common_EventScript_NopReturn
	buffernumberstring STR_VAR_1, VAR_NATHANIEL_WINS
	goto_if_eq VAR_NATHANIEL_WINS, 1, BossMemory_EventScript_ImmortalOne
	goto_if_lt VAR_NATHANIEL_WINS, 5, BossMemory_EventScript_ImmortalFew
	goto_if_lt VAR_NATHANIEL_WINS, 10, BossMemory_EventScript_ImmortalMany
	msgbox BossMemory_Text_ImmortalLots, MSGBOX_DEFAULT
	return

BossMemory_EventScript_ImmortalOne::
	msgbox BossMemory_Text_ImmortalOne, MSGBOX_DEFAULT
	return

BossMemory_EventScript_ImmortalFew::
	msgbox BossMemory_Text_ImmortalFew, MSGBOX_DEFAULT
	return

BossMemory_EventScript_ImmortalMany::
	msgbox BossMemory_Text_ImmortalMany, MSGBOX_DEFAULT
	return

BossMemory_EventScript_TutCounts::
	goto_if_eq VAR_NATHANIEL_WINS, 0, Common_EventScript_NopReturn
	buffernumberstring STR_VAR_1, VAR_NATHANIEL_WINS
	goto_if_eq VAR_NATHANIEL_WINS, 1, BossMemory_EventScript_TutOne
	goto_if_lt VAR_NATHANIEL_WINS, 5, BossMemory_EventScript_TutFew
	goto_if_lt VAR_NATHANIEL_WINS, 10, BossMemory_EventScript_TutMany
	msgbox BossMemory_Text_TutLots, MSGBOX_DEFAULT
	return

BossMemory_EventScript_TutOne::
	msgbox BossMemory_Text_TutOne, MSGBOX_DEFAULT
	return

BossMemory_EventScript_TutFew::
	msgbox BossMemory_Text_TutFew, MSGBOX_DEFAULT
	return

BossMemory_EventScript_TutMany::
	msgbox BossMemory_Text_TutMany, MSGBOX_DEFAULT
	return

BossMemory_EventScript_NathanielLostOnce::
	goto_if_eq VAR_NATHANIEL_WINS, 0, Common_EventScript_NopReturn
	buffernumberstring STR_VAR_1, VAR_NATHANIEL_WINS
	msgbox BossMemory_Text_ToOne, MSGBOX_DEFAULT
	return

@ ------------------------------------------------------------------ IVORY reads your mind
BossMemory_EventScript_IvoryReadsYou::
	closemessage
	playse SE_M_CONFUSE_RAY
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	specialvar VAR_0x8009, IvoryReadsYourPartner
	call_if_eq VAR_0x8009, TRUE, BossMemory_EventScript_ItHasAName
	call_if_eq VAR_0x8009, FALSE, BossMemory_EventScript_ItHasNoName
	msgbox BossMemory_Text_Hours, MSGBOX_DEFAULT
	return

BossMemory_EventScript_ItHasAName::
	msgbox BossMemory_Text_Named, MSGBOX_DEFAULT
	return

BossMemory_EventScript_ItHasNoName::
	msgbox BossMemory_Text_NotNamed, MSGBOX_DEFAULT
	return

BossMemory_EventScript_IvoryReadsYouAgain::
	special IvoryReadsYourFears
	msgbox BossMemory_Text_Fears, MSGBOX_DEFAULT
	return

BossMemory_Text_Missing:
	.string "{NARRATOR}Some of your POKé BALLS are too\n"
	.string "light.\p"
	.string "{NARRATOR}{STR_VAR_1}\n"
	.string "didn't come back with you.\p"
	.string "{NARRATOR}HE's still got them. They aren't\n"
	.string "gone. They're only in there.\p"
	.string "{NARRATOR}Beat him, and they'll come home.$"

BossMemory_Text_InThere:
	.string "{NARRATOR}Something moves inside him.\p"
	.string "{NARRATOR}{STR_VAR_1}…\p"
	.string "{NARRATOR}They heard you! They're holding on\n"
	.string "to his hands!\p"
	.string "{NARRATOR}He can't fight with all of his\n"
	.string "POKéMON now!$"

BossMemory_Text_LetsGo:
	.string "{NARRATOR}The dark lets go, one finger at a\n"
	.string "time.\p"
	.string "{NARRATOR}{STR_VAR_1}\n"
	.string "came walking out of it!$"

BossMemory_Text_Home:
	.string "{NARRATOR}Everybody's back with you!$"

BossMemory_Text_HomeBox:
	.string "{NARRATOR}Your hands are full, so some of them\n"
	.string "ran on ahead to your PC BOX.$"

BossMemory_Text_NathanielOne:
	.string "NATHANIEL: That's once.\p"
	.string "NATHANIEL: You've lost to me ONE time.\p"
	.string "NATHANIEL: I don't need to write that\n"
	.string "down. …I have, though.$"

BossMemory_Text_NathanielFew:
	.string "NATHANIEL: That's {STR_VAR_1} times now.\p"
	.string "NATHANIEL: You blink before you lose.\p"
	.string "NATHANIEL: You did it all {STR_VAR_1}\n"
	.string "times.$"

BossMemory_Text_NathanielMany:
	.string "NATHANIEL: {STR_VAR_1}. I counted.\p"
	.string "NATHANIEL: You've lost to me {STR_VAR_1}\n"
	.string "times, and you still walk in like it's\l"
	.string "the first.\p"
	.string "NATHANIEL: I had to buy a second\n"
	.string "notebook.$"

BossMemory_Text_NathanielLots:
	.string "NATHANIEL: {STR_VAR_1} times.\p"
	.string "NATHANIEL: And you're standing up AGAIN.\n"
	.string "That isn't in any of my notes.\p"
	.string "NATHANIEL: …Please don't tell me why.\n"
	.string "It's the only thing I look forward to.$"

BossMemory_Text_ImmortalOne:
	.string "IMMORTAL: That's once.\p"
	.string "IMMORTAL: You've lost to me ONE time.\p"
	.string "IMMORTAL: I don't need to write that\n"
	.string "down. …I have, though.$"

BossMemory_Text_ImmortalFew:
	.string "IMMORTAL: That's {STR_VAR_1} times now.\p"
	.string "IMMORTAL: You blink before you lose.\p"
	.string "IMMORTAL: You did it all {STR_VAR_1}\n"
	.string "times.$"

BossMemory_Text_ImmortalMany:
	.string "IMMORTAL: {STR_VAR_1}. I counted.\p"
	.string "IMMORTAL: You've lost to me {STR_VAR_1}\n"
	.string "times, and you still walk in like it's\l"
	.string "the first.\p"
	.string "IMMORTAL: I had to buy a second\n"
	.string "notebook.$"

BossMemory_Text_ImmortalLots:
	.string "IMMORTAL: {STR_VAR_1} times.\p"
	.string "IMMORTAL: And you're standing up AGAIN.\n"
	.string "That isn't in any of my notes.\p"
	.string "IMMORTAL: …Please don't tell me why.\n"
	.string "It's the only thing I look forward to.$"

BossMemory_Text_TutOne:
	.string "TUT: That's once.\p"
	.string "TUT: You've lost to me ONE time.\p"
	.string "TUT: I don't need to write that\n"
	.string "down. …I have, though.$"

BossMemory_Text_TutFew:
	.string "TUT: That's {STR_VAR_1} times now.\p"
	.string "TUT: You blink before you lose.\p"
	.string "TUT: You did it all {STR_VAR_1}\n"
	.string "times.$"

BossMemory_Text_TutMany:
	.string "TUT: {STR_VAR_1}. I counted.\p"
	.string "TUT: You've lost to me {STR_VAR_1}\n"
	.string "times, and you still walk in like it's\l"
	.string "the first.\p"
	.string "TUT: I had to buy a second\n"
	.string "notebook.$"

BossMemory_Text_TutLots:
	.string "TUT: {STR_VAR_1} times.\p"
	.string "TUT: And you're standing up AGAIN.\n"
	.string "That isn't in any of my notes.\p"
	.string "TUT: …Please don't tell me why.\n"
	.string "It's the only thing I look forward to.$"

BossMemory_Text_ToOne:
	.string "NATHANIEL: {STR_VAR_1} to one.\p"
	.string "NATHANIEL: And you only ever needed\n"
	.string "the one, didn't you?$"

BossMemory_Text_Named:
	.string "IVORY: Hold still. …Ah. There it is.\p"
	.string "IVORY: {STR_VAR_1}. You gave it that\n"
	.string "name yourself. You said it out loud\l"
	.string "first, to hear if it was right.$"

BossMemory_Text_NotNamed:
	.string "IVORY: Hold still. …Ah. There it is.\p"
	.string "IVORY: Your {STR_VAR_2} hasn't got a\n"
	.string "name. It has noticed. It would never\l"
	.string "tell you.$"

BossMemory_Text_Hours:
	.string "IVORY: {STR_VAR_3} hours you've spent on\n"
	.string "this. {STR_VAR_3}! And you told somebody\l"
	.string "it was only a few minutes.\p"
	.string "IVORY: So much noise in there. Let me\n"
	.string "turn it down.$"

BossMemory_Text_Fears:
	.string "IVORY: And you brought the loud one!\n"
	.string "Let me see what's new in there.\p"
	.string "IVORY: {STR_VAR_1} times you've written\n"
	.string "everything down, in case it all goes\l"
	.string "wrong. {STR_VAR_1}! So careful!\p"
	.string "IVORY: And {STR_VAR_2} times you ran to\n"
	.string "a nurse. She worries about you.$"
