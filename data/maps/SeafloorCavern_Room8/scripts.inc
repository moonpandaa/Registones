SeafloorCavern_Room8_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SeafloorCavern_Room8_OnTransition
	.byte 0

SeafloorCavern_Room8_OnTransition:
	call_if_ge VAR_SEAFLOOR_CAVERN_STATE, 2, SeafloorCavern_Room8_EventScript_NoNurse
	end

SeafloorCavern_Room8_EventScript_NoNurse::
	setflag FLAG_TEMP_1
	return

@ She isn't real either, but the healing is. She's back every time you come in
SeafloorCavern_Room8_EventScript_Nurse::
	lock
	faceplayer
	msgbox SeafloorCavern_Room8_Text_Welcome, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox SeafloorCavern_Room8_Text_SeeYouAgain, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_SEAFLOOR_CAVERN_NURSE, SeafloorCavern_Entrance_Movement_Flicker
	waitmovement 0
	removeobject LOCALID_SEAFLOOR_CAVERN_NURSE
	delay 30
	msgbox SeafloorCavern_Room8_Text_ReallyHealed, MSGBOX_DEFAULT
	release
	end

SeafloorCavern_Room8_Text_Welcome:
	.string "NURSE: Hello! Welcome to our POKéMON\n"
	.string "CENTER! We're SO happy to see you!\p"
	.string "{NARRATOR}There's no counter. There's no machine.\n"
	.string "There's only a NURSE, at the bottom of\l"
	.string "the sea.\p"
	.string "NURSE: I'll take your POKéMON for a few\n"
	.string "seconds!$"

SeafloorCavern_Room8_Text_SeeYouAgain:
	.string "NURSE: We hope to see you again!\p"
	.string "We hope to see you again!\p"
	.string "We hope to see you ag$"

SeafloorCavern_Room8_Text_ReallyHealed:
	.string "Your POKéMON really are healed.\p"
	.string "It's better not to think about it.$"
