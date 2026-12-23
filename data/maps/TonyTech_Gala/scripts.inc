@ Registones: the party on the top floor of TONY TECH. Written by scripts/missions/gala/install.py
TonyTech_Gala_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TonyTech_Gala_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TonyTech_Gala_OnWarp
	.byte 0

TonyTech_Gala_OnWarp:
	map_script_2 VAR_TEMP_0, 0, TonyTech_Gala_EventScript_LookUp
	.2byte 0

TonyTech_Gala_EventScript_LookUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

TonyTech_Gala_OnFrame:
	map_script_2 VAR_TEMP_0, 0, TonyTech_Gala_EventScript_Welcome
	.2byte 0

TonyTech_Gala_EventScript_Welcome::
	lockall
	setvar VAR_TEMP_0, 1
	delay 40
	applymovement LOCALID_GALA_PIPER, TonyTech_Gala_Movement_PiperComes
	applymovement LOCALID_PLAYER, TonyTech_Gala_Movement_StepIn
	waitmovement 0
	msgbox Gala_Text_PiperHello, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GALA_PIPER, TonyTech_Gala_Movement_PiperAside
	waitmovement 0
	copyobjectxytoperm LOCALID_GALA_PIPER
	releaseall
	end

TonyTech_Gala_Movement_StepIn:
	walk_up
	step_end

TonyTech_Gala_Movement_PiperComes:
	walk_down
	step_end

TonyTech_Gala_Movement_PiperAside:
	walk_right
	walk_right
	walk_in_place_faster_left
	step_end

TonyTech_Gala_EventScript_Piper::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_5, TonyTech_Gala_EventScript_PiperAfter
	msgbox Gala_Text_Piper, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_PiperAfter::
	msgbox Gala_Text_PiperAfter, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_Balloon::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_1, TonyTech_Gala_EventScript_BalloonHas
	msgbox Gala_Text_Balloon, MSGBOX_DEFAULT
	giveitem ITEM_AIR_BALLOON
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_TEMP_1
TonyTech_Gala_EventScript_BalloonHas::
	msgbox Gala_Text_BalloonHas, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_Card::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_2, TonyTech_Gala_EventScript_CardHas
	msgbox Gala_Text_Card, MSGBOX_DEFAULT
	giveitem ITEM_RED_CARD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_TEMP_2
TonyTech_Gala_EventScript_CardHas::
	msgbox Gala_Text_CardHas, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_Vest::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_3, TonyTech_Gala_EventScript_VestHas
	msgbox Gala_Text_Vest, MSGBOX_DEFAULT
	giveitem ITEM_ASSAULT_VEST
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_TEMP_3
TonyTech_Gala_EventScript_VestHas::
	msgbox Gala_Text_VestHas, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_Jonny::
	msgbox Gala_Text_Jonny, MSGBOX_NPC
	end

TonyTech_Gala_EventScript_Pianist::
	msgbox Gala_Text_Pianist, MSGBOX_NPC
	end

TonyTech_Gala_EventScript_Bar::
	msgbox Gala_Text_Bar, MSGBOX_SIGN
	end

TonyTech_Gala_EventScript_Paper::
	goto_if_unset FLAG_TEMP_5, TonyTech_Gala_EventScript_NoPaper
	msgbox Gala_Text_Folder, MSGBOX_SIGN
TonyTech_Gala_EventScript_NoPaper::
	end

TonyTech_Gala_EventScript_Aldrich::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_4, TonyTech_Gala_EventScript_AldrichAgain
	msgbox Gala_Text_Aldrich, MSGBOX_DEFAULT
	setflag FLAG_TEMP_4
TonyTech_Gala_EventScript_AldrichAgain::
	msgbox Gala_Text_AldrichAsk, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_Tony::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_5, TonyTech_Gala_EventScript_TonyAfter
	msgbox Gala_Text_Tony, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TonyTech_Gala_EventScript_TonyNo
	closemessage
	applymovement LOCALID_GALA_TONY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_APPLAUSE
	delay 40
	msgbox Gala_Text_TonyGo, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_MR_TONY
	trainerbattle_earlyrival TRAINER_MR_TONY, RIVAL_BATTLE_HEAL_AFTER, Gala_Text_TonyLost, Gala_Text_TonyWon
	@ win or lose, it is a party
	playse SE_APPLAUSE
	removeobject LOCALID_GALA_ALDRICH
	delay 70
	msgbox Gala_Text_TonyGift, MSGBOX_DEFAULT
	giveitem ITEM_NANO_ARMOR
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GALA_OVER
	setflag FLAG_TEMP_5
	msgbox Gala_Text_TonyArmor, MSGBOX_DEFAULT
	checkspecies SPECIES_SPIDANTULA
	call_if_eq VAR_RESULT, TRUE, TonyTech_Gala_EventScript_TonyHas
	call_if_eq VAR_RESULT, FALSE, TonyTech_Gala_EventScript_TonyHasnt
	msgbox Gala_Text_TonyEnd, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_TonyHas::
	closemessage
	playmoncry SPECIES_SPIDANTULA, CRY_MODE_NORMAL
	waitmoncry
	msgbox Gala_Text_TonyHas, MSGBOX_DEFAULT
	setvar VAR_RESULT, 2
	return

TonyTech_Gala_EventScript_TonyHasnt::
	msgbox Gala_Text_TonyHasnt, MSGBOX_DEFAULT
	return

TonyTech_Gala_EventScript_TonyNo::
	msgbox Gala_Text_TonyNo, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_TonyAfter::
	msgbox Gala_Text_TonyAfter, MSGBOX_DEFAULT
	release
	end

TonyTech_Gala_EventScript_Door::
	lockall
	goto_if_unset FLAG_TEMP_5, TonyTech_Gala_EventScript_Stay
	msgbox Gala_Text_Leave, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TonyTech_Gala_EventScript_StepBack
	closemessage
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_RUSTBORO_CITY, 11, 17
	waitstate
	releaseall
	end

TonyTech_Gala_EventScript_Stay::
	msgbox Gala_Text_Stay, MSGBOX_DEFAULT
TonyTech_Gala_EventScript_StepBack::
	closemessage
	applymovement LOCALID_PLAYER, TonyTech_Gala_Movement_StepIn
	waitmovement 0
	releaseall
	end
