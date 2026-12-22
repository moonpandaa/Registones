AquaHideout_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, AquaHideout_B1F_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B1F_OnTransition
	.byte 0

AquaHideout_B1F_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, AquaHideout_B1F_EventScript_TryRemoveElectrode
	end

AquaHideout_B1F_EventScript_TryRemoveElectrode::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

AquaHideout_B1F_OnTransition:
	call_if_unset FLAG_DEFEATED_ELECTRODE_1_AQUA_HIDEOUT, AquaHideout_B1F_EventScript_ShowElectrode1
	call_if_unset FLAG_DEFEATED_ELECTRODE_2_AQUA_HIDEOUT, AquaHideout_B1F_EventScript_ShowElectrode2
	end

AquaHideout_B1F_EventScript_ShowElectrode1::
	clearflag FLAG_HIDE_AQUA_HIDEOUT_B1F_ELECTRODE_1
	return

AquaHideout_B1F_EventScript_ShowElectrode2::
	clearflag FLAG_HIDE_AQUA_HIDEOUT_B1F_ELECTRODE_2
	return

AquaHideout_B1F_EventScript_Electrode1::
	lock
	faceplayer
	setwildbattle SPECIES_ELECTRODE, 30
	waitse
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AquaHideout_B1F_EventScript_DefeatedElectrode1
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, AquaHideout_B1F_EventScript_DefeatedElectrode1
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, AquaHideout_B1F_EventScript_DefeatedElectrode1
	setflag FLAG_DEFEATED_ELECTRODE_1_AQUA_HIDEOUT
	release
	end

AquaHideout_B1F_EventScript_DefeatedElectrode1::
	setflag FLAG_DEFEATED_ELECTRODE_1_AQUA_HIDEOUT
	goto Common_EventScript_RemoveStaticPokemon
	end

AquaHideout_B1F_EventScript_Electrode2::
	lock
	faceplayer
	setwildbattle SPECIES_ELECTRODE, 30
	waitse
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, AquaHideout_B1F_EventScript_DefeatedElectrode2
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, AquaHideout_B1F_EventScript_DefeatedElectrode2
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, AquaHideout_B1F_EventScript_DefeatedElectrode2
	setflag FLAG_DEFEATED_ELECTRODE_2_AQUA_HIDEOUT
	release
	end

AquaHideout_B1F_EventScript_DefeatedElectrode2::
	setflag FLAG_DEFEATED_ELECTRODE_2_AQUA_HIDEOUT
	goto Common_EventScript_RemoveStaticPokemon
	end

AquaHideout_B1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_2, AquaHideout_B1F_Text_Grunt2Intro, AquaHideout_B1F_Text_Grunt2Defeat, AquaHideout_B1F_EventScript_Grunt2Defeated
	msgbox AquaHideout_B1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B1F_EventScript_Grunt2Defeated::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AquaHideout_B1F_Text_Grunt2PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B1F_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_3, AquaHideout_B1F_Text_Grunt3Intro, AquaHideout_B1F_Text_Grunt3Defeat, AquaHideout_B1F_EventScript_Grunt3Defeated
	msgbox AquaHideout_B1F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B1F_EventScript_Grunt3Defeated::
	msgbox AquaHideout_B1F_Text_Grunt3PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B1F_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_5, AquaHideout_B1F_Text_Grunt5Intro, AquaHideout_B1F_Text_Grunt5Defeat
	msgbox AquaHideout_B1F_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B1F_EventScript_Grunt7::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_7, AquaHideout_B1F_Text_Grunt7Intro, AquaHideout_B1F_Text_Grunt7Defeat
	msgbox AquaHideout_B1F_Text_Grunt7PostBattle, MSGBOX_AUTOCLOSE
	end

@ Registones: a man in a red mask who knows more than he should
AquaHideout_B1F_EventScript_Wade::
	lock
	faceplayer
	goto_if_set FLAG_MET_WADE, AquaHideout_B1F_EventScript_WadeAgain
	msgbox AquaHideout_B1F_Text_WadeHello, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_MET_WADE
	msgbox AquaHideout_B1F_Text_WadeTaco, MSGBOX_DEFAULT
	release
	end

AquaHideout_B1F_EventScript_WadeAgain::
	msgbox AquaHideout_B1F_Text_WadeAgain, MSGBOX_DEFAULT
	release
	end

AquaHideout_B1F_EventScript_Riolu::
	lock
	waitse
	playmoncry SPECIES_RIOLU, CRY_MODE_WEAK
	msgbox AquaHideout_B1F_Text_Riolu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AquaHideout_B1F_EventScript_Kirlia::
	lock
	waitse
	playmoncry SPECIES_KIRLIA, CRY_MODE_WEAK
	msgbox AquaHideout_B1F_Text_Kirlia, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AquaHideout_B1F_EventScript_Subject17File::
	lockall
	playse SE_PC_ON
	msgbox AquaHideout_B1F_Text_Subject17File, MSGBOX_DEFAULT
	releaseall
	end

