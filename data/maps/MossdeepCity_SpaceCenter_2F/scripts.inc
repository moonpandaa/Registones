MossdeepCity_SpaceCenter_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_SpaceCenter_2F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_SpaceCenter_2F_OnFrame
	.byte 0

MossdeepCity_SpaceCenter_2F_OnTransition:
	call_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_MoveCivilians
	call_if_eq VAR_MOSSDEEP_SPACE_CENTER_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_MoveDefeatedGrunts
	end

MossdeepCity_SpaceCenter_2F_EventScript_MoveCivilians::
	clearflag FLAG_INTERACTED_WITH_STEVEN_SPACE_CENTER
	setobjectxyperm LOCALID_SPACE_CENTER_2F_SCIENTIST, 5, 3
	setobjectmovementtype LOCALID_SPACE_CENTER_2F_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_SPACE_CENTER_2F_RICH_BOY, 3, 2
	setobjectmovementtype LOCALID_SPACE_CENTER_2F_RICH_BOY, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_SPACE_CENTER_2F_GENTLEMAN, 1, 3
	setobjectmovementtype LOCALID_SPACE_CENTER_2F_GENTLEMAN, MOVEMENT_TYPE_FACE_RIGHT
	return

MossdeepCity_SpaceCenter_2F_EventScript_MoveDefeatedGrunts::
	setobjectxyperm LOCALID_SPACE_CENTER_GRUNT_6, 11, 2
	setobjectxyperm LOCALID_SPACE_CENTER_GRUNT_7, 15, 2
	setobjectxyperm LOCALID_SPACE_CENTER_GRUNT_5, 13, 4
	return

MossdeepCity_SpaceCenter_2F_OnFrame:
	map_script_2 VAR_MOSSDEEP_SPACE_CENTER_STATE, 1, MossdeepCity_SpaceCenter_2F_EventScript_ThreeMagmaGrunts
	.2byte 0

MossdeepCity_SpaceCenter_2F_EventScript_ThreeMagmaGrunts::
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_Delay48
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_YoureOutnumberedTakeUsOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_SpaceCenter_2F_EventScript_BattleThreeMagmaGrunts
	msgbox MossdeepCity_SpaceCenter_2F_Text_GoodAnswer, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MossdeepCity_SpaceCenter_2F_Movement_PlayerExit
	waitmovement 0
	warp MAP_MOSSDEEP_CITY_SPACE_CENTER_1F, 13, 1
	waitstate
	releaseall
	end

MossdeepCity_SpaceCenter_2F_Movement_PlayerExit:
	walk_up
	step_end

MossdeepCity_SpaceCenter_2F_EventScript_BattleThreeMagmaGrunts::
	msgbox MossdeepCity_SpaceCenter_2F_Text_Grunt5Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_SPACE_CENTER_5, MossdeepCity_SpaceCenter_2F_Text_Grunt5Defeat
	applymovement LOCALID_SPACE_CENTER_GRUNT_5, MossdeepCity_SpaceCenter_2F_Movement_Grunt5Defeated
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_Grunt6Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_SPACE_CENTER_6, MossdeepCity_SpaceCenter_2F_Text_Grunt6Defeat
	applymovement LOCALID_SPACE_CENTER_GRUNT_6, MossdeepCity_SpaceCenter_2F_Movement_Grunt6Defeated
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_Grunt7Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_SPACE_CENTER_7, MossdeepCity_SpaceCenter_2F_Text_Grunt7Defeat
	applymovement LOCALID_SPACE_CENTER_GRUNT_7, MossdeepCity_SpaceCenter_2F_Movement_Grunt7Defeated
	waitmovement 0
	setvar VAR_MOSSDEEP_SPACE_CENTER_STATE, 2
	copyobjectxytoperm LOCALID_SPACE_CENTER_GRUNT_6
	copyobjectxytoperm LOCALID_SPACE_CENTER_GRUNT_7
	copyobjectxytoperm LOCALID_SPACE_CENTER_GRUNT_5
	releaseall
	end

MossdeepCity_SpaceCenter_2F_Movement_Grunt6Defeated:
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

MossdeepCity_SpaceCenter_2F_Movement_Grunt5Defeated:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

MossdeepCity_SpaceCenter_2F_Movement_Grunt7Defeated:
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

MossdeepCity_SpaceCenter_2F_EventScript_Scientist::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, MossdeepCity_SpaceCenter_2F_EventScript_ScientistNormal
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_ScientistMagma
	goto_if_lt VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_ScientistNormal
	goto MossdeepCity_SpaceCenter_2F_EventScript_ScientistMagma
	end

