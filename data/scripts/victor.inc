@ Registones: act 3, VICTOR. Made by scripts/post/victor/install_a.py (words in words.py)
Victor_EventScript_End::
	releaseall
	end

@ one of the iron men. No catching, no running. VAR_RESULT = how it went (losing sends you to the POKeMON CENTER)
Victor_EventScript_StartFight::
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setvar VAR_0x8004, 1
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartSentinelBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	lockall
	delay 20
	return

Victor_EventScript_Heavy::
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 3
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

@ ------------------------------------------------------------------ BROOKLET TOWN: TEMP_18 the SENTINEL and MOM, 19 JAMES
Victor_EventScript_SetUpTown::
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	goto_if_ne VAR_POST_GAME_STATE, 28, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_18
	setobjectxyperm LOCALID_PARTY_FAT_MAN, 17, 14
	setobjectxyperm LOCALID_PARTY_BOY, 16, 17
	setvar VAR_TEMP_5, 1
	savebgm MUS_RS_PURPLE_MEN
	return

Victor_EventScript_IsMomOut::
	checkplayergender
	goto_if_eq VAR_POST_GAME_STATE, 28, Victor_EventScript_MomIsOut
	call_if_eq VAR_RESULT, MALE, Victor_EventScript_MomInBrendans
	call_if_eq VAR_RESULT, FEMALE, Victor_EventScript_MomInMays
	return

Victor_EventScript_MomIsOut::
	call_if_eq VAR_RESULT, MALE, Victor_EventScript_MomOutBrendans
	call_if_eq VAR_RESULT, FEMALE, Victor_EventScript_MomOutMays
	return

Victor_EventScript_MomInBrendans::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	return

Victor_EventScript_MomInMays::
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	return

Victor_EventScript_MomOutBrendans::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
	return

Victor_EventScript_MomOutMays::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
	return

Victor_EventScript_Thud::
	lockall
	setvar VAR_TEMP_5, 0
	delay 20
	call Victor_EventScript_Heavy
	delay 20
	call Victor_EventScript_Heavy
	delay 20
	msgbox Victor_Text_Thud, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Victor_EventScript_TownMom::
Victor_EventScript_TownSentinel::
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 29, Victor_EventScript_TownLate
	msgbox Victor_Text_MomFirst, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Victor_Text_Good, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Victor_Text_Fix, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_PC_ON
	msgbox Victor_Text_Scan, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	call_if_eq VAR_RESULT, YES, Victor_EventScript_TellYes
	call_if_eq VAR_RESULT, NO, Victor_EventScript_TellNo
	closemessage
	delay 20
	fadeoutbgm 0
	msgbox Victor_Text_Harder, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SENTINEL, 96, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_SENTINEL, 96, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, hpEv=252, atkEv=128, spDefEv=128, move1=MOVE_HEAVY_SLAM, move2=MOVE_THUNDER_PUNCH, move3=MOVE_ICE_PUNCH, move4=MOVE_EARTHQUAKE
	call Victor_EventScript_StartFight
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Victor_EventScript_End
	msgbox Victor_Text_Won, MSGBOX_DEFAULT
	closemessage
	delay 20
	call Victor_EventScript_Heavy
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTOR_TOWN_SENTINEL
	fadescreen FADE_FROM_BLACK
	delay 30
	msgbox Victor_Text_MomAfter, MSGBOX_DEFAULT
	closemessage
	delay 20
	clearflag FLAG_TEMP_19
	playse SE_DOOR
	addobject LOCALID_VICTOR_TOWN_JAMES
	fadedefaultbgm
	msgbox Victor_Text_James, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Victor_Text_JamesTwo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 29
	playse SE_EXIT
	removeobject LOCALID_VICTOR_TOWN_JAMES
	setflag FLAG_TEMP_19
	releaseall
	end

Victor_EventScript_TellYes::
	msgbox Victor_Text_Yes, MSGBOX_DEFAULT
	return

