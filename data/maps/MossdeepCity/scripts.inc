MossdeepCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_OnFrame
	.byte 0

MossdeepCity_OnFrame:
	map_script_2 VAR_TEMP_5, 1, Victor_EventScript_Grey
	map_script_2 VAR_WESTVILLE_STATE, 0, MossdeepCity_EventScript_ShowBegins
	.2byte 0

@ The colors drain away and a sitcom opening starts playing out of nowhere
MossdeepCity_EventScript_ShowBegins::
	lockall
	setvar VAR_WESTVILLE_STATE, 1
	delay 40
	msgbox MossdeepCity_Text_ShowTheme, MSGBOX_DEFAULT
	closemessage
	playse SE_APPLAUSE
	delay 100
	msgbox MossdeepCity_Text_ShowApplause, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_OnTransition:
	call SusGuy_EventScript_SetUp
	call Victor_EventScript_SetUpWest
	call Kaiser_EventScript_SetUpWest
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_1
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_2
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_3
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_4
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	end

MossdeepCity_EventScript_PokefanF::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_PokefanFInColor
	msgbox MossdeepCity_Text_CasseroleShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PokefanFInColor::
	msgbox MossdeepCity_Text_CasseroleInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_Sailor::
	lock
	faceplayer
	goto_if_ge VAR_MOSSDEEP_CITY_STATE, 3, MossdeepCity_EventScript_SailorMagmaGone
	goto_if_set FLAG_RECEIVED_HM_DIVE, MossdeepCity_EventScript_SailorMagmaGone
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_SailorAwake
	msgbox MossdeepCity_Text_SailorShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_SailorAwake::
	msgbox MossdeepCity_Text_SailorAwake, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_SailorMagmaGone::
	msgbox MossdeepCity_Text_FeelReliefOnLand, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_NinjaBoy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_NinjaBoyInColor
	msgbox MossdeepCity_Text_TwinsShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_NinjaBoyInColor::
	msgbox MossdeepCity_Text_TwinsInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_ExpertMInColor
	msgbox MossdeepCity_Text_ExpertShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_ExpertMInColor::
	msgbox MossdeepCity_Text_ExpertInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_GirlInColor
	msgbox MossdeepCity_Text_FlowersShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_GirlInColor::
	msgbox MossdeepCity_Text_FlowersInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_WomanInColor
	msgbox MossdeepCity_Text_LuckyRockShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WomanInColor::
	msgbox MossdeepCity_Text_LuckyRockInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WhiteRock::
	msgbox MossdeepCity_Text_ItsAWhiteRock, MSGBOX_SIGN
	end

MossdeepCity_EventScript_GymSign::
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_GymSignInColor
	msgbox MossdeepCity_Text_GymSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_GymSignInColor::
	msgbox MossdeepCity_Text_GymSignInColor, MSGBOX_SIGN
	end

MossdeepCity_EventScript_CitySign::
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_CitySignInColor
	msgbox MossdeepCity_Text_CitySign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_CitySignInColor::
	msgbox MossdeepCity_Text_CitySignInColor, MSGBOX_SIGN
	end

MossdeepCity_EventScript_SpaceCenterSign::
	msgbox MossdeepCity_Text_SpaceCenterSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_VisitedMossdeep::
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setvar VAR_TEMP_1, 1
	end

