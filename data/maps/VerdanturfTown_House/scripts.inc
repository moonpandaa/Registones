VerdanturfTown_House_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_House_OnTransition
	.byte 0

VerdanturfTown_House_OnTransition:
	call_if_unset FLAG_BADGE03_GET, VerdanturfTown_House_EventScript_NoRing
	end

VerdanturfTown_House_EventScript_NoRing::
	setflag FLAG_TEMP_15
	return

VerdanturfTown_House_EventScript_Ring::
	lockall
	playse SE_M_MORNING_SUN
	msgbox VerdanturfTown_House_Text_Ring, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_House_EventScript_NoThanks
	closemessage
	playse SE_WARP_IN
	fadescreen FADE_TO_WHITE
	warpsilent MAP_CAPE_TOWN_SANCTUM_HALL, 8, 13
	waitstate
VerdanturfTown_House_EventScript_NoThanks::
	releaseall
	end

VerdanturfTown_House_EventScript_Woman1::
	msgbox VerdanturfTown_House_Text_TrainersGatherAtPokemonLeague, MSGBOX_NPC
	end

VerdanturfTown_House_EventScript_Woman2::
	msgbox VerdanturfTown_House_Text_DefeatEliteFourInARow, MSGBOX_NPC
	end

VerdanturfTown_House_Text_TrainersGatherAtPokemonLeague:
	.string "My grandmother used to say there's a\n"
	.string "man in a castle at the end of time.\p"
	.string "He already knows how everything ends.\n"
	.string "She said he was very polite about it.$"

VerdanturfTown_House_Text_DefeatEliteFourInARow:
	.string "A doctor moved in here after he hurt\n"
	.string "his hands. Now he studies magic, if\l"
	.string "you can believe it.\p"
	.string "His cape waved at me yesterday. He\n"
	.string "wasn't wearing it.$"


VerdanturfTown_House_Text_Ring:
	.string "A ring of orange sparks is turning in\n"
	.string "the air, where a cupboard should be.\p"
	.string "There's a much bigger room on the other\n"
	.string "side.\p"
	.string "Step through?$"