Victor_EventScript_TellNo::
	msgbox Victor_Text_No, MSGBOX_DEFAULT
	return

Victor_EventScript_TownLate::
	msgbox Victor_Text_MomLate, MSGBOX_DEFAULT
	releaseall
	end

Victor_EventScript_TownJames::
	releaseall
	end

@ ------------------------------------------------------------------ the lab: TEMP_6 the SENTINEL, 7 the mark
Victor_EventScript_SetUpLab::
	clearflag FLAG_TEMP_6
	setflag FLAG_TEMP_11
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 7
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_RIGHT
	end

Victor_EventScript_SetUpLabAfter::
	goto_if_ge VAR_POST_GAME_STATE, 40, Common_EventScript_NopReturn
	setflag FLAG_TEMP_11
	clearflag FLAG_TEMP_7
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	setobjectmovementtype LOCALID_BIRCHS_LAB_BIRCH, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 6
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_FACE_RIGHT
	goto_if_ge VAR_POST_GAME_STATE, 32, VictorsCastle_EventScript_SetUpLab
	return

Victor_EventScript_NewBruse::
	lockall
	applymovement LOCALID_PLAYER, Victor_EventScript_M_WalkIn
	waitmovement LOCALID_PLAYER
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_PLAYER
	msgbox Victor_Text_LabCalm, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Victor_Text_LabJames, MSGBOX_DEFAULT
	msgbox Victor_Text_LabMark, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_LabRichards, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_RIVAL
	msgbox Victor_Text_LabJamesTwo, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_BIRCHS_LAB_RIVAL
	msgbox Victor_Text_LabLook, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadeoutbgm 0
	playse SE_PC_ON
	msgbox Victor_Text_LabAsk, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SENTINEL, 97, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_SENTINEL, 97, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, hpEv=252, atkEv=128, spDefEv=128, move1=MOVE_HEAVY_SLAM, move2=MOVE_THUNDER_PUNCH, move3=MOVE_ICE_PUNCH, move4=MOVE_EARTHQUAKE
	call Victor_EventScript_StartFight
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Victor_EventScript_End
	clearflag FLAG_TEMP_7
	addobject LOCALID_VICTOR_LAB_MARK
	msgbox Victor_Text_LabWon, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Victor_Text_LabCard, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox Victor_Text_LabFourth, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_LabWhose, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTOR_LAB_SENTINEL
	setflag FLAG_TEMP_6
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	msgbox Victor_Text_LabGo, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_WESTVILLE_GYM_SCARLET
	setvar VAR_POST_GAME_STATE, 30
	releaseall
	end

Victor_EventScript_LabMark::
	msgbox Victor_Text_LabMarkSign, MSGBOX_SIGN
	end

Victor_EventScript_LabRichards::
	goto_if_ge VAR_POST_GAME_STATE, 40, Kaiser_EventScript_AfterR
	goto_if_ge VAR_POST_GAME_STATE, 32, VictorsCastle_EventScript_LabRich
	msgbox Victor_Text_LabBusyR, MSGBOX_DEFAULT
	release
	end

Victor_EventScript_LabSoon::
	msgbox Victor_Text_Soon, MSGBOX_DEFAULT
	release
	end

Victor_EventScript_LabJames::
	goto_if_ge VAR_POST_GAME_STATE, 40, Kaiser_EventScript_AfterJ
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 32, VictorsCastle_EventScript_LabJames
	msgbox Victor_Text_LabBusyJ, MSGBOX_DEFAULT
	release
	end

Victor_EventScript_LabSoonJames::
	msgbox Victor_Text_SoonJ, MSGBOX_DEFAULT
	release
	end


Victor_EventScript_M_WalkIn:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end
@ ------------------------------------------------------------------ WESTVILLE. It's black and white again: src/westville.c
Victor_EventScript_SetUpWest::
	setflag FLAG_TEMP_11
	goto_if_lt VAR_POST_GAME_STATE, 30, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 37, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	goto_if_set FLAG_SAW_WESTVILLE_FADE, Common_EventScript_NopReturn
	setvar VAR_TEMP_5, 1
	return