MossdeepCity_EventScript_TeamMagmaEnterSpaceCenter::
	lockall
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_Delay48
	waitmovement 0
	getplayerxy VAR_0x8004, VAR_0x8005
	special SpawnCameraObject
	call_if_eq VAR_0x8005, 21, MossdeepCity_EventScript_LookDown5
	call_if_eq VAR_0x8005, 22, MossdeepCity_EventScript_LookDown4
	call_if_eq VAR_0x8005, 23, MossdeepCity_EventScript_LookDown3
	call_if_eq VAR_0x8005, 24, MossdeepCity_EventScript_LookDown2
	msgbox MossdeepCity_Text_IvoryNoMoreShows, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_WESTVILLE_IVORY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox MossdeepCity_Text_IvoryBoyDoesAsTold, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_WESTVILLE_JAMES, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 60
	msgbox MossdeepCity_Text_IvoryItsNobody, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MOSSDEEP_GRUNT_1, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_2, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_3, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_4, MossdeepCity_Movement_GruntFaceSpaceCenter
	waitmovement 0
	applymovement LOCALID_WESTVILLE_IVORY, MossdeepCity_Movement_IvoryEnterSpaceCenter
	applymovement LOCALID_WESTVILLE_JAMES, MossdeepCity_Movement_JamesEnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_1, MossdeepCity_Movement_Grunt1EnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_2, MossdeepCity_Movement_Grunt2EnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_3, MossdeepCity_Movement_Grunt3EnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_4, MossdeepCity_Movement_Grunt4EnterSpaceCenter
	waitmovement 0
	removeobject LOCALID_WESTVILLE_IVORY
	removeobject LOCALID_WESTVILLE_JAMES
	removeobject LOCALID_MOSSDEEP_GRUNT_1
	removeobject LOCALID_MOSSDEEP_GRUNT_2
	removeobject LOCALID_MOSSDEEP_GRUNT_3
	removeobject LOCALID_MOSSDEEP_GRUNT_4
	delay 30
	call_if_eq VAR_0x8005, 21, MossdeepCity_EventScript_LookUp5
	call_if_eq VAR_0x8005, 22, MossdeepCity_EventScript_LookUp4
	call_if_eq VAR_0x8005, 23, MossdeepCity_EventScript_LookUp3
	call_if_eq VAR_0x8005, 24, MossdeepCity_EventScript_LookUp2
	special RemoveCameraObject
	setvar VAR_MOSSDEEP_CITY_STATE, 2
	setflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	releaseall
	end

@ The camera moves down to them, so the message box does not cover them
MossdeepCity_EventScript_LookDown5::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraDown5
	waitmovement 0
	return

MossdeepCity_EventScript_LookDown4::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraDown4
	waitmovement 0
	return

MossdeepCity_EventScript_LookDown3::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraDown3
	waitmovement 0
	return

MossdeepCity_EventScript_LookDown2::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraDown2
	waitmovement 0
	return

MossdeepCity_EventScript_LookUp5::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraUp5
	waitmovement 0
	return

MossdeepCity_EventScript_LookUp4::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraUp4
	waitmovement 0
	return

MossdeepCity_EventScript_LookUp3::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraUp3
	waitmovement 0
	return

MossdeepCity_EventScript_LookUp2::
	applymovement LOCALID_CAMERA, MossdeepCity_Movement_CameraUp2
	waitmovement 0
	return

MossdeepCity_Movement_CameraDown5:
	walk_down
MossdeepCity_Movement_CameraDown4:
	walk_down
MossdeepCity_Movement_CameraDown3:
	walk_down
MossdeepCity_Movement_CameraDown2:
	walk_down
	walk_down
	step_end

MossdeepCity_Movement_CameraUp5:
	walk_up
MossdeepCity_Movement_CameraUp4:
	walk_up
MossdeepCity_Movement_CameraUp3:
	walk_up
MossdeepCity_Movement_CameraUp2:
	walk_up
	walk_up
	step_end

MossdeepCity_Movement_GruntFaceSpaceCenter:
	face_right
	delay_16
	delay_16
	delay_16
	step_end

MossdeepCity_Movement_IvoryEnterSpaceCenter:
	walk_down
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_JamesEnterSpaceCenter:
	walk_down
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt1EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt2EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt3EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt4EnterSpaceCenter:
	delay_16
	delay_8
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_EventScript_Man::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_ManInColor
	msgbox MossdeepCity_Text_SwimmerShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_ManInColor::
	msgbox MossdeepCity_Text_SwimmerInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_KingsRockBoy::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_KINGS_ROCK, MossdeepCity_EventScript_ReceivedKingsRock
	msgbox MossdeepCity_Text_WantKingsRockStevenGaveMe, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_EventScript_DeclineKingsRock
	msgbox MossdeepCity_Text_YouCanKeepIt, MSGBOX_DEFAULT
	giveitem ITEM_KINGS_ROCK
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_KINGS_ROCK
	release
	end

