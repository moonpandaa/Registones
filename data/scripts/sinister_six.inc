@ Registones: QUEEN CITY after the sixth badge. VENOM without EDDY, FLINT, and NORMAN's SINISTER SIX. Written by scripts/missions/six/story.py
@ In QUEEN CITY FLAG_TEMP_2 to 7 hide the drain, PETER, the heap of sand, HORN, J.J. and NORMAN. VAR_TEMP_3 = 4: J.J. rings.
@ In the power plant FLAG_TEMP_2 to A hide the people, and VAR_TEMP_3 to 6 are 0 where somebody is still in your way.

SixQuest_EventScript_PhoneWillRing::
	setvar VAR_TEMP_9, 0
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_SPIDER_CAUGHT, Common_EventScript_NopReturn
	goto_if_set FLAG_SIX_CALLED, Common_EventScript_NopReturn
	setvar VAR_TEMP_9, 1
	return

SixQuest_OnFrame::
	map_script_2 VAR_TEMP_9, 1, SixQuest_EventScript_JJCalls
	.2byte 0

SixQuest_EventScript_JJCalls::
	lockall
	setvar VAR_TEMP_9, 0
	setvar VAR_TEMP_3, 0
	setflag FLAG_SIX_CALLED
	pokenavcall SixQuest_Text_JJCalls
	waitmessage
	releaseall
	end

@ ------------------------------------------------------------------ the city
SixQuest_EventScript_SetUpCity::
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	setflag FLAG_TEMP_6
	setflag FLAG_TEMP_7
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_unset FLAG_SPIDER_CAUGHT, Common_EventScript_NopReturn
	goto_if_set FLAG_SIX_HORN, Common_EventScript_NopReturn
	call_if_unset FLAG_SIX_CALLED, SixQuest_EventScript_JJWillRing
	goto_if_unset FLAG_SIX_VENOM, SixQuest_EventScript_ItRains
	goto_if_unset FLAG_SIX_FLINT, SixQuest_EventScript_ItIsSandy
	clearflag FLAG_TEMP_5
	clearflag FLAG_TEMP_6
	return

SixQuest_EventScript_JJWillRing::
	setvar VAR_TEMP_3, 4
	return

SixQuest_EventScript_ItRains::
	setweather WEATHER_RAIN
	clearflag FLAG_TEMP_2
	return

SixQuest_EventScript_ItIsSandy::
	setweather WEATHER_SANDSTORM
	clearflag FLAG_TEMP_4
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	return

SixQuest_EventScript_FlintIsBack::
	clearflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	goto_if_unset FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, Common_EventScript_NopReturn
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	return

SixQuest_EventScript_NotNow::
	closemessage
	releaseall
	end

SixQuest_EventScript_Drain::
	lockall
	msgbox SixQuest_Text_Drain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SixQuest_EventScript_NotNow
	closemessage
	delay 20
	playse SE_M_BUBBLE3
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playmoncry SPECIES_MUK_SYMBIOTE, CRY_MODE_ENCOUNTER
	fadescreenspeed FADE_TO_BLACK, 0
	setvar VAR_0x8004, LOCALID_SIX_DRAIN
	setvar VAR_0x8005, OBJ_EVENT_GFX_VENOM
	special ChangeObjectLook
	delay 20
	fadescreen FADE_FROM_BLACK
	waitmoncry
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SIX_DRAIN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixQuest_Text_Rises, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox SixQuest_Text_Venom, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_VENOM_ALONE
	trainerbattle_earlyrival TRAINER_VENOM_ALONE, RIVAL_BATTLE_HEAL_AFTER, SixQuest_Text_VenomWon, SixQuest_Text_VenomLost
	goto_if_eq VAR_RESULT, TRUE, SixQuest_EventScript_VenomAgain
	msgbox SixQuest_Text_VenomGone, MSGBOX_DEFAULT
	closemessage
	playse SE_M_BUBBLE
	fadescreenspeed FADE_TO_BLACK, 0
	setvar VAR_0x8004, LOCALID_SIX_DRAIN
	setvar VAR_0x8005, OBJ_EVENT_GFX_LAST_DROP
	special ChangeObjectLook
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox SixQuest_Text_Drop, MSGBOX_DEFAULT
	closemessage
	playse SE_M_ACID_ARMOR
	call_if_eq VAR_FACING, DIR_EAST, SixQuest_EventScript_DropGoesEast
	call_if_ne VAR_FACING, DIR_EAST, SixQuest_EventScript_DropGoesWest
	setflag FLAG_SIX_VENOM
	removeobject LOCALID_SIX_DRAIN
	setflag FLAG_TEMP_2
	delay 50
	pokenavcall SixQuest_Text_Eddy
	waitmessage
	closemessage
	delay 30
	clearflag FLAG_TEMP_3
	addobject LOCALID_SIX_PETER
	applymovement LOCALID_SIX_PETER, SixQuest_Movement_PeterRuns
	waitmovement 0
	applymovement LOCALID_PLAYER, SixQuest_Movement_LookRight
	waitmovement 0
	msgbox SixQuest_Text_PeterIn, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox SixQuest_Text_PeterIn2, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 4
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Venom, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	setweather WEATHER_SANDSTORM
	doweather
	delay 60
	applymovement LOCALID_SIX_PETER, Common_Movement_ExclamationMark
	waitmovement 0
	call_if_unset FLAG_HIDE_MAUVILLE_CITY_WATTSON, SixQuest_EventScript_FlintIsNotThere
	setflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	clearflag FLAG_TEMP_4
	addobject LOCALID_SIX_FLINT
	msgbox SixQuest_Text_PeterSand, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SIX_PETER, SixQuest_Movement_PeterLeaves
	waitmovement 0
	removeobject LOCALID_SIX_PETER
	setflag FLAG_TEMP_3
	releaseall
	end

SixQuest_EventScript_FlintIsNotThere::
	removeobject LOCALID_QUEEN_CITY_FLINT
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	return

SixQuest_EventScript_DropGoesEast::
	applymovement LOCALID_SIX_DRAIN, SixQuest_Movement_DropEast
	waitmovement 0
	return

SixQuest_EventScript_DropGoesWest::
	applymovement LOCALID_SIX_DRAIN, SixQuest_Movement_DropWest
	waitmovement 0
	return

SixQuest_EventScript_VenomAgain::
	msgbox SixQuest_Text_VenomAgain, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_SIX_DRAIN
	setvar VAR_0x8005, OBJ_EVENT_GFX_STORM_DRAIN_GOO
	special ChangeObjectLook
	releaseall
	end

SixQuest_EventScript_Heap::
	lockall
	msgbox SixQuest_Text_Heap, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SixQuest_EventScript_NotNow
	closemessage
	playse SE_M_SANDSTORM
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 14
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	fadescreenspeed FADE_TO_WHITE, 0
	setvar VAR_0x8004, LOCALID_SIX_FLINT
	setvar VAR_0x8005, OBJ_EVENT_GFX_FLINT
	special ChangeObjectLook
	delay 10
	fadescreen FADE_FROM_WHITE
	applymovement LOCALID_SIX_FLINT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixQuest_Text_FlintRises, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox SixQuest_Text_FlintAngry, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_FLINT_ANGRY
	trainerbattle_earlyrival TRAINER_FLINT_ANGRY, RIVAL_BATTLE_HEAL_AFTER, SixQuest_Text_FlintWon, SixQuest_Text_FlintLost
	goto_if_eq VAR_RESULT, TRUE, SixQuest_EventScript_FlintAgain
	msgbox SixQuest_Text_FlintSorry, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox SixQuest_Text_FlintGo, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SIX_FLINT
	playse SE_M_SAND_ATTACK
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_SIX_FLINT
	setflag FLAG_TEMP_4
	setweather WEATHER_SUNNY
	doweather
	call SixQuest_EventScript_FlintIsBack
	fadescreen FADE_FROM_WHITE
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 5
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Flint, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	delay 30
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 3
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	clearflag FLAG_TEMP_5
	addobject LOCALID_SIX_HORN
	clearflag FLAG_TEMP_6
	addobject LOCALID_SIX_JJ
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox SixQuest_Text_Crash, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_FlintAgain::
	msgbox SixQuest_Text_FlintAgain, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, LOCALID_SIX_FLINT
	setvar VAR_0x8005, OBJ_EVENT_GFX_SAND_HEAP
	special ChangeObjectLook
	releaseall
	end