Victor_EventScript_TwinsAreOut::
	goto_if_ge VAR_POST_GAME_STATE, 37, Common_EventScript_NopReturn
	setflag FLAG_TEMP_2
	return

Victor_EventScript_Grey::
	lockall
	setvar VAR_TEMP_5, 0
	setflag FLAG_SAW_WESTVILLE_FADE
	fadeoutbgm 1
	delay 50
	msgbox Victor_Text_Grey, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Victor_EventScript_WestTommy::
	goto_if_eq VAR_POST_GAME_STATE, 35, Kaiser_EventScript_WTommy
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 31, Victor_EventScript_WestTommyAfter
	msgbox Victor_Text_Tommy, MSGBOX_DEFAULT
	release
	end

Victor_EventScript_WestTommyAfter::
	goto_if_ge VAR_POST_GAME_STATE, 37, Kaiser_EventScript_AfterT
	msgbox Victor_Text_WestAfterT, MSGBOX_DEFAULT
	release
	end

Victor_EventScript_WestBilly::
	goto_if_eq VAR_POST_GAME_STATE, 35, Kaiser_EventScript_WBilly
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 31, Victor_EventScript_WestBillyAfter
	msgbox Victor_Text_Billy, MSGBOX_DEFAULT
	release
	end

Victor_EventScript_WestBillyAfter::
	goto_if_ge VAR_POST_GAME_STATE, 37, Kaiser_EventScript_AfterB
	msgbox Victor_Text_WestAfterB, MSGBOX_DEFAULT
	release
	end

Victor_EventScript_WestMark::
	msgbox Victor_Text_WestMark, MSGBOX_SIGN
	end

Victor_EventScript_WestSentinel::
	goto_if_eq VAR_POST_GAME_STATE, 35, Kaiser_EventScript_WSent
	lockall
	goto_if_ge VAR_POST_GAME_STATE, 31, Victor_EventScript_WestLater
	msgbox Victor_Text_WestHello, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_WestAsk, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SENTINEL, 98, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_SENTINEL, 98, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, hpEv=252, atkEv=128, spDefEv=128, move1=MOVE_HEAVY_SLAM, move2=MOVE_THUNDER_PUNCH, move3=MOVE_ICE_PUNCH, move4=MOVE_EARTHQUAKE
	call Victor_EventScript_StartFight
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Victor_EventScript_End
	msgbox Victor_Text_WestWon, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Victor_Text_WestQuiet, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Victor_Text_WestBoys, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_WestStay, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 31
	releaseall
	end

Victor_EventScript_WestLater::
	goto_if_ge VAR_POST_GAME_STATE, 37, Kaiser_EventScript_AfterS
	msgbox Victor_Text_WestAfter, MSGBOX_DEFAULT
	releaseall
	end

@ ------------------------------------------------------------------ EISEN CITY: TEMP_6 the heaps, 7 MAGNUS, 9 the plastic one
Victor_EventScript_IsMagnusIn::
	clearflag FLAG_TEMP_11
	goto_if_lt VAR_POST_GAME_STATE, 31, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 40, Common_EventScript_NopReturn
	setflag FLAG_TEMP_11
	return

Victor_EventScript_SetUpEisen::
	setflag FLAG_TEMP_6
	setflag FLAG_TEMP_7
	setflag FLAG_TEMP_9
	goto_if_lt VAR_POST_GAME_STATE, 31, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 40, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_6
	goto_if_ge VAR_POST_GAME_STATE, 32, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_7
	return

Victor_EventScript_Heap::
	msgbox Victor_Text_MagHeap, MSGBOX_SIGN
	end

