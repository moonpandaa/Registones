@ Registones: "A spider got out" in QUEEN CITY. Written by scripts/missions/queen/story1.py
@ DR. BRUSE's old student PETER lets a spider out, THE DAILY HORN calls it a MENACE, and it only ever helps people.
@ FLAG_TEMP_13 to 19 hide the people and the spider in the city. VAR_TEMP_3: 1 = the phone rings, 2 = the spider drops down.

SpiderGotOut_OnFrame::
	map_script_2 VAR_TEMP_3, 1, SpiderGotOut_EventScript_BruseCalls
	map_script_2 VAR_TEMP_3, 2, SpiderGotOut_EventScript_SpiderDropsDown
	map_script_2 VAR_TEMP_3, 4, SixQuest_EventScript_JJCalls
	map_script_2 VAR_TEMP_4, 1, Wilson_EventScript_PeterCalls
	.2byte 0

SpiderGotOut_EventScript_SetUpCity::
	setvar VAR_TEMP_3, 0
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	goto_if_unset FLAG_BADGE03_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_SPIDER_BRUSE_CALLED, SpiderGotOut_EventScript_PhoneWillRing
	goto_if_set FLAG_SPIDER_CAUGHT, Common_EventScript_NopReturn
	goto_if_set FLAG_SPIDER_PRINTED, SpiderGotOut_EventScript_SpiderIsOutside
	goto_if_unset FLAG_SPIDER_HIRED, Common_EventScript_NopReturn
	call_if_unset FLAG_SPIDER_PHOTO_1, SpiderGotOut_EventScript_ShowSpot1
	call_if_unset FLAG_SPIDER_PHOTO_2, SpiderGotOut_EventScript_ShowSpot2
	call_if_unset FLAG_SPIDER_PHOTO_3, SpiderGotOut_EventScript_ShowSpot3
	return

SpiderGotOut_EventScript_PhoneWillRing::
	setvar VAR_TEMP_3, 1
	return

SpiderGotOut_EventScript_SpiderIsOutside::
	setvar VAR_TEMP_3, 2
	return

SpiderGotOut_EventScript_ShowSpot1::
	clearflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	return

SpiderGotOut_EventScript_ShowSpot2::
	clearflag FLAG_TEMP_15
	clearflag FLAG_TEMP_16
	return

SpiderGotOut_EventScript_ShowSpot3::
	clearflag FLAG_TEMP_17
	clearflag FLAG_TEMP_18
	return

SpiderGotOut_EventScript_BruseCalls::
	lockall
	setvar VAR_TEMP_3, 0
	setflag FLAG_SPIDER_BRUSE_CALLED
	pokenavcall SpiderGotOut_Text_BruseCalls
	waitmessage
	releaseall
	end

@ ------------------------------------------------------------------ PETER's lab
SpiderGotOut_LabOnResume::
	special KeepCurtainsMoving
	end

SpiderGotOut_LabOnTransition::
	call SixQuest_EventScript_LabSetUp
	setflag FLAG_TEMP_11
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPIDER_TANK
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SPIDER_WINDOW
	call_if_set FLAG_SPIDER_IS_LOOSE, SpiderGotOut_EventScript_TankStaysBroken
	end

SpiderGotOut_EventScript_TankStaysBroken::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPIDER_TANK_BROKEN
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SPIDER_WINDOW_THREAD
	return

SpiderGotOut_EventScript_Tank::
	lockall
	goto_if_set FLAG_SPIDER_IS_LOOSE, SpiderGotOut_EventScript_EmptyTank
	msgbox SpiderGotOut_Text_Tank, MSGBOX_DEFAULT
	releaseall
	end

SpiderGotOut_EventScript_EmptyTank::
	msgbox SpiderGotOut_Text_EmptyTank, MSGBOX_DEFAULT
	releaseall
	end

SpiderGotOut_EventScript_Window::
	lockall
	goto_if_set FLAG_SPIDER_IS_LOOSE, SpiderGotOut_EventScript_WindowThread
	msgbox SpiderGotOut_Text_Window, MSGBOX_DEFAULT
	releaseall
	end

SpiderGotOut_EventScript_WindowThread::
	msgbox SpiderGotOut_Text_WindowThread, MSGBOX_DEFAULT
	releaseall
	end

SpiderGotOut_EventScript_LabNotes::
	msgbox SpiderGotOut_Text_LabNotes, MSGBOX_SIGN
	end

SpiderGotOut_EventScript_LabMachine::
	msgbox SpiderGotOut_Text_LabMachine, MSGBOX_SIGN
	end

SpiderGotOut_EventScript_RoommateAfter::
	call_if_unset FLAG_RECEIVED_HM_ROCK_SMASH, SpiderGotOut_EventScript_RoommateGivesRockSmash
	goto_if_set FLAG_TEMP_12, SixQuest_EventScript_Roommate
	msgbox SpiderGotOut_Text_RoommateAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_RoommateGivesRockSmash::
	msgbox MauvilleCity_House1_Text_ImRockSmashDudeTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_ROCK_SMASH
	setflag FLAG_RECEIVED_HM_ROCK_SMASH
	setflag FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY
	return

