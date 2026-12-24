AncientTomb_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AncientTomb_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, AncientTomb_OnTransition
	.byte 0

@ A caught REGI is gone before the screen comes back
AncientTomb_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, AncientTomb_EventScript_TryRemoveRegi
	end

AncientTomb_EventScript_TryRemoveRegi::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_ANCIENT_TOMB_REGISPACE
	return

@ Registones: the SPACE STONE. NUCLEA got here first with the WEATHER
@ INSTITUTE's readings and blasted the inner wall open.
@ VAR_UNUSED_0x4091 = ancient tomb state
@ 0 = NUCLEA is here, 1 = NUCLEA beaten (Regispace waiting), 2 = Space Stone won
@ FLAG_UNUSED_0x02F hides NUCLEA, FLAG_UNUSED_0x030 hides Regispace
AncientTomb_OnTransition:
	setflag FLAG_LANDMARK_ANCIENT_TOMB
	special PutRegiToSleep
	@ In the story there is only its gem in the dark. The rest of it is a surprise
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPACE_GEM
	call_if_ge VAR_POST_GAME_STATE, 1, AncientTomb_EventScript_RegispaceIsAwake
	call_if_ge VAR_UNUSED_0x4091, 1, AncientTomb_EventScript_HideNuclea
	call_if_ge VAR_UNUSED_0x4091, 2, AncientTomb_EventScript_HideRegispace
	call AncientTomb_EventScript_SetUpRegiHome
	end

AncientTomb_EventScript_RegispaceIsAwake::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_SPECIES(REGISPACE)
	return

AncientTomb_EventScript_HideNuclea::
	setflag FLAG_UNUSED_0x02F
	return

AncientTomb_EventScript_HideRegispace::
	setflag FLAG_UNUSED_0x030
	return

AncientTomb_EventScript_NucleaScene::
	lockall
	msgbox AncientTomb_Text_NucleaMuttering, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_REGISPACE, CRY_MODE_ENCOUNTER
	special DoSealedChamberShakingEffect_Long
	waitmoncry
	applymovement LOCALID_ANCIENT_TOMB_NUCLEA, Common_Movement_FaceDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_ANCIENT_TOMB_NUCLEA, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AncientTomb_Text_NucleaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_KAYLEE, AncientTomb_Text_NucleaDefeat
	msgbox AncientTomb_Text_NucleaRetreats, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ANCIENT_TOMB_NUCLEA
	setflag FLAG_UNUSED_0x02F
	setvar VAR_UNUSED_0x4091, 1
	fadescreen FADE_FROM_BLACK
	msgbox AncientTomb_Text_AirBending, MSGBOX_DEFAULT
	releaseall
	end

AncientTomb_EventScript_NucleaTalk::
	end

AncientTomb_EventScript_Regispace::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 1, AncientTomb_EventScript_RegiHome
	msgbox AncientTomb_Text_YouReachOut, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	call RegiWakes_EventScript_StepBack
	fadeoutbgm 1
	delay 20
	@ The gem shoots off, spirals around the whole room, and stops where it was. You can't keep your eyes on it
	special SwirlSpaceGem
	applymovement LOCALID_PLAYER, AncientTomb_Movement_WatchTheGem
	waitstate
	waitmovement 0
	setvar VAR_0x8005, SPECIES_REGISPACE
	special ShowRegiTrueForm
	waitstate
	waitmoncry
	msgbox AncientTomb_Text_RegiChallenge, MSGBOX_DEFAULT
	closemessage
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_REGISPACE, 35
	@ Its own moves: no Destiny Bond or crit setups in a boss fight
	createmon 1, 0, SPECIES_REGISPACE, 35, abilityNum=0, hpIv=15, atkIv=15, defIv=15, speedIv=15, spAtkIv=15, spDefIv=15, move1=MOVE_SHOCK_WAVE, move2=MOVE_AIR_CUTTER, move3=MOVE_SWIFT, move4=MOVE_THUNDER_WAVE
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AncientTomb_EventScript_DefeatedRegispace
	msgbox AncientTomb_Text_RegiStillAwake, MSGBOX_DEFAULT
	release
	end

