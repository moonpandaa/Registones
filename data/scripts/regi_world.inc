@ Registones: what the sleeping REGIS do to people. See src/regi_world.c

@ TIME. The message is still the one that was just read
RegiWorld_EventScript_SaysItAgain::
	closemessage
	playse SE_BALL_TRAY_BALL
	delay 24
	message NULL
	waitmessage
	waitbuttonpress
	message RegiWorld_Text_DidIJustSayThat
	waitmessage
	waitbuttonpress
	release
	return

@ MIND
RegiWorld_EventScript_KnewWhatYoudSay::
	closemessage
	delay 24
	message RegiWorld_Text_ThatsWhatIWasGoingToSay
	waitmessage
	waitbuttonpress
	release
	return

@ SOUL: somebody who fell, on the way up MT. VOR
RegiWorld_EventScript_Shadow::
	lock
	faceplayer
	special BufferShadowName
	msgbox RegiWorld_Text_Shadow, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	delay 20
	fadescreen FADE_FROM_BLACK
	release
	end

RegiWorld_Text_DidIJustSayThat:
	.string "…Wait. Did I just say that?$"

RegiWorld_Text_ThatsWhatIWasGoingToSay:
	.string "{NARRATOR}You open your mouth to answer.\p"
	.string "“I know,” they say. “I heard you\n"
	.string "thinking it.”$"

RegiWorld_Text_Shadow:
	.string "{NARRATOR}It's {STR_VAR_1}.\p"
	.string "It's only a shadow. It looks at you for\n"
	.string "a long time.\p"
	.string "It isn't angry. It never was.$"