MossdeepCity_EventScript_ReceivedKingsRock::
	msgbox MossdeepCity_Text_StevensHouseOverThere, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_DeclineKingsRock::
	msgbox MossdeepCity_Text_WhatToDoWithWeirdRock, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_BlackBelt::
	lock
	faceplayer
	goto_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_BlackBeltInColor
	msgbox MossdeepCity_Text_BlackBeltShow, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_BlackBeltInColor::
	msgbox MossdeepCity_Text_BlackBeltInColor, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_Scott::
	lock
	faceplayer
	call_if_unset FLAG_BADGE07_GET, MossdeepCity_EventScript_ScottInTheShow
	call_if_set FLAG_BADGE07_GET, MossdeepCity_EventScript_ScottInColor
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, MossdeepCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MossdeepCity_EventScript_ScottExitEast
	addvar VAR_SCOTT_STATE, 1
	removeobject LOCALID_MOSSDEEP_SCOTT
	release
	end

MossdeepCity_EventScript_ScottInTheShow::
	msgbox MossdeepCity_Text_ScottSomethingWrongWithTown, MSGBOX_DEFAULT
	return

MossdeepCity_EventScript_ScottInColor::
	msgbox MossdeepCity_Text_ScottInColor, MSGBOX_DEFAULT
	return

MossdeepCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MossdeepCity_Movement_PlayerWatchScottExit
	applymovement LOCALID_MOSSDEEP_SCOTT, MossdeepCity_Movement_ScottExitNorth
	waitmovement 0
	return

MossdeepCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MossdeepCity_Movement_PlayerWatchScottExit
	applymovement LOCALID_MOSSDEEP_SCOTT, MossdeepCity_Movement_ScottExitEast
	waitmovement 0
	return

MossdeepCity_Movement_PlayerWatchScottExit:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MossdeepCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MossdeepCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MossdeepCity_Text_WantKingsRockStevenGaveMe:
	.string "I'm the boy who holds the rock! That's\n"
	.string "my whole part!\p"
	.string "I think it's called a KING'S ROCK.\n"
	.string "Do you want it?$"

MossdeepCity_Text_YouCanKeepIt:
	.string "Really? Then you can be the one who\n"
	.string "holds the rock now.\p"
	.string "Hold it like you mean it!$"

MossdeepCity_Text_StevensHouseOverThere:
	.string "SCARLET's house is right over there!\p"
	.string "Sometimes her curtains wave at me.$"

MossdeepCity_Text_WhatToDoWithWeirdRock:
	.string "Then I'll keep on holding it. Somebody\n"
	.string "has to!$"

MossdeepCity_Text_FeelReliefOnLand:
	.string "You chased them all out? You've got\n"
	.string "sea legs AND guts, kid!\p"
	.string "The sea's blue again. I could look at it\n"
	.string "all day.\p"
	.string "I'm a SAILOR, so I suppose I will.$"

MossdeepCity_Text_ItsAWhiteRock:
	.string "It's a white rock.$"

MossdeepCity_Text_GymSign:
	.string "DO NOT ENTER!\p"
	.string "SCARLET's HIDEOUT\n"
	.string "LEADER: SCARLET\p"
	.string "“Filmed in front of a live audience!”$"

MossdeepCity_Text_CitySign:
	.string "WESTVILLE\n"
	.string "“Home is where you make it up!”$"

MossdeepCity_Text_SpaceCenterSign:
	.string "WESTVILLE SPACE CENTER\n"
	.string "“The closest place to space.”$"

MossdeepCity_Text_ScottSomethingWrongWithTown:
	.string "SCOTT: Psst! {PLAYER}! Act natural!\p"
	.string "I came to see the LEADER, and nobody\n"
	.string "here will break character!\p"
	.string "A lady handed me a casserole. The dish\n"
	.string "was EMPTY, {PLAYER}!\p"
	.string "…\p"
	.string "Somebody's laughing. Can you hear\n"
	.string "that?\p"
	.string "I'm getting out of here while I still\n"
	.string "have my colors!$"

MossdeepCity_Text_FlowersShow:
	.string "I just love the flowers here!\p"
	.string "They're gray, and gray, and this one is\n"
	.string "my very favorite.\p"
	.string "It's gray.$"

MossdeepCity_Text_FlowersInColor:
	.string "RED! And YELLOW! And look at this one,\n"
	.string "it's PINK!\p"
	.string "I'm never going inside again!$"

