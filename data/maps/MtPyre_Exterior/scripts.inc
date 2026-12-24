MtPyre_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_Exterior_OnTransition
	.byte 0

MtPyre_Exterior_OnTransition:
	special SetUpShadowsOfTheFallen
	call MtPyre_Exterior_EventScript_WhoIsHere
	call MtPyre_Exterior_EventScript_CheckEnterFromSummit
	end

@ TEMP_11: what is left of the BLACK HAND, TEMP_12: NUCLEA, TEMP_13: MORA
MtPyre_Exterior_EventScript_WhoIsHere::
	goto_if_lt VAR_MT_VOR_STATE, 2, MtPyre_Exterior_EventScript_NobodyIsHere
	goto_if_ge VAR_MT_VOR_STATE, 7, MtPyre_Exterior_EventScript_NobodyIsHere
	goto_if_ge VAR_MT_VOR_STATE, 6, MtPyre_Exterior_EventScript_SistersWentUp
	goto_if_ge VAR_MT_VOR_CLIMB, 3, MtPyre_Exterior_EventScript_SistersStandAside
	setflag FLAG_TEMP_13
	return

MtPyre_Exterior_EventScript_NobodyIsHere::
	setflag FLAG_TEMP_11
MtPyre_Exterior_EventScript_SistersWentUp::
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	return

MtPyre_Exterior_EventScript_SistersStandAside::
	setobjectxyperm LOCALID_MT_VOR_NUCLEA, 18, 12
	setobjectxyperm LOCALID_MT_VOR_MORA, 21, 12
	setobjectmovementtype LOCALID_MT_VOR_NUCLEA, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_MT_VOR_MORA, MOVEMENT_TYPE_FACE_LEFT
	return

MtPyre_Exterior_EventScript_CheckEnterFromSummit::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_lt VAR_TEMP_1, 12, MtPyre_Exterior_EventScript_EnterFromSummit
	return

MtPyre_Exterior_EventScript_EnterFromSummit::
	setweather WEATHER_FOG_HORIZONTAL
	return

MtPyre_Exterior_EventScript_FogTrigger::
	setweather WEATHER_FOG_HORIZONTAL
	doweather
	end

MtPyre_Exterior_EventScript_SunTrigger::
	setweather WEATHER_SUNNY
	doweather
	end

MtPyre_Exterior_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_1, MtPyre_Exterior_Text_Grunt1Intro, MtPyre_Exterior_Text_Grunt1Defeat
	msgbox MtPyre_Exterior_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Exterior_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_2, MtPyre_Exterior_Text_Grunt2Intro, MtPyre_Exterior_Text_Grunt2Defeat
	msgbox MtPyre_Exterior_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Exterior_EventScript_Proxy::
	msgbox MtPyre_Exterior_Text_Proxy, MSGBOX_NPC
	end

MtPyre_Exterior_EventScript_Corbys::
	msgbox MtPyre_Exterior_Text_Corbys, MSGBOX_NPC
	end

@ ------------------------------------------------------------------ NUCLEA, one last time
MtPyre_Exterior_EventScript_NucleaStop::
	lockall
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_0, 20, MtPyre_Exterior_EventScript_StepLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox MtPyre_Exterior_Text_NucleaStop, MSGBOX_DEFAULT
	msgbox MtPyre_Exterior_Text_NucleaLookAtMe, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_MT_PYRE_3, MtPyre_Exterior_Text_NucleaDefeat
	setvar VAR_MT_VOR_CLIMB, 3
	msgbox MtPyre_Exterior_Text_NucleaNowhere, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 20
	clearflag FLAG_TEMP_13
	addobject LOCALID_MT_VOR_MORA
	msgbox MtPyre_Exterior_Text_MoraThereYouAre, MSGBOX_DEFAULT
	closemessage
	fadeinbgm 1
	applymovement LOCALID_MT_VOR_MORA, MtPyre_Exterior_Movement_MoraComesUp
	applymovement LOCALID_PLAYER, MtPyre_Exterior_Movement_PlayerWatchesMora
	waitmovement 0
	applymovement LOCALID_MT_VOR_NUCLEA, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MtPyre_Exterior_Text_YouLeft, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox MtPyre_Exterior_Text_ShouldHaveLostOnce, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_NUCLEA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 60
	msgbox MtPyre_Exterior_Text_SensorsLeaking, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_MT_VOR_MORA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Exterior_Text_MoraTheStone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_NUCLEA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MtPyre_Exterior_Text_NobodyGetsPast, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MT_VOR_NUCLEA, MtPyre_Exterior_Movement_NucleaStepsAside
	applymovement LOCALID_MT_VOR_MORA, MtPyre_Exterior_Movement_MoraStepsAside
	waitmovement 0
	copyobjectxytoperm LOCALID_MT_VOR_NUCLEA
	copyobjectxytoperm LOCALID_MT_VOR_MORA
	setobjectmovementtype LOCALID_MT_VOR_NUCLEA, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_MT_VOR_MORA, MOVEMENT_TYPE_FACE_LEFT
	releaseall
	end

MtPyre_Exterior_EventScript_StepLeft::
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	return

MtPyre_Exterior_EventScript_Nuclea::
	msgbox MtPyre_Exterior_Text_NucleaSeventyPercent, MSGBOX_NPC
	end

MtPyre_Exterior_EventScript_Mora::
	msgbox MtPyre_Exterior_Text_MoraGoOn, MSGBOX_NPC
	end

