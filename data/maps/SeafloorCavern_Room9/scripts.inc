SeafloorCavern_Room9_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SeafloorCavern_Room9_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SeafloorCavern_Room9_OnTransition
	.byte 0

@ A caught REGI is gone before the screen comes back
SeafloorCavern_Room9_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SeafloorCavern_Room9_EventScript_TryRemoveRegi
	end

SeafloorCavern_Room9_EventScript_TryRemoveRegi::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_SEAFLOOR_CAVERN_HAND
	return

@ VAR_SEAFLOOR_CAVERN_STATE: 0 = IVORY is waking it, 1 = REGIREAL is waiting, 2 = the REALITY STONE is won
SeafloorCavern_Room9_OnTransition:
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	call_if_eq VAR_SEAFLOOR_CAVERN_STATE, 0, SeafloorCavern_Room9_EventScript_SetUpAsleep
	call_if_eq VAR_SEAFLOOR_CAVERN_STATE, 1, SeafloorCavern_Room9_EventScript_SetUpAwake
	call SeafloorCavern_Room9_EventScript_SetUpRegiHome
	end

SeafloorCavern_Room9_EventScript_SetUpAsleep::
	clearflag FLAG_TEMP_1
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_4
	return

SeafloorCavern_Room9_EventScript_SetUpAwake::
	clearflag FLAG_TEMP_1
	clearflag FLAG_TEMP_4
	setobjectxyperm LOCALID_SEAFLOOR_CAVERN_JAMES, 15, 43
	setobjectmovementtype LOCALID_SEAFLOOR_CAVERN_JAMES, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_SEAFLOOR_CAVERN_HAND, MOVEMENT_TYPE_FACE_UP
	return

SeafloorCavern_Room9_EventScript_Trigger41::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room9_Movement_ToJames41
	waitmovement 0
	goto SeafloorCavern_Room9_EventScript_Ivory
	end

SeafloorCavern_Room9_Movement_ToJames41:
	walk_right
	walk_down
	walk_right
	step_end

SeafloorCavern_Room9_EventScript_Trigger42::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room9_Movement_ToJames42
	waitmovement 0
	goto SeafloorCavern_Room9_EventScript_Ivory
	end

SeafloorCavern_Room9_Movement_ToJames42:
	walk_right
	walk_right
	step_end

SeafloorCavern_Room9_EventScript_Trigger43::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room9_Movement_ToJames43
	waitmovement 0
	goto SeafloorCavern_Room9_EventScript_Ivory
	end

SeafloorCavern_Room9_Movement_ToJames43:
	walk_right
	walk_up
	walk_right
	step_end

SeafloorCavern_Room9_EventScript_Ivory::
	delay 20
	msgbox SeafloorCavern_Room9_Text_Shh, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	applymovement LOCALID_SEAFLOOR_CAVERN_IVORY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_DidYouLikeYourMother, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox SeafloorCavern_Room9_Text_FinishIt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, SeafloorCavern_Room9_Movement_JamesWalksUp
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_JamesDots, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, SeafloorCavern_Room9_EventScript_JamesTreecko
	case 1, SeafloorCavern_Room9_EventScript_JamesTorchic
	case 2, SeafloorCavern_Room9_EventScript_JamesMudkip
	end

SeafloorCavern_Room9_EventScript_JamesTreecko::
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_2, SeafloorCavern_Room9_Text_JamesDefeat
	goto SeafloorCavern_Room9_EventScript_JamesRemembers
	end

SeafloorCavern_Room9_EventScript_JamesTorchic::
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_3, SeafloorCavern_Room9_Text_JamesDefeat
	goto SeafloorCavern_Room9_EventScript_JamesRemembers
	end

SeafloorCavern_Room9_EventScript_JamesMudkip::
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_4, SeafloorCavern_Room9_Text_JamesDefeat
	goto SeafloorCavern_Room9_EventScript_JamesRemembers
	end