SpiderGotOut_EventScript_Peter::
	lock
	faceplayer
	goto_if_set FLAG_SIX_NORMAN, SixQuest_EventScript_PeterAfter
	goto_if_set FLAG_SPIDER_PETER_THANKED, SpiderGotOut_EventScript_PeterDone
	goto_if_set FLAG_SPIDER_CAUGHT, SpiderGotOut_EventScript_PeterThanks
	goto_if_set FLAG_SPIDER_IS_LOOSE, SpiderGotOut_EventScript_PeterWaits
	goto_if_set FLAG_SPIDER_GOT_CELL, SpiderGotOut_EventScript_Experiment
	goto_if_set FLAG_SPIDER_NEEDS_CELL, SpiderGotOut_EventScript_PeterRemindsYou
	goto_if_set FLAG_SPIDER_BRUSE_CALLED, SpiderGotOut_EventScript_PeterAsks
	msgbox SpiderGotOut_Text_PeterEarly, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_PeterAsks::
	msgbox SpiderGotOut_Text_PeterAsks, MSGBOX_DEFAULT
	setflag FLAG_SPIDER_NEEDS_CELL
	release
	end

SpiderGotOut_EventScript_PeterRemindsYou::
	msgbox SpiderGotOut_Text_PeterReminds, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_PeterWaits::
	msgbox SpiderGotOut_Text_PeterWaits, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_PeterDone::
	msgbox SpiderGotOut_Text_PeterDone, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_Experiment::
	msgbox SpiderGotOut_Text_ExperimentStarts, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PETER
	delay 20
	playse SE_CLICK
	delay 30
	msgbox SpiderGotOut_Text_ThreeTwoOne, MSGBOX_DEFAULT
	closemessage
	playse SE_THUNDERSTORM
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	delay 12
	playse SE_THUNDER
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 24
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playse SE_M_THUNDERBOLT
	fadescreenspeed FADE_TO_WHITE, 0
	setvar VAR_0x8004, LOCALID_SPIDER_TANK
	setvar VAR_0x8005, OBJ_EVENT_GFX_SPIDER_TANK_BROKEN
	special ChangeObjectLook
	delay 40
	fadescreen FADE_FROM_WHITE
	playse SE_TRUCK_DOOR
	delay 50
	clearflag FLAG_TEMP_11
	addobject LOCALID_LOOSE_SPIDER
	playmoncry SPECIES_SPIDANTULA, CRY_MODE_ENCOUNTER
	applymovement LOCALID_LOOSE_SPIDER, SpiderGotOut_Movement_JumpOut
	waitmovement LOCALID_LOOSE_SPIDER
	waitmoncry
	applymovement LOCALID_PETER, Common_Movement_ExclamationMark
	waitmovement LOCALID_PETER
	msgbox SpiderGotOut_Text_ItsRed, MSGBOX_DEFAULT
	closemessage
	playse SE_M_BITE
	applymovement LOCALID_LOOSE_SPIDER, SpiderGotOut_Movement_Bite
	applymovement LOCALID_PETER, SpiderGotOut_Movement_Ow
	waitmovement 0
	msgbox SpiderGotOut_Text_Ow, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRING_SHOT
	@ Over the tank, up on the sill, one look back, and out
	setobjectsubpriority LOCALID_LOOSE_SPIDER, MAP_MAUVILLE_CITY_HOUSE1, 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SpiderGotOut_Movement_LookAtWindow
	applymovement LOCALID_LOOSE_SPIDER, SpiderGotOut_Movement_ToTheWindow
	applymovement LOCALID_PETER, SpiderGotOut_Movement_PeterWatches
	waitmovement LOCALID_LOOSE_SPIDER
	playmoncry SPECIES_SPIDANTULA, CRY_MODE_NORMAL
	delay 40
	waitmoncry
	applymovement LOCALID_LOOSE_SPIDER, Common_Movement_FaceUp
	waitmovement LOCALID_LOOSE_SPIDER
	delay 12
	playse SE_M_STRING_SHOT2
	removeobject LOCALID_LOOSE_SPIDER
	setvar VAR_0x8004, LOCALID_SPIDER_WINDOW
	setvar VAR_0x8005, OBJ_EVENT_GFX_SPIDER_WINDOW_ESCAPE
	special ChangeObjectLook
	delay 120
	applymovement LOCALID_CAMERA, SpiderGotOut_Movement_LookBack
	waitmovement LOCALID_CAMERA
	special RemoveCameraObject
	msgbox SpiderGotOut_Text_WindowWasOpen, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ROCK_SMASH_DUDE, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_ROCK_SMASH_DUDE
	msgbox SpiderGotOut_Text_DidYouGetPowers, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SpiderGotOut_Text_NoPowers, MSGBOX_DEFAULT
	applymovement LOCALID_PETER, Common_Movement_FacePlayer
	waitmovement LOCALID_PETER
	msgbox SpiderGotOut_Text_FindIt, MSGBOX_DEFAULT
	setflag FLAG_SPIDER_IS_LOOSE
	release
	end

