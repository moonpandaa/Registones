@ The HEADMASTER teaches a boss's ability: leave a POKéMON with him, walk 1000 steps, come back.
@ Goto this from his own script once everybody is home (post-game part 3). See src/signature_lessons.c
SignatureLessons_EventScript_Headmaster::
	lock
	faceplayer
	specialvar VAR_RESULT, GetLessonState
	switch VAR_RESULT
	case LESSON_STARTED, SignatureLessons_EventScript_Started
	case LESSON_HALFWAY, SignatureLessons_EventScript_Halfway
	case LESSON_FINISHED, SignatureLessons_EventScript_Finished
	msgbox SignatureLessons_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SignatureLessons_EventScript_NotToday
	msgbox SignatureLessons_Text_WhoWillStay, MSGBOX_DEFAULT
	special ChoosePartyMon
	specialvar VAR_RESULT, CheckPupil
	switch VAR_RESULT
	case PUPIL_CANCELLED, SignatureLessons_EventScript_NotToday
	case PUPIL_EGG, SignatureLessons_EventScript_Egg
	case PUPIL_NO_LESSON, SignatureLessons_EventScript_NoLesson
	case PUPIL_FORBIDDEN, SignatureLessons_EventScript_Forbidden
	case PUPIL_ALREADY_KNOWS, SignatureLessons_EventScript_AlreadyKnows
	case PUPIL_MAIL, SignatureLessons_EventScript_Mail
	case PUPIL_LAST_ONE, SignatureLessons_EventScript_LastOne
	msgbox SignatureLessons_Text_ICanTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SignatureLessons_EventScript_NotToday
	special LeavePupil
	playse SE_EXIT
	msgbox SignatureLessons_Text_ComeBack, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_NotToday::
	msgbox SignatureLessons_Text_NotToday, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_Egg::
	msgbox SignatureLessons_Text_Egg, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_NoLesson::
	msgbox SignatureLessons_Text_NoLesson, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_Forbidden::
	msgbox SignatureLessons_Text_Forbidden, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_AlreadyKnows::
	msgbox SignatureLessons_Text_AlreadyKnows, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_Mail::
	msgbox SignatureLessons_Text_Mail, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_LastOne::
	msgbox SignatureLessons_Text_LastOne, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_Started::
	msgbox SignatureLessons_Text_Started, MSGBOX_YESNO
	goto SignatureLessons_EventScript_TakeBackEarly

SignatureLessons_EventScript_Halfway::
	msgbox SignatureLessons_Text_Halfway, MSGBOX_YESNO
	goto SignatureLessons_EventScript_TakeBackEarly

SignatureLessons_EventScript_TakeBackEarly::
	goto_if_eq VAR_RESULT, NO, SignatureLessons_EventScript_KeepAtIt
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SignatureLessons_EventScript_NoRoom
	special TakePupilBack
	msgbox SignatureLessons_Text_BackEarly, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_KeepAtIt::
	msgbox SignatureLessons_Text_KeepAtIt, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_NoRoom::
	msgbox SignatureLessons_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

SignatureLessons_EventScript_Finished::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SignatureLessons_EventScript_NoRoom
	msgbox SignatureLessons_Text_ItIsReady, MSGBOX_DEFAULT
	special TakePupilBack
	playfanfare MUS_LEVEL_UP
	message SignatureLessons_Text_Learned
	waitmessage
	waitfanfare
	msgbox SignatureLessons_Text_UseItWell, MSGBOX_DEFAULT
	release
	end

SignatureLessons_Text_Offer:
	.string "HEADMASTER: The people you fought\n"
	.string "taught their POKéMON strange things.\p"
	.string "I've been inside most of their heads.\n"
	.string "I know how they did it.\p"
	.string "Leave a POKéMON with me for a while\n"
	.string "and I'll teach it. Shall we?$"

SignatureLessons_Text_WhoWillStay:
	.string "HEADMASTER: Who will stay for class?$"

SignatureLessons_Text_ICanTeach:
	.string "HEADMASTER: Ah, {STR_VAR_1}! This is\n"
	.string "what {STR_VAR_3}'s could do.\p"
	.string "{STR_VAR_2}. It will take\n"
	.string "about 1000 of your steps.\p"
	.string "Will you leave {STR_VAR_1} here?$"

SignatureLessons_Text_ComeBack:
	.string "HEADMASTER: Go for a long walk.\n"
	.string "{STR_VAR_1} is already in its seat.$"

SignatureLessons_Text_NotToday:
	.string "HEADMASTER: Another day, then.\n"
	.string "I knew you'd say that.$"

SignatureLessons_Text_Egg:
	.string "HEADMASTER: It's asleep in there.\n"
	.string "It's dreaming about soup.$"

SignatureLessons_Text_NoLesson:
	.string "HEADMASTER: Nobody you fought ever\n"
	.string "taught one like {STR_VAR_1} a trick.\p"
	.string "Think of the LEADERS, the LEAGUE and\n"
	.string "the BLACK HAND. Who was their best?$"

SignatureLessons_Text_Forbidden:
	.string "HEADMASTER: …No.\p"
	.string "I looked at how that one was done.\n"
	.string "I won't teach it to anybody.$"

SignatureLessons_Text_AlreadyKnows:
	.string "HEADMASTER: {STR_VAR_1} already knows\n"
	.string "it. It's quite proud of itself.$"

SignatureLessons_Text_Mail:
	.string "HEADMASTER: It's carrying a letter.\n"
	.string "Take that off, and I won't peek.$"

SignatureLessons_Text_LastOne:
	.string "HEADMASTER: Then who would walk home\n"
	.string "with you? Bring one more POKéMON.$"

SignatureLessons_Text_Started:
	.string "HEADMASTER: {STR_VAR_1} has only just\n"
	.string "started. It thinks about you a lot.\p"
	.string "Do you want it back already?$"

SignatureLessons_Text_Halfway:
	.string "HEADMASTER: {STR_VAR_1} nearly has it.\n"
	.string "It broke a window this morning!\p"
	.string "Do you want it back already?$"

SignatureLessons_Text_BackEarly:
	.string "HEADMASTER: Off you go, {STR_VAR_1}.\n"
	.string "Next time we start from page one.$"

SignatureLessons_Text_KeepAtIt:
	.string "HEADMASTER: Good. Back to class!$"

SignatureLessons_Text_NoRoom:
	.string "HEADMASTER: {STR_VAR_1} wants to come,\n"
	.string "but your party is full.$"

SignatureLessons_Text_ItIsReady:
	.string "HEADMASTER: You're just in time.\n"
	.string "{STR_VAR_1} wants to show you.$"

SignatureLessons_Text_Learned:
	.string "{STR_VAR_1} learned {STR_VAR_3}'s\n"
	.string "ability, {STR_VAR_2}!$"

SignatureLessons_Text_UseItWell:
	.string "HEADMASTER: {STR_VAR_3} used it to win.\n"
	.string "I think you'll use it better.$"