SeafloorCavern_Room9_EventScript_JamesRemembers::
	special Script_FadeOutMapMusic
	waitstate
	msgbox SeafloorCavern_Room9_Text_JamesWhy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, SeafloorCavern_Room9_Movement_JamesShakes
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_JamesDontKnowYou, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_0x8004, STONE_GLOW_MIND
	setvar VAR_0x8005, LOCALID_PLAYER
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox SeafloorCavern_Room9_Text_MindStoneBurns, MSGBOX_DEFAULT
	closemessage
	delay 80
	msgbox SeafloorCavern_Room9_Text_JamesYourShoes, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox SeafloorCavern_Room9_Text_JamesNewspaper, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_SEAFLOOR_CAVERN_IVORY, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox SeafloorCavern_Room9_Text_IvoryNo, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_JamesMissedAPiece, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room9_Text_IvoryAnotherWorld, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_IVORY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	@ The hand comes out of the lake
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandRises1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, Common_Movement_WalkInPlaceFasterUp
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitmovement 0
	playse SE_M_WATERFALL
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandRises2
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitmovement 0
	playse SE_M_WATERFALL
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandRises3
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	waitmovement 0
	setvar VAR_0x8004, SPECIES_REGIREAL
	special RegiRoars
	waitmoncry
	msgbox SeafloorCavern_Room9_Text_IvoryMakeItSo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, STONE_GLOW_REALITY
	setvar VAR_0x8005, LOCALID_SEAFLOOR_CAVERN_HAND
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 0
	removeobject LOCALID_SEAFLOOR_CAVERN_IVORY
	addobject LOCALID_SEAFLOOR_CAVERN_PIECE
	delay 30
	fadescreen FADE_FROM_WHITE
	delay 60
	msgbox SeafloorCavern_Room9_Text_ChessPiece, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room9_Text_JamesIsThatHim, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, SeafloorCavern_Room9_Movement_JamesToPiece
	waitmovement 0
	delay 20
	playse SE_SELECT
	removeobject LOCALID_SEAFLOOR_CAVERN_PIECE
	msgbox SeafloorCavern_Room9_Text_JamesHisTurn, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	delay 20
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, SeafloorCavern_Room9_Movement_JamesBack
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_JamesThatWasUpThere, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room9_Text_JamesSorry, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, SeafloorCavern_Room9_Movement_JamesOutOfTheWay
	waitmovement 0
	copyobjectxytoperm LOCALID_SEAFLOOR_CAVERN_JAMES
	msgbox SeafloorCavern_Room9_Text_JamesHandsYours, MSGBOX_DEFAULT
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	fadedefaultbgm
	releaseall
	end

SeafloorCavern_Room9_Movement_JamesWalksUp:
	walk_slow_left
	step_end

SeafloorCavern_Room9_Movement_JamesShakes:
	walk_in_place_faster_right
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_right
	walk_in_place_faster_left
	step_end

SeafloorCavern_Room9_Movement_HandRises1:
	face_left
	delay_16
	step_end

SeafloorCavern_Room9_Movement_HandRises2:
	face_right
	delay_16
	step_end

SeafloorCavern_Room9_Movement_HandRises3:
	face_up
	delay_16
	step_end

SeafloorCavern_Room9_Movement_JamesToPiece:
	walk_right
	walk_right
	step_end

SeafloorCavern_Room9_Movement_JamesBack:
	walk_left
	walk_left
	step_end

SeafloorCavern_Room9_Movement_JamesOutOfTheWay:
	walk_down
	walk_in_place_faster_up
	step_end

@ He patches you up as often as you need it
SeafloorCavern_Room9_EventScript_James::
	lock
	faceplayer
	msgbox SeafloorCavern_Room9_Text_JamesNeedABreather, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SeafloorCavern_Room9_EventScript_NoBreather
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
SeafloorCavern_Room9_EventScript_NoBreather::
	msgbox SeafloorCavern_Room9_Text_JamesReady, MSGBOX_DEFAULT
	release
	end

SeafloorCavern_Room9_EventScript_Lake::
	lockall
	goto_if_eq VAR_SEAFLOOR_CAVERN_STATE, 0, SeafloorCavern_Room9_EventScript_LeaveLake
	goto_if_ge VAR_POST_GAME_STATE, 1, SeafloorCavern_Room9_EventScript_RegiHome
	goto_if_ge VAR_SEAFLOOR_CAVERN_STATE, 2, SeafloorCavern_Room9_EventScript_JustALake
	msgbox SeafloorCavern_Room9_Text_HandLooksAtYou, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room9_Text_AreYouSure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SeafloorCavern_Room9_EventScript_NotSure
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 1
	delay 20
	setvar VAR_0x8005, SPECIES_REGIREAL
	special ShowRegiTrueForm
	waitstate
	waitmoncry
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_REGIREAL, 46
	@ Its own moves: no Destiny Bond or crit setups in a boss fight
	createmon 1, 0, SPECIES_REGIREAL, 46, abilityNum=0, hpIv=15, atkIv=15, defIv=15, speedIv=15, spAtkIv=15, spDefIv=15, move1=MOVE_DAZZLING_GLEAM, move2=MOVE_MYSTICAL_FIRE, move3=MOVE_POWER_GEM, move4=MOVE_LIGHT_SCREEN
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SeafloorCavern_Room9_EventScript_DefeatedRegireal
	msgbox SeafloorCavern_Room9_Text_StillThere, MSGBOX_DEFAULT
	releaseall
	end