SpiderGotOut_EventScript_PeterThanks::
	msgbox SpiderGotOut_Text_PeterThanks, MSGBOX_DEFAULT
	giveitem ITEM_MAGNET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SPIDER_PETER_THANKED
	msgbox SpiderGotOut_Text_PeterDone, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_Movement_JumpOut:
	jump_down
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_down
	step_end

SpiderGotOut_Movement_Bite:
	face_left
	jump_in_place_left
	jump_in_place_left
	step_end

SpiderGotOut_Movement_Ow:
	face_down
	delay_16
	jump_in_place_down
	jump_in_place_down
	step_end

SpiderGotOut_Movement_ToTheWindow:
	jump_2_up
	walk_faster_up
	walk_faster_up
	walk_faster_left
	face_up
	delay_8
	jump_2_up
	face_down
	step_end

SpiderGotOut_Movement_LookAtWindow:
	delay_8
	walk_up
	walk_up
	walk_up
	step_end

SpiderGotOut_Movement_LookBack:
	walk_down
	walk_down
	walk_down
	step_end

SpiderGotOut_Movement_PeterWatches:
	delay_16
	face_up
	step_end

@ ------------------------------------------------------------------ MAX, down on ROUTE 110
SpiderGotOut_EventScript_Max::
	lock
	faceplayer
	goto_if_set FLAG_SIX_NORMAN, SixQuest_EventScript_MaxOutside
	goto_if_set FLAG_SPIDER_GOT_CELL, SpiderGotOut_EventScript_MaxAfter
	goto_if_set FLAG_SPIDER_NEEDS_CELL, SpiderGotOut_EventScript_MaxAsksHisName
	msgbox SpiderGotOut_Text_MaxHello, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	closemessage
	applymovement LOCALID_MAX, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SpiderGotOut_EventScript_MaxAsksHisName::
	call_if_unset FLAG_TEMP_1, SpiderGotOut_EventScript_MaxIntroduces
	msgbox SpiderGotOut_Text_MaxWhatsMyName, MSGBOX_DEFAULT
	dynmultichoice 18, 2, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SpiderGotOut_Text_Matt, SpiderGotOut_Text_Max, SpiderGotOut_Text_Mark, SpiderGotOut_Text_PowerGuy
	call_if_eq VAR_RESULT, 1, SpiderGotOut_EventScript_MaxSmiles
	call_if_ne VAR_RESULT, 1, SpiderGotOut_EventScript_MaxSighs
	playfanfare MUS_OBTAIN_ITEM
	message SpiderGotOut_Text_GotCell
	waitfanfare
	waitmessage
	waitbuttonpress
	setflag FLAG_SPIDER_GOT_CELL
	msgbox SpiderGotOut_Text_MaxCareful, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAX, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SpiderGotOut_EventScript_MaxIntroduces::
	msgbox SpiderGotOut_Text_MaxHello, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	return

SpiderGotOut_EventScript_MaxSmiles::
	setflag FLAG_REMEMBERED_MAX
	msgbox SpiderGotOut_Text_MaxSmiles, MSGBOX_DEFAULT
	return

SpiderGotOut_EventScript_MaxSighs::
	msgbox SpiderGotOut_Text_MaxSighs, MSGBOX_DEFAULT
	return

SpiderGotOut_EventScript_MaxAfter::
	goto_if_unset FLAG_REMEMBERED_MAX, SpiderGotOut_EventScript_MaxAfterSad
	msgbox SpiderGotOut_Text_MaxAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_MaxAfterSad::
	msgbox SpiderGotOut_Text_MaxAfterSad, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ THE DAILY HORN
SpiderGotOut_EventScript_Typist::
	msgbox SpiderGotOut_Text_Typist, MSGBOX_NPC
	end

SpiderGotOut_EventScript_EddysDesk::
	msgbox SpiderGotOut_Text_EddysDesk, MSGBOX_SIGN
	end

SpiderGotOut_EventScript_OldPages::
	goto_if_set FLAG_SPIDER_LAST_PAGE, SpiderGotOut_EventScript_ReadLastPage
	msgbox SpiderGotOut_Text_OldPages, MSGBOX_SIGN
	end

SpiderGotOut_EventScript_ReadLastPage::
	lockall
	setvar VAR_0x8004, 3
	special ShowFrontPage
	msgbox SpiderGotOut_Text_YouAreFamous, MSGBOX_DEFAULT
	special HideFrontPage
	releaseall
	end