SixQuest_EventScript_JJOutside::
	msgbox SixQuest_Text_JJ, MSGBOX_NPC
	end

SixQuest_EventScript_Horn::
	lockall
	applymovement LOCALID_SIX_HORN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixQuest_Text_Horn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SixQuest_EventScript_HornWait
	closemessage
	cleartrainerflag TRAINER_SIX_HORN
	trainerbattle_earlyrival TRAINER_SIX_HORN, RIVAL_BATTLE_HEAL_AFTER, SixQuest_Text_HornWon, SixQuest_Text_HornLost
	goto_if_eq VAR_RESULT, TRUE, SixQuest_EventScript_HornAgain
	msgbox SixQuest_Text_HornAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SIX_JJ, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 6
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Horn, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	delay 20
	clearflag FLAG_TEMP_7
	addobject LOCALID_SIX_NORMAN
	applymovement LOCALID_SIX_NORMAN, SixQuest_Movement_NormanComes
	waitmovement 0
	msgbox SixQuest_Text_NormanIn, MSGBOX_DEFAULT
	msgbox SixQuest_Text_NormanHeal, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox SixQuest_Text_NormanGift, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_HYPER_POTION, 5
	msgbox SixQuest_Text_NormanBye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SIX_NORMAN, SixQuest_Movement_NormanGoes
	waitmovement 0
	removeobject LOCALID_SIX_NORMAN
	setflag FLAG_TEMP_7
	setflag FLAG_SIX_HORN
	delay 50
	playse SE_PC_OFF
	fadescreenspeed FADE_TO_BLACK, 0
	removeobject LOCALID_SIX_HORN
	setflag FLAG_TEMP_5
	removeobject LOCALID_SIX_JJ
	setflag FLAG_TEMP_6
	delay 40
	msgbox SixQuest_Text_Dark, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_FROM_BLACK
	delay 30
	pokenavcall SixQuest_Text_PeterCalls
	waitmessage
	call_if_eq VAR_NEW_MAUVILLE_STATE, 0, SixQuest_EventScript_KickTheDoorIn
	releaseall
	end

SixQuest_EventScript_KickTheDoorIn::
	setvar VAR_NEW_MAUVILLE_STATE, 1
	return

SixQuest_EventScript_HornWait::
	msgbox SixQuest_Text_HornWait, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_HornAgain::
	msgbox SixQuest_Text_HornAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_Movement_DropEast:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

SixQuest_Movement_DropWest:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

SixQuest_Movement_PeterRuns:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	jump_in_place_left
	step_end

SixQuest_Movement_PeterLeaves:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

SixQuest_Movement_LookRight:
	face_right
	step_end

SixQuest_Movement_NormanComes:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

SixQuest_Movement_NormanGoes:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ ------------------------------------------------------------------ the way in
SixQuest_EventScript_SetUpEntrance::
	setflag FLAG_TEMP_2
	goto_if_unset FLAG_SIX_HORN, Common_EventScript_NopReturn
	goto_if_set FLAG_SIX_HUNTER, Common_EventScript_NopReturn
	goto_if_set FLAG_TEMP_3, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_2
	return

SixQuest_EventScript_PeterAtDoor::
	lockall
	applymovement LOCALID_SIX_PETER_DOOR, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixQuest_Text_PeterDoor, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	special HealPlayerParty
	delay 20
	fadescreen FADE_FROM_BLACK
	msgbox SixQuest_Text_PeterDoor2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SIX_PETER_DOOR, SixQuest_Movement_PeterSneaks
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_SIX_PETER_DOOR
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	delay 50
	playse SE_M_STRING_SHOT
	msgbox SixQuest_Text_PeterDoor3, MSGBOX_DEFAULT
	closemessage
	playse SE_M_VITAL_THROW
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	delay 40
	msgbox SixQuest_Text_Door4, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_Movement_PeterSneaks:
	walk_right
	walk_up
	walk_up
	step_end

@ ------------------------------------------------------------------ the power plant
SixQuest_EventScript_SetUpPlant::
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	setflag FLAG_TEMP_6
	setflag FLAG_TEMP_7
	setflag FLAG_TEMP_8
	setflag FLAG_TEMP_9
	setflag FLAG_TEMP_A
	setvar VAR_TEMP_3, 1
	setvar VAR_TEMP_4, 1
	setvar VAR_TEMP_5, 1
	setvar VAR_TEMP_6, 1
	setvar VAR_TEMP_7, 0
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PETER_NET
	goto_if_unset FLAG_SIX_HORN, Common_EventScript_NopReturn
	goto_if_set FLAG_SIX_NORMAN, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_3
	clearflag FLAG_TEMP_9
	call_if_unset FLAG_SIX_HUNTER, SixQuest_EventScript_PlaceHunter
	call_if_set FLAG_SIX_HUNTER, SixQuest_EventScript_PlaceFreePeter
	call_if_unset FLAG_SIX_BECK, SixQuest_EventScript_PlaceBeck
	call_if_unset FLAG_SIX_HAWK, SixQuest_EventScript_PlaceHawk
	call_if_unset FLAG_SIX_MAX, SixQuest_EventScript_PlaceMax
	return

SixQuest_EventScript_PlaceHunter::
	clearflag FLAG_TEMP_2
	setvar VAR_TEMP_3, 0
	return

SixQuest_EventScript_PlaceFreePeter::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PETER_SUIT
	return

SixQuest_EventScript_PlaceBeck::
	clearflag FLAG_TEMP_4
	clearflag FLAG_TEMP_5
	clearflag FLAG_TEMP_6
	setvar VAR_TEMP_4, 0
	return

SixQuest_EventScript_PlaceHawk::
	setvar VAR_TEMP_5, 0
	return

SixQuest_EventScript_PlaceMax::
	clearflag FLAG_TEMP_8
	setvar VAR_TEMP_6, 0
	return

SixQuest_EventScript_StaysOn::
	end

SixQuest_EventScript_GeneratorIsOn::
	msgbox SixQuest_Text_Generator, MSGBOX_SIGN
	end

@ HUNTER, and PETER in his net
SixQuest_EventScript_Peter::
	lockall
	goto_if_unset FLAG_SIX_HUNTER, SixQuest_EventScript_PeterInNet
	applymovement LOCALID_PLANT_PETER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixQuest_Text_PeterHeal, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_STRING_SHOT
	special HealPlayerParty
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox SixQuest_Text_PeterHeal2, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_PeterInNet::
	msgbox SixQuest_Text_Net, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_Hunter::
	lockall
	setvar VAR_TEMP_3, 1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLANT_HUNTER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SixQuest_Text_Hunter, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox SixQuest_Text_Hunter2, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SIX_HUNTER
	trainerbattle_earlyrival TRAINER_SIX_HUNTER, RIVAL_BATTLE_HEAL_AFTER, SixQuest_Text_HunterWon, SixQuest_Text_HunterLost
	goto_if_eq VAR_RESULT, TRUE, SixQuest_EventScript_HunterAgain
	msgbox SixQuest_Text_HunterGone, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SIX_HUNTER
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_PLANT_HUNTER
	setflag FLAG_TEMP_2
	setvar VAR_0x8004, LOCALID_PLANT_PETER
	setvar VAR_0x8005, OBJ_EVENT_GFX_PETER_SUIT
	special ChangeObjectLook
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_PETER_SUIT
	playse SE_M_CUT
	delay 30
	fadescreen FADE_FROM_BLACK
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 7
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Hunter, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	applymovement LOCALID_PLAYER, SixQuest_Movement_LookRight
	waitmovement 0
	applymovement LOCALID_PLANT_PETER, SixQuest_Movement_PeterHops
	waitmovement 0
	msgbox SixQuest_Text_PeterFree, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_HunterAgain::
	msgbox SixQuest_Text_HunterAgain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, SixQuest_Movement_BackOff
	waitmovement 0
	setvar VAR_TEMP_3, 0
	releaseall
	end