SeafloorCavern_Room9_EventScript_NotSure::
	msgbox SeafloorCavern_Room9_Text_JamesTakeYourTime, MSGBOX_DEFAULT
	releaseall
	end

SeafloorCavern_Room9_EventScript_LeaveLake::
	releaseall
	end

SeafloorCavern_Room9_EventScript_JustALake::
	msgbox SeafloorCavern_Room9_Text_JustALake, MSGBOX_DEFAULT
	releaseall
	end

SeafloorCavern_Room9_EventScript_DefeatedRegireal::
	showobjectat LOCALID_SEAFLOOR_CAVERN_HAND, MAP_SEAFLOOR_CAVERN_ROOM9
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandSinks
	playse SE_M_WATERFALL
	waitmovement 0
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_SEAFLOOR_CAVERN_HAND
	setvar VAR_SEAFLOOR_CAVERN_STATE, 2
	fadescreen FADE_FROM_WHITE
	msgbox SeafloorCavern_Room9_Text_HandClosed, MSGBOX_DEFAULT
	giveitem ITEM_REALITY_STONE
	closemessage
	@ The stone's colour runs out of the cave
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox SeafloorCavern_Room9_Text_StoneIsWarm, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_JAMES, SeafloorCavern_Room9_Movement_JamesJoinsYou
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_JamesFive, MSGBOX_DEFAULT
	closemessage
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	msgbox SeafloorCavern_Room9_Text_JamesWithYou, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ENTRANCE_AQUA_GRUNT
	setvar VAR_EISEN_CITY_STATE, 3
	setvar VAR_ROUTE128_STATE, 1
	clearflag FLAG_HIDE_ROUTE_128_JAMES
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warp MAP_ROUTE128, 38, 22
	waitstate
	releaseall
	end

SeafloorCavern_Room9_Movement_HandSinks:
	face_right
	delay_16
	face_left
	delay_16
	face_down
	delay_16
	step_end

SeafloorCavern_Room9_Movement_JamesJoinsYou:
	walk_up
	walk_in_place_faster_right
	step_end

SeafloorCavern_Room9_Text_Shh:
	.string "IVORY: Shhh. It's almost awake.$"

SeafloorCavern_Room9_Text_DidYouLikeYourMother:
	.string "IVORY: Did you like your mother? I made\n"
	.string "her myself.\p"
	.string "The hands are always the hardest part.\p"
	.string "People think the REALITY REGIGEM breaks\n"
	.string "things. It doesn't. It only asks one\l"
	.string "little question.\p"
	.string "“Are you sure?”$"

SeafloorCavern_Room9_Text_FinishIt:
	.string "IVORY: I asked your friend a hundred\n"
	.string "times. Now he isn't sure of anything.\p"
	.string "Soldier. This one is called {PLAYER}.\n"
	.string "Finish it.$"

SeafloorCavern_Room9_Text_JamesDots:
	.string "JAMES: … … …$"

SeafloorCavern_Room9_Text_JamesDefeat:
	.string "… … …!$"

SeafloorCavern_Room9_Text_JamesWhy:
	.string "JAMES: Why won't you stay down?$"

SeafloorCavern_Room9_Text_JamesDontKnowYou:
	.string "JAMES: I don't know you.\p"
	.string "{HUGE}I DON'T KNOW YOU!$"

SeafloorCavern_Room9_Text_MindStoneBurns:
	.string "The golden gem is so hot that you can\n"
	.string "feel it through your BAG.\p"
	.string "You take it out and hold it up to him.$"

SeafloorCavern_Room9_Text_JamesYourShoes:
	.string "JAMES: …Your shoes.$"

SeafloorCavern_Room9_Text_JamesNewspaper:
	.string "JAMES: You used to put newspaper in\n"
	.string "your shoes. So they'd let you on the big\l"
	.string "rides.\p"
	.string "…{PLAYER}?$"