SpiderGotOut_EventScript_JJ::
	lock
	faceplayer
	call DailyHorn_EventScript_JJsCopy
	goto_if_set FLAG_SIX_NORMAN, SixQuest_EventScript_JJLast
	goto_if_set FLAG_SPIDER_LAST_PAGE, SpiderGotOut_EventScript_JJDone
	goto_if_set FLAG_SPIDER_CAUGHT, SpiderGotOut_EventScript_JJLastPage
	goto_if_set FLAG_SPIDER_PRINTED, SpiderGotOut_EventScript_JJGoOutside
	goto_if_set FLAG_SPIDER_HIRED, SpiderGotOut_EventScript_JJWhereAreThey
	goto_if_set FLAG_SPIDER_IS_LOOSE, SpiderGotOut_EventScript_JJHiresYou
	msgbox SpiderGotOut_Text_JJEarly, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_JJHiresYou::
	playse SE_PIN
	applymovement LOCALID_JJ, Common_Movement_ExclamationMark
	waitmovement LOCALID_JJ
	msgbox SpiderGotOut_Text_JJHires, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SpiderGotOut_Text_GotCamera
	waitfanfare
	waitmessage
	waitbuttonpress
	setflag FLAG_SPIDER_HIRED
	msgbox SpiderGotOut_Text_JJWhere, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_JJWhereAreThey::
	goto_if_unset FLAG_SPIDER_PHOTO_1, SpiderGotOut_EventScript_JJNotEnough
	goto_if_unset FLAG_SPIDER_PHOTO_2, SpiderGotOut_EventScript_JJNotEnough
	goto_if_unset FLAG_SPIDER_PHOTO_3, SpiderGotOut_EventScript_JJNotEnough
	msgbox SpiderGotOut_Text_JJGiveMe, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 0
	special ShowFrontPage
	msgbox SpiderGotOut_Text_Page1, MSGBOX_DEFAULT
	setvar VAR_0x8004, 1
	special ShowFrontPage
	msgbox SpiderGotOut_Text_Page2, MSGBOX_DEFAULT
	setvar VAR_0x8004, 2
	special ShowFrontPage
	msgbox SpiderGotOut_Text_Page3, MSGBOX_DEFAULT
	special HideFrontPage
	msgbox SpiderGotOut_Text_ButItHelped, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox SpiderGotOut_Text_PaysYou, MSGBOX_DEFAULT
	addmoney 5000
	showmoneybox 0, 0
	updatemoneybox
	playse SE_SHOP
	delay 60
	hidemoneybox
	setflag FLAG_SPIDER_PRINTED
	msgbox SpiderGotOut_Text_GetItsFace, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_JJNotEnough::
	msgbox SpiderGotOut_Text_JJNotEnough, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_JJGoOutside::
	msgbox SpiderGotOut_Text_GetItsFace, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_JJLastPage::
	msgbox SpiderGotOut_Text_JJYouCaughtIt, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 3
	special ShowFrontPage
	msgbox SpiderGotOut_Text_Page4, MSGBOX_DEFAULT
	special HideFrontPage
	setflag FLAG_SPIDER_LAST_PAGE
	msgbox SpiderGotOut_Text_JJDone, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_JJDone::
	msgbox SpiderGotOut_Text_JJDone, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ three good deeds
SpiderGotOut_EventScript_Thief::
	lock
	goto_if_set FLAG_SPIDER_PHOTO_1, SpiderGotOut_EventScript_ThiefAfter
	msgbox SpiderGotOut_Text_Thief, MSGBOX_DEFAULT
	playmoncry SPECIES_SPIDANTULA, CRY_MODE_NORMAL
	msgbox SpiderGotOut_Text_ThiefLook, MSGBOX_DEFAULT
	waitmoncry
	call SpiderGotOut_EventScript_Snap
	playse SE_M_STRING_SHOT
	applymovement LOCALID_SPIDER_AT_MART, SpiderGotOut_Movement_SwingAway
	waitmovement LOCALID_SPIDER_AT_MART
	removeobject LOCALID_SPIDER_AT_MART
	setflag FLAG_TEMP_14
	setflag FLAG_SPIDER_PHOTO_1
	call SpiderGotOut_EventScript_HowMany
	msgbox SpiderGotOut_Text_ThiefAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_ThiefAfter::
	msgbox SpiderGotOut_Text_ThiefAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_Biker::
	lock
	goto_if_set FLAG_SPIDER_PHOTO_2, SpiderGotOut_EventScript_BikerAfter
	msgbox SpiderGotOut_Text_Biker, MSGBOX_DEFAULT
	playmoncry SPECIES_SPIDANTULA, CRY_MODE_NORMAL
	msgbox SpiderGotOut_Text_BikerLook, MSGBOX_DEFAULT
	waitmoncry
	call SpiderGotOut_EventScript_Snap
	playse SE_M_STRING_SHOT
	applymovement LOCALID_SPIDER_AT_POND, SpiderGotOut_Movement_SwingAway
	waitmovement LOCALID_SPIDER_AT_POND
	removeobject LOCALID_SPIDER_AT_POND
	setflag FLAG_TEMP_16
	setflag FLAG_SPIDER_PHOTO_2
	call SpiderGotOut_EventScript_HowMany
	msgbox SpiderGotOut_Text_BikerAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_BikerAfter::
	msgbox SpiderGotOut_Text_BikerAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_Gambler::
	lock
	goto_if_set FLAG_SPIDER_PHOTO_3, SpiderGotOut_EventScript_GamblerAfter
	msgbox SpiderGotOut_Text_Gambler, MSGBOX_DEFAULT
	playmoncry SPECIES_SPIDANTULA, CRY_MODE_NORMAL
	msgbox SpiderGotOut_Text_GamblerLook, MSGBOX_DEFAULT
	waitmoncry
	call SpiderGotOut_EventScript_Snap
	playse SE_M_STRING_SHOT
	applymovement LOCALID_SPIDER_AT_CORNER, SpiderGotOut_Movement_SwingAway
	waitmovement LOCALID_SPIDER_AT_CORNER
	removeobject LOCALID_SPIDER_AT_CORNER
	setflag FLAG_TEMP_18
	setflag FLAG_SPIDER_PHOTO_3
	call SpiderGotOut_EventScript_HowMany
	msgbox SpiderGotOut_Text_GamblerAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_GamblerAfter::
	msgbox SpiderGotOut_Text_GamblerAfter, MSGBOX_DEFAULT
	release
	end

