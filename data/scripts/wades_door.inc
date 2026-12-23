@ Registones: post-game part 3. Made by scripts/post/part3/install.py
@ 8 = the school doesn't answer and WADE is at the door, 9 to 12 = he is in the thick of it. His crayon book waits until then
WadesDoor_EventScript_PlaceWade::
	goto_if_lt VAR_POST_GAME_STATE, 8, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 13, Common_EventScript_NopReturn
	setflag FLAG_TEMP_11
	goto_if_gt VAR_POST_GAME_STATE, 8, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	setobjectxyperm LOCALID_SALEM_WADE, 11, 6
	setobjectmovementtype LOCALID_SALEM_WADE, MOVEMENT_TYPE_FACE_UP
	setvar VAR_TEMP_2, 1
	return

WadesDoor_EventScript_End::
	end

WadesDoor_EventScript_11::
	lockall
	call WadesDoor_EventScript_Knocking
	applymovement LOCALID_SALEM_WADE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_SALEM_WADE
	goto WadesDoor_EventScript_Talks

WadesDoor_EventScript_12::
	lockall
	call WadesDoor_EventScript_Knocking
	applymovement LOCALID_SALEM_WADE, WadesDoor_EventScript_M_Over
	waitmovement LOCALID_SALEM_WADE
	goto WadesDoor_EventScript_Talks

WadesDoor_EventScript_Knocking::
	setvar VAR_TEMP_2, 0
	playse SE_WALL_HIT
	delay 16
	playse SE_WALL_HIT
	delay 16
	playse SE_WALL_HIT
	delay 30
	msgbox WadesDoor_Text_Knocks, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_SALEM_WADE, Common_Movement_ExclamationMark
	waitmovement LOCALID_SALEM_WADE
	return

WadesDoor_EventScript_Talks::
	msgbox WadesDoor_Text_Again, MSGBOX_DEFAULT
	msgbox WadesDoor_Text_Serious, MSGBOX_DEFAULT
	msgbox WadesDoor_Text_Truck, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox WadesDoor_Text_Fought, MSGBOX_DEFAULT
	msgbox WadesDoor_Text_Clue, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, WadesDoor_EventScript_M_LetPast
	applymovement LOCALID_SALEM_WADE, WadesDoor_EventScript_M_Runs
	waitmovement LOCALID_SALEM_WADE
	waitmovement 0
	removeobject LOCALID_SALEM_WADE
	setflag FLAG_TEMP_11
	setvar VAR_POST_GAME_STATE, 9
	releaseall
	end

WadesDoor_EventScript_M_Over:
	walk_right
	walk_in_place_faster_down
	step_end

WadesDoor_EventScript_M_LetPast:
	lock_facing_direction
	walk_in_place_faster_down
	unlock_facing_direction
	step_end

WadesDoor_EventScript_M_Runs:
	jump_2_down
	walk_faster_down
	walk_faster_down
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

WadesDoor_Text_Knocks:
	.string "WADE: Hello? Little pig, little pig? Room\n"
	.string "service? Girl Scouts?$"

WadesDoor_Text_Again:
	.string "WADE: Oh, GOOD. The main character!\p"
	.string "WADE: I've been standing here since you\n"
	.string "unplugged that TV. That was AGES ago.\l"
	.string "Did you go FISHING?$"

WadesDoor_Text_Serious:
	.string "WADE: Okay. Serious face. You can't see\n"
	.string "it, but I'm doing it.\p"
	.string "WADE: STRIKE is back. He's a COLONEL\n"
	.string "now. New hat. Same everything.$"

WadesDoor_Text_Truck:
	.string "WADE: He came at breakfast, with a\n"
	.string "truck. The big kids are off camping, so\l"
	.string "he took all of the little ones.\p"
	.string "WADE: And the bald man with the wheels.$"

WadesDoor_Text_Fought:
	.string "WADE: I did fight them. All of them, on\n"
	.string "my own. It was really cool, and you\l"
	.string "missed it.\p"
	.string "WADE: …I lost. I've grown most of it\n"
	.string "back.$"

WadesDoor_Text_Clue:
	.string "WADE: You go in and look for a clue.\n"
	.string "There's always one. I'll find a door and\l"
	.string "kick it.\p"
	.string "WADE: Save first! I always save first.\n"
	.string "It took me four tries to get this\l"
	.string "speech right.$"
