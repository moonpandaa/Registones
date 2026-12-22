SeafloorCavern_Room3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SeafloorCavern_Room3_OnTransition
	.byte 0

@ VAR_TEMP_1: 0 = HIS DAUGHTER is in the way. She and the other you are only here until JAMES is free
SeafloorCavern_Room3_OnTransition:
	setflag FLAG_TEMP_2
	call_if_eq VAR_SEAFLOOR_CAVERN_STATE, 0, SeafloorCavern_Room3_EventScript_ShowYou
	goto_if_ge VAR_SEAFLOOR_CAVERN_STATE, 1, SeafloorCavern_Room3_EventScript_NoDaughter
	goto_if_defeated TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_EventScript_NoDaughter
	end

SeafloorCavern_Room3_EventScript_NoDaughter::
	setflag FLAG_TEMP_1
	setvar VAR_TEMP_1, 1
	end

SeafloorCavern_Room3_EventScript_ShowYou::
	clearflag FLAG_TEMP_2
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BRENDAN_NORMAL
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAY_NORMAL
	return

SeafloorCavern_Room3_EventScript_You::
	lock
	faceplayer
	msgbox SeafloorCavern_Room3_Text_ItsYou, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox SeafloorCavern_Room3_Text_YouAskYou, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_SEAFLOOR_CAVERN_YOU, SeafloorCavern_Entrance_Movement_Flicker
	waitmovement 0
	removeobject LOCALID_SEAFLOOR_CAVERN_YOU
	release
	end

SeafloorCavern_Room3_EventScript_DaughterTrigger6::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room3_Movement_ToDaughter6
	waitmovement 0
	goto SeafloorCavern_Room3_EventScript_DaughterScene
	end

SeafloorCavern_Room3_Movement_ToDaughter6:
	walk_right
	walk_right
	step_end

SeafloorCavern_Room3_EventScript_DaughterTrigger7::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room3_Movement_ToDaughter7
	waitmovement 0
	goto SeafloorCavern_Room3_EventScript_DaughterScene
	end

SeafloorCavern_Room3_Movement_ToDaughter7:
	walk_right
	step_end

SeafloorCavern_Room3_EventScript_DaughterTrigger8::
	lockall
	goto SeafloorCavern_Room3_EventScript_DaughterScene
	end

SeafloorCavern_Room3_EventScript_DaughterTrigger9::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room3_Movement_ToDaughter9
	waitmovement 0
	goto SeafloorCavern_Room3_EventScript_DaughterScene
	end

SeafloorCavern_Room3_Movement_ToDaughter9:
	walk_left
	step_end

SeafloorCavern_Room3_EventScript_DaughterTrigger10::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room3_Movement_ToDaughter10
	waitmovement 0
	goto SeafloorCavern_Room3_EventScript_DaughterScene
	end

SeafloorCavern_Room3_Movement_ToDaughter10:
	walk_left
	walk_left
	step_end

SeafloorCavern_Room3_EventScript_DaughterTrigger11::
	lockall
	applymovement LOCALID_PLAYER, SeafloorCavern_Room3_Movement_ToDaughter11
	waitmovement 0
	goto SeafloorCavern_Room3_EventScript_DaughterScene
	end

SeafloorCavern_Room3_Movement_ToDaughter11:
	walk_left
	walk_left
	walk_left
	step_end

SeafloorCavern_Room3_EventScript_Daughter::
	lockall
SeafloorCavern_Room3_EventScript_DaughterScene::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox SeafloorCavern_Room3_Text_DaughterIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_Text_DaughterDefeat
	setvar VAR_TEMP_1, 1
	msgbox SeafloorCavern_Room3_Text_DaughterAfterwards, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_DAUGHTER, SeafloorCavern_Room3_Movement_DaughterLeaves
	waitmovement 0
	removeobject LOCALID_SEAFLOOR_CAVERN_DAUGHTER
	fadedefaultbgm
	releaseall
	end

SeafloorCavern_Room3_Movement_DaughterLeaves:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

SeafloorCavern_Room3_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_5, SeafloorCavern_Room3_Text_Grunt5Intro, SeafloorCavern_Room3_Text_Grunt5Defeat
	msgbox SeafloorCavern_Room3_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_Text_ItsYou:
	.string "It's you.\p"
	.string "It moves when you move. It breathes\n"
	.string "when you breathe. It even has your bed\l"
	.string "hair.$"

SeafloorCavern_Room3_Text_YouAskYou:
	.string "{PLAYER}: Are you sure you want to go\n"
	.string "down there?$"

SeafloorCavern_Room3_Text_DaughterIntro:
	.string "???: You walked past your own mother to\n"
	.string "get here.\p"
	.string "Most people stay for dinner.\p"
	.string "I'm HIS daughter. One of them. HE sent\n"
	.string "me to stop you, and HE's watching.\p"
	.string "So I have to make this look good. Try to\n"
	.string "keep up.$"

SeafloorCavern_Room3_Text_DaughterDefeat:
	.string "…Good. That looked good.$"

SeafloorCavern_Room3_Text_DaughterAfterwards:
	.string "???: HE'll ask me if I tried.\p"
	.string "I tried.\p"
	.string "The one with the soft voice is at the\n"
	.string "bottom. Your friend is with him. What's\l"
	.string "left of your friend.\p"
	.string "One piece of advice, small person.\n"
	.string "Nothing down here is real.\p"
	.string "If something is very happy to see you,\n"
	.string "run.$"

SeafloorCavern_Room3_Text_Grunt5Intro:
	.string "HIS daughter is up there. She told me\n"
	.string "to go home.\p"
	.string "I said HE wouldn't like that. She said\n"
	.string "that was the whole idea.$"

SeafloorCavern_Room3_Text_Grunt5Defeat:
	.string "I should have gone home…$"

SeafloorCavern_Room3_Text_Grunt5PostBattle:
	.string "HE has two daughters. The blue one\n"
	.string "shouts at us all day.\p"
	.string "The green one is worse. She's polite.$"

