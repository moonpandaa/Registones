CaveOfOrigin_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CaveOfOrigin_B1F_OnTransition
	.byte 0

@ Registones: REGIMON sleeps here. VAR_EISEN_CITY_STATE 7 = the doctors are here, 8 = the old man let you in, 9 = REGIMON is awake
CaveOfOrigin_B1F_OnTransition:
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	call_if_ge VAR_EISEN_CITY_STATE, 9, CaveOfOrigin_B1F_EventScript_SetUpAwake
	call_if_lt VAR_EISEN_CITY_STATE, 9, CaveOfOrigin_B1F_EventScript_SetUpAsleep
	end

CaveOfOrigin_B1F_EventScript_SetUpAsleep::
	clearflag FLAG_TEMP_11
	clearflag FLAG_TEMP_13
	clearflag FLAG_TEMP_14
	return

CaveOfOrigin_B1F_EventScript_SetUpAwake::
	call_if_unset FLAG_RECEIVED_REGIMON, CaveOfOrigin_B1F_EventScript_ShowRegimon
	goto_if_set FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_14
	goto_if_set FLAG_BEAT_DR_RICHARDS, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_13
	return

CaveOfOrigin_B1F_EventScript_ShowRegimon::
	clearflag FLAG_TEMP_12
	return

CaveOfOrigin_B1F_EventScript_WakeUp::
	lockall
	delay 20
	msgbox CaveOfOrigin_B1F_Text_ComeDown, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, CaveOfOrigin_B1F_Movement_AroundRegimon
	waitmovement 0
	delay 20
	msgbox CaveOfOrigin_B1F_Text_EmptyHouse, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 30
	message CaveOfOrigin_B1F_Text_PowerStone
	waitmessage
	playse SE_CLICK
	turnobject LOCALID_STAND_POWER, DIR_WEST
	setvar VAR_0x8004, STONE_GLOW_POWER
	setvar VAR_0x8005, LOCALID_STAND_POWER
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, STONE_GLOW_NONE
	setvar VAR_0x8005, STONE_GLOW_POWER
	special ShiftRoomHue
	waitstate
	playmoncry SPECIES_REGIPOWER, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	message CaveOfOrigin_B1F_Text_SpaceStone
	waitmessage
	playse SE_CLICK
	turnobject LOCALID_STAND_SPACE, DIR_EAST
	setvar VAR_0x8004, STONE_GLOW_SPACE
	setvar VAR_0x8005, LOCALID_STAND_SPACE
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, STONE_GLOW_POWER
	setvar VAR_0x8005, STONE_GLOW_SPACE
	special ShiftRoomHue
	waitstate
	playmoncry SPECIES_REGISPACE, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	message CaveOfOrigin_B1F_Text_TimeStone
	waitmessage
	playse SE_CLICK
	turnobject LOCALID_STAND_TIME, DIR_NORTH
	setvar VAR_0x8004, STONE_GLOW_TIME
	setvar VAR_0x8005, LOCALID_STAND_TIME
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, STONE_GLOW_SPACE
	setvar VAR_0x8005, STONE_GLOW_TIME
	special ShiftRoomHue
	waitstate
	playmoncry SPECIES_REGITIME, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	message CaveOfOrigin_B1F_Text_MindStone
	waitmessage
	playse SE_CLICK
	turnobject LOCALID_STAND_MIND, DIR_WEST
	setvar VAR_0x8004, STONE_GLOW_MIND
	setvar VAR_0x8005, LOCALID_STAND_MIND
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, STONE_GLOW_TIME
	setvar VAR_0x8005, STONE_GLOW_MIND
	special ShiftRoomHue
	waitstate
	playmoncry SPECIES_REGIMIND, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	message CaveOfOrigin_B1F_Text_RealityStone
	waitmessage
	playse SE_CLICK
	turnobject LOCALID_STAND_REALITY, DIR_EAST
	setvar VAR_0x8004, STONE_GLOW_REALITY
	setvar VAR_0x8005, LOCALID_STAND_REALITY
	special DoStoneGlowEffect
	waitstate
	setvar VAR_0x8004, STONE_GLOW_MIND
	setvar VAR_0x8005, STONE_GLOW_REALITY
	special ShiftRoomHue
	waitstate
	playmoncry SPECIES_REGIREAL, CRY_MODE_NORMAL
	waitmoncry
	delay 20
	msgbox CaveOfOrigin_B1F_Text_SixthStand, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_NOTE_C
	delay 20
	playse SE_NOTE_E
	delay 20
	playse SE_NOTE_G
	delay 20
	playse SE_NOTE_C_HIGH
	delay 20
	turnobject LOCALID_REGIMON_ASLEEP, DIR_WEST
	playse SE_M_DETECT
	delay 60
	msgbox CaveOfOrigin_B1F_Text_FiveEyes, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_REGIMON_ASLEEP, DIR_NORTH
	playse SE_M_CHARGE
	setvar VAR_0x8004, STONE_GLOW_REALITY
	setvar VAR_0x8005, STONE_GLOW_NONE
	special ShiftRoomHue
	waitstate
	delay 40
	call CaveOfOrigin_B1F_EventScript_Tremble
	call CaveOfOrigin_B1F_EventScript_Tremble
	call CaveOfOrigin_B1F_EventScript_Tremble
	turnobject LOCALID_REGIMON_ASLEEP, DIR_NORTH
	playse SE_M_EXPLOSION
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	fadescreenspeed FADE_TO_WHITE, 1
	turnobject LOCALID_STAND_POWER, DIR_SOUTH
	turnobject LOCALID_STAND_SPACE, DIR_SOUTH
	turnobject LOCALID_STAND_TIME, DIR_SOUTH
	turnobject LOCALID_STAND_MIND, DIR_SOUTH
	turnobject LOCALID_STAND_REALITY, DIR_SOUTH
	setflag FLAG_TEMP_11
	removeobject LOCALID_REGIMON_ASLEEP
	clearflag FLAG_TEMP_12
	addobject LOCALID_REGIMON
	setvar VAR_EISEN_CITY_STATE, 9
	delay 40
	setvar VAR_0x8004, SPECIES_REGIMON
	special RegiRoars
	fadescreenspeed FADE_FROM_WHITE, 2
	waitmoncry
	delay 40
	applymovement LOCALID_REGIMON, CaveOfOrigin_B1F_Movement_LookAround
	waitmovement 0
	msgbox CaveOfOrigin_B1F_Text_ItIsAwake, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_REGIMON, Common_Movement_WalkDown
	waitmovement 0
	delay 30
	msgbox CaveOfOrigin_B1F_Text_FistBump, MSGBOX_DEFAULT
	closemessage
	playse SE_M_COMET_PUNCH
	delay 30
	playmoncry SPECIES_REGIMON, CRY_MODE_NORMAL
	waitmoncry
	msgbox CaveOfOrigin_B1F_Text_ItLikesYou, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_GiveRegimon