AncientTomb_Movement_WatchTheGem:
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	delay_16
	face_up
	delay_16
	face_right
	delay_16
	face_down
	delay_16
	face_left
	delay_16
	face_up
	delay_8
	face_right
	delay_8
	face_down
	delay_8
	face_left
	delay_8
	face_up
	step_end

AncientTomb_EventScript_DefeatedRegispace::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_ANCIENT_TOMB_REGISPACE
	setflag FLAG_UNUSED_0x030
	setvar VAR_UNUSED_0x4091, 2
	fadescreen FADE_FROM_WHITE
	msgbox AncientTomb_Text_RegiFolded, MSGBOX_DEFAULT
	giveitem ITEM_SPACE_STONE
	closemessage
	@ The stone's colour runs out of the cave
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox AncientTomb_Text_SpaceStoneHums, MSGBOX_DEFAULT
	release
	end

AncientTomb_EventScript_CaveEntranceMiddle::
	lockall
	msgbox gText_BigHoleInTheWall, MSGBOX_DEFAULT
	releaseall
	end

AncientTomb_EventScript_CaveEntranceSide::
	lockall
	braillemsgbox AncientTomb_Braille_ShineInTheMiddle
	releaseall
	end

AncientTomb_Text_NucleaMuttering:
	.string "…Coordinates confirmed.\p"
	.string "The INSTITUTE's sensors were right.\n"
	.string "Space folds here like a crumpled map.\p"
	.string "This time, HE will have no reason\n"
	.string "to take me apart.$"

AncientTomb_Text_NucleaIntro:
	.string "NUCLEA: You.\p"
	.string "The child from the museum. My\n"
	.string "sensors flagged you at the door.\p"
	.string "I have been rebuilt eleven times.\n"
	.string "Every failure, another piece of me\l"
	.string "replaced with metal.\p"
	.string "I am done failing.\p"
	.string "Calculating your odds of survival…\p"
	.string "… … …\n"
	.string "Zero.$"

AncientTomb_Text_NucleaDefeat:
	.string "Error… Error… Recalculating…$"

AncientTomb_Text_NucleaRetreats:
	.string "NUCLEA: …Damage at forty percent.\n"
	.string "Retreat is the only logical choice.\p"
	.string "But understand this, child.\p"
	.string "Every time you break me, HE builds\n"
	.string "me back stronger.\p"
	.string "Next time, I will not be the one\n"
	.string "who breaks.$"

AncientTomb_Text_AirBending:
	.string "Past the broken wall, the air is\n"
	.string "bending… like heat over a road.\p"
	.string "Something in there is humming.$"

AncientTomb_Text_YouReachOut:
	.string "A tiny blue light is floating in the\n"
	.string "dark. You reach out for it…$"

AncientTomb_Text_RegiChallenge:
	.string "There is a whole galaxy in this room.\n"
	.string "It was always bigger than the room.\p"
	.string "The walls around it stretch and bend,\n"
	.string "like the room is breathing.\p"
	.string "It has noticed you!$"

AncientTomb_Text_RegiStillAwake:
	.string "The blue stone keeps humming.\n"
	.string "REGISPACE is still waiting…$"

AncientTomb_Text_RegiFolded:
	.string "The galaxy folded in on itself and\n"
	.string "vanished…\p"
	.string "Something blue and glowing was\n"
	.string "left behind.$"

AncientTomb_Text_SpaceStoneHums:
	.string "The SPACE REGISTONE hums. Everything\n"
	.string "around it feels a little farther away.\p"
	.string "Three stones down.$"

@ ------------------------------------------------------------------ after the story: the REGI is back, and this time it can be caught
AncientTomb_EventScript_SetUpRegiHome::
	goto_if_eq VAR_POST_GAME_STATE, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_REGISPACE, Common_EventScript_NopReturn
	clearflag FLAG_UNUSED_0x030
	return