SixQuest_Movement_PeterHops:
	jump_in_place_left
	jump_in_place_left
	step_end

SixQuest_Movement_BackOff:
	walk_right
	walk_right
	face_left
	step_end

@ BECK: the first two that you talk to are never him
SixQuest_EventScript_Smoke::
	lockall
	fadescreenspeed FADE_TO_WHITE, 0
	playse SE_M_POISON_POWDER
	delay 30
	applymovement LOCALID_PLAYER, SixQuest_Movement_WalkBack
	waitmovement 0
	fadescreen FADE_FROM_WHITE
	msgbox SixQuest_Text_Smoke, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_Beck1::
	lockall
	setvar VAR_0x8008, 1
	applymovement LOCALID_PLANT_BECK_1, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_TEMP_7, 2, SixQuest_EventScript_RealBeck
	call_if_eq VAR_TEMP_7, 0, SixQuest_EventScript_BeckOne
	call_if_eq VAR_TEMP_7, 1, SixQuest_EventScript_BeckTwo
	playse SE_M_POISON_POWDER
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	removeobject LOCALID_PLANT_BECK_1
	setflag FLAG_TEMP_4
	addvar VAR_TEMP_7, 1
	releaseall
	end

SixQuest_EventScript_Beck2::
	lockall
	setvar VAR_0x8008, 2
	applymovement LOCALID_PLANT_BECK_2, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_TEMP_7, 2, SixQuest_EventScript_RealBeck
	call_if_eq VAR_TEMP_7, 0, SixQuest_EventScript_BeckOne
	call_if_eq VAR_TEMP_7, 1, SixQuest_EventScript_BeckTwo
	playse SE_M_POISON_POWDER
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	removeobject LOCALID_PLANT_BECK_2
	setflag FLAG_TEMP_5
	addvar VAR_TEMP_7, 1
	releaseall
	end

SixQuest_EventScript_Beck3::
	lockall
	setvar VAR_0x8008, 3
	applymovement LOCALID_PLANT_BECK_3, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_TEMP_7, 2, SixQuest_EventScript_RealBeck
	call_if_eq VAR_TEMP_7, 0, SixQuest_EventScript_BeckOne
	call_if_eq VAR_TEMP_7, 1, SixQuest_EventScript_BeckTwo
	playse SE_M_POISON_POWDER
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	removeobject LOCALID_PLANT_BECK_3
	setflag FLAG_TEMP_6
	addvar VAR_TEMP_7, 1
	releaseall
	end

SixQuest_EventScript_BeckOne::
	msgbox SixQuest_Text_Fake1, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_BeckTwo::
	msgbox SixQuest_Text_Fake2, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_RealBeck::
	msgbox SixQuest_Text_Beck, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SIX_BECK
	trainerbattle_earlyrival TRAINER_SIX_BECK, RIVAL_BATTLE_HEAL_AFTER, SixQuest_Text_BeckWon, SixQuest_Text_BeckLost
	goto_if_eq VAR_RESULT, TRUE, SixQuest_EventScript_BeckAgain
	msgbox SixQuest_Text_BeckGone, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SIX_BECK
	setvar VAR_TEMP_4, 1
	playse SE_M_POISON_POWDER
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_PLANT_BECK_1
	removeobject LOCALID_PLANT_BECK_2
	removeobject LOCALID_PLANT_BECK_3
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	setflag FLAG_TEMP_6
	fadescreen FADE_FROM_WHITE
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 8
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Beck, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	releaseall
	end

SixQuest_EventScript_BeckAgain::
	msgbox SixQuest_Text_BeckAgain, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_Movement_WalkBack:
	walk_faster_right
	walk_faster_right
	step_end

@ HAWK
SixQuest_EventScript_Hawk::
	lockall
	setvar VAR_TEMP_5, 1
	delay 20
	playse SE_M_WING_ATTACK
	msgbox SixQuest_Text_HawkIn, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_7
	addobject LOCALID_PLANT_HAWK
	applymovement LOCALID_PLANT_HAWK, SixQuest_Movement_HawkLands
	waitmovement 0
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	msgbox SixQuest_Text_Hawk, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox SixQuest_Text_Hawk2, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SIX_HAWK
	trainerbattle_earlyrival TRAINER_SIX_HAWK, RIVAL_BATTLE_HEAL_AFTER, SixQuest_Text_HawkWon, SixQuest_Text_HawkLost
	goto_if_eq VAR_RESULT, TRUE, SixQuest_EventScript_HawkAgain
	msgbox SixQuest_Text_HawkGone, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SIX_HAWK
	playse SE_M_WING_ATTACK
	applymovement LOCALID_PLANT_HAWK, SixQuest_Movement_HawkLeaves
	waitmovement 0
	removeobject LOCALID_PLANT_HAWK
	setflag FLAG_TEMP_7
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 9
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Hawk, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	releaseall
	end

SixQuest_EventScript_HawkAgain::
	msgbox SixQuest_Text_HawkAgain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLANT_HAWK, SixQuest_Movement_HawkLeaves
	waitmovement 0
	removeobject LOCALID_PLANT_HAWK
	setflag FLAG_TEMP_7
	applymovement LOCALID_PLAYER, SixQuest_Movement_StepDown
	waitmovement 0
	setvar VAR_TEMP_5, 0
	releaseall
	end

SixQuest_Movement_HawkLands:
	slide_down
	slide_down
	face_down
	step_end

SixQuest_Movement_HawkLeaves:
	slide_up
	slide_up
	slide_up
	slide_up
	step_end

SixQuest_Movement_StepDown:
	walk_down
	face_up
	step_end

@ MAX. You type his name
SixQuest_EventScript_Max::
	lockall
	setvar VAR_TEMP_6, 1
	applymovement LOCALID_PLAYER, SixQuest_Movement_LookRight
	applymovement LOCALID_PLANT_MAX, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_THUNDERSTORM
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox SixQuest_Text_Max1, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox SixQuest_Text_Max2, MSGBOX_DEFAULT
	msgbox SixQuest_Text_Max3, MSGBOX_DEFAULT
	closemessage
	call_if_set FLAG_REMEMBERED_MAX, SixQuest_EventScript_MaxAlmostSmiles
	goto_if_set FLAG_TEMP_B, SixQuest_EventScript_MaxFight
	delay 30
	msgbox SixQuest_Text_MaxAsk, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	special TypeHisName
	waitstate
	specialvar VAR_RESULT, IsThatMax
	goto_if_eq VAR_RESULT, 1, SixQuest_EventScript_MaxRight
	setflag FLAG_TEMP_B
	call_if_eq VAR_RESULT, 2, SixQuest_EventScript_MaxBlank
	call_if_eq VAR_RESULT, 0, SixQuest_EventScript_MaxWrong
	delay 40
SixQuest_EventScript_MaxFight::
	playse SE_THUNDER
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox SixQuest_Text_MaxWrong2, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SIX_MAX
	trainerbattle_earlyrival TRAINER_SIX_MAX, RIVAL_BATTLE_HEAL_AFTER, SixQuest_Text_MaxWon, SixQuest_Text_MaxLost
	goto_if_eq VAR_RESULT, TRUE, SixQuest_EventScript_MaxAgain
	setflag FLAG_SIX_MAX
	delay 30
	playse SE_PC_OFF
	msgbox SixQuest_Text_MaxGone, MSGBOX_DEFAULT
	closemessage
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_PLANT_MAX
	setflag FLAG_TEMP_8
	fadescreen FADE_FROM_WHITE
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 11
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Power, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	releaseall
	end