SpiderGotOut_EventScript_Snap::
	closemessage
	playse SE_CLICK
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	delay 20
	return

SpiderGotOut_EventScript_HowMany::
	setvar VAR_0x8009, 0
	call_if_set FLAG_SPIDER_PHOTO_1, SpiderGotOut_EventScript_OneMore
	call_if_set FLAG_SPIDER_PHOTO_2, SpiderGotOut_EventScript_OneMore
	call_if_set FLAG_SPIDER_PHOTO_3, SpiderGotOut_EventScript_OneMore
	buffernumberstring STR_VAR_1, VAR_0x8009
	playfanfare MUS_OBTAIN_ITEM
	message SpiderGotOut_Text_PhotoCount
	waitfanfare
	waitmessage
	waitbuttonpress
	return

SpiderGotOut_EventScript_OneMore::
	addvar VAR_0x8009, 1
	return

SpiderGotOut_Movement_SwingAway:
	jump_in_place_down
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	set_invisible
	step_end

@ ------------------------------------------------------------------ upside down
SpiderGotOut_EventScript_SpiderDropsDown::
	lockall
	setvar VAR_TEMP_3, 0
	delay 30
	playse SE_M_STRING_SHOT
	clearflag FLAG_TEMP_19
	addobject LOCALID_HANGING_SPIDER
	delay 20
	playse SE_PIN
	applymovement OBJ_EVENT_ID_PLAYER, SpiderGotOut_Movement_LookAtSpider
	waitmovement OBJ_EVENT_ID_PLAYER
	releaseall
	end

SpiderGotOut_Movement_LookAtSpider:
	emote_exclamation_mark
	delay_16
	delay_16
	face_right
	step_end

SpiderGotOut_EventScript_HangingSpider::
	lockall
	msgbox SpiderGotOut_Text_UpsideDown, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SPIDANTULA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_SPIDANTULA, 27
	createmon 1, 0, SPECIES_SPIDANTULA, 27, abilityNum=0, move1=MOVE_WEB_SLINGER, move2=MOVE_FORCE_PALM, move3=MOVE_THUNDER_WAVE, move4=MOVE_QUICK_ATTACK
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SpiderGotOut_EventScript_Caught
	msgbox SpiderGotOut_Text_ItWaits, MSGBOX_DEFAULT
	releaseall
	end

SpiderGotOut_EventScript_Caught::
	setflag FLAG_SPIDER_CAUGHT
	removeobject LOCALID_HANGING_SPIDER
	setflag FLAG_TEMP_19
	msgbox SpiderGotOut_Text_Caught, MSGBOX_DEFAULT
	releaseall
	end

SpiderGotOut_Text_BruseCalls:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "DR. BRUSE: {PLAYER}? It's BRUSE. I'm\n"
	.string "calm. Very calm.\p"
	.string "I had a student once, PETER.\n"
	.string "Brilliant kid. Never sleeps, never\l"
	.string "eats.\p"
	.string "He has a lab in QUEEN CITY now, in\n"
	.string "the house next to the harbor. He just\l"
	.string "left me a message that was only the\l"
	.string "word “oops”.\p"
	.string "Could you look in on him? Bring\n"
	.string "food.\p"
	.string "… … … … … …\n"
	.string "Click!$"

SpiderGotOut_Text_Tank:
	.string "A GALVANTULA sits in a web as thick as\n"
	.string "rope.\p"
	.string "It taps the glass once, very politely.$"

SpiderGotOut_Text_EmptyTank:
	.string "The tank is empty.\p"
	.string "There's a hole in it, shaped a bit like a\n"
	.string "spider with excellent timing.$"

SpiderGotOut_Text_LabNotes:
	.string "PETER's notes are taped to the wall.\p"
	.string "“Web strength: stronger than STEEL!\n"
	.string "Web smell: not great.”\p"
	.string "“Remember to eat.” It's dated last\n"
	.string "week.$"

SpiderGotOut_Text_Window:
	.string "PETER's window. It's wide open.\p"
	.string "There's a note on the frame:\n"
	.string "“PETER! CLOSE ME! - PETER”$"

SpiderGotOut_Text_WindowThread:
	.string "A long, shiny thread hangs from the\n"
	.string "frame. It's stronger than it looks.\p"
	.string "The window is still open.$"

