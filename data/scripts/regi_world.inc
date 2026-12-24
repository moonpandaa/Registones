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

@ REGITIME, REGISPACE and REGIMIND stand at (8, 7). Wherever you touched it from, you end up in front of it with room between you
RegiWakes_EventScript_StepBack::
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8009, 8, RegiWakes_EventScript_StepBackFromBelow
	call_if_eq VAR_0x8009, 6, RegiWakes_EventScript_StepBackFromBehind
	call_if_eq VAR_0x8008, 7, RegiWakes_EventScript_StepBackFromTheLeft
	call_if_eq VAR_0x8008, 9, RegiWakes_EventScript_StepBackFromTheRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RegiWakes_EventScript_StepBackFromBelow::
	applymovement LOCALID_PLAYER, RegiWakes_Movement_StepBackFromBelow
	waitmovement 0
	return

RegiWakes_EventScript_StepBackFromBehind::
	applymovement LOCALID_PLAYER, RegiWakes_Movement_StepBackFromBehind
	waitmovement 0
	return

RegiWakes_EventScript_StepBackFromTheLeft::
	applymovement LOCALID_PLAYER, RegiWakes_Movement_StepBackFromTheLeft
	waitmovement 0
	return

RegiWakes_EventScript_StepBackFromTheRight::
	applymovement LOCALID_PLAYER, RegiWakes_Movement_StepBackFromTheRight
	waitmovement 0
	return

RegiWakes_Movement_StepBackFromBelow:
	lock_facing_direction
	jump_down
	unlock_facing_direction
	step_end

RegiWakes_Movement_StepBackFromBehind:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	step_end

RegiWakes_Movement_StepBackFromTheLeft:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	step_end

RegiWakes_Movement_StepBackFromTheRight:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	step_end
