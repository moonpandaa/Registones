SeafloorCavern_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SeafloorCavern_Entrance_OnResume
	.byte 0

SeafloorCavern_Entrance_OnResume:
	setdivewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, 6, 5
	setescapewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, 6, 5
	end

@ Nothing in this cave is real, as long as the REALITY STONE is in it
SeafloorCavern_Entrance_EventScript_Mom::
	lock
	faceplayer
	msgbox SeafloorCavern_Entrance_Text_DinnersReady, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox SeafloorCavern_Entrance_Text_WhyLookLikeThat, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_SEAFLOOR_CAVERN_MOM, SeafloorCavern_Entrance_Movement_Flicker
	waitmovement 0
	removeobject LOCALID_SEAFLOOR_CAVERN_MOM
	delay 40
	msgbox SeafloorCavern_Entrance_Text_NobodyThere, MSGBOX_DEFAULT
	release
	end

SeafloorCavern_Entrance_Movement_Flicker::
	set_invisible
	delay_4
	set_visible
	delay_8
	set_invisible
	delay_4
	set_visible
	delay_4
	set_invisible
	delay_8
	set_visible
	delay_2
	set_invisible
	delay_2
	set_visible
	delay_2
	set_invisible
	step_end

SeafloorCavern_Entrance_Text_DinnersReady:
	.string "MOM: There you are! Dinner's on the\n"
	.string "table.\p"
	.string "Wash your hands first, please. You're\n"
	.string "all wet.$"

SeafloorCavern_Entrance_Text_WhyLookLikeThat:
	.string "MOM: {PLAYER}? Why are you looking at me\n"
	.string "like that?$"

SeafloorCavern_Entrance_Text_NobodyThere:
	.string "Nobody's there. Your real MOM is at\n"
	.string "home, a whole sea away.\p"
	.string "It still smells like dinner.$"