Victor_EventScript_Magnus::
	lockall
	faceplayer
	msgbox Victor_Text_MagHi, MSGBOX_DEFAULT
	msgbox Victor_Text_MagEleven, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_MagPlans, MSGBOX_DEFAULT
	msgbox Victor_Text_MagTell, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Victor_Text_MagVictor, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_MagTwelve, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	delay 20
	playse SE_FALL
	delay 50
	fadescreenspeed FADE_TO_WHITE, 0
	clearflag FLAG_TEMP_9
	addobject LOCALID_VICTOR_PLASTIC
	turnobject LOCALID_VICTOR_PLASTIC, DIR_WEST
	fadescreenspeed FADE_FROM_WHITE, 0
	call Victor_EventScript_Heavy
	applymovement LOCALID_VICTOR_MAGNUS, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_VICTOR_MAGNUS
	msgbox Victor_Text_Fall, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Victor_Text_MagPlastic, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_Plastic, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_VICTOR_MAGNUS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Victor_Text_MagHelp, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SENTINEL, 100, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_SENTINEL, 100, item=ITEM_LEFTOVERS, abilityNum=2, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, hpEv=252, atkEv=128, spDefEv=128, move1=MOVE_HEAVY_SLAM, move2=MOVE_THUNDER_PUNCH, move3=MOVE_ICE_PUNCH, move4=MOVE_EARTHQUAKE
	call Victor_EventScript_StartFight
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Victor_EventScript_End
	msgbox Victor_Text_MagWon, MSGBOX_DEFAULT
	closemessage
	call Victor_EventScript_Heavy
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTOR_PLASTIC
	setflag FLAG_TEMP_9
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	delay 30
	msgbox Victor_Text_MagThanks, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_MagWarn, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Victor_Text_MagWhere, MSGBOX_DEFAULT
	closemessage
	delay 10
	applymovement LOCALID_VICTOR_MAGNUS, EisenCity_Movement_MagnusFloatsUp
	waitmovement LOCALID_VICTOR_MAGNUS
	removeobject LOCALID_VICTOR_MAGNUS
	setflag FLAG_TEMP_7
	msgbox Victor_Text_MagGone, MSGBOX_DEFAULT
	closemessage
	setvar VAR_POST_GAME_STATE, 32
	delay 80
	pokenavcall Victor_Text_Ring
	waitmessage
	delay 20
	releaseall
	end

Victor_EventScript_Board::
	msgbox Victor_Text_Board, MSGBOX_SIGN
	end


Victor_Text_Thud:
	.string "{HUGE}THUD.\p"
	.string "{HUGE}THUD.\p"
	.string "…Something enormous is trying very\n"
	.string "hard not to step on the flowers.$"

Victor_Text_MomFirst:
	.string "MOM: {PLAYER}! Come and see! It carried\n"
	.string "my shopping!\p"
	.string "MOM: It carried my SHOPPING BAGS, too.\n"
	.string "It carried the man from the SHOP. I had\l"
	.string "to ask it to put him down.$"

Victor_Text_Good:
	.string "VICTRON: GOOD MORNING. PLEASE DO NOT\n"
	.string "BE AFRAID. VICTOR IS FIXING IT.$"

Victor_Text_Fix:
	.string "MOM: It did the gutters. It did next\n"
	.string "door's gutters. It ironed a HEDGE.$"

Victor_Text_Scan:
	.string "VICTRON: SCANNING.\p"
	.string "VICTRON: {PLAYER}. CHAMPION. SHOES:\n"
	.string "MUDDY.\p"
	.string "VICTRON: WHERE ARE THE SIX REGISTONES,\n"
	.string "PLEASE?\p"
	.string "{NARRATOR}Tell it?$"

Victor_Text_Yes:
	.string "You tell it that you've lost them.\p"
	.string "VICTRON: THANK YOU. THAT WAS A LIE.\n"
	.string "YOUR EARS WENT PINK.$"

Victor_Text_No:
	.string "VICTRON: THANK YOU FOR YOUR HONESTY.$"