@ It only wants to play tag. VAR_TEMP_5: how often you've touched it
AncientTomb_EventScript_RegiHome::
	goto_if_set FLAG_PLAYED_TAG, AncientTomb_EventScript_NoMoreTag
	switch VAR_TEMP_5
	case 0, AncientTomb_EventScript_Tag1
	case 1, AncientTomb_EventScript_Tag2
	goto AncientTomb_EventScript_Tag3
	end

AncientTomb_EventScript_NoMoreTag::
	msgbox AncientTomb_Text_Home_NoMoreTag, MSGBOX_DEFAULT
	closemessage
	goto AncientTomb_EventScript_RegiHomeFight
	end

AncientTomb_EventScript_Tag1::
	setvar VAR_0x8004, STONE_GLOW_SPACE
	setvar VAR_0x8005, LOCALID_ANCIENT_TOMB_REGISPACE
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox AncientTomb_Text_Home_ItSpins, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_ANCIENT_TOMB_REGISPACE, AncientTomb_Movement_BlinkOut
	waitmovement 0
	setobjectxyperm LOCALID_ANCIENT_TOMB_REGISPACE, 5, 5
	setobjectxy LOCALID_ANCIENT_TOMB_REGISPACE, 5, 5
	applymovement LOCALID_ANCIENT_TOMB_REGISPACE, AncientTomb_Movement_BlinkIn
	waitmovement 0
	setvar VAR_TEMP_5, 1
	msgbox AncientTomb_Text_Home_Tag, MSGBOX_DEFAULT
	releaseall
	end

AncientTomb_EventScript_Tag2::
	msgbox AncientTomb_Text_Home_Tag2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_ANCIENT_TOMB_REGISPACE, AncientTomb_Movement_BlinkOut
	waitmovement 0
	setobjectxyperm LOCALID_ANCIENT_TOMB_REGISPACE, 9, 9
	setobjectxy LOCALID_ANCIENT_TOMB_REGISPACE, 9, 9
	applymovement LOCALID_ANCIENT_TOMB_REGISPACE, AncientTomb_Movement_BlinkIn
	waitmovement 0
	setvar VAR_TEMP_5, 2
	releaseall
	end

@ The third time it jumps right behind you
AncientTomb_EventScript_Tag3::
	msgbox AncientTomb_Text_Home_Tag3, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_ANCIENT_TOMB_REGISPACE, AncientTomb_Movement_BlinkOut
	waitmovement 0
	delay 40
	msgbox AncientTomb_Text_Home_WhereDidItGo, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_eq VAR_0x8009, 10, AncientTomb_EventScript_BehindYouBelow
	goto_if_eq VAR_0x8009, 8, AncientTomb_EventScript_BehindYouAbove
	goto_if_eq VAR_0x8008, 8, AncientTomb_EventScript_BehindYouLeft
	setvar VAR_0x800A, 11
	setvar VAR_0x800B, 9
	call AncientTomb_EventScript_AppearBehindYou
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	goto AncientTomb_EventScript_Boo
	end

AncientTomb_EventScript_BehindYouBelow::
	setvar VAR_0x800A, 9
	setvar VAR_0x800B, 11
	call AncientTomb_EventScript_AppearBehindYou
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	goto AncientTomb_EventScript_Boo
	end

AncientTomb_EventScript_BehindYouAbove::
	setvar VAR_0x800A, 9
	setvar VAR_0x800B, 7
	call AncientTomb_EventScript_AppearBehindYou
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	goto AncientTomb_EventScript_Boo
	end

AncientTomb_EventScript_BehindYouLeft::
	setvar VAR_0x800A, 7
	setvar VAR_0x800B, 9
	call AncientTomb_EventScript_AppearBehindYou
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	goto AncientTomb_EventScript_Boo
	end