SixQuest_EventScript_MaxAlmostSmiles::
	msgbox SixQuest_Text_Max3b, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_MaxBlank::
	msgbox SixQuest_Text_MaxBlank, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_MaxWrong::
	msgbox SixQuest_Text_MaxWrong, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_MaxRight::
	msgbox SixQuest_Text_MaxRight, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SixQuest_Text_MaxRight2, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_PLAYER, SixQuest_Movement_Nod
	waitmovement 0
	delay 20
	msgbox SixQuest_Text_MaxRight3, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SIX_MAX
	setflag FLAG_SIX_MAX_KNOWN
	playse SE_M_THUNDER_WAVE
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_PLANT_MAX
	setflag FLAG_TEMP_8
	fadescreen FADE_FROM_WHITE
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 10
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Max, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	releaseall
	end

SixQuest_EventScript_MaxAgain::
	msgbox SixQuest_Text_MaxAgain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, SixQuest_Movement_StepLeft
	waitmovement 0
	setvar VAR_TEMP_6, 0
	releaseall
	end

SixQuest_Movement_Nod:
	face_down
	delay_8
	face_right
	step_end

SixQuest_Movement_StepLeft:
	walk_left
	walk_left
	face_right
	step_end

@ NORMAN
SixQuest_EventScript_Norman::
	lockall
	applymovement LOCALID_PLANT_NORMAN, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_TEMP_C, SixQuest_EventScript_AreYouReady
	msgbox SixQuest_Text_Norman1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_STRING_SHOT
	clearflag FLAG_TEMP_A
	addobject LOCALID_PLANT_PETER_2
	applymovement LOCALID_PLANT_PETER_2, SixQuest_Movement_PeterSwingsIn
	waitmovement 0
	msgbox SixQuest_Text_PeterCatch, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox SixQuest_Text_Norman2, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RS_MISCHIEF, FALSE
	msgbox SixQuest_Text_Norman3, MSGBOX_DEFAULT
	msgbox SixQuest_Text_Norman4, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_M_SELF_DESTRUCT
	fadescreen FADE_TO_WHITE
	setvar VAR_0x8004, LOCALID_PLANT_NORMAN
	setvar VAR_0x8005, OBJ_EVENT_GFX_GOBLIN
	special ChangeObjectLook
	delay 40
	fadescreen FADE_FROM_WHITE
	applymovement LOCALID_PLANT_NORMAN, SixQuest_Movement_Laugh
	waitmovement 0
	msgbox SixQuest_Text_Norman5, MSGBOX_DEFAULT
	closemessage
	checkspecies SPECIES_SPIDANTULA
	call_if_ne VAR_RESULT, PARTY_SIZE, SixQuest_EventScript_PeterSeesIt
	setflag FLAG_TEMP_C
	call_if_set FLAG_SIX_MAX_KNOWN, SixQuest_EventScript_MaxTurns
	call_if_unset FLAG_SIX_MAX_KNOWN, SixQuest_EventScript_Powered
SixQuest_EventScript_AreYouReady::
	msgbox SixQuest_Text_Ready, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SixQuest_EventScript_NotReady
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_ne VAR_RESULT, 0, SixQuest_EventScript_LastFight
	special LoadPlayerParty
	goto SixQuest_EventScript_AreYouReady

SixQuest_EventScript_NotReady::
	msgbox SixQuest_Text_NotReady, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_PeterSeesIt::
	msgbox SixQuest_Text_Lizard, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_MaxTurns::
	msgbox SixQuest_Text_MaxTurns, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_PC_OFF
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox SixQuest_Text_MaxTurns2, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_Powered::
	playse SE_THUNDERSTORM
	fadescreenspeed FADE_TO_WHITE, 0
	fadescreenspeed FADE_FROM_WHITE, 0
	msgbox SixQuest_Text_Powered, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_LastFight::
	cleartrainerflag TRAINER_SIX_NORMAN
	goto_if_unset FLAG_SIX_MAX_KNOWN, SixQuest_EventScript_LastFightPowered
	multi_2_vs_1 TRAINER_SIX_NORMAN, SixQuest_Text_NormanLost, PARTNER_PETER
	goto SixQuest_EventScript_AfterLastFight

SixQuest_EventScript_LastFightPowered::
	multi_2_vs_1 TRAINER_SIX_NORMAN_POWERED, SixQuest_Text_NormanLost, PARTNER_PETER
SixQuest_EventScript_AfterLastFight::
	special HealPlayerParty
	goto_if_eq VAR_RESULT, 1, SixQuest_EventScript_NormanFalls
	msgbox SixQuest_Text_Lost, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SixQuest_EventScript_NormanFalls::
	setflag FLAG_SIX_NORMAN
	fadeoutbgm 4
	delay 40
	playse SE_PC_OFF
	fadescreen FADE_TO_WHITE
	setvar VAR_0x8004, LOCALID_PLANT_NORMAN
	setvar VAR_0x8005, OBJ_EVENT_GFX_MR_NORMAN
	special ChangeObjectLook
	delay 40
	fadescreen FADE_FROM_WHITE
	msgbox SixQuest_Text_After1, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SixQuest_Text_After2, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SixQuest_Text_After3, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PIN
	setvar VAR_0x8004, 12
	special ShowFrontPage
	msgbox SixQuest_Text_Page_Norman, MSGBOX_DEFAULT
	special HideFrontPage
	closemessage
	delay 20
	fadescreen FADE_TO_BLACK
	delay 60
	playbgm MUS_RS_WHAT_IT_COST, FALSE
	call_if_set FLAG_SIX_MAX_KNOWN, SixQuest_EventScript_RoofMax
	call_if_unset FLAG_SIX_MAX_KNOWN, SixQuest_EventScript_RoofPlain
	delay 40
	msgbox SixQuest_Text_Roof2, MSGBOX_DEFAULT
	closemessage
	delay 60
	fadeoutbgm 4
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 5
	special ShowStillPicture
	setvar VAR_0x8005, 0
	special ShowHollow
	playbgm MUS_RS_LOVELY_DAY, FALSE
	fadescreen FADE_FROM_BLACK
	delay 40
	playse SE_M_BUBBLE3
	msgbox SixQuest_Text_Cave1, MSGBOX_DEFAULT
	closemessage
	delay 40
	special DropIsFound
	msgbox SixQuest_Text_Cave2, MSGBOX_DEFAULT
	closemessage
	delay 60
	fadeoutbgm 1
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	warp MAP_MAUVILLE_CITY, 32, 15
	waitstate
	releaseall
	end

SixQuest_EventScript_RoofMax::
	setvar VAR_0x8004, 4
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 60
	msgbox SixQuest_Text_Roof1, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_CLICK
	fadescreenspeed FADE_TO_BLACK, 0
	special HideStillPicture
	setvar VAR_0x8004, 3
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 90
	msgbox SixQuest_Text_RoofMax, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SixQuest_Text_RoofMax2, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_EventScript_RoofPlain::
	setvar VAR_0x8004, 4
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 60
	msgbox SixQuest_Text_Roof1, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SixQuest_Text_RoofPlain, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SixQuest_Text_RoofPlain2, MSGBOX_DEFAULT
	closemessage
	return

SixQuest_Movement_PeterSwingsIn:
	walk_faster_right
	walk_faster_right
	walk_faster_right
	face_right
	step_end

SixQuest_Movement_Laugh:
	jump_in_place_down
	jump_in_place_down
	jump_in_place_down
	step_end

@ ------------------------------------------------------------------ afterwards, and people who aren't where they usually are
SixQuest_EventScript_LabSetUp::
	setflag FLAG_TEMP_12
	goto_if_unset FLAG_SIX_CALLED, SixQuest_EventScript_PeterIsHome
	goto_if_unset FLAG_SIX_NORMAN, Common_EventScript_NopReturn
SixQuest_EventScript_PeterIsHome::
	clearflag FLAG_TEMP_12
	return

SixQuest_EventScript_Roommate::
	msgbox SixQuest_Text_Roommate, MSGBOX_DEFAULT
	release
	end