Victor_Text_Harder:
	.string "VICTRON: I AM GOING TO ASK AGAIN,\n"
	.string "HARDER.\p"
	.string "VICTRON: MADAM, PLEASE STAND BACK.\n"
	.string "MIND THE EGGS.$"

Victor_Text_Won:
	.string "VICTRON: THIS UNIT IS… NOT… VERY\n"
	.string "WELL.\p"
	.string "{NARRATOR}It puts the shopping down, gently, on\n"
	.string "the grass. Then it switches itself off.$"

Victor_Text_MomAfter:
	.string "MOM: …Oh. You've broken him.\p"
	.string "MOM: I know, love. I know. But he asked\n"
	.string "me how I WAS.$"

Victor_Text_James:
	.string "JAMES: {PLAYER}! There's one in the LAB!$"

Victor_Text_JamesTwo:
	.string "JAMES: It's wearing… No. You've got to\n"
	.string "see it. BRUSE has gone, and it's… Just\l"
	.string "come.$"

Victor_Text_MomLate:
	.string "MOM: There's one on every road, they\n"
	.string "said on the radio. They've mended four\l"
	.string "bridges.\p"
	.string "MOM: Nobody mends a bridge for nothing,\n"
	.string "{PLAYER}.$"

Victor_Text_LabCalm:
	.string "VICTRON: GOOD MORNING. I AM DR. BRUSE.\n"
	.string "I AM CALM.$"

Victor_Text_LabJames:
	.string "JAMES: That's NOT DR. BRUSE!\p"
	.string "VICTRON: I HAVE FILED HIS PAPERS. I\n"
	.string "HAVE WATERED HIS PLANT. I HAVE STAYED\l"
	.string "CALM SINCE FIVE THIRTY. HE NEVER DID.$"

Victor_Text_LabMark:
	.string "It's standing on something green. A\n"
	.string "mark, burned into the floor. It's the\l"
	.string "shape of a POKé BALL.$"

Victor_Text_LabRichards:
	.string "DR. RICHARDS: It's quite good, actually.\n"
	.string "It's put everything in order.$"

Victor_Text_LabJamesTwo:
	.string "JAMES: BRUSE has been TAKEN, and\n"
	.string "you're… Are you even LISTENING?\p"
	.string "DR. RICHARDS: Mm? I've nearly finished\n"
	.string "this. Do shut the door.$"

Victor_Text_LabLook:
	.string "JAMES looks at you. DR. RICHARDS hasn't\n"
	.string "turned round once.$"

Victor_Text_LabAsk:
	.string "VICTRON: THE STONES ARE IN THIS ROOM.\n"
	.string "THANK YOU FOR BRINGING ME TO THEM.\p"
	.string "JAMES: You were ALREADY in here!\p"
	.string "VICTRON: I AM TRYING TO BE GRACIOUS.$"

Victor_Text_LabWon:
	.string "VICTRON: DR. BRUSE… WOULD HAVE BEEN…\n"
	.string "VERY CROSS.\p"
	.string "{NARRATOR}Its chest falls open. There's a card\n"
	.string "inside, in very good handwriting.$"

Victor_Text_LabCard:
	.string "“DR. BRUSE. Collected, with thanks.\p"
	.string "“SCARLET, of WESTVILLE. Today. Mind\n"
	.string "the children.\p"
	.string "“MAGNUS, of EISEN CITY. Today. Send\n"
	.string "eleven.”$"

Victor_Text_LabFourth:
	.string "There's a fourth name. Somebody has\n"
	.string "stood a mug of coffee on it, and it's\l"
	.string "come off on the mug.$"

Victor_Text_LabWhose:
	.string "JAMES: Whose mug is that?\p"
	.string "DR. RICHARDS: Mm? Mine, I should think.$"

Victor_Text_LabGo:
	.string "JAMES: SCARLET's got the BOYS with her.\n"
	.string "Go! I'll stay here with him. Somebody\l"
	.string "should.$"

Victor_Text_LabBusyR:
	.string "DR. RICHARDS: Nearly there. It wants to\n"
	.string "close, you know. The gauntlet. It's been\l"
	.string "waiting to.$"