AquaHideout_B1F_EventScript_LabNotes::
	msgbox AquaHideout_B1F_Text_LabNotes, MSGBOX_SIGN
	end

AquaHideout_B1F_Text_WadeHello:
	.string "Oh, good. The main character. I thought\n"
	.string "you'd turned the game off.\p"
	.string "I'm WADE. Red suit, great smile, tragic\n"
	.string "past.\p"
	.string "You can't see the smile. Or the past.\n"
	.string "They only give me two lines at a time.\p"
	.string "So! Two pads. The left one goes to the\n"
	.string "plot.\p"
	.string "The right one goes to a free item and a\n"
	.string "wall.\p"
	.string "And because I like you, here. It's a\n"
	.string "taco.$"

AquaHideout_B1F_Text_WadeTaco:
	.string "WADE: The game says that's a FULL\n"
	.string "RESTORE. The game is lying to you. Taco.\p"
	.string "No, I'm not locked up. I'm waiting for my\n"
	.string "scene. I think this was it.$"

AquaHideout_B1F_Text_WadeAgain:
	.string "WADE: Why don't I come with you? They\n"
	.string "only drew me in four directions, that's\l"
	.string "why.\p"
	.string "Go on. STRIKE has a whole speech ready.\n"
	.string "Don't mash the button, he worked hard\l"
	.string "on it.$"

AquaHideout_B1F_Text_Riolu:
	.string "RIOLU has a collar with a number on it.\n"
	.string "23.\p"
	.string "Its cage is full of deep scratches. Its\n"
	.string "paws don't have a mark on them.$"

AquaHideout_B1F_Text_Kirlia:
	.string "KIRLIA is holding its own hands.\p"
	.string "The tag on the cage says: HEARS YOU\n"
	.string "THINKING. DO NOT THINK NEAR THIS ONE.$"

AquaHideout_B1F_Text_Subject17File:
	.string "The screen is still on.\p"
	.string "“SUBJECT 17. A boy. Brought in by the\n"
	.string "pale man after the fight at sea.\p"
	.string "“Left arm: replaced. Memory: being\n"
	.string "removed. Answers to: SOLDIER.\p"
	.string "“Note: talks in his sleep. “Why do I\n"
	.string "always have to be the villain?””$"

AquaHideout_B1F_Text_LabNotes:
	.string "“Reminder from the MAJOR: we do not say\n"
	.string "POKéMON on the forms. We say ASSET.\p"
	.string "“Also, somebody keeps putting tacos in\n"
	.string "the specimen fridge. Stop it.”$"

AquaHideout_B1F_Text_Grunt2Intro:
	.string "These pads throw you all over the\n"
	.string "building. It took me a week to find the\l"
	.string "break room.$"

AquaHideout_B1F_Text_Grunt2Defeat:
	.string "And now I've found the floor.$"

AquaHideout_B1F_Text_Grunt2PostBattle:
	.string "The pads aren't there to keep you out,\n"
	.string "you know.\p"
	.string "They're there to keep things in.$"

AquaHideout_B1F_Text_Grunt3Intro:
	.string "I built the arm! The best thing I ever\n"
	.string "made! And that pale man didn't even say\l"
	.string "thank you!$"

AquaHideout_B1F_Text_Grunt3Defeat:
	.string "You should see what it does to a door…$"

AquaHideout_B1F_Text_Grunt3PostBattle:
	.string "The boy woke up halfway through.\p"
	.string "He wasn't scared of us. He just kept\n"
	.string "asking where his friend was.\p"
	.string "…I went home early that day.$"

AquaHideout_B1F_Text_Grunt5Intro:
	.string "Careful! You're dripping seawater on\n"
	.string "ten years of work!$"

AquaHideout_B1F_Text_Grunt5Defeat:
	.string "Ten years…$"

AquaHideout_B1F_Text_Grunt5PostBattle:
	.string "We only take the GIFTED ones.\p"
	.string "A normal RIOLU gets hurt and cries.\n"
	.string "This one was fine by lunch.\p"
	.string "Don't you want to know why? The MAJOR\n"
	.string "does. He wants to know very badly.$"

AquaHideout_B1F_Text_Grunt7Intro:
	.string "The red light on my helmet means I'm\n"
	.string "angry!\p"
	.string "It's always on. The switch is broken.$"

AquaHideout_B1F_Text_Grunt7Defeat:
	.string "Now it means I'm embarrassed.$"

AquaHideout_B1F_Text_Grunt7PostBattle:
	.string "A man broke out of here once, fifteen\n"
	.string "years ago. He cut through that wall like\l"
	.string "it was cheese.\p"
	.string "They never fixed the wall. They just\n"
	.string "tell you not to stand next to it.$"