MossdeepCity_SpaceCenter_2F_EventScript_ScientistNormal::
	msgbox MossdeepCity_SpaceCenter_2F_Text_MossdeepIdealForRockets, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_2F_EventScript_ScientistMagma::
	msgbox MossdeepCity_SpaceCenter_2F_Text_WhyWouldMagmaStealRocketFuel, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_2F_EventScript_Gentleman::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, MossdeepCity_SpaceCenter_2F_EventScript_GentlemanNormal
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_GentlemanMagma
	goto_if_lt VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_GentlemanNormal
	goto MossdeepCity_SpaceCenter_2F_EventScript_GentlemanMagma
	end

MossdeepCity_SpaceCenter_2F_EventScript_GentlemanNormal::
	msgbox MossdeepCity_SpaceCenter_2F_Text_WouldveLikedToBeAstronaut, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_2F_EventScript_GentlemanMagma::
	msgbox MossdeepCity_SpaceCenter_2F_Text_MagmaCantGetAwayWithThis, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_2F_EventScript_RichBoy::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, MossdeepCity_SpaceCenter_2F_EventScript_RichBoyNormal
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_RichBoyMagma
	goto_if_lt VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_2F_EventScript_RichBoyNormal
	goto MossdeepCity_SpaceCenter_2F_EventScript_RichBoyMagma
	end

MossdeepCity_SpaceCenter_2F_EventScript_RichBoyNormal::
	msgbox MossdeepCity_SpaceCenter_2F_Text_WishOrdinaryPeopleCouldGoIntoSpace, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_2F_EventScript_RichBoyMagma::
	msgbox MossdeepCity_SpaceCenter_2F_Text_DoesMagmaWantToGoToSpace, MSGBOX_DEFAULT
	release
	end

@ Battle for the below 3 grunts is handled in MossdeepCity_SpaceCenter_2F_EventScript_BattleThreeMagmaGrunts
MossdeepCity_SpaceCenter_2F_EventScript_Grunt6::
	msgbox MossdeepCity_SpaceCenter_2F_Text_Grunt6PostBattle, MSGBOX_NPC
	end

MossdeepCity_SpaceCenter_2F_EventScript_Grunt7::
	msgbox MossdeepCity_SpaceCenter_2F_Text_Grunt7PostBattle, MSGBOX_NPC
	end

MossdeepCity_SpaceCenter_2F_EventScript_Grunt5::
	msgbox MossdeepCity_SpaceCenter_2F_Text_Grunt5PostBattle, MSGBOX_NPC
	end

MossdeepCity_SpaceCenter_2F_EventScript_Ivory::
	lockall
	msgbox MossdeepCity_SpaceCenter_2F_Text_IvoryHush, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_SpaceCenter_2F_EventScript_James::
	lockall
	msgbox MossdeepCity_SpaceCenter_2F_Text_JamesDoesntBlink, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_SpaceCenter_2F_EventScript_Scarlet::
	lockall
	goto_if_set FLAG_INTERACTED_WITH_STEVEN_SPACE_CENTER, MossdeepCity_SpaceCenter_2F_EventScript_ReadyForBattlePrompt
	setflag FLAG_INTERACTED_WITH_STEVEN_SPACE_CENTER
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletStayClose, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_IvoryLovelyShow, MSGBOX_DEFAULT
	call BossMemory_EventScript_IvoryReadsYouAgain
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletGiveHimBack, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_JAMES, MossdeepCity_SpaceCenter_2F_Movement_JamesStepsUp
	waitmovement 0
	delay 40
	msgbox MossdeepCity_SpaceCenter_2F_Text_WhosJames, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletBreakHisGrip, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	releaseall
	end

MossdeepCity_SpaceCenter_2F_Movement_JamesStepsUp:
	delay_16
	walk_slow_right
	step_end

MossdeepCity_SpaceCenter_2F_EventScript_ReadyForBattlePrompt::
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletAreYouReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_SpaceCenter_2F_EventScript_ChoosePartyForMultiBattle
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletTakeYourTime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	releaseall
	end

MossdeepCity_SpaceCenter_2F_EventScript_ChoosePartyForMultiBattle::
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_ne VAR_RESULT, 0, MossdeepCity_SpaceCenter_2F_EventScript_DoScarletMultiBattle
	special LoadPlayerParty
	goto MossdeepCity_SpaceCenter_2F_EventScript_ReadyForBattlePrompt