Victor_Text_LabBusyJ:
	.string "JAMES: He hasn't eaten. He hasn't asked\n"
	.string "about BRUSE. He just keeps saying\l"
	.string "“nearly”.\p"
	.string "JAMES: Get to SCARLET, {PLAYER}. Then\n"
	.string "MAGNUS.$"

Victor_Text_LabMarkSign:
	.string "A green POKé BALL, burned into the\n"
	.string "floor. DR. BRUSE's glasses are next to\l"
	.string "it, folded.$"

Victor_Text_Grey:
	.string "The colours have gone again.\p"
	.string "No music, this time. Nobody's clapping.$"

Victor_Text_Tommy:
	.string "TOMMY: Mum was doing the washing up.\n"
	.string "Then there was a green light, and she\l"
	.string "was doing it, and then she WASN'T.\p"
	.string "TOMMY: And then all the colours fell\n"
	.string "off.$"

Victor_Text_Billy:
	.string "BILLY: It says that it's our mum. It's\n"
	.string "NOT our mum.\p"
	.string "BILLY: …It does the voices, though.\n"
	.string "When it reads.$"

Victor_Text_WestHello:
	.string "VICTRON: HELLO. I AM THEIR MOTHER.\p"
	.string "TOMMY: You're NOT!\p"
	.string "VICTRON: I AM THEIR MOTHER UNTIL SIX.\n"
	.string "I HAVE MADE TOAST. I HAVE MADE FOUR\l"
	.string "HUNDRED TOAST.$"

Victor_Text_WestMark:
	.string "It's standing next to a green mark. The\n"
	.string "only green thing in the whole town.$"

Victor_Text_WestAsk:
	.string "VICTRON: YOU ARE {PLAYER}. YOU MAKE US\n"
	.string "FALL DOWN. PLEASE DO NOT DO IT IN\l"
	.string "FRONT OF THE CHILDREN.\p"
	.string "BILLY: Do it! Do it in FRONT of us!$"

Victor_Text_WestWon:
	.string "VICTRON: I LOOKED UP HOW TO BE A\n"
	.string "MOTHER. THERE WERE NINE THOUSAND\l"
	.string "BOOKS.\p"
	.string "VICTRON: NONE OF THEM SAID HOW.$"

Victor_Text_WestQuiet:
	.string "It doesn't switch itself off. It sits\n"
	.string "down on the step, and it holds out a\l"
	.string "slice of toast.$"

Victor_Text_WestBoys:
	.string "BILLY: …It's a bit burnt.\p"
	.string "TOMMY: Mum always burns it.\p"
	.string "BILLY: Can we keep it? Only till she's\n"
	.string "back?$"

Victor_Text_WestStay:
	.string "VICTRON: VICTOR SAYS THAT I AM TO\n"
	.string "TAKE THE STONES FROM YOU.\p"
	.string "VICTRON: THEY HAVE NOT HAD A BATH. I\n"
	.string "WILL DO IT AFTER.$"

Victor_Text_WestAfter:
	.string "VICTRON: SHH. THEY ARE IN BED.\p"
	.string "{NARRATOR}They're standing right behind you.$"

Victor_Text_WestAfterT:
	.string "TOMMY: It fell asleep reading. It went\n"
	.string "“ONCE UPON A TIME” and then it went\l"
	.string "“UPDATING”.$"

Victor_Text_WestAfterB:
	.string "BILLY: She'll be back. She was holding\n"
	.string "all the colours up, on her own. We never\l"
	.string "knew. We'd have HELPED.$"

Victor_Text_MagHeap:
	.string "A VICTRON. It's been crumpled up, like\n"
	.string "a bag of crisps.$"

Victor_Text_MagHi:
	.string "MAGNUS is sitting on a VICTRON. There\n"
	.string "are ten more, all over the island. He's\l"
	.string "having a cup of tea.$"