CaveOfOrigin_B1F_EventScript_Tremble::
	turnobject LOCALID_REGIMON_ASLEEP, DIR_EAST
	playse SE_M_ROCK_THROW
	delay 4
	turnobject LOCALID_REGIMON_ASLEEP, DIR_WEST
	delay 4
	turnobject LOCALID_REGIMON_ASLEEP, DIR_EAST
	delay 4
	turnobject LOCALID_REGIMON_ASLEEP, DIR_WEST
	delay 24
	return

@ It waits here if there was no room for it
CaveOfOrigin_B1F_EventScript_Regimon::
	lockall
	applymovement LOCALID_REGIMON, Common_Movement_FacePlayer
	waitmovement 0
	playmoncry SPECIES_REGIMON, CRY_MODE_NORMAL
	msgbox CaveOfOrigin_B1F_Text_StillWaiting, MSGBOX_DEFAULT
	waitmoncry
CaveOfOrigin_B1F_EventScript_GiveRegimon::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_REGIMON
	givemon SPECIES_REGIMON, 45, move1=MOVE_DESTINY_BOND, move2=MOVE_EXTREME_SPEED, move3=MOVE_TRI_ATTACK, move4=MOVE_DRAIN_PUNCH
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, CaveOfOrigin_B1F_EventScript_RegimonToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, CaveOfOrigin_B1F_EventScript_RegimonToPC
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	releaseall
	end