MossdeepCity_Text_TwinsShow:
	.string "Golly! TOMMY and BILLY are the fastest\n"
	.string "kids in the whole neighborhood!\p"
	.string "They were babies yesterday.$"

MossdeepCity_Text_TwinsInColor:
	.string "TOMMY and BILLY are still here! I was\n"
	.string "scared they were only in the show.\p"
	.string "We're going to race on the beach!\n"
	.string "TOMMY says he'll run backwards.$"

MossdeepCity_Text_ExpertShow:
	.string "I've lived here for forty years, kid!\p"
	.string "Or was it since Tuesday?$"

MossdeepCity_Text_ExpertInColor:
	.string "It felt like forty years. The calendar\n"
	.string "says it was six weeks.\p"
	.string "I have a LOT of mail to read.$"

MossdeepCity_Text_SwimmerShow:
	.string "I tried to swim out of here once.\p"
	.string "I got as far as the rocks. Then I was\n"
	.string "walking in through my own front door.\p"
	.string "“Honey, I'm home!” I said.\p"
	.string "I'm not even married.$"

MossdeepCity_Text_SwimmerInColor:
	.string "Look at that water! It goes on and on,\n"
	.string "and it doesn't lead back to my house!\p"
	.string "I could swim all the way to EISEN CITY!\p"
	.string "I won't. But I COULD!$"

MossdeepCity_Text_LuckyRockShow:
	.string "This is the SPACE CENTER's lucky rock.\p"
	.string "It's white. I'm almost sure it has\n"
	.string "always been white.$"

MossdeepCity_Text_LuckyRockInColor:
	.string "The colors came back, so I ran right\n"
	.string "over here to see the lucky rock!\p"
	.string "It's still white.\p"
	.string "It really was just a white rock.$"

MossdeepCity_Text_BlackBeltShow:
	.string "What a lovely day! It's always such\n"
	.string "a lovely day in WESTVILLE!\p"
	.string "It hasn't rained since the very first\n"
	.string "episode.$"

MossdeepCity_Text_BlackBeltInColor:
	.string "Ahh… Real waves. Real wind. I think\n"
	.string "I'm getting a real sunburn.\p"
	.string "You're off to EISEN CITY next? They\n"
	.string "say its LEADER bends metal without\l"
	.string "touching it.\p"
	.string "They also say you should never, ever\n"
	.string "bring up his daughter.$"

MossdeepCity_Text_ShowTheme:
	.string "“There's a town by the sea where the\n"
	.string "neighbors all wave…”\p"
	.string "“…where the lawns are all trimmed and\n"
	.string "the children behave!”\p"
	.string "“If you're lost, if you're lonely, if\n"
	.string "you've nowhere to be…”\p"
	.string "“…come on home to WESTVILLE!\n"
	.string "Come on home with me!”$"

MossdeepCity_Text_ShowApplause:
	.string "Somewhere, a big crowd claps.\p"
	.string "There is no crowd.$"

MossdeepCity_Text_SailorShow:
	.string "Ahoy there, neighbor! Nothing ever goes\n"
	.string "wrong in WESTVILLE!\p"
	.string "…\p"
	.string "Say, have you seen a ship? I think\n"
	.string "I came here on a ship.$"

MossdeepCity_Text_SailorAwake:
	.string "My ship! It's BLUE! I forgot my own\n"
	.string "ship was blue!\p"
	.string "Listen, kid. While we were all stuck in\n"
	.string "that show, black cloaks marched right\l"
	.string "into the SPACE CENTER.\p"
	.string "And we WAVED at them!$"

MossdeepCity_Text_CasseroleShow:
	.string "Why, hello, dear! Welcome to the\n"
	.string "neighborhood! Did you bring\l"
	.string "a casserole?\p"
	.string "Everybody brings a casserole.\p"
	.string "Everybody. Every day. The very same\n"
	.string "casserole.$"

MossdeepCity_Text_CasseroleInColor:
	.string "I heard every word I said, dear. I just\n"
	.string "couldn't stop saying them.\p"
	.string "My cheeks hurt from all that smiling.\p"
	.string "And I never want to see another\n"
	.string "casserole.$"

MossdeepCity_Text_GymSignInColor:
	.string "SCARLET's HIDEOUT\n"
	.string "LEADER: SCARLET\p"
	.string "“The mother who dreamed up a town!”$"