SeafloorCavern_Room9_Text_IvoryNo:
	.string "IVORY: No. No, no. That isn't how it goes.\p"
	.string "I took that boy apart TWICE.$"

SeafloorCavern_Room9_Text_JamesMissedAPiece:
	.string "JAMES: Yeah. You missed a piece.$"

SeafloorCavern_Room9_Text_IvoryAnotherWorld:
	.string "IVORY: Then I'll have a world where I\n"
	.string "didn't.$"

SeafloorCavern_Room9_Text_IvoryMakeItSo:
	.string "IVORY: REGIREAL! Make it so that this\n"
	.string "child was never b$"

SeafloorCavern_Room9_Text_ChessPiece:
	.string "Where IVORY was standing, there's a\n"
	.string "little white chess piece.\p"
	.string "It's frowning.$"

SeafloorCavern_Room9_Text_JamesIsThatHim:
	.string "JAMES: …Is that him?$"

SeafloorCavern_Room9_Text_JamesHisTurn:
	.string "JAMES put the chess piece in his\n"
	.string "pocket.\p"
	.string "JAMES: He told me to be quiet for three\n"
	.string "months.\p"
	.string "His turn.$"

SeafloorCavern_Room9_Text_JamesThatWasUpThere:
	.string "JAMES: Did you feel that? That wasn't\n"
	.string "down here. That was up THERE.$"

SeafloorCavern_Room9_Text_JamesSorry:
	.string "JAMES: {PLAYER}, I'm sorry. For all of it.\n"
	.string "I'll say it properly when there isn't a\l"
	.string "giant hand behind you.\p"
	.string "Here. They made me carry medicine for\n"
	.string "everybody. Nobody ever said thanks.$"

SeafloorCavern_Room9_Text_JamesHandsYours:
	.string "JAMES: The hand is yours. I've got your\n"
	.string "back.\p"
	.string "I should have had it this whole time.$"

SeafloorCavern_Room9_Text_JamesNeedABreather:
	.string "JAMES: Need a breather?$"

SeafloorCavern_Room9_Text_JamesReady:
	.string "JAMES: It's not going anywhere. It's a\n"
	.string "hand.$"

SeafloorCavern_Room9_Text_HandLooksAtYou:
	.string "A giant hand is standing in the lake.\n"
	.string "There's a red hole in its palm.\p"
	.string "You can't see the bottom. It feels like\n"
	.string "the hole is looking at you.$"

SeafloorCavern_Room9_Text_AreYouSure:
	.string "One finger bends, very slowly.\p"
	.string "Are you sure?$"

SeafloorCavern_Room9_Text_JamesTakeYourTime:
	.string "JAMES: Take your time. It's been here\n"
	.string "for a thousand years.$"

SeafloorCavern_Room9_Text_StillThere:
	.string "The hand is still standing there. It's\n"
	.string "still asking.$"

SeafloorCavern_Room9_Text_HandClosed:
	.string "The hand closed, one finger at a time,\n"
	.string "and sank.\p"
	.string "Something small and red washed up at\n"
	.string "your feet.$"

SeafloorCavern_Room9_Text_StoneIsWarm:
	.string "For a second, the cave is your kitchen,\n"
	.string "and you're five years old.\p"
	.string "Then it's a cave again.$"

SeafloorCavern_Room9_Text_JamesFive:
	.string "JAMES: That's five of them.\p"
	.string "You know what that means, right? HE\n"
	.string "doesn't have to look for them anymore.\l"
	.string "HE only has to look for you.$"

SeafloorCavern_Room9_Text_JamesWithYou:
	.string "JAMES: That's coming from EISEN CITY.\p"
	.string "On ROUTE 119 I asked if you were with\n"
	.string "me. I had it backwards.\p"
	.string "I'm with you.$"

SeafloorCavern_Room9_Text_JustALake:
	.string "It's just a lake now. You're almost sure.$"

@ ------------------------------------------------------------------ after the story: the REGI is back, and this time it can be caught
SeafloorCavern_Room9_EventScript_SetUpRegiHome::
	goto_if_eq VAR_POST_GAME_STATE, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_REGIREAL, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_4
	call_if_set FLAG_PLAYED_ROCK_PAPER_SCISSORS, SeafloorCavern_Room9_EventScript_HandIsUp
	return