CaveOfOrigin_B1F_EventScript_RegimonToParty::
	call CaveOfOrigin_B1F_EventScript_RegimonFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CaveOfOrigin_B1F_EventScript_RichardsExplains
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto CaveOfOrigin_B1F_EventScript_RichardsExplains

CaveOfOrigin_B1F_EventScript_RegimonToPC::
	call CaveOfOrigin_B1F_EventScript_RegimonFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CaveOfOrigin_B1F_EventScript_RegimonSentToPC
	call Common_EventScript_NameReceivedBoxMon
CaveOfOrigin_B1F_EventScript_RegimonSentToPC::
	call Common_EventScript_TransferredToPC
	goto CaveOfOrigin_B1F_EventScript_RichardsExplains

CaveOfOrigin_B1F_EventScript_RegimonFanfare::
	closemessage
	setflag FLAG_RECEIVED_REGIMON
	setflag FLAG_TEMP_12
	removeobject LOCALID_REGIMON
	showmonpic SPECIES_REGIMON, 10, 3
	playfanfare MUS_OBTAIN_ITEM
	message CaveOfOrigin_B1F_Text_ReceivedRegimon
	waitmessage
	waitfanfare
	hidemonpic
	bufferspeciesname STR_VAR_1, SPECIES_REGIMON
	return

CaveOfOrigin_B1F_EventScript_RichardsExplains::
	closemessage
	goto_if_set FLAG_TEMP_13, CaveOfOrigin_B1F_EventScript_Done
	playbgm MUS_CAVE_OF_ORIGIN, FALSE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox CaveOfOrigin_B1F_Text_EmptyIsThePoint, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAVE_RICHARDS, CaveOfOrigin_B1F_Movement_HoldsUpHand
	waitmovement 0
	msgbox CaveOfOrigin_B1F_Text_TheOtherHand, MSGBOX_DEFAULT
	msgbox CaveOfOrigin_B1F_Text_WaterfallInTheWay, MSGBOX_DEFAULT
	giveitem ITEM_HM_WATERFALL
	setflag FLAG_RECEIVED_HM_WATERFALL
	msgbox CaveOfOrigin_B1F_Text_WaterfallGoesUp, MSGBOX_DEFAULT
	closemessage
CaveOfOrigin_B1F_EventScript_Done::
	releaseall
	end

CaveOfOrigin_B1F_Movement_AroundRegimon:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

CaveOfOrigin_B1F_Movement_LookAround:
	delay_16
	walk_in_place_left
	delay_16
	delay_16
	walk_in_place_right
	delay_16
	delay_16
	walk_in_place_down
	delay_16
	step_end

CaveOfOrigin_B1F_Movement_HoldsUpHand:
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

CaveOfOrigin_B1F_EventScript_Stand::
	msgbox CaveOfOrigin_B1F_Text_EmptyStand, MSGBOX_SIGN
	end

CaveOfOrigin_B1F_EventScript_Asleep::
	msgbox CaveOfOrigin_B1F_Text_Asleep, MSGBOX_SIGN
	end