AncientTomb_EventScript_AppearBehindYou::
	setobjectxyperm LOCALID_ANCIENT_TOMB_REGISPACE, VAR_0x800A, VAR_0x800B
	setobjectxy LOCALID_ANCIENT_TOMB_REGISPACE, VAR_0x800A, VAR_0x800B
	playse SE_M_TELEPORT
	applymovement LOCALID_ANCIENT_TOMB_REGISPACE, AncientTomb_Movement_BlinkIn
	waitmovement 0
	applymovement LOCALID_ANCIENT_TOMB_REGISPACE, Common_Movement_FacePlayer
	waitmovement 0
	delay 30
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	return

AncientTomb_EventScript_Boo::
	waitmovement 0
	setflag FLAG_PLAYED_TAG
	msgbox AncientTomb_Text_Home_Boo, MSGBOX_DEFAULT
	closemessage
	goto AncientTomb_EventScript_RegiHomeFight
	end

AncientTomb_Movement_BlinkOut:
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_8
	step_end

AncientTomb_Movement_BlinkIn:
	set_visible
	delay_4
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_4
	set_visible
	delay_8
	step_end

AncientTomb_Text_Home_ItSpins:
	.string "REGISPACE looks at you. It spins\n"
	.string "around, once.\p"
	.string "You reach out, and…$"


AncientTomb_Text_Home_Tag:
	.string "It's over THERE now. It's hopping up\n"
	.string "and down.\p"
	.string "…Is it playing TAG?$"


AncientTomb_Text_Home_Tag2:
	.string "Got it! …No. Almost.$"


AncientTomb_Text_Home_Tag3:
	.string "This time you're fast. This time you've\n"
	.string "really…$"


AncientTomb_Text_Home_WhereDidItGo:
	.string "…Where did it go?$"


AncientTomb_Text_Home_Boo:
	.string "It tagged you! You're IT!\p"
	.string "REGISPACE is laughing. It sounds like a\n"
	.string "telephone falling down the stairs.\p"
	.string "Now it wants to play something bigger!$"


AncientTomb_Text_Home_NoMoreTag:
	.string "REGISPACE bounces up and down. It\n"
	.string "already won at tag.\p"
	.string "It wants to win at this, too!$"


AncientTomb_EventScript_RegiHomeFight::
	waitse
	setvar VAR_0x8004, SPECIES_REGISPACE
	special RegiRoars
	delay 40
	waitmoncry
	setwildbattle SPECIES_REGISPACE, 65
	@ Its own signature move, and nothing that takes you down with it
	createmon 1, 0, SPECIES_REGISPACE, 65, move1=MOVE_WORMHOLE, move2=MOVE_AIR_SLASH, move3=MOVE_POWER_GEM, move4=MOVE_THUNDER_WAVE
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, AncientTomb_EventScript_CaughtRegi
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AncientTomb_EventScript_RegiFainted
	msgbox AncientTomb_Text_Home_RegiStays, MSGBOX_DEFAULT
	releaseall
	end

AncientTomb_EventScript_CaughtRegi::
	setflag FLAG_CAUGHT_REGISPACE
	setflag FLAG_UNUSED_0x030
	@ The stone's colour goes with it
	playse SE_M_MORNING_SUN
	special DrainStoneHue
	waitstate
	msgbox AncientTomb_Text_Home_CaughtRegi, MSGBOX_DEFAULT
	call PostGame_EventScript_CountRegis
	releaseall
	end

@ It isn't gone. It is back the next time you come in
AncientTomb_EventScript_RegiFainted::
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_ANCIENT_TOMB_REGISPACE
	fadescreen FADE_FROM_WHITE
	msgbox AncientTomb_Text_Home_RegiFainted, MSGBOX_DEFAULT
	releaseall
	end

AncientTomb_Text_Home_CaughtRegi:
	.string "The blue light folds itself up and goes\n"
	.string "with REGISPACE.\p"
	.string "For a second, you were standing in two\n"
	.string "places. Both of them were happy.$"


AncientTomb_Text_Home_RegiFainted:
	.string "REGISPACE folded itself up until it was\n"
	.string "too small to see.\p"
	.string "It's still giggling in here somewhere.\n"
	.string "It'll be back.$"


AncientTomb_Text_Home_RegiStays:
	.string "REGISPACE hops up and down.\p"
	.string "Again! Again!$"