MossdeepCity_SpaceCenter_2F_EventScript_DoScarletMultiBattle::
	switch VAR_STARTER_MON
	case 0, MossdeepCity_SpaceCenter_2F_EventScript_JamesTreecko
	case 1, MossdeepCity_SpaceCenter_2F_EventScript_JamesTorchic
	case 2, MossdeepCity_SpaceCenter_2F_EventScript_JamesMudkip
	end

MossdeepCity_SpaceCenter_2F_EventScript_JamesTreecko::
	multi_2_vs_2 TRAINER_MAY_LILYCOVE_TREECKO, MossdeepCity_SpaceCenter_2F_Text_JamesDefeat, TRAINER_TABITHA_MOSSDEEP, MossdeepCity_SpaceCenter_2F_Text_IvoryDefeat, PARTNER_SCARLET
	goto MossdeepCity_SpaceCenter_2F_EventScript_AfterMultiBattle

MossdeepCity_SpaceCenter_2F_EventScript_JamesTorchic::
	multi_2_vs_2 TRAINER_MAY_LILYCOVE_TORCHIC, MossdeepCity_SpaceCenter_2F_Text_JamesDefeat, TRAINER_TABITHA_MOSSDEEP, MossdeepCity_SpaceCenter_2F_Text_IvoryDefeat, PARTNER_SCARLET
	goto MossdeepCity_SpaceCenter_2F_EventScript_AfterMultiBattle

MossdeepCity_SpaceCenter_2F_EventScript_JamesMudkip::
	multi_2_vs_2 TRAINER_MAY_LILYCOVE_MUDKIP, MossdeepCity_SpaceCenter_2F_Text_JamesDefeat, TRAINER_TABITHA_MOSSDEEP, MossdeepCity_SpaceCenter_2F_Text_IvoryDefeat, PARTNER_SCARLET
	goto MossdeepCity_SpaceCenter_2F_EventScript_AfterMultiBattle

MossdeepCity_SpaceCenter_2F_EventScript_AfterMultiBattle::
	switch VAR_RESULT
	case 1, MossdeepCity_SpaceCenter_2F_EventScript_IvoryAndJamesDefeated
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut

@ SCARLET reaches into JAMES's head. For one moment he is himself again.
MossdeepCity_SpaceCenter_2F_EventScript_IvoryAndJamesDefeated::
	delay 20
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletReachesIn, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 2
	playse SE_M_MORNING_SUN
	special TurnRoomRed
	delay 60
	msgbox MossdeepCity_SpaceCenter_2F_Text_JamesRemembers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_JAMES, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	applymovement LOCALID_SPACE_CENTER_JAMES, Common_Movement_FacePlayer
	waitmovement 0
	delay 30
	msgbox MossdeepCity_SpaceCenter_2F_Text_JamesKnowsYou, MSGBOX_DEFAULT
	closemessage
	playse SE_M_CONFUSE_RAY
	special TurnRoomBack
	applymovement LOCALID_SPACE_CENTER_JAMES, MossdeepCity_SpaceCenter_2F_Movement_JamesShakes
	waitmovement 0
	delay 40
	msgbox MossdeepCity_SpaceCenter_2F_Text_IvoryWipesHim, MSGBOX_DEFAULT
	msgbox MossdeepCity_SpaceCenter_2F_Text_IvoryHeardTheStone, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	fadescreen FADE_TO_BLACK
	setvar VAR_MOSSDEEP_CITY_STATE, 3
	setvar VAR_MOSSDEEP_SPACE_CENTER_STATE, 3
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_1F_TEAM_MAGMA
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA
	setflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	removeobject LOCALID_SPACE_CENTER_GRUNT_6
	removeobject LOCALID_SPACE_CENTER_GRUNT_7
	removeobject LOCALID_SPACE_CENTER_GRUNT_5
	removeobject LOCALID_SPACE_CENTER_IVORY
	removeobject LOCALID_SPACE_CENTER_JAMES
	setobjectxy LOCALID_SPACE_CENTER_2F_SCIENTIST, 5, 6
	turnobject LOCALID_SPACE_CENTER_2F_SCIENTIST, DIR_SOUTH
	setobjectxy LOCALID_SPACE_CENTER_2F_GENTLEMAN, 11, 8
	turnobject LOCALID_SPACE_CENTER_2F_GENTLEMAN, DIR_NORTH
	setobjectxy LOCALID_SPACE_CENTER_2F_RICH_BOY, 6, 2
	turnobject LOCALID_SPACE_CENTER_2F_RICH_BOY, DIR_NORTH
	delay 40
	fadescreen FADE_FROM_BLACK
	fadeinbgm 2
	applymovement LOCALID_SPACE_CENTER_SCARLET, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletHeKnewYou, MSGBOX_DEFAULT
	msgbox MossdeepCity_SpaceCenter_2F_Text_ScarletShoalCave, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN
	removeobject LOCALID_SPACE_CENTER_SCARLET
	setflag FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_MAGMA_NOTE
	clearflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN
	setflag FLAG_HIDE_MOSSDEEP_CITY_SCOTT
	removeobject LOCALID_SPACE_CENTER_2F_SCIENTIST
	setobjectxyperm LOCALID_SPACE_CENTER_2F_SCIENTIST, 5, 6
	setobjectmovementtype LOCALID_SPACE_CENTER_2F_SCIENTIST, MOVEMENT_TYPE_WANDER_AROUND
	addobject LOCALID_SPACE_CENTER_2F_SCIENTIST
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MossdeepCity_SpaceCenter_2F_Movement_JamesShakes:
	walk_in_place_faster_left
	walk_in_place_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_right
	face_right
	step_end