@ ------------------------------------------------------------------ DR. RICHARDS: a friendly battle, as often as you like until you win
CaveOfOrigin_B1F_EventScript_Richards::
	lock
	faceplayer
	msgbox CaveOfOrigin_B1F_Text_WantToTryItOut, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CaveOfOrigin_B1F_EventScript_RichardsLater
	msgbox CaveOfOrigin_B1F_Text_DontHoldBack, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_LUCAS_2 @ losing also counts as "battled", so it has to be cleared for the next try
	trainerbattle_earlyrival TRAINER_LUCAS_2, RIVAL_BATTLE_HEAL_AFTER, CaveOfOrigin_B1F_Text_RichardsLost, CaveOfOrigin_B1F_Text_RichardsWon
	goto_if_eq VAR_RESULT, TRUE, CaveOfOrigin_B1F_EventScript_RichardsPatchesUp
	setflag FLAG_BEAT_DR_RICHARDS
	msgbox CaveOfOrigin_B1F_Text_WheresMyPen, MSGBOX_DEFAULT
	giveitem ITEM_SCOPE_LENS
	msgbox CaveOfOrigin_B1F_Text_DinnerWasAtSix, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_13
	removeobject LOCALID_CAVE_RICHARDS
	playse SE_EXIT
	delay 30
	fadescreen FADE_FROM_BLACK
	release
	end

CaveOfOrigin_B1F_EventScript_RichardsPatchesUp::
	msgbox CaveOfOrigin_B1F_Text_PatchEverybodyUp, MSGBOX_DEFAULT
	release
	end

CaveOfOrigin_B1F_EventScript_RichardsLater::
	msgbox CaveOfOrigin_B1F_Text_NoHurry, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ DR. BRUSE reads the six lines on the wall. Also used in the lab after the game
CaveOfOrigin_B1F_EventScript_Bruse::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_BRUSES_LEFTOVERS, CaveOfOrigin_B1F_EventScript_BruseLeftovers
Regimon_EventScript_AskBruse::
	message CaveOfOrigin_B1F_Text_SixLines
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_BruseMenu

CaveOfOrigin_B1F_EventScript_BruseLeftovers::
	msgbox CaveOfOrigin_B1F_Text_TenShawarmas, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_BRUSES_LEFTOVERS
	goto Regimon_EventScript_AskBruse

CaveOfOrigin_B1F_EventScript_BruseMenu::
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, CaveOfOrigin_B1F_Text_OptionPower, CaveOfOrigin_B1F_Text_OptionSpace, CaveOfOrigin_B1F_Text_OptionTime, CaveOfOrigin_B1F_Text_OptionMind, CaveOfOrigin_B1F_Text_OptionSoul, CaveOfOrigin_B1F_Text_OptionReality, CaveOfOrigin_B1F_Text_OptionNothing
	switch VAR_RESULT
	case 0, CaveOfOrigin_B1F_EventScript_HintPower
	case 1, CaveOfOrigin_B1F_EventScript_HintSpace
	case 2, CaveOfOrigin_B1F_EventScript_HintTime
	case 3, CaveOfOrigin_B1F_EventScript_HintMind
	case 4, CaveOfOrigin_B1F_EventScript_HintSoul
	case 5, CaveOfOrigin_B1F_EventScript_HintReality
	msgbox CaveOfOrigin_B1F_Text_GoodLuck, MSGBOX_DEFAULT
	release
	end

CaveOfOrigin_B1F_EventScript_HintPower::
	msgbox CaveOfOrigin_B1F_Text_HintPower, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_AnotherLine

CaveOfOrigin_B1F_EventScript_HintSpace::
	msgbox CaveOfOrigin_B1F_Text_HintSpace, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_AnotherLine

CaveOfOrigin_B1F_EventScript_HintTime::
	msgbox CaveOfOrigin_B1F_Text_HintTime, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_AnotherLine

CaveOfOrigin_B1F_EventScript_HintMind::
	msgbox CaveOfOrigin_B1F_Text_HintMind, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_AnotherLine

CaveOfOrigin_B1F_EventScript_HintSoul::
	msgbox CaveOfOrigin_B1F_Text_HintSoul, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_AnotherLine

CaveOfOrigin_B1F_EventScript_HintReality::
	msgbox CaveOfOrigin_B1F_Text_HintReality, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_AnotherLine