MossdeepCity_Text_CitySignInColor:
	.string "WESTVILLE\n"
	.string "“Home is where you make it!”\p"
	.string "Somebody painted over the last word.$"

MossdeepCity_Text_ScottInColor:
	.string "SCOTT: {PLAYER}! That was YOU?\p"
	.string "I only came to see the LEADER. Next\n"
	.string "thing I know, I'm the funny uncle!\p"
	.string "I had a catchphrase!\p"
	.string "I don't want to talk about it.$"

MossdeepCity_Text_IvoryNoMoreShows:
	.string "???: Quiet now, all of you. The town is\n"
	.string "waking up. There will be no more shows.\p"
	.string "The great dish has nearly found it.\n"
	.string "One more stone for HIM.$"

MossdeepCity_Text_IvoryBoyDoesAsTold:
	.string "???: And our soldier will do as he is told.\p"
	.string "Won't you?$"

MossdeepCity_Text_IvoryItsNobody:
	.string "JAMES: … … …\p"
	.string "???: What is it? What are you looking\n"
	.string "at?\p"
	.string "…Ah. That's nobody.\p"
	.string "Say it for me. It's nobody.\p"
	.string "JAMES: …It's nobody.\p"
	.string "???: Good boy.$"

@ Registones: people in the redrawn town
Westville_EventScript_Umpire::
	goto_if_set FLAG_BADGE07_GET, Westville_EventScript_UmpireAfter
	msgbox Westville_Text_Umpire, MSGBOX_NPC
	end

Westville_EventScript_UmpireAfter::
	msgbox Westville_Text_UmpireAfter, MSGBOX_NPC
	end

Westville_Text_Umpire:
	.string "Every game here ends the same way.\p"
	.string "The little guy hits a home run in the\n"
	.string "last inning, and everybody hugs.\p"
	.string "Nobody ever remembers the score.$"

Westville_Text_UmpireAfter:
	.string "We played a real game today. We lost\n"
	.string "twelve to nothing!\p"
	.string "Best day of my life!$"

Westville_EventScript_Diner::
	goto_if_set FLAG_BADGE07_GET, Westville_EventScript_DinerAfter
	msgbox Westville_Text_Diner, MSGBOX_NPC
	end

Westville_EventScript_DinerAfter::
	msgbox Westville_Text_DinerAfter, MSGBOX_NPC
	end

Westville_Text_Diner:
	.string "Welcome to the diner, sugar! Would you\n"
	.string "like the usual?\p"
	.string "Everybody has the usual. I don't know\n"
	.string "what's in it. The plate is empty.$"

Westville_Text_DinerAfter:
	.string "We finally have a menu! And food! That\n"
	.string "is a big step for a diner.\p"
	.string "I'm still going to call you sugar.$"

Westville_EventScript_Lawn::
	goto_if_set FLAG_BADGE07_GET, Westville_EventScript_LawnAfter
	msgbox Westville_Text_Lawn, MSGBOX_NPC
	end

Westville_EventScript_LawnAfter::
	msgbox Westville_Text_LawnAfter, MSGBOX_NPC
	end

Westville_Text_Lawn:
	.string "Morning, neighbor! Lovely house, isn't\n"
	.string "it? I live here!\p"
	.string "…Don't walk around the back.\p"
	.string "There isn't a back.$"

Westville_Text_LawnAfter:
	.string "My house has a back now! And a garden!\n"
	.string "And a very big water bill!$"

Westville_EventScript_Extra::
	goto_if_set FLAG_BADGE07_GET, Westville_EventScript_ExtraAfter
	msgbox Westville_Text_Extra, MSGBOX_NPC
	end

Westville_EventScript_ExtraAfter::
	msgbox Westville_Text_ExtraAfter, MSGBOX_NPC
	end

Westville_Text_Extra:
	.string "Shh! We're only in the background.\p"
	.string "If I walk past that house one more time,\n"
	.string "I might get a name.$"

Westville_Text_ExtraAfter:
	.string "The lights and the cameras were gone\n"
	.string "when I woke up. So was the front door.\p"
	.string "My name is DOTTIE, by the way. I had\n"
	.string "one the whole time.$"