SpiderGotOut_Text_LabMachine:
	.string "A machine for making small lightning.\p"
	.string "There's a sticker: “DO NOT LEAN.”\n"
	.string "There's a dent the size of a roommate.$"

SpiderGotOut_Text_RoommateAfter:
	.string "PETER got bitten by a glowing spider\n"
	.string "and NOTHING happened.\p"
	.string "I got a paper cut yesterday and I still\n"
	.string "can't close my hand.$"

SpiderGotOut_Text_PeterEarly:
	.string "PETER: Oh! Hi. Sorry about the mess. And\n"
	.string "the smell. And him.\p"
	.string "I'm PETER. I'm trying to make thread\n"
	.string "that's stronger than steel.\p"
	.string "It's going great! Please don't touch\n"
	.string "the tank.$"

SpiderGotOut_Text_PeterAsks:
	.string "PETER: DR. BRUSE sent you? Is he mad?\n"
	.string "He sounds so CALM when he's mad.\p"
	.string "I'm fine! It's just… look.\p"
	.string "That GALVANTULA's web is stronger than\n"
	.string "steel. With one good jolt, a single\l"
	.string "thread could hold up a BRIDGE.\p"
	.string "I only need the jolt. MAX has one! He\n"
	.string "keeps the power plant running.\p"
	.string "He's usually by the water on ROUTE 110,\n"
	.string "just south of the city. Ask him for a\l"
	.string "SPARK CELL.\p"
	.string "I'd go myself, but I can't remember his\n"
	.string "name, and it's gotten awkward.\p"
	.string "…Wait. MAX! His name is MAX! See? I'm a\n"
	.string "scientist.$"

SpiderGotOut_Text_PeterReminds:
	.string "PETER: The power plant guy is by the\n"
	.string "water on ROUTE 110, south of the city.\l"
	.string "Ask him for a SPARK CELL.\p"
	.string "His name is… it starts with M.$"

SpiderGotOut_Text_ExperimentStarts:
	.string "PETER: You got the SPARK CELL! Okay.\n"
	.string "Okay okay okay.\p"
	.string "It goes in here. The jolt goes along\n"
	.string "here. And the spider stays in THERE.\p"
	.string "What could go wrong? Actually, don't\n"
	.string "answer that. I have a list.$"

SpiderGotOut_Text_ThreeTwoOne:
	.string "PETER: Three… two…$"

SpiderGotOut_Text_ItsRed:
	.string "PETER: It's… RED?\p"
	.string "And BLUE? It was yellow! It was yellow a\n"
	.string "SECOND ago!$"

SpiderGotOut_Text_Ow:
	.string "PETER: OW! It BIT me!$"

SpiderGotOut_Text_WindowWasOpen:
	.string "PETER: …The window was open.\p"
	.string "Why is the window ALWAYS open?!$"

SpiderGotOut_Text_DidYouGetPowers:
	.string "ROCK SMASH DUDE: Bro.\p"
	.string "Did you get POWERS?$"

SpiderGotOut_Text_NoPowers:
	.string "PETER: …\p"
	.string "…\p"
	.string "No. I just feel a bit sick.$"

SpiderGotOut_Text_FindIt:
	.string "PETER: {PLAYER}, it's out there\n"
	.string "somewhere, all alone, and it's full of\l"
	.string "lightning.\p"
	.string "Please find it before somebody gets\n"
	.string "hurt. Or before somebody hurts IT.\p"
	.string "If anyone hears about a red and blue\n"
	.string "spider first, it'll be THE DAILY HORN.\l"
	.string "It's next to the POKéMON MART.\p"
	.string "Don't tell J.J. I sent you. He still owes\n"
	.string "me for a picture.$"

SpiderGotOut_Text_PeterWaits:
	.string "PETER: Any luck? Try THE DAILY HORN,\n"
	.string "next to the POKéMON MART.\p"
	.string "I'd come along, but I've been sick in\n"
	.string "every room but this one.$"

SpiderGotOut_Text_PeterThanks:
	.string "PETER: You found it! And it LIKES you!\n"
	.string "Look at it! It's waving!\p"
	.string "I ran the numbers. That jolt made it\n"
	.string "faster, stronger, and it feels danger\l"
	.string "coming before it happens.\p"
	.string "I can't keep it in a tank. Not a spider\n"
	.string "that stops to help people.\p"
	.string "It picked you. So take care of each\n"
	.string "other, okay?\p"
	.string "And here. This was going to be part two\n"
	.string "of the experiment. There won't be a\l"
	.string "part two.$"

SpiderGotOut_Text_PeterDone:
	.string "PETER: DR. BRUSE called. He laughed for\n"
	.string "a whole minute.\p"
	.string "Then he told me to close the window.\p"
	.string "I hear things about it, you know. People\n"
	.string "say hi to it in the street now.\p"
	.string "With great… no, sorry. I had something\n"
	.string "good there. It's gone.$"