CaveOfOrigin_B1F_EventScript_AnotherLine::
	message CaveOfOrigin_B1F_Text_AnotherLine
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_BruseMenu

CaveOfOrigin_B1F_Text_OptionPower:
	.string "POWER$"

CaveOfOrigin_B1F_Text_OptionSpace:
	.string "SPACE$"

CaveOfOrigin_B1F_Text_OptionTime:
	.string "TIME$"

CaveOfOrigin_B1F_Text_OptionMind:
	.string "MIND$"

CaveOfOrigin_B1F_Text_OptionSoul:
	.string "SOUL$"

CaveOfOrigin_B1F_Text_OptionReality:
	.string "REALITY$"

CaveOfOrigin_B1F_Text_OptionNothing:
	.string "NEVER MIND$"

CaveOfOrigin_B1F_Text_ComeDown:
	.string "DR. RICHARDS: {PLAYER}! Come down here.\n"
	.string "Careful, don't step on the giant.$"

CaveOfOrigin_B1F_Text_EmptyHouse:
	.string "DR. BRUSE: It was like this when we got\n"
	.string "here. I think it's asleep.\p"
	.string "DR. BRUSE: I listened to its chest. It\n"
	.string "sounds like an empty house.\p"
	.string "DR. RICHARDS: Because it IS empty!\n"
	.string "Look. There's a hole where the stone\l"
	.string "should be.\p"
	.string "DR. RICHARDS: And six stands around it.\n"
	.string "{PLAYER}, put your stones down. One at a\l"
	.string "time, please.\p"
	.string "DR. BRUSE: If it wakes up angry, I'm\n"
	.string "going to need everybody to stand\l"
	.string "behind me.$"

CaveOfOrigin_B1F_Text_PowerStone:
	.string "You put down the purple stone.$"

CaveOfOrigin_B1F_Text_SpaceStone:
	.string "You put down the blue stone.$"

CaveOfOrigin_B1F_Text_TimeStone:
	.string "You put down the green stone.$"

CaveOfOrigin_B1F_Text_MindStone:
	.string "You put down the golden stone.$"

CaveOfOrigin_B1F_Text_RealityStone:
	.string "You put down the red stone.$"

CaveOfOrigin_B1F_Text_SixthStand:
	.string "DR. BRUSE: One of them is still dark.\p"
	.string "DR. RICHARDS: The SOUL REGISTONE. SCHMIDT\n"
	.string "is looking for that one. I'd hoped five\l"
	.string "would be enough.\p"
	.string "DR. RICHARDS: …\p"
	.string "DR. RICHARDS: Maybe it isn't. I'm sorry,\n"
	.string "{PLAYER}. I really thought…$"

CaveOfOrigin_B1F_Text_FiveEyes:
	.string "DR. BRUSE: RICHARDS. Look at its eyes.\p"
	.string "DR. RICHARDS: One, two, three, four,\n"
	.string "five…$"

CaveOfOrigin_B1F_Text_ItIsAwake:
	.string "DR. RICHARDS: It's awake. It's awake!\n"
	.string "BRUSE, write that down!\p"
	.string "DR. BRUSE: With what? I'm holding lunch.\p"
	.string "DR. RICHARDS: It only took a spark from\n"
	.string "each one. Your stones are all still\l"
	.string "there, {PLAYER}. I counted twice.$"

CaveOfOrigin_B1F_Text_FistBump:
	.string "REGIMON looks at its hands. Then it\n"
	.string "looks at yours.\p"
	.string "It holds out a fist.\p"
	.string "You bump it.$"

CaveOfOrigin_B1F_Text_ItLikesYou:
	.string "DR. RICHARDS: Twenty years, and it\n"
	.string "walks right past me.\p"
	.string "DR. BRUSE: I think it already picked.\p"
	.string "REGIMON wants to go with you!$"

CaveOfOrigin_B1F_Text_StillWaiting:
	.string "REGIMON is still waiting for you.$"