SixQuest_EventScript_PeterAfter::
	goto_if_set FLAG_SIX_THANKED, SixQuest_EventScript_PeterDone
	msgbox SixQuest_Text_PeterThanks, MSGBOX_DEFAULT
	giveitem ITEM_WEB_SHOOTERS
	goto_if_eq VAR_RESULT, FALSE, SixQuest_EventScript_PeterFull
	setflag FLAG_SIX_THANKED
SixQuest_EventScript_PeterDone::
	msgbox SixQuest_Text_PeterDone, MSGBOX_DEFAULT
	release
	end

SixQuest_EventScript_PeterFull::
	msgbox SixQuest_Text_PeterFull, MSGBOX_DEFAULT
	release
	end

SixQuest_EventScript_JJLast::
	msgbox SixQuest_Text_JJLast, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 13
	special ShowFrontPage
	waitbuttonpress
	special HideFrontPage
	release
	end

SixQuest_EventScript_OfficeSetUp::
	setflag FLAG_TEMP_12
	goto_if_unset FLAG_SIX_FLINT, SixQuest_EventScript_JJIsIn
	goto_if_unset FLAG_SIX_HORN, Common_EventScript_NopReturn
SixQuest_EventScript_JJIsIn::
	clearflag FLAG_TEMP_12
	return

SixQuest_OfficeOnTransition::
	call SixQuest_EventScript_OfficeSetUp
	end

SixQuest_EventScript_MaxOnRoute::
	setflag FLAG_TEMP_12
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_MAX
	goto_if_unset FLAG_SIX_CALLED, SixQuest_EventScript_MaxIsThere
	goto_if_unset FLAG_SIX_NORMAN, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_HOOD_MAX
SixQuest_EventScript_MaxIsThere::
	clearflag FLAG_TEMP_12
	return

SixQuest_EventScript_MaxOutside::
	goto_if_unset FLAG_SIX_MAX_KNOWN, SixQuest_EventScript_MaxOutsideSad
	msgbox SixQuest_Text_MaxOutside, MSGBOX_DEFAULT
	release
	end

SixQuest_EventScript_MaxOutsideSad::
	msgbox SixQuest_Text_MaxOutsideSad, MSGBOX_DEFAULT
	release
	end

SixQuest_Text_JJCalls:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "J.J.: KID! It's J.J.! THE DAILY HORN!\p"
	.string "It's been raining on QUEEN CITY for\n"
	.string "three days, and there's something\l"
	.string "in my STORM DRAIN!\p"
	.string "It's BLACK! It's got TEETH! It said\n"
	.string "“hungry” to my REPORTER!\p"
	.string "It's right outside the POKéMON\n"
	.string "CENTER! Get over here before\l"
	.string "somebody else gets the PICTURE!\p"
	.string "… … … … … …\n"
	.string "Click!$"

SixQuest_Text_Drain:
	.string "Something black is coming up through\n"
	.string "the bars of the drain. It has no shape,\l"
	.string "and then it has a smile.\p"
	.string "It's saying a name, over and over.\n"
	.string "“EDDY. EDDY. EDDY.”\p"
	.string "Step closer?$"

SixQuest_Text_Rises:
	.string "…You.\p"
	.string "You smell like the mountain. You were\n"
	.string "there. You were there when he let GO of\l"
	.string "us.\p"
	.string "We were never cold with EDDY.$"

SixQuest_Text_Venom:
	.string "VILE: There's nobody in here. Do you\n"
	.string "see?\p"
	.string "Nobody is so LOUD.\p"
	.string "Hold still. We only need somebody to\n"
	.string "stand up in.$"

SixQuest_Text_VenomLost:
	.string "VILE: No! No, no, it's cold out THERE!$"

SixQuest_Text_VenomWon:
	.string "VILE: Warm…$"

SixQuest_Text_VenomAgain:
	.string "VILE: You don't fit either. You're too\n"
	.string "full already.\p"
	.string "Come back. Come back when you're\n"
	.string "lonely.$"

SixQuest_Text_VenomGone:
	.string "VILE: He used to put the radio on for\n"
	.string "us. When it got quiet.\p"
	.string "…He put the radio on.$"

SixQuest_Text_Drop:
	.string "It lets go of its shape, all at once, and\n"
	.string "runs back down through the bars.\p"
	.string "All except for one drop.\p"
	.string "It sits there, shaking. Then it crawls\n"
	.string "away to the south, faster than a drop\l"
	.string "should.$"

SixQuest_Text_Eddy:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "EDDY: …Don't say anything. I heard\n"
	.string "it too. I was miles away, and I heard\l"
	.string "it.\p"
	.string "I still buy food for two, you know.\n"
	.string "Every week. I get home and I put it\l"
	.string "back.\p"
	.string "Is it gone?\p"
	.string "…Good. That's good.\p"
	.string "…Did it ask for me?\p"
	.string "… … … … … …\n"
	.string "Click!$"

SixQuest_Text_PeterIn:
	.string "???: Hey! HEY! I heard screaming! Is\n"
	.string "everybody…\p"
	.string "…oh. You did it already.\p"
	.string "Hi! I'm, uh. I'm nobody. I'm a friendly\n"
	.string "person who lives in the neighborhood.\l"
	.string "In a mask.$"

SixQuest_Text_PeterIn2:
	.string "PETER: …It's PETER. It's me. Please don't tell\n"
	.string "anyone.\p"
	.string "I still don't have any powers! I just\n"
	.string "made things. The web comes out of my\l"
	.string "WRISTS, look!\p"
	.string "It goes about four meters. Then I fall\n"
	.string "down.\p"
	.string "My boss gave me the goggles. NORMAN. He\n"
	.string "pays for my whole lab. He says I'm going\l"
	.string "to change the world.$"

SixQuest_Text_PeterSand:
	.string "PETER: Um. {PLAYER}?\p"
	.string "The rain stopped. So why is the sand\n"
	.string "going UPHILL?$"

SixQuest_Text_Page_Venom:
	.string "A newspaper hits you in the face.\p"
	.string "“IT WAS IN THE DRAIN!” The ink is still\n"
	.string "wet. How does J.J. do that?$"

SixQuest_Text_Heap:
	.string "A heap of wet sand is pulling itself\n"
	.string "together, one grain at a time.\p"
	.string "Two dents in it are looking at you. They\n"
	.string "look angry.\p"
	.string "Wait for it to finish?$"

SixQuest_Text_FlintRises:
	.string "FLINT: Three days of rain, {PLAYER}.\p"
	.string "Do you know what rain does to ME? I\n"
	.string "went down EVERY drain in this city!\p"
	.string "I've got a hand in the harbor and a knee\n"
	.string "in the fountain!$"

SixQuest_Text_FlintAngry:
	.string "FLINT: And a very nice man came by, and\n"
	.string "he talked to the bucket I was in. He\l"
	.string "told me whose idea it was.\p"
	.string "Wash the streets, someone said. Wash\n"
	.string "the sand away. He said that was YOU.\p"
	.string "I LIKED you!$"

SixQuest_Text_FlintLost:
	.string "FLINT: Hngh… you'd have run by now. If\n"
	.string "you'd done it, you'd have run.$"

SixQuest_Text_FlintWon:
	.string "FLINT: That's for my left knee!$"

SixQuest_Text_FlintAgain:
	.string "FLINT: And STAY off my beach!\p"
	.string "…I'll be right here. I'm not walking\n"
	.string "anywhere until I've dried.$"

SixQuest_Text_FlintSorry:
	.string "FLINT: …It wasn't you.\p"
	.string "I believed him because he had such a\n"
	.string "kind face. And I'd been in a bucket.\p"
	.string "He asked me to join something. Five men\n"
	.string "so far. He looks for people that\l"
	.string "nobody's looking for, he said.\p"
	.string "I told him I've got a daughter who's\n"
	.string "looking for me. He wrote that down and\l"
	.string "crossed me out.$"

SixQuest_Text_FlintGo:
	.string "FLINT: Be careful, kid. People like that\n"
	.string "don't shout. They bring you soup.\p"
	.string "I'm going home. All of me, I hope.$"