MtPyre_Exterior_Movement_MoraComesUp:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

MtPyre_Exterior_Movement_PlayerWatchesMora:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

MtPyre_Exterior_Movement_NucleaStepsAside:
	walk_left
	walk_in_place_faster_right
	step_end

MtPyre_Exterior_Movement_MoraStepsAside:
	walk_right
	walk_in_place_faster_left
	step_end

MtPyre_Exterior_Text_Grunt1Intro:
	.string "Halt! This mountain belongs to the\n"
	.string "BLACK HAND!\p"
	.string "…I think. Does it still?$"

MtPyre_Exterior_Text_Grunt1Defeat:
	.string "Yeah. That's fair.$"

MtPyre_Exterior_Text_Grunt1PostBattle:
	.string "Everybody else went home this morning.\n"
	.string "Nobody told us to stop, so we didn't\l"
	.string "stop.$"

MtPyre_Exterior_Text_Grunt2Intro:
	.string "I've been with the BLACK HAND for six\n"
	.string "years! I own ONE set of clothes, and\l"
	.string "it's THIS!$"

MtPyre_Exterior_Text_Grunt2Defeat:
	.string "I could've been a baker!$"

MtPyre_Exterior_Text_Grunt2PostBattle:
	.string "My mom thinks I work at a bank.\p"
	.string "…Do you think a bank would take me?$"

MtPyre_Exterior_Text_Proxy:
	.string "PROXY: Put your POKéBALLS away. We're\n"
	.string "not going to fight you.\p"
	.string "PROXY: Nineteen years. This morning HE\n"
	.string "walked past us and said, “Thank you.”\p"
	.string "PROXY: HE never thanked us before.\n"
	.string "That's how I knew it was over.$"

MtPyre_Exterior_Text_Corbys:
	.string "CORBYS: …Still… wet…\p"
	.string "CORBYS: …My… cape… shrank…$"

MtPyre_Exterior_Text_NucleaStop:
	.string "NUCLEA: Stop.\p"
	.string "NUCLEA: HE told everybody to go home. I\n"
	.string "don't HAVE a home. HE saw to that.$"

MtPyre_Exterior_Text_NucleaLookAtMe:
	.string "NUCLEA: Eleven times HE took me apart.\n"
	.string "Eleven times I got up and said, “Thank\l"
	.string "you, FATHER.”\p"
	.string "NUCLEA: And today HE didn't even look\n"
	.string "at me.\p"
	.string "NUCLEA: If I bring HIM your stones,\n"
	.string "HE'll have to look at me.\p"
	.string "NUCLEA: Calculating your odds…\n"
	.string "… … …\p"
	.string "NUCLEA: I don't want to know. Just\n"
	.string "FIGHT me!$"

MtPyre_Exterior_Text_NucleaDefeat:
	.string "…Good.\n"
	.string "No. NOT good. I don't know!$"

MtPyre_Exterior_Text_NucleaNowhere:
	.string "NUCLEA: Damage at ninety percent.\n"
	.string "Retreat is the only logical choice.\p"
	.string "NUCLEA: …There's nowhere to retreat to.$"

MtPyre_Exterior_Text_MoraThereYouAre:
	.string "???: There you are.$"

MtPyre_Exterior_Text_YouLeft:
	.string "NUCLEA: MORA. You LEFT.\p"
	.string "MORA: I know. I came back.\p"
	.string "NUCLEA: Why?\p"
	.string "MORA: You're up here, and I was down\n"
	.string "there. It was a stupid way to do it.$"

MtPyre_Exterior_Text_ShouldHaveLostOnce:
	.string "NUCLEA: Every time we fought, you won.\n"
	.string "And every time you won, HE took another\l"
	.string "piece of me.\p"
	.string "MORA: I know. I counted them.\p"
	.string "MORA: I should have lost. Just once. I\n"
	.string "never did, and I'm sorry.$"

MtPyre_Exterior_Text_SensorsLeaking:
	.string "NUCLEA: …My sensors are leaking.\p"
	.string "MORA: That's crying.\p"
	.string "NUCLEA: I don't like it.\p"
	.string "MORA: Nobody does. It gets better if\n"
	.string "you stop calling it a leak.$"

MtPyre_Exterior_Text_MoraTheStone:
	.string "MORA: The stone is awake, {PLAYER}. It\n"
	.string "asks you for something you love.\p"
	.string "MORA: HE brought me here once, when I\n"
	.string "was little. HE stood at the edge, and HE\l"
	.string "held my hand very tight.\p"
	.string "MORA: I was going to be HIS answer. I'm\n"
	.string "not anybody's answer.$"

MtPyre_Exterior_Text_NobodyGetsPast:
	.string "NUCLEA: Go up. We will watch the stairs.\n"
	.string "Nobody gets past my sister.\p"
	.string "MORA: Nobody gets past MY sister.$"

MtPyre_Exterior_Text_NucleaSeventyPercent:
	.string "NUCLEA: I calculated your odds. I\n"
	.string "wasn't going to tell you.\p"
	.string "NUCLEA: They aren't zero.$"

MtPyre_Exterior_Text_MoraGoOn:
	.string "MORA: Your friend is up there. So is\n"
	.string "SCHMIDT. HE isn't. HE's waiting until all\l"
	.string "six are in one place.\p"
	.string "MORA: When HE comes, we'll be right\n"
	.string "behind you.$"