CaveOfOrigin_B1F_Text_ReceivedRegimon:
	.string "{PLAYER} received REGIMON!$"

CaveOfOrigin_B1F_Text_EmptyIsThePoint:
	.string "DR. RICHARDS: Now listen, {PLAYER},\n"
	.string "because this is my favorite part.\p"
	.string "DR. RICHARDS: REGIMON is empty.\n"
	.string "Whatever it goes through with you is\l"
	.string "what's going to fill it up.\p"
	.string "DR. RICHARDS: There are six ways to do\n"
	.string "it, one for every stone. The first one\l"
	.string "it finishes, it keeps for good.\p"
	.string "DR. BRUSE: They're written on the wall\n"
	.string "down here. I can read them to you.\p"
	.string "DR. RICHARDS: If you don't like what\n"
	.string "it's turning into, just press B and tell\l"
	.string "it no. It'll start that one over.$"

CaveOfOrigin_B1F_Text_TheOtherHand:
	.string "DR. RICHARDS: The slabs upstairs tell\n"
	.string "the rest. A long time ago, somebody else\l"
	.string "came here. HE wanted all six at once.\p"
	.string "DR. RICHARDS: HE's back, {PLAYER}. And\n"
	.string "whatever HE's building, it has room for\l"
	.string "six.\p"
	.string "DR. RICHARDS: Everything I know about\n"
	.string "HIM ends at a door. Past ROUTE 128, on\l"
	.string "the way to the POKéMON LEAGUE.\p"
	.string "DR. RICHARDS: It's solid stone, with six\n"
	.string "dots on it. Nobody has ever opened it.\p"
	.string "DR. RICHARDS: Nobody ever walked up to\n"
	.string "it with REGIMON, either.$"

CaveOfOrigin_B1F_Text_WaterfallInTheWay:
	.string "DR. RICHARDS: There's also a waterfall\n"
	.string "in front of it. My wife says I always\l"
	.string "forget the practical part.$"

CaveOfOrigin_B1F_Text_WaterfallGoesUp:
	.string "DR. RICHARDS: Any WATER POKéMON will\n"
	.string "carry you up. Hold on to your hat.$"

CaveOfOrigin_B1F_Text_EmptyStand:
	.string "A stone stand with a hollow on top. It's\n"
	.string "empty.$"

CaveOfOrigin_B1F_Text_Asleep:
	.string "A giant made of pale stone is lying\n"
	.string "here. It has six eyes. All of them are\l"
	.string "dark.$"

CaveOfOrigin_B1F_Text_WantToTryItOut:
	.string "DR. RICHARDS: REGIMON has never been\n"
	.string "in a battle. Not a real one.\p"
	.string "DR. RICHARDS: I brought my family's\n"
	.string "POKéMON. They're all named after… well,\l"
	.string "my family.\p"
	.string "DR. RICHARDS: Would you like to try it\n"
	.string "out on us? I'll heal everybody\l"
	.string "afterward.$"

CaveOfOrigin_B1F_Text_NoHurry:
	.string "DR. RICHARDS: No hurry. I'm just going\n"
	.string "to look at this wall for six more hours.$"

CaveOfOrigin_B1F_Text_DontHoldBack:
	.string "DR. RICHARDS: Wonderful! Don't hold\n"
	.string "back. SUSIE won't.$"

CaveOfOrigin_B1F_Text_RichardsLost:
	.string "Fantastic! I lost!$"

CaveOfOrigin_B1F_Text_RichardsWon:
	.string "I won? I never win! Somebody call my\n"
	.string "wife!$"

CaveOfOrigin_B1F_Text_PatchEverybodyUp:
	.string "DR. RICHARDS: There. Everybody's\n"
	.string "healed. Come and see me again when\l"
	.string "you're ready.$"