SixQuest_Text_Page_Flint:
	.string "Another newspaper. This one has sand\n"
	.string "in it.\p"
	.string "“SAND FIGHTS KID!” There's a small note\n"
	.string "at the bottom: “Sand says sorry.”$"

SixQuest_Text_Crash:
	.string "{HUGE}CRASH!\p"
	.string "Something very big just hit THE DAILY\n"
	.string "HORN. Somebody very loud is hitting it\l"
	.string "back.$"

SixQuest_Text_JJ:
	.string "J.J.: It says HORN over the DOOR! I'VE\n"
	.string "got the name! It's been MY name for\l"
	.string "FORTY YEARS!\p"
	.string "This overgrown GARDEN STATUE runs into\n"
	.string "my wall, and what does he shout?\l"
	.string "“HORN!”\p"
	.string "That's FREE ADVERTISING! For HIM! With\n"
	.string "MY name! Kid, SUE him! With POKéMON!$"

SixQuest_Text_JJAfter1:
	.string "J.J.: That's how we do it at THE DAILY\n"
	.string "HORN! I'm putting you on the front\l"
	.string "page. In the BACK of the front page.$"

SixQuest_Text_Horn:
	.string "HORN: I am HORN! HORN is me! Is big, loud,\n"
	.string "has horn! What has newspaper?\l"
	.string "Newspaper has PAPER!\p"
	.string "Before, nobody knows me. I carry\n"
	.string "pianos, six years, up the stairs. Do\l"
	.string "they say thank you? They say “careful\l"
	.string "with the piano”.\p"
	.string "Then comes nice man. He asks my name.\n"
	.string "He builds me this suit. He says, go,\l"
	.string "knock on every door in the city.\p"
	.string "{NARRATOR}You're in front of a door. (Fight him?)$"

SixQuest_Text_HornWait:
	.string "HORN: Good. HORN needs to breathe also.\n"
	.string "Suit has very small hole.$"

SixQuest_Text_HornLost:
	.string "HORN: Ah. Now HORN is stuck.$"

SixQuest_Text_HornWon:
	.string "HORN: HA! Careful with the PIANO!$"

SixQuest_Text_HornAgain:
	.string "HORN: You lie down. Is okay. HORN will\n"
	.string "knock on this door while he waits.$"

SixQuest_Text_HornAfter:
	.string "HORN: You fight nicely. You look a\n"
	.string "person in the eye. The hole is up here,\l"
	.string "but thank you.\p"
	.string "Would you… the zipper is on the back.\n"
	.string "I've been in here since Tuesday.$"

SixQuest_Text_Page_Horn:
	.string "“NAME THIEF!” J.J. is holding it up\n"
	.string "himself, about an inch from your nose.$"

SixQuest_Text_NormanIn:
	.string "???: Bravo! Oh, BRAVO!\p"
	.string "I saw all of it from across the street.\n"
	.string "My hands are still shaking.\p"
	.string "NORMAN: NORMAN. I build things for people who\n"
	.string "could use a hand up. You must be\l"
	.string "{PLAYER}. PETER never stops talking\l"
	.string "about you.$"

SixQuest_Text_NormanHeal:
	.string "NORMAN: Your poor POKéMON. Here, let me.\n"
	.string "No, I insist, I carry this machine\l"
	.string "everywhere.$"

SixQuest_Text_NormanGift:
	.string "NORMAN: And something for the road.$"

SixQuest_Text_NormanBye:
	.string "NORMAN: What I'd give for ten of you.\p"
	.string "Do people thank you, {PLAYER}? For all\n"
	.string "this? Do they remember you the week\l"
	.string "after?\p"
	.string "…No. They never do. Isn't that sad?\p"
	.string "Well! Mind how you go. It'll be dark soon.$"

SixQuest_Text_Dark:
	.string "Every light in QUEEN CITY goes out.$"

SixQuest_Text_PeterCalls:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "PETER: {PLAYER}! Did your lights go?\n"
	.string "Mine went! My frozen dinner is just\l"
	.string "DINNER now!\p"
	.string "All of it comes from the power\n"
	.string "plant. NEW QUEEN CITY, over the\l"
	.string "water from ROUTE 110. MAX runs it.\p"
	.string "He isn't picking up. MAX ALWAYS\n"
	.string "picks up. He says hello before it\l"
	.string "even rings.\p"
	.string "I'm going over there. You SURF, I'll…\n"
	.string "figure out the water part. Meet me\l"
	.string "at the door!\p"
	.string "… … … … … …\n"
	.string "Click!$"

SixQuest_Text_PeterDoor:
	.string "PETER: I made it! I'm very wet, and I\n"
	.string "don't want to talk about it.\p"
	.string "The door was open. Somebody kicked it\n"
	.string "in. The generator's running again, too.\l"
	.string "Hear it?\p"
	.string "There are at least four people in there.\n"
	.string "One of them keeps laughing and there's\l"
	.string "nobody with him.$"

SixQuest_Text_PeterDoor2:
	.string "PETER: Okay. Plan! I go first, because\n"
	.string "I'm very quiet, and you…$"

SixQuest_Text_PeterDoor3:
	.string "PETER: {HUGE}…WAAAAH!$"

SixQuest_Text_Door4:
	.string "There's a snap, and a long, swinging\n"
	.string "creak.\p"
	.string "Then a very small voice: “I'm okay. I'm\n"
	.string "upside down.”$"

SixQuest_Text_Net:
	.string "PETER: Hi. So there was a net.\p"
	.string "It's a REALLY good net. I tried to take\n"
	.string "notes, but the pen fell up.\p"
	.string "He's right over there. He said I'm bait.\n"
	.string "I said for who, and he just smiled.$"

SixQuest_Text_Hunter:
	.string "HUNTER: Quiet, little spider. The other\n"
	.string "one's here.\p"
	.string "I've hunted everything that breathes.\n"
	.string "Then I got old, and they built a parking\l"
	.string "lot in my jungle.\p"
	.string "They gave me a job in it. I gave out\n"
	.string "tickets. For nine years, no one looked\l"
	.string "at my face.\p"
	.string "The man in the green suit did. He said,\n"
	.string "“You're HUNTER. I saw you once, when I\l"
	.string "was a boy. You were wonderful.”$"

SixQuest_Text_Hunter2:
	.string "HUNTER: He says you can't be caught.\p"
	.string "Run, please. It's better if you run.$"

SixQuest_Text_HunterLost:
	.string "HUNTER: Hah! I'd forgotten what it\n"
	.string "feels like!$"

SixQuest_Text_HunterWon:
	.string "HUNTER: You didn't even run.$"

SixQuest_Text_HunterAgain:
	.string "HUNTER: No, no. I don't keep small ones.\n"
	.string "Go. Eat something. Come back bigger.$"

SixQuest_Text_HunterGone:
	.string "HUNTER: Wonderful. You were wonderful.\n"
	.string "Do you see how easy that is to say?\p"
	.string "I'll take the spider down. And then I'm\n"
	.string "going to see if there's any jungle left\l"
	.string "behind that parking lot.$"

SixQuest_Text_Page_Hunter:
	.string "It's J.J.'s paper. You're under a lake.\n"
	.string "HOW?\p"
	.string "“MAN HUNTS KID!”$"

SixQuest_Text_PeterFree:
	.string "PETER: Thanks! All my blood was in my\n"
	.string "ears.\p"
	.string "I can patch up your POKéMON whenever\n"
	.string "you need it. Web's really just a bandage\l"
	.string "with ambition.\p"
	.string "I'll hold the door here. You find MAX.\n"
	.string "I'll be right behind you!$"

SixQuest_Text_PeterHeal:
	.string "PETER: Hold still, everybody. This is\n"
	.string "going to be very sticky, and then very\l"
	.string "fine.$"

SixQuest_Text_PeterHeal2:
	.string "PETER: There! Go on. I'm right behind\n"
	.string "you. Emotionally, I'm next to you.$"

SixQuest_Text_Smoke:
	.string "You walk into green smoke.\p"
	.string "You walk out of green smoke, exactly\n"
	.string "where you started.\p"
	.string "Somebody laughs, from three places at\n"
	.string "once.$"

