MeteorFalls_StevensCave_MapScripts::
	.byte 0

MeteorFalls_StevensCave_EventScript_Steven::
	lock
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	release
	end

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	release
	end

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
	.string "MR. TIMELY: You found the last room. I\n"
	.string "didn't know you would. I LOVE not\l"
	.string "knowing!\p"
	.string "No time door this time. Just a man in a\n"
	.string "cave who wants to see how good you\l"
	.string "got. Yes, I brought the chair.\p"
	.string "Don't be polite, {PLAYER}. I won't be.$"

MeteorFalls_StevensCave_Text_StevenDefeat:
	.string "Again! You did it AGAIN!$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
	.string "MR. TIMELY: The first time we met, you'd\n"
	.string "just shaken a whole cave to pieces.\p"
	.string "I already knew how it would end. I was\n"
	.string "wrong. It was much better.\p"
	.string "Where do you go from here?\p"
	.string "… … … … … …\p"
	.string "I have no idea. Isn't that wonderful?$"