MossdeepCity_SpaceCenter_2F_Text_MossdeepIdealForRockets:
	.string "WESTVILLE is perfect for rockets. The\n"
	.string "weather is always exactly the same.\p"
	.string "EXACTLY the same. Every day. At the\n"
	.string "same time.\l"
	.string "…Huh.$"

MossdeepCity_SpaceCenter_2F_Text_WhyWouldMagmaStealRocketFuel:
	.string "That pale man asked us to be quiet.\n"
	.string "He has such a soft, gentle voice.\p"
	.string "I've never been so scared in my life.$"

MossdeepCity_SpaceCenter_2F_Text_WouldveLikedToBeAstronaut:
	.string "I always wanted to go to space. They\n"
	.string "told me I was too old.\p"
	.string "Then space came to US! So who's\n"
	.string "laughing now?\l"
	.string "Not me. It's terrifying.$"

MossdeepCity_SpaceCenter_2F_Text_MagmaCantGetAwayWithThis:
	.string "He looked at my coffee cup, and it just\n"
	.string "floated up into the air.\p"
	.string "Then he said “Hush,” and it broke.$"

MossdeepCity_SpaceCenter_2F_Text_WishOrdinaryPeopleCouldGoIntoSpace:
	.string "I wish ordinary people could go to\n"
	.string "space, too.\l"
	.string "Not only the ones who can fly.$"

MossdeepCity_SpaceCenter_2F_Text_DoesMagmaWantToGoToSpace:
	.string "Is that boy with the metal arm okay?\p"
	.string "He hasn't blinked ONCE.$"

MossdeepCity_SpaceCenter_2F_Text_YoureOutnumberedTakeUsOn:
	.string "Three of us. One of you.\p"
	.string "You're going to fight us anyway?$"

MossdeepCity_SpaceCenter_2F_Text_GoodAnswer:
	.string "Smart. Go home and hide.\p"
	.string "HE likes it when they hide.$"

MossdeepCity_SpaceCenter_2F_Text_Grunt5Intro:
	.string "Then fight us. One…$"

MossdeepCity_SpaceCenter_2F_Text_Grunt5Defeat:
	.string "That was only one…$"

MossdeepCity_SpaceCenter_2F_Text_Grunt6Intro:
	.string "…two…$"

MossdeepCity_SpaceCenter_2F_Text_Grunt6Defeat:
	.string "That was only two…$"

MossdeepCity_SpaceCenter_2F_Text_Grunt7Intro:
	.string "…three.$"

MossdeepCity_SpaceCenter_2F_Text_Grunt7Defeat:
	.string "There is no four…$"

MossdeepCity_SpaceCenter_2F_Text_Grunt6PostBattle:
	.string "IVORY doesn't get angry. He gets quiet.\p"
	.string "He is very quiet right now.$"

MossdeepCity_SpaceCenter_2F_Text_Grunt7PostBattle:
	.string "You walked past three of us for one\n"
	.string "boy? What is he to you?$"

MossdeepCity_SpaceCenter_2F_Text_Grunt5PostBattle:
	.string "We can count higher. We just never\n"
	.string "needed to before.$"

MossdeepCity_SpaceCenter_2F_Text_IvoryHush:
	.string "IVORY: Hush, child. The dish is\n"
	.string "listening.$"

MossdeepCity_SpaceCenter_2F_Text_JamesDoesntBlink:
	.string "JAMES: … … …\p"
	.string "{NARRATOR}He looks right through you.$"