SixQuest_Text_Fake1:
	.string "BECK: Congratulations! You've found me.\n"
	.string "How clever. How…\p"
	.string "{NARRATOR}He's made of smoke.$"

SixQuest_Text_Fake2:
	.string "BECK: Second try! That's worse than the\n"
	.string "first, statistically.\p"
	.string "This one was only a light and a mirror.$"

SixQuest_Text_Beck:
	.string "BECK: Ah. Well. There were only ever\n"
	.string "three.\p"
	.string "I did effects, you know. For films.\n"
	.string "Forty films! Explosions, ghosts, the\l"
	.string "sea.\p"
	.string "When it was good, they forgot that\n"
	.string "anyone had made it. That's how you knew\l"
	.string "it was good.\p"
	.string "So here's one with my NAME on it.$"

SixQuest_Text_BeckLost:
	.string "BECK: Cut! CUT! Who's in charge of the\n"
	.string "lighting?$"

SixQuest_Text_BeckWon:
	.string "BECK: And… scene.$"

SixQuest_Text_BeckAgain:
	.string "BECK: You were beaten by a man with a\n"
	.string "fish tank on his head. Take a moment.$"

SixQuest_Text_BeckGone:
	.string "BECK: The smoke's real, at least. The\n"
	.string "smoke has always been good.\p"
	.string "…You looked for me. Three times.\n"
	.string "Nobody's ever stayed for the credits\l"
	.string "before.\p"
	.string "{NARRATOR}The corridor's clear. It was never very\n"
	.string "long.$"

SixQuest_Text_Page_Beck:
	.string "“WHICH ONE IS HE?” Somebody in the\n"
	.string "office has drawn a circle around the\l"
	.string "wrong one.$"

SixQuest_Text_HawkIn:
	.string "A shadow comes down the shaft. It has\n"
	.string "a very big wingspan, and it's wheezing.$"

SixQuest_Text_Hawk:
	.string "HAWK: Hold it there, kid.\p"
	.string "Twenty-six years I built engines for\n"
	.string "MR. TONY's father. The kid takes over\l"
	.string "and gets robots. You know what they\l"
	.string "gave me? A pen.\p"
	.string "So I took the pen, and I took some\n"
	.string "wings.\p"
	.string "NORMAN found me on a park bench, with\n"
	.string "the wings in a shopping bag. Sat right\l"
	.string "down. Asked what they could do.$"

SixQuest_Text_Hawk2:
	.string "HAWK: You seem nice. You remind me of my\n"
	.string "granddaughter.\p"
	.string "She'd also be flat on her back in a\n"
	.string "minute.$"

SixQuest_Text_HawkLost:
	.string "HAWK: Ohhh. Ohh, that's my hip.$"

SixQuest_Text_HawkWon:
	.string "HAWK: Not bad for a man with a pen!$"

SixQuest_Text_HawkAgain:
	.string "HAWK: Up you get. Slowly. Bend the\n"
	.string "knees, don't be a hero about it.$"

SixQuest_Text_HawkGone:
	.string "HAWK: You're good. You ever want wings,\n"
	.string "I know a fella. It's me.\p"
	.string "Listen. The boy up ahead. The blue one.\n"
	.string "He isn't like the rest of us, he didn't\l"
	.string "pick it.\p"
	.string "He keeps asking us all one question,\n"
	.string "and every one of us got it wrong. I felt\l"
	.string "sick about it.\p"
	.string "You get it right, you hear?$"

SixQuest_Text_Page_Hawk:
	.string "“GRANDPA FLIES!” It floats down out of\n"
	.string "the shaft after him.$"

SixQuest_Text_Max1:
	.string "???: Don't come closer. Please. I'm not\n"
	.string "in charge of where it goes anymore.$"

SixQuest_Text_Max2:
	.string "???: I fell into the big machine. It was\n"
	.string "a Tuesday.\p"
	.string "I was in there for eleven hours, and it\n"
	.string "was so LOUD, and I kept thinking,\l"
	.string "somebody'll notice the lights are\l"
	.string "flickering.\p"
	.string "Everybody noticed the lights. Nobody\n"
	.string "noticed me.$"

SixQuest_Text_Max3:
	.string "???: You've met me. You asked me for\n"
	.string "something once, by the water, on ROUTE\l"
	.string "110. I gave it to you.\p"
	.string "I told you what I'm called.$"

SixQuest_Text_Max3b:
	.string "???: And you knew it. That day, you KNEW\n"
	.string "it. I went home and I told my plant\l"
	.string "about it.$"

SixQuest_Text_MaxAsk:
	.string "???: Everybody in this place has got it\n"
	.string "wrong today. So just say it. That's all I\l"
	.string "want.\p"
	.string "What's my name?$"

SixQuest_Text_MaxRight:
	.string "…\p"
	.string "The humming stops.$"

SixQuest_Text_MaxRight2:
	.string "MAX: …Say it again.$"

SixQuest_Text_MaxRight3:
	.string "MAX: You know, HE had to look it up.\n"
	.string "NORMAN. This morning. He checked his\l"
	.string "little book, right in front of me.\p"
	.string "I thought it didn't matter. He was so\n"
	.string "nice about it.\p"
	.string "He's at the GENERATOR. He thinks I'm\n"
	.string "guarding him.\p"
	.string "Go on in, {PLAYER}. See? I know yours,\n"
	.string "too. I'll be in the wires.$"

SixQuest_Text_MaxBlank:
	.string "???: …\p"
	.string "Nothing? You didn't even want to\n"
	.string "guess?$"

SixQuest_Text_MaxWrong:
	.string "???: {STR_VAR_2}.\p"
	.string "…\p"
	.string "{STR_VAR_2}?$"

SixQuest_Text_MaxWrong2:
	.string "???: No. It's okay. It's always close, or\n"
	.string "it isn't.\p"
	.string "I thought that if you didn't know it,\n"
	.string "then I'd be sad. But I'm not sad, look.\l"
	.string "Look how BRIGHT it's getting.$"

SixQuest_Text_MaxLost:
	.string "???: Oh. That's… quiet.$"

SixQuest_Text_MaxWon:
	.string "???: Now look up. LOOK UP!$"

SixQuest_Text_MaxAgain:
	.string "???: Get up. Get up, I'm not finished.\n"
	.string "You have to be here for it, or it doesn't\l"
	.string "count.$"

SixQuest_Text_MaxGone:
	.string "It's MAX.\p"
	.string "M, A, X. It's only three letters.\p"
	.string "He goes out like a street light, and\n"
	.string "something small and blue runs off along\l"
	.string "the wires.$"

SixQuest_Text_Page_Max:
	.string "“IT'S MAX!” They spelled it right. It\n"
	.string "says so twice.$"

SixQuest_Text_Page_Power:
	.string "“POWER GUY ANGRY!”\p"
	.string "They never even asked.$"

SixQuest_Text_Norman1:
	.string "NORMAN: {PLAYER}! Oh, thank goodness. I\n"
	.string "came as soon as the lights went out.\l"
	.string "That poor man, that poor, poor…$"

SixQuest_Text_PeterCatch:
	.string "PETER: NORMAN? What are you doing\n"
	.string "here? Mind the wire, that's live, that's…\l"
	.string "that's plugged into YOU.$"

SixQuest_Text_Norman2:
	.string "NORMAN: …Ah.\p"
	.string "PETER. You were supposed to be at home.\n"
	.string "I sent you a frozen dinner.$"

SixQuest_Text_Norman3:
	.string "NORMAN: Do you know what I noticed,\n"
	.string "PETER? All my life, I've been good at\l"
	.string "names. It makes people so happy.\p"
	.string "And then I noticed there were people\n"
	.string "whose names NOBODY knew. And they'd do\l"
	.string "anything. They'd do ANYTHING, for the\l"
	.string "one man who did.\p"
	.string "I didn't lie to them. I sat with them. I\n"
	.string "brought soup. I only left out what it\l"
	.string "was for.$"

