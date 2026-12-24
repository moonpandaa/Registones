@ Registones: this is SCARLET's house. It keeps its Emerald name in the files.
@ VAR_STEVENS_HOUSE_STATE: 0 = she holds the tide back, 1 = the Mind Stone is safe, 2 = she gave DIVE
MossdeepCity_StevensHouse_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_StevensHouse_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_StevensHouse_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_StevensHouse_OnFrame
	.byte 0

MossdeepCity_StevensHouse_OnLoad:
	call_if_unset FLAG_SYS_GAME_CLEAR, MossdeepCity_StevensHouse_EventScript_HideHusbandsLetter
	end

MossdeepCity_StevensHouse_EventScript_HideHusbandsLetter::
	setmetatile 6, 4, METATILE_GenericBuilding_TableEdge, TRUE
	return

MossdeepCity_StevensHouse_OnTransition:
	call_if_eq VAR_STEVENS_HOUSE_STATE, 2, MossdeepCity_StevensHouse_EventScript_SetScarletPos
	end

MossdeepCity_StevensHouse_EventScript_SetScarletPos::
	setobjectxyperm LOCALID_WESTVILLE_HOUSE_SCARLET, 6, 5
	setobjectmovementtype LOCALID_WESTVILLE_HOUSE_SCARLET, MOVEMENT_TYPE_FACE_UP
	return

MossdeepCity_StevensHouse_OnFrame:
	map_script_2 VAR_STEVENS_HOUSE_STATE, 1, MossdeepCity_StevensHouse_EventScript_ScarletGivesDive
	.2byte 0

MossdeepCity_StevensHouse_EventScript_ScarletGivesDive::
	lockall
	applymovement LOCALID_WESTVILLE_HOUSE_SCARLET, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_WESTVILLE_HOUSE_SCARLET, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WESTVILLE_HOUSE_SCARLET, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_WESTVILLE_HOUSE_SCARLET, MossdeepCity_StevensHouse_Movement_ScarletApproachPlayer
	waitmovement 0
	msgbox MossdeepCity_StevensHouse_Text_YouveEarnedHMDive, MSGBOX_DEFAULT
	giveitem ITEM_HM_DIVE
	setflag FLAG_RECEIVED_HM_DIVE
	msgbox MossdeepCity_StevensHouse_Text_ExplainDive, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_WESTVILLE_HOUSE_SCARLET, MossdeepCity_StevensHouse_Movement_ScarletReturn
	waitmovement 0
	setflag FLAG_HIDE_MOSSDEEP_CITY_SCOTT
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ENTRANCE_AQUA_GRUNT
	setvar VAR_STEVENS_HOUSE_STATE, 2
	releaseall
	end

MossdeepCity_StevensHouse_Movement_ScarletApproachPlayer:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

MossdeepCity_StevensHouse_Movement_ScarletReturn:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MossdeepCity_StevensHouse_EventScript_BeldumPokeball::
	lockall
	msgbox MossdeepCity_StevensHouse_Text_TakeBallContainingBeldum, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_StevensHouse_EventScript_LeaveBeldum
	goto MossdeepCity_StevensHouse_EventScript_GiveBeldum
	end

MossdeepCity_StevensHouse_EventScript_LeaveBeldum::
	msgbox MossdeepCity_StevensHouse_Text_LeftPokeBallWhereItWas, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_GiveBeldum::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BELDUM
	givemon SPECIES_BELDUM, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, MossdeepCity_StevensHouse_EventScript_SendBeldumParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, MossdeepCity_StevensHouse_EventScript_SendBeldumPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

MossdeepCity_StevensHouse_EventScript_SendBeldumParty::
	call MossdeepCity_StevensHouse_EventScript_ReceivedBeldumFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_StevensHouse_EventScript_ReceivedBeldum
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto MossdeepCity_StevensHouse_EventScript_ReceivedBeldum
	end

MossdeepCity_StevensHouse_EventScript_SendBeldumPC::
	call MossdeepCity_StevensHouse_EventScript_ReceivedBeldumFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_StevensHouse_EventScript_BeldumTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto MossdeepCity_StevensHouse_EventScript_BeldumTransferredToPC
	end

MossdeepCity_StevensHouse_EventScript_BeldumTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto MossdeepCity_StevensHouse_EventScript_ReceivedBeldum
	end

MossdeepCity_StevensHouse_EventScript_ReceivedBeldumFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_BELDUM
	removeobject LOCALID_STEVENS_HOUSE_BALL
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_StevensHouse_Text_ObtainedBeldum
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_BELDUM
	return

MossdeepCity_StevensHouse_EventScript_ReceivedBeldum::
	setflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_BELDUM_POKEBALL
	setflag FLAG_RECEIVED_BELDUM
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_Scarlet::
	lock
	faceplayer
	goto_if_ge VAR_STEVENS_HOUSE_STATE, 2, MossdeepCity_StevensHouse_EventScript_ScarletCavern
	msgbox MossdeepCity_StevensHouse_Text_ScarletHoldingTheTide, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox MossdeepCity_StevensHouse_Text_ScarletGoNow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_StevensHouse_EventScript_ScarletCavern::
	msgbox MossdeepCity_StevensHouse_Text_ScarletCavern, MSGBOX_DEFAULT
	release
	end