SeafloorCavern_Room9_EventScript_HandIsUp::
	setobjectmovementtype LOCALID_SEAFLOOR_CAVERN_HAND, MOVEMENT_TYPE_FACE_UP
	return

SeafloorCavern_Room9_EventScript_RegiHome::
	goto_if_set FLAG_TEMP_4, SeafloorCavern_Room9_EventScript_JustALake
	goto_if_set FLAG_PLAYED_ROCK_PAPER_SCISSORS, SeafloorCavern_Room9_EventScript_BestOfThree
	msgbox SeafloorCavern_Room9_Text_Home_FingersInTheLake, MSGBOX_DEFAULT
	closemessage
	playse SE_M_WATERFALL
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandRises1
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandRises2
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandRises3
	waitmovement 0
	waitse
	delay 20
	msgbox SeafloorCavern_Room9_Text_Home_Fist, MSGBOX_DEFAULT
SeafloorCavern_Room9_EventScript_Choose::
	message SeafloorCavern_Room9_Text_Home_WhatDoYouShow
	waitmessage
	dynmultichoice 18, 4, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, SeafloorCavern_Room9_Text_Home_Rock, SeafloorCavern_Room9_Text_Home_Paper, SeafloorCavern_Room9_Text_Home_Scissors
	switch VAR_RESULT
	case 0, SeafloorCavern_Room9_EventScript_YouShowRock
	case 1, SeafloorCavern_Room9_EventScript_YouShowPaper
	case 2, SeafloorCavern_Room9_EventScript_YouShowScissors
	msgbox SeafloorCavern_Room9_Text_Home_NoGivingUp, MSGBOX_DEFAULT
	goto SeafloorCavern_Room9_EventScript_Choose
	end

SeafloorCavern_Room9_EventScript_YouShowRock::
	msgbox SeafloorCavern_Room9_Text_Home_RockWins, MSGBOX_DEFAULT
	call SeafloorCavern_Room9_EventScript_ChangeReality
	msgbox SeafloorCavern_Room9_Text_Home_RockLoses, MSGBOX_DEFAULT
	goto SeafloorCavern_Room9_EventScript_Cheater
	end

SeafloorCavern_Room9_EventScript_YouShowPaper::
	msgbox SeafloorCavern_Room9_Text_Home_PaperWins, MSGBOX_DEFAULT
	call SeafloorCavern_Room9_EventScript_ChangeReality
	msgbox SeafloorCavern_Room9_Text_Home_PaperLoses, MSGBOX_DEFAULT
	goto SeafloorCavern_Room9_EventScript_Cheater
	end

SeafloorCavern_Room9_EventScript_YouShowScissors::
	msgbox SeafloorCavern_Room9_Text_Home_ScissorsWin, MSGBOX_DEFAULT
	call SeafloorCavern_Room9_EventScript_ChangeReality
	msgbox SeafloorCavern_Room9_Text_Home_ScissorsLose, MSGBOX_DEFAULT
	goto SeafloorCavern_Room9_EventScript_Cheater
	end

@ That isn't what happened. THIS is what happened
SeafloorCavern_Room9_EventScript_ChangeReality::
	closemessage
	delay 40
	setvar VAR_0x8004, STONE_GLOW_REALITY
	setvar VAR_0x8005, LOCALID_SEAFLOOR_CAVERN_HAND
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	return

SeafloorCavern_Room9_EventScript_Cheater::
	setflag FLAG_PLAYED_ROCK_PAPER_SCISSORS
	msgbox SeafloorCavern_Room9_Text_Home_Cheater, MSGBOX_DEFAULT
	closemessage
	goto SeafloorCavern_Room9_EventScript_RegiHomeFight
	end

SeafloorCavern_Room9_EventScript_BestOfThree::
	msgbox SeafloorCavern_Room9_Text_Home_BestOfThree, MSGBOX_DEFAULT
	closemessage
	goto SeafloorCavern_Room9_EventScript_RegiHomeFight
	end

SeafloorCavern_Room9_Text_Home_FingersInTheLake:
	.string "Five fingertips are sticking out of the\n"
	.string "lake.\p"
	.string "One of them is waving at you.$"


SeafloorCavern_Room9_Text_Home_Fist:
	.string "REGIREAL makes a fist. It shakes it up\n"
	.string "and down. Once. Twice.\p"
	.string "…It wants to play ROCK, PAPER,\n"
	.string "SCISSORS!$"


SeafloorCavern_Room9_Text_Home_WhatDoYouShow:
	.string "What do you show?$"