SixQuest_Text_Norman4:
	.string "PETER: You asked me what I was\n"
	.string "building. You were the first person who\l"
	.string "ever asked me that.\p"
	.string "NORMAN: I was, wasn't I?\p"
	.string "The gas was going to make me remember\n"
	.string "everything, forever. It's working\l"
	.string "beautifully. There's only one thing\l"
	.string "that…\p"
	.string "…there was…\p"
	.string "…who are you two?$"

SixQuest_Text_Norman5:
	.string "NORMAN: It doesn't matter! He knows.\n"
	.string "The OTHER one knows. He's so much\l"
	.string "better at PARTIES!\p"
	.string "GNORMAN: And it's GNORMAN now. The G is\n"
	.string "for GOBLIN!$"

SixQuest_Text_Lizard:
	.string "PETER looks at SPIDANTULA. SPIDANTULA\n"
	.string "looks at PETER.\p"
	.string "PETER: You kept him! He's got so BIG!\n"
	.string "…Is that MY old gym shirt?$"

SixQuest_Text_MaxTurns:
	.string "GNORMAN: MAX! More power! Give me ALL of\n"
	.string "it!\p"
	.string "…\p"
	.string "MAX? Is it MAX? Matt?$"

SixQuest_Text_MaxTurns2:
	.string "MAX: It was right there in your little\n"
	.string "book.\p"
	.string "{NARRATOR}Every light on the glider goes out.$"

SixQuest_Text_Powered:
	.string "GNORMAN: Do you hear that hum? He still\n"
	.string "thinks I'm his friend. That's every\l"
	.string "light in QUEEN CITY, and I'm WEARING it!$"

SixQuest_Text_Ready:
	.string "PETER: {PLAYER}, I'm really scared, so\n"
	.string "let's go right now, before I notice.\p"
	.string "Ready?$"

SixQuest_Text_NotReady:
	.string "PETER: Okay. Okay! He's laughing at a\n"
	.string "pipe, I think we've got a minute.$"

SixQuest_Text_NormanLost:
	.string "GNORMAN: Which of us… is losing?$"

SixQuest_Text_Lost:
	.string "PETER drags you both behind a machine\n"
	.string "and patches everyone up.\p"
	.string "PETER: He forgot we were here. He\n"
	.string "forgot in the MIDDLE of it. Tell me when\l"
	.string "you're ready.$"

SixQuest_Text_After1:
	.string "The mask comes off. He looks at it as if\n"
	.string "somebody had handed him a stranger's\l"
	.string "hat.\p"
	.string "NORMAN: I'm so sorry. This is very\n"
	.string "embarrassing. Could you tell me where I\l"
	.string "am?\p"
	.string "I seem to have forgotten my… I had a…\n"
	.string "I'm usually so good with names.$"

SixQuest_Text_After2:
	.string "PETER: …\p"
	.string "It's NORMAN. Your name's NORMAN.\p"
	.string "You pay for my lab. You came to my\n"
	.string "science fair, and you were the only one\l"
	.string "there, and you asked me nine questions.\p"
	.string "NORMAN: Did I? That sounds nice of me.\p"
	.string "PETER: Yeah. It was.$"

SixQuest_Text_After3:
	.string "PETER: Come on. I'll walk you out. Mind\n"
	.string "the wire.$"

SixQuest_Text_Roof1:
	.string "That night, on the roof of THE DAILY\n"
	.string "HORN.\p"
	.string "PETER: He wasn't pretending. When he\n"
	.string "was nice. That's the part I can't solve.\p"
	.string "I wrote it all out. It doesn't come out\n"
	.string "even.$"

SixQuest_Text_RoofMax:
	.string "PETER: …Hey. HEY. Look at the power\n"
	.string "plant's office. Look at the WINDOWS.$"

SixQuest_Text_RoofMax2:
	.string "All over QUEEN CITY, people have\n"
	.string "stopped in the street. They're looking\l"
	.string "up.\p"
	.string "They're reading it out loud.$"

SixQuest_Text_RoofPlain:
	.string "PETER: The lights are back on. Somebody\n"
	.string "must be running it.\p"
	.string "All of them but one. See? There, in the\n"
	.string "middle. I think that was his desk.$"

SixQuest_Text_RoofPlain2:
	.string "PETER: M, A, X. I'm going to write it on my\n"
	.string "hand.$"

SixQuest_Text_Roof2:
	.string "PETER: You know what I was thinking?\n"
	.string "With great power, there's always, sort\l"
	.string "of… there comes…\p"
	.string "…\p"
	.string "…a great big electric bill. No. I had it!\n"
	.string "I had it for a SECOND!$"

SixQuest_Text_Cave1:
	.string "Far to the south, in ULKA HOLLOW, a drop\n"
	.string "of something black has been crawling\l"
	.string "for days.\p"
	.string "It's cold. It's hungry. It isn't sad\n"
	.string "anymore.$"

SixQuest_Text_Cave2:
	.string "A pair of boots stops in front of it.\p"
	.string "“Well, well,” says a man who escaped\n"
	.string "from somewhere, and hums when he's\l"
	.string "happy.\p"
	.string "“Aren't you a pretty color?”$"

SixQuest_Text_PeterThanks:
	.string "PETER: Hi! Shh. My roommate's asleep. He\n"
	.string "thinks I've taken up tennis.\p"
	.string "I go and see NORMAN on Sundays. He\n"
	.string "asks me what I'm building, every single\l"
	.string "time. I don't mind telling it again.\p"
	.string "I made you something.$"

SixQuest_Text_PeterDone:
	.string "PETER: Whoever's got those on comes in\n"
	.string "with a THWIP, and everybody else is\l"
	.string "stuck to the floor. Slower, I mean.\l"
	.string "They're not hurt! I checked!\p"
	.string "MR. TONY called me. HAWK's teaching the\n"
	.string "robots. HORN carries my groceries. Up\l"
	.string "the stairs. He's so careful.\p"
	.string "See you around the neighborhood,\n"
	.string "{PLAYER}!$"

SixQuest_Text_PeterFull:
	.string "PETER: You've got no room! Take\n"
	.string "something out, I'll wait. I've got a\l"
	.string "chair.$"

SixQuest_Text_Roommate:
	.string "PETER? Haven't seen him.\p"
	.string "He's definitely not out in a red hoodie,\n"
	.string "falling off things. Why would you ask me\l"
	.string "that? Who sent you?$"

SixQuest_Text_JJOut:
	.string "J.J. isn't here. His chair is still\n"
	.string "spinning.$"

SixQuest_Text_JJLast:
	.string "J.J.: “WHO IS THIS KID?” He's got a\n"
	.string "MASK! What's he HIDING? A FACE, I bet!\p"
	.string "Two kids saved the city, they tell me.\n"
	.string "Well, one of them had the decency to be\l"
	.string "PHOTOGRAPHED!\p"
	.string "He's a MENACE! Find him and tell him he's\n"
	.string "a MENACE! …And ask if he's cold in that.\l"
	.string "It's a very thin sweater.$"

SixQuest_Text_MaxOutside:
	.string "MAX: {PLAYER}! Hi. They gave me a bigger\n"
	.string "office. I don't need it. I live in the\l"
	.string "wall sockets, mostly.\p"
	.string "People wave at the street lights now. I\n"
	.string "blink back. It's a whole thing.\p"
	.string "Six years I waited for somebody to look\n"
	.string "up. And it only took one person to say\l"
	.string "it first.$"

SixQuest_Text_MaxOutsideSad:
	.string "MAX: It's MAX.\p"
	.string "…I'm not angry. I read about it in the\n"
	.string "paper, and they got it wrong, too.\p"
	.string "You could just say it, sometimes. When\n"
	.string "you turn a light on. I'd hear it.$"

SixQuest_Text_Generator:
	.string "It's very loud, and it's very warm. A\n"
	.string "thick cable runs out of it and around\l"
	.string "the corner.$"

SixQuest_Text_Page_Norman:
	.string "“NICE MAN NASTY!”\p"
	.string "PETER folds it up small and puts it in\n"
	.string "his pocket, where NORMAN can't see it.$"