CaveOfOrigin_B1F_Text_WheresMyPen:
	.string "DR. RICHARDS: Did you SEE that? I have\n"
	.string "to write it down. Where's my pen?\p"
	.string "It's behind his ear. He looks for it in\n"
	.string "four different pockets, all at the same\l"
	.string "time.\p"
	.string "DR. RICHARDS: Here, take this instead.\n"
	.string "It's for looking at very small things.\l"
	.string "It'll show you where to hit.$"

CaveOfOrigin_B1F_Text_DinnerWasAtSix:
	.string "DR. RICHARDS looks at his watch.\p"
	.string "DR. RICHARDS: Dinner was at six. My wife\n"
	.string "is going to be furious, and I won't even\l"
	.string "see it coming.\p"
	.string "DR. RICHARDS: BRUSE knows every word\n"
	.string "on these walls. If you get stuck, ask\l"
	.string "him.\p"
	.string "DR. RICHARDS: I'm proud of you, {PLAYER}.\n"
	.string "Go and open that door.$"

CaveOfOrigin_B1F_Text_TenShawarmas:
	.string "DR. BRUSE: I bought ten SHAWARMAS. We\n"
	.string "ate nine.\p"
	.string "DR. BRUSE: I've never said this in my\n"
	.string "life, but I have LEFTOVERS. Here.$"

CaveOfOrigin_B1F_Text_SixLines:
	.string "DR. BRUSE: I wrote down all six lines\n"
	.string "from the wall. Which one should I read?$"

CaveOfOrigin_B1F_Text_AnotherLine:
	.string "DR. BRUSE: Do you want another one?$"

CaveOfOrigin_B1F_Text_GoodLuck:
	.string "DR. BRUSE: I'll be here. It's quiet. I like\n"
	.string "quiet.$"

CaveOfOrigin_B1F_Text_HintPower:
	.string "“FIVE TIMES IT STRUCK WHERE IT HURT\n"
	.string "THE MOST.”\p"
	.string "DR. BRUSE: Five critical hits that each\n"
	.string "knock somebody out. They don't have to\l"
	.string "be in the same battle.\p"
	.string "DR. BRUSE: It ends up very big and very\n"
	.string "angry. I'm not judging.$"

CaveOfOrigin_B1F_Text_HintSpace:
	.string "“TEN FELL BEFORE THEY COULD MOVE.”\p"
	.string "DR. BRUSE: REGIMON has to go first and\n"
	.string "take somebody down from full HP in one\l"
	.string "hit. Ten times.\p"
	.string "DR. BRUSE: EXTREME SPEED should help.$"

CaveOfOrigin_B1F_Text_HintTime:
	.string "“IT GREW IN THE HOUR THAT BELONGS TO\n"
	.string "NO DAY.”\p"
	.string "DR. BRUSE: We think that's midnight.\n"
	.string "REGIMON has to grow a level between\l"
	.string "twelve and one in the morning.\p"
	.string "DR. BRUSE: A RARE CANDY counts. I'm not\n"
	.string "going to tell your mom you were up.$"

CaveOfOrigin_B1F_Text_HintMind:
	.string "“TEN TIMES THEY ATTACKED ITS MIND. IT\n"
	.string "STAYED.”\p"
	.string "DR. BRUSE: It has to take ten hits from\n"
	.string "special moves. If it faints, you start\l"
	.string "counting again.$"

CaveOfOrigin_B1F_Text_HintSoul:
	.string "“IT FELL, AND TOOK ITS ENEMY WITH IT.”\p"
	.string "DR. BRUSE: That's DESTINY BOND.\n"
	.string "REGIMON already knows it.\p"
	.string "DR. BRUSE: The next line says it gets\n"
	.string "back up. I read that one four times to\l"
	.string "be sure.$"

CaveOfOrigin_B1F_Text_HintReality:
	.string "“IT WON UNDER THREE DIFFERENT SKIES.”\p"
	.string "DR. BRUSE: Sun, rain, sandstorm or snow.\n"
	.string "Win in any three of them, with REGIMON\l"
	.string "still standing at the end.$"