SpiderGotOut_Text_MaxHello:
	.string "MAX: Oh! You're talking to ME?\p"
	.string "I'm MAX. I run the power plant across\n"
	.string "the water. Every light in QUEEN CITY\l"
	.string "goes through me.\p"
	.string "Not that anybody knows. People just\n"
	.string "call me “the power guy”.\p"
	.string "One day they'll look up and know my\n"
	.string "name. All of them.\p"
	.string "…Sorry. I eat lunch alone a lot.$"

SpiderGotOut_Text_MaxWhatsMyName:
	.string "MAX: A SPARK CELL? For PETER? He called\n"
	.string "me “Mark” at my own birthday party.\p"
	.string "I'll give you one. But I want to know\n"
	.string "something first.\p"
	.string "I told you my name. What is it?$"

SpiderGotOut_Text_Matt:
	.string "MATT$"

SpiderGotOut_Text_Max:
	.string "MAX$"

SpiderGotOut_Text_Mark:
	.string "MARK$"

SpiderGotOut_Text_PowerGuy:
	.string "POWER GUY$"

SpiderGotOut_Text_MaxSmiles:
	.string "MAX: …You remembered.\p"
	.string "You know, I've worked here for six\n"
	.string "years. You're the first.\p"
	.string "I won't forget that, {PLAYER}. I mean it.$"

SpiderGotOut_Text_MaxSighs:
	.string "MAX: …Right.\p"
	.string "No, that's fine. It's close. It's always\n"
	.string "close.\p"
	.string "It's MAX, by the way. M, A, X. Three\n"
	.string "letters. It's not a LONG name.$"

SpiderGotOut_Text_GotCell:
	.string "{PLAYER} got the SPARK CELL!\n"
	.string "It tickles.$"

SpiderGotOut_Text_MaxCareful:
	.string "MAX: Careful with that. It's a whole\n"
	.string "street's worth of power.\p"
	.string "If you ever feel it humming, put it down\n"
	.string "and run. I love that sound.$"

SpiderGotOut_Text_MaxAfter:
	.string "MAX: {PLAYER}! See, I remember yours,\n"
	.string "too.\p"
	.string "The plant's been humming louder at\n"
	.string "night. I've started humming back.$"

SpiderGotOut_Text_MaxAfterSad:
	.string "MAX: Oh. It's you. You're the one who…\n"
	.string "never mind.\p"
	.string "The lights went out on my street last\n"
	.string "night. I was the only one who didn't\l"
	.string "mind the dark.$"

SpiderGotOut_Text_Typist:
	.string "I've typed the word “MENACE” so often\n"
	.string "that the M fell off.\p"
	.string "Now everything we print is about an\n"
	.string "ENACE. Nobody has noticed.$"

SpiderGotOut_Text_EddysDesk:
	.string "A desk nobody has touched in months.\p"
	.string "There's a name plate: “EDDY”.\p"
	.string "A note is stuck to the screen. “You're\n"
	.string "FIRED! J.J.” Somebody wrote under it:\l"
	.string "“We'll see.”$"

SpiderGotOut_Text_OldPages:
	.string "Shelves full of old front pages.\p"
	.string "“ROCKET CREW: HEROES OR MENACE?”\n"
	.string "“SAND IN PARK: MENACE?”\l"
	.string "“WEATHER: NICE. TOO NICE?”$"

SpiderGotOut_Text_YouAreFamous:
	.string "It's your front page! It has been\n"
	.string "framed, and somebody drew a moustache\l"
	.string "on you.$"

SpiderGotOut_Text_JJEarly:
	.string "J.J.: WHO let a kid in here? Do you have\n"
	.string "pictures? NO? Then you're a MENACE to\l"
	.string "my floor!\p"
	.string "This is THE DAILY HORN! We print the\n"
	.string "TRUTH! And if there isn't any, we print\l"
	.string "it LOUDER!$"

SpiderGotOut_Text_JJHires:
	.string "J.J.: What do you want, kid? I'm BUSY!\n"
	.string "There's a red and blue SPIDER swinging\l"
	.string "around MY city!\p"
	.string "It's on the walls! It's on the roofs! It\n"
	.string "has SIX ARMS and it's up to NO GOOD with\l"
	.string "every ONE of them!\p"
	.string "You've SEEN it? Then you're HIRED! I\n"
	.string "want THREE pictures! And I want them\l"
	.string "YESTERDAY!$"

SpiderGotOut_Text_GotCamera:
	.string "{PLAYER} got J.J.'s CAMERA!\n"
	.string "It smells of cigars.$"

SpiderGotOut_Text_JJWhere:
	.string "J.J.: People saw it by the MART next\n"
	.string "door, by the harbor in the east, and at\l"
	.string "the GAME CORNER!\p"
	.string "Now get OUT of here! And close the\n"
	.string "DOOR! No, OPEN it first!$"

SpiderGotOut_Text_JJNotEnough:
	.string "J.J.: Did I say one picture? Did I say\n"
	.string "TWO? THREE! The MART, the harbor, the\l"
	.string "GAME CORNER!\p"
	.string "I've got a front page here with a big\n"
	.string "HOLE in it, kid!$"