SeafloorCavern_Room9_Text_Home_Rock:
	.string "ROCK$"

SeafloorCavern_Room9_Text_Home_Paper:
	.string "PAPER$"

SeafloorCavern_Room9_Text_Home_Scissors:
	.string "SCISSORS$"

SeafloorCavern_Room9_Text_Home_NoGivingUp:
	.string "REGIREAL shakes its fist again. It\n"
	.string "won't let you off that easily.$"


SeafloorCavern_Room9_Text_Home_RockWins:
	.string "You show ROCK. REGIREAL shows\n"
	.string "SCISSORS.\p"
	.string "You win!$"


SeafloorCavern_Room9_Text_Home_RockLoses:
	.string "You show ROCK. REGIREAL shows PAPER.\p"
	.string "REGIREAL wins. It ALWAYS showed PAPER.$"


SeafloorCavern_Room9_Text_Home_PaperWins:
	.string "You show PAPER. REGIREAL shows ROCK.\p"
	.string "You win!$"


SeafloorCavern_Room9_Text_Home_PaperLoses:
	.string "You show PAPER. REGIREAL shows\n"
	.string "SCISSORS.\p"
	.string "REGIREAL wins. It ALWAYS showed\n"
	.string "SCISSORS.$"


SeafloorCavern_Room9_Text_Home_ScissorsWin:
	.string "You show SCISSORS. REGIREAL shows\n"
	.string "PAPER.\p"
	.string "You win!$"


SeafloorCavern_Room9_Text_Home_ScissorsLose:
	.string "You show SCISSORS. REGIREAL shows\n"
	.string "ROCK.\p"
	.string "REGIREAL wins. It ALWAYS showed ROCK.$"


SeafloorCavern_Room9_Text_Home_Cheater:
	.string "…That's CHEATING!\p"
	.string "REGIREAL gives you a thumbs up. It\n"
	.string "wants to play something else now!$"


SeafloorCavern_Room9_Text_Home_BestOfThree:
	.string "REGIREAL holds up two fingers. Best of\n"
	.string "three?$"


SeafloorCavern_Room9_EventScript_RegiHomeFight::
	waitse
	setvar VAR_0x8004, SPECIES_REGIREAL
	special RegiRoars
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGIREAL, 65
	@ Its own signature move, and nothing that takes you down with it
	createmon 1, 0, SPECIES_REGIREAL, 65, move1=MOVE_REALITY_BREAK, move2=MOVE_EARTH_POWER, move3=MOVE_PSYCHIC, move4=MOVE_DAZZLING_GLEAM
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SeafloorCavern_Room9_EventScript_CaughtRegi
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SeafloorCavern_Room9_EventScript_RegiFainted
	msgbox SeafloorCavern_Room9_Text_Home_RegiStays, MSGBOX_DEFAULT
	releaseall
	end

SeafloorCavern_Room9_EventScript_CaughtRegi::
	setflag FLAG_CAUGHT_REGIREAL
	setflag FLAG_TEMP_4
	@ The stone's colour goes with it
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox SeafloorCavern_Room9_Text_Home_CaughtRegi, MSGBOX_DEFAULT
	call PostGame_EventScript_CountRegis
	releaseall
	end

@ It isn't gone. It is back the next time you come in
SeafloorCavern_Room9_EventScript_RegiFainted::
	applymovement LOCALID_SEAFLOOR_CAVERN_HAND, SeafloorCavern_Room9_Movement_HandSinks
	playse SE_M_WATERFALL
	waitmovement 0
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_SEAFLOOR_CAVERN_HAND
	fadescreen FADE_FROM_WHITE
	msgbox SeafloorCavern_Room9_Text_Home_RegiFainted, MSGBOX_DEFAULT
	releaseall
	end

SeafloorCavern_Room9_Text_Home_CaughtRegi:
	.string "The lake is blue. It has always been\n"
	.string "blue.\p"
	.string "You're holding hands with REGIREAL.\n"
	.string "It's holding all of yours at once.$"


SeafloorCavern_Room9_Text_Home_RegiFainted:
	.string "The hand pulled the lake over itself\n"
	.string "like a blanket.\p"
	.string "It'll be back. It'll say that it won.$"


SeafloorCavern_Room9_Text_Home_RegiStays:
	.string "REGIREAL drums its fingers on the\n"
	.string "water.\p"
	.string "It can wait.$"
