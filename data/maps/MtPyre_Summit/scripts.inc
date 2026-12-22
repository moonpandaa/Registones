MtPyre_Summit_MapScripts::
	.byte 0

@ Registones: the orbs are gone from the story. The two old people only know the legend of the stone that asks a question.
@ The last climb (SCHMIDT, REGISOUL, HIM) will be built here.
MtPyre_Summit_EventScript_OldMan::
	lock
	faceplayer
	msgbox MtPyre_Summit_Text_WillYouHearOutMyTale, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_OldManTale
	call_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_DeclineOldManTale
	release
	end

MtPyre_Summit_EventScript_OldManTale::
	msgbox MtPyre_Summit_Text_StoneTale, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_DeclineOldManTale::
	msgbox MtPyre_Summit_Text_WellThatTooIsFine, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_OldLady::
	msgbox MtPyre_Summit_Text_SomebodyAtTheEdge, MSGBOX_NPC
	end

MtPyre_Summit_Text_WillYouHearOutMyTale:
	.string "MT. VOR is where we say goodbye. To\n"
	.string "POKéMON. To people, too, sometimes.\p"
	.string "There's an old story about this\n"
	.string "mountain. It isn't a happy one.\p"
	.string "Do you want to hear it?$"

MtPyre_Summit_Text_StoneTale:
	.string "They say a stone sleeps inside MT. VOR.\p"
	.string "It isn't the strongest one. It isn't the\n"
	.string "brightest. But it's the only one that\l"
	.string "asks a question.\p"
	.string "“What would you give up?”\p"
	.string "A lot of people have climbed up here to\n"
	.string "answer it.\p"
	.string "Every one of them walked back down\n"
	.string "alone.$"

MtPyre_Summit_Text_WellThatTooIsFine:
	.string "That's smart. Some stories want\n"
	.string "something back.$"

MtPyre_Summit_Text_SomebodyAtTheEdge:
	.string "Somebody was sitting at the edge last\n"
	.string "night. I said good evening.\p"
	.string "He said, “Is it?” and he didn't turn\n"
	.string "around.\p"
	.string "There's only one path up here, dear. I\n"
	.string "was standing on it.$"