SpiderGotOut_Text_JJGiveMe:
	.string "J.J.: Give me those! …Blurry! CROOKED!\n"
	.string "Your THUMB is in this one!\p"
	.string "They're PERFECT! STOP THE PRESSES!\n"
	.string "START THE PRESSES!$"

SpiderGotOut_Text_Page1:
	.string "J.J.: “MENACE MUGS MAN!” Look at him!\n"
	.string "That poor fellow is all tied UP!\p"
	.string "What do you mean, he was robbing the\n"
	.string "MART?$"

SpiderGotOut_Text_Page2:
	.string "J.J.: “BIKE DESTROYED!” An innocent\n"
	.string "BICYCLE!\p"
	.string "The kid's alive? Page nine! Tiny\n"
	.string "letters!$"

SpiderGotOut_Text_Page3:
	.string "J.J.: “SIGN STOLEN!” It HAD the sign! In\n"
	.string "its HANDS! It has SIX! What more do you\l"
	.string "NEED?$"

SpiderGotOut_Text_ButItHelped:
	.string "You tell J.J. that the spider was\n"
	.string "helping. All three times.$"

SpiderGotOut_Text_PaysYou:
	.string "J.J.: …\p"
	.string "HELPING? That's how it GETS you!\p"
	.string "Here's your money, kid. Don't spend it\n"
	.string "on anything I'd call a MENACE.$"

SpiderGotOut_Text_GetItsFace:
	.string "J.J.: I want one more! Its FACE, right up\n"
	.string "close! Go on, it can't be FAR!\p"
	.string "If it's outside my DOOR, I want to know\n"
	.string "about it!$"

SpiderGotOut_Text_JJYouCaughtIt:
	.string "J.J.: You CAUGHT it? You've got the\n"
	.string "MENACE in your POCKET?\p"
	.string "Don't MOVE! Say CHEESE! Not YOU, kid,\n"
	.string "the SPIDER!$"

SpiderGotOut_Text_Page4:
	.string "J.J.: “KID TAMES MENACE!”\p"
	.string "…“Is KID also a MENACE?”\p"
	.string "It's called ASKING QUESTIONS, kid!$"

SpiderGotOut_Text_JJDone:
	.string "J.J.: Sold every copy! People are writing\n"
	.string "to me that they LIKE the thing!\p"
	.string "I had to print a second page just to\n"
	.string "disagree with them!$"

SpiderGotOut_Text_Thief:
	.string "“HELP! Get it OFF me! It's so STICKY!\p"
	.string "I was only taking the money! From the\n"
	.string "till! While nobody was looking!”$"

SpiderGotOut_Text_ThiefLook:
	.string "A red and blue spider peeks over the\n"
	.string "edge of the roof. It checks its knots.$"

SpiderGotOut_Text_ThiefAfter:
	.string "“I'm never stealing again. I can't feel\n"
	.string "my knees.\p"
	.string "Tell the MART I said sorry. And tell\n"
	.string "them to bring scissors.”$"

SpiderGotOut_Text_Biker:
	.string "“My brakes went! I was going STRAIGHT\n"
	.string "for the harbor!\p"
	.string "Then something went THWIP, and I was\n"
	.string "hanging in the air like laundry!”$"

SpiderGotOut_Text_BikerLook:
	.string "There's a hairy face up in the trees,\n"
	.string "with far too many eyes. All of them look\l"
	.string "relieved.$"

SpiderGotOut_Text_BikerAfter:
	.string "“It fixed my brakes, too! They're made\n"
	.string "of web now.\p"
	.string "They work a bit TOO well.”$"

SpiderGotOut_Text_Gambler:
	.string "“That big sign came loose, right over my\n"
	.string "head. Well, I said to myself, that's my\l"
	.string "luck.\p"
	.string "And it just stopped! That little thing\n"
	.string "up there has been holding it for an\l"
	.string "HOUR.”$"

SpiderGotOut_Text_GamblerLook:
	.string "A red and blue spider is tying the last\n"
	.string "knot on the sign. It looks very tired.$"

SpiderGotOut_Text_GamblerAfter:
	.string "“I went straight back in and put it all\n"
	.string "on red. And then on blue.\p"
	.string "I lost everything. But I felt very\n"
	.string "safe.”$"

SpiderGotOut_Text_PhotoCount:
	.string "Click! That's {STR_VAR_1} of 3 pictures\n"
	.string "for J.J.$"

SpiderGotOut_Text_UpsideDown:
	.string "The spider hangs upside down, right in\n"
	.string "front of your nose.\p"
	.string "It has been following you this whole\n"
	.string "time. It looks tired, and hungry, and\l"
	.string "very curious.\p"
	.string "It pokes you with one claw, very gently.\n"
	.string "It wants to see what you can do!$"

SpiderGotOut_Text_ItWaits:
	.string "The spider swings back up onto its line\n"
	.string "and hangs there, waiting.\p"
	.string "It wants another go!$"

SpiderGotOut_Text_Caught:
	.string "The red and blue spider is with you now!\p"
	.string "PETER would want to know. J.J. would\n"
	.string "want to know even more.$"