@ Before SCARLET lets the town go, everything in the house is black and white and wrong
MossdeepCity_StevensHouse_EventScript_Photos::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_StevensHouse_EventScript_PhotosInColor
	msgbox MossdeepCity_StevensHouse_Text_PhotosBlurry, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_PhotosInColor::
	msgbox MossdeepCity_StevensHouse_Text_PhotosInColor, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_Costumes::
	lockall
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_StevensHouse_EventScript_CostumesInColor
	msgbox MossdeepCity_StevensHouse_Text_Costumes, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_CostumesInColor::
	msgbox MossdeepCity_StevensHouse_Text_CostumesInColor, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_StevensHouse_EventScript_Letter::
	lockall
	msgbox MossdeepCity_StevensHouse_Text_LetterFromHusband, MSGBOX_DEFAULT
	releaseall
	end

@ Unused, leftover from RS
MossdeepCity_StevensHouse_EventScript_DiveItemBall::
	finditem ITEM_HM_DIVE
	setflag FLAG_RECEIVED_HM_DIVE
	end

MossdeepCity_StevensHouse_Text_YouveEarnedHMDive:
	.string "SCARLET: {PLAYER}! You did it!\p"
	.string "I felt it from here. The whole sea\n"
	.string "sighed, and I could let go.\p"
	.string "Can I see it? Just for a second…\p"
	.string "… … …\p"
	.string "My husband used to dream of a yellow\n"
	.string "light. He said it hummed to him.\p"
	.string "It was this. It was calling him the\n"
	.string "whole time…\p"
	.string "Take it back, please. Before I start\n"
	.string "wishing again.\p"
	.string "And take this. You'll need it.$"

MossdeepCity_StevensHouse_Text_ExplainDive:
	.string "SCARLET: That's DIVE. When you SURF,\n"
	.string "look for the dark patches of water.\p"
	.string "Use DIVE there and you go all the way\n"
	.string "down. Use it again to come back up.\p"
	.string "When you beat IVORY, his thoughts fell\n"
	.string "open like a dropped book.\p"
	.string "I read one page.\p"
	.string "There's a cavern on the sea floor,\n"
	.string "under ROUTE 128. A red stone is down\l"
	.string "there. HE wants it next.\p"
	.string "That's where they're taking JAMES.\p"
	.string "He said NO, {PLAYER}. Do you know how\n"
	.string "hard that is? I couldn't have done it.\p"
	.string "Go bring him home.$"

MossdeepCity_StevensHouse_Text_ScarletCavern:
	.string "SCARLET: The cavern is on the sea\n"
	.string "floor, under ROUTE 128.\p"
	.string "I'll look after everyone here. The\n"
	.string "right way, this time.$"

MossdeepCity_StevensHouse_Text_TakeBallContainingBeldum:
	.string "{PLAYER} checked the POKé BALL.\p"
	.string "It contained the POKéMON\n"
	.string "BELDUM.\p"
	.string "Take the POKé BALL?$"

MossdeepCity_StevensHouse_Text_ObtainedBeldum:
	.string "{PLAYER} obtained a BELDUM.$"

@ Unused
MossdeepCity_StevensHouse_Text_NoSpaceForAnotherMon:
	.string "There is no space for another POKéMON.$"

MossdeepCity_StevensHouse_Text_LeftPokeBallWhereItWas:
	.string "{PLAYER} left the POKé BALL where\n"
	.string "it was.$"

MossdeepCity_StevensHouse_Text_LetterFromHusband:
	.string "It's a letter in perfect handwriting.\p"
	.string "“To {PLAYER}.\p"
	.string "“Somebody put me back together. I have\n"
	.string "all of his memories and none of his\l"
	.string "feelings.\p"
	.string "“I stood outside this house for an\n"
	.string "hour. I did not know what to say to\l"
	.string "her, so I left.\p"
	.string "“The POKé BALL on this table holds a\n"
	.string "BELDUM. It is a machine, and it is\l"
	.string "learning to have a heart.\p"
	.string "“So am I. I will come home when I am\n"
	.string "finished.”\p"
	.string "It isn't signed.$"

MossdeepCity_StevensHouse_Text_PhotosBlurry:
	.string "A wedding photo.\p"
	.string "The woman is SCARLET. The man's face\n"
	.string "is a gray smudge.\p"
	.string "The harder you look, the blurrier it\n"
	.string "gets.$"

MossdeepCity_StevensHouse_Text_PhotosInColor:
	.string "A wedding photo.\p"
	.string "SCARLET is laughing. The man next to\n"
	.string "her has a red face, a gold cape and\l"
	.string "the kindest smile you've ever seen.$"

MossdeepCity_StevensHouse_Text_Costumes:
	.string "Two little costumes for trick or\n"
	.string "treating. One has a cape. One has\l"
	.string "running shoes.\p"
	.string "There are no mirrors in this house.$"

MossdeepCity_StevensHouse_Text_CostumesInColor:
	.string "Two little costumes for trick or\n"
	.string "treating. One is blue with a red cape.\l"
	.string "One is green with running shoes.\p"
	.string "They're folded very carefully.$"

MossdeepCity_StevensHouse_Text_ScarletHoldingTheTide:
	.string "SCARLET: Don't mind my hands. I'm\n"
	.string "holding up an ocean.\p"
	.string "It's not that hard. It's like holding\n"
	.string "a door for someone.\p"
	.string "Your POKéMON look tired. Come here.$"

MossdeepCity_StevensHouse_Text_ScarletGoNow:
	.string "SCARLET: There. SHOAL CAVE is north of\n"
	.string "town, on ROUTE 125.\p"
	.string "Go. I can hold the sea, but I can't\n"
	.string "hold it forever.$"