MossdeepCity_SpaceCenter_2F_Text_ScarletStayClose:
	.string "SCARLET: {PLAYER}. Good. Stay close\n"
	.string "to me.$"

MossdeepCity_SpaceCenter_2F_Text_IvoryLovelyShow:
	.string "IVORY: SCARLET, my dear. You kept a\n"
	.string "whole town busy for us. Such a lovely\l"
	.string "show.\p"
	.string "While they sang for you, we borrowed\n"
	.string "their great big dish.\p"
	.string "It can hear a stone dreaming. Isn't\n"
	.string "that wonderful?$"

MossdeepCity_SpaceCenter_2F_Text_ScarletGiveHimBack:
	.string "SCARLET: You used me. You used my boys.\n"
	.string "And now you're using him.\p"
	.string "Give him back.\p"
	.string "IVORY: Give who back? There is no boy\n"
	.string "here. There's only a hand.\p"
	.string "And a hand does as it's told.$"

MossdeepCity_SpaceCenter_2F_Text_WhosJames:
	.string "SCARLET: JAMES! Look who came for you!\n"
	.string "It's {PLAYER}! It's your best friend!\p"
	.string "JAMES: … … …\p"
	.string "People keep calling me that.$"

MossdeepCity_SpaceCenter_2F_Text_ScarletBreakHisGrip:
	.string "SCARLET: He's in there. I can feel him.\n"
	.string "But IVORY's holding on too tight.\p"
	.string "If we beat them both, I can get in.\p"
	.string "Two against two, {PLAYER}. Pick your\n"
	.string "three best POKéMON and tell me when.$"

MossdeepCity_SpaceCenter_2F_Text_ScarletAreYouReady:
	.string "SCARLET: You and me against IVORY and\n"
	.string "JAMES. Are you ready?$"

MossdeepCity_SpaceCenter_2F_Text_ScarletTakeYourTime:
	.string "SCARLET: Then get ready. I won't let\n"
	.string "them leave this room.$"

MossdeepCity_SpaceCenter_2F_Text_JamesDefeat:
	.string "… … {PLAYER}?$"

MossdeepCity_SpaceCenter_2F_Text_IvoryDefeat:
	.string "So much… noise…$"

MossdeepCity_SpaceCenter_2F_Text_ScarletReachesIn:
	.string "SCARLET: NOW!\p"
	.string "{NARRATOR}She puts her hand on JAMES's head.\n"
	.string "The whole room turns red.$"

MossdeepCity_SpaceCenter_2F_Text_JamesRemembers:
	.string "SCARLET: Come on. Come on, JAMES. Give\n"
	.string "me one thing. One thing that's yours.\p"
	.string "JAMES: There was… a backyard. We played\n"
	.string "HERO AND VILLAIN.\p"
	.string "{PLAYER} always made me be the villain.$"

MossdeepCity_SpaceCenter_2F_Text_JamesKnowsYou:
	.string "JAMES: {PLAYER}?\p"
	.string "{PLAYER}, I'm so sorry, I didn't want\n"
	.string "to do any of it, I tried to st…$"

MossdeepCity_SpaceCenter_2F_Text_IvoryWipesHim:
	.string "IVORY: Hush.\p"
	.string "JAMES's eyes go empty.$"

MossdeepCity_SpaceCenter_2F_Text_IvoryHeardTheStone:
	.string "IVORY: You're loud, child. But you're\n"
	.string "late. We've already heard it.\p"
	.string "One of the stones sleeps under the\n"
	.string "ice, in SHOAL CAVE.\p"
	.string "HE will be so pleased with us.\p"
	.string "Come along, soldier.$"

MossdeepCity_SpaceCenter_2F_Text_ScarletHeKnewYou:
	.string "SCARLET: They're gone.\p"
	.string "… … …\p"
	.string "He knew you, {PLAYER}. IVORY built\n"
	.string "a wall in his head, and for one moment\l"
	.string "you were on the other side of it.\p"
	.string "There's a crack in that wall now.\n"
	.string "Cracks grow.$"

MossdeepCity_SpaceCenter_2F_Text_ScarletShoalCave:
	.string "SCARLET: SHOAL CAVE is north of town, on\n"
	.string "ROUTE 125. The sea fills it up for half\l"
	.string "of every day.\p"
	.string "Not today. I'll hold the tide back for\n"
	.string "as long as you need.\p"
	.string "That's the MIND REGISTONE in there. My\n"
	.string "husband used to dream about it.\p"
	.string "Don't let IVORY have it. And come see\n"
	.string "me at home after. It's the house on the\l"
	.string "west side of town.$"