Victor_Text_MagEleven:
	.string "MAGNUS: He sent eleven men made of\n"
	.string "STEEL.\p"
	.string "MAGNUS: To ME.$"

Victor_Text_MagPlans:
	.string "MAGNUS: Who PLANS this? I'd like to\n"
	.string "meet him. I'd like to sit him down with a\l"
	.string "pencil.$"

Victor_Text_MagTell:
	.string "You tell him about BRUSE, and about\n"
	.string "SCARLET.\p"
	.string "MAGNUS puts the cup down.$"

Victor_Text_MagVictor:
	.string "MAGNUS: VICTOR. Yes. He came here once,\n"
	.string "you know. He looked at everything that\l"
	.string "I'd built, and he said: “It's nearly\l"
	.string "right.”\p"
	.string "MAGNUS: Nobody's ever frightened me so\n"
	.string "politely.$"

Victor_Text_MagTwelve:
	.string "MAGNUS: And it was only eleven of them.\n"
	.string "He's usually so…$"

Victor_Text_Fall:
	.string "VICTRON: GOOD AFTERNOON.$"

Victor_Text_MagPlastic:
	.string "MAGNUS lifts one hand. Nothing\n"
	.string "happens.\p"
	.string "He lifts the other one.\p"
	.string "MAGNUS: …It's PLASTIC.$"

Victor_Text_Plastic:
	.string "VICTRON: YES.\p"
	.string "MAGNUS: That's CHEATING!\p"
	.string "VICTRON: THANK YOU. WE WORKED VERY\n"
	.string "HARD ON IT.$"

Victor_Text_MagHelp:
	.string "MAGNUS: {PLAYER}. I'm not going to say\n"
	.string "this twice. I'm not even going to enjoy\l"
	.string "saying it once.\p"
	.string "MAGNUS: HELP.$"

Victor_Text_MagWon:
	.string "VICTRON: PLASTIC DOES NOT RUST. IT\n"
	.string "ONLY… GETS SAD.$"

Victor_Text_MagThanks:
	.string "MAGNUS: We won't mention this to\n"
	.string "anybody.$"

Victor_Text_MagWarn:
	.string "MAGNUS: Now listen. He's going to ask\n"
	.string "you to his house. He'll be charming.\l"
	.string "You're going to beat him, because you\l"
	.string "always do.\p"
	.string "MAGNUS: And it's not going to matter.\n"
	.string "I've been beaten by you. I know what it\l"
	.string "looks like when a man's let it happen.$"

Victor_Text_MagWhere:
	.string "MAGNUS: I won't come through his front\n"
	.string "door. But when it all goes wrong, look\l"
	.string "for something made of metal. I'll be\l"
	.string "behind it.$"

Victor_Text_MagGone:
	.string "He goes up into the sky, still holding\n"
	.string "the cup.$"

Victor_Text_Ring:
	.string "DR. RICHARDS: Hello, {PLAYER}! It's\n"
	.string "finished. Isn't that nice? Do come\l"
	.string "home. Bring the stones.\p"
	.string "{NARRATOR}…He hung up before you could say\n"
	.string "anything. You didn't have the stones.\l"
	.string "They've been in the lab all this time.$"

Victor_Text_Soon:
	.string "DR. RICHARDS: It's finished. It only has\n"
	.string "to cool down now. Come back when you've\l"
	.string "had a rest. We'll want everybody there.$"

Victor_Text_SoonJ:
	.string "JAMES: He's smiling, {PLAYER}. He's been\n"
	.string "smiling since you left.\p"
	.string "JAMES: Get everybody ready. I mean it.\n"
	.string "EVERYBODY.$"

Victor_Text_Board:
	.string "WHAT WE KNOW ABOUT VICTOR: 1. He's got\n"
	.string "BRUSE. 2. He's got SCARLET. 3. He did the\l"
	.string "gutters.\p"
	.string "Under it, in green ink: “4. He is coming\n"
	.string "to tea. V.”$"
