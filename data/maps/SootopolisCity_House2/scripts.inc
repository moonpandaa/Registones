SootopolisCity_House2_MapScripts::
	.byte 0

SootopolisCity_House2_EventScript_ExpertF::
	lock
	faceplayer
	msgbox SootopolisCity_House2_Text_DidYouKnowAboutMtPyreOrbs, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, SootopolisCity_House2_EventScript_KnowAboutOrbs
	call_if_eq VAR_RESULT, NO, SootopolisCity_House2_EventScript_DontKnowAboutOrbs
	release
	end

SootopolisCity_House2_EventScript_KnowAboutOrbs::
	msgbox SootopolisCity_House2_Text_YesTwoOrbsSideBySide, MSGBOX_DEFAULT
	return

SootopolisCity_House2_EventScript_DontKnowAboutOrbs::
	msgbox SootopolisCity_House2_Text_OughtToVisitAndSee, MSGBOX_DEFAULT
	return

SootopolisCity_House2_Text_DidYouKnowAboutMtPyreOrbs:
	.string "MT. VOR…\n"
	.string "Do you know what people see in the still\l"
	.string "water at the top?$"

SootopolisCity_House2_Text_YesTwoOrbsSideBySide:
	.string "Then you know. They see the ones\n"
	.string "they've lost.\p"
	.string "I went once. I didn't stay long. If I\n"
	.string "had, I never would have left.$"

SootopolisCity_House2_Text_OughtToVisitAndSee:
	.string "No? Go one day. But go with somebody,\n"
	.string "and promise each other you'll come back\l"
	.string "down.$"

