LavaridgeTown_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, LavaridgeTown_OnWarp
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavaridgeTown_OnFrame
	.byte 0

LavaridgeTown_OnTransition:
	call Leader_EventScript_SetUpGreen
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	call LokiQuest_EventScript_PlaceOldWoman
	call Abyss_EventScript_Frisco_SetUp
	call_if_set FLAG_WHITEOUT_TO_LAVARIDGE, LavaridgeTown_EventScript_ClearLavaridgeWhiteOut
	call_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, LavaridgeTown_EventScript_ShowMtChimneyTrainers
	call Common_EventScript_SetupRivalGfxId
	call Common_EventScript_SetupRivalOnBikeGfxId
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_CheckSetRivalPos
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_HideMapNamePopup
	end

LavaridgeTown_EventScript_ClearLavaridgeWhiteOut::
	clearflag FLAG_WHITEOUT_TO_LAVARIDGE
	return

LavaridgeTown_EventScript_CheckSetRivalPos::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 9, LavaridgeTown_EventScript_SetRivalPos
	return

LavaridgeTown_EventScript_SetRivalPos::
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL, 11, 9
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL_ON_BIKE, 9, 8
	setobjectmovementtype LOCALID_LAVARIDGE_RIVAL_ON_BIKE, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_HIDE_LAVARIDGE_TOWN_RIVAL
	return

LavaridgeTown_EventScript_ShowMtChimneyTrainers::
	clearflag FLAG_HIDE_MT_CHIMNEY_TRAINERS
	return

LavaridgeTown_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

LavaridgeTown_OnFrame:
	map_script_2 VAR_TEMP_C, 1, LavaridgeTown_EventScript_GrowBack
	map_script_2 VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_RivalGiveGoGoggles
	.2byte 0

LavaridgeTown_EventScript_RivalGiveGoGoggles::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalNoticePlayer
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExitHerbShop
	delay 20
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_PlayBrendanMusic
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer2
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	end

LavaridgeTown_EventScript_MayGiveGoGoggles::
	msgbox LavaridgeTown_Text_MayNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_MayExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_BrendanGiveGoGoggles::
	msgbox LavaridgeTown_Text_BrendanNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_RivalExit::
	closemessage
	removeobject LOCALID_LAVARIDGE_RIVAL
	addobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	delay 30
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit2
	removeobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	setvar VAR_LAVARIDGE_TOWN_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LavaridgeTown_EventScript_PlayMayMusic::
	playbgm MUS_RS_JAMES, TRUE
	return

LavaridgeTown_EventScript_PlayBrendanMusic::
	playbgm MUS_RS_JAMES, TRUE
	return

LavaridgeTown_EventScript_RivalNoticePlayer::
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExitHerbShop::
	opendoor 12, 15
	waitdooranim
	addobject LOCALID_LAVARIDGE_RIVAL
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalExitHerbShop
	waitmovement 0
	closedoor 12, 15
	waitdooranim
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer1::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer2::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer2
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit1::
	applymovement LOCALID_PLAYER, LavaridgeTown_Movement_PlayerWatchRivalExit
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit2::
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit2
	waitmovement 0
	return

LavaridgeTown_Movement_RivalExit2:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

LavaridgeTown_Movement_PlayerWatchRivalExit:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LavaridgeTown_Movement_RivalExit1:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

LavaridgeTown_Movement_RivalApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

LavaridgeTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	walk_up
	step_end

LavaridgeTown_Movement_RivalExitHerbShop:
	walk_down
	step_end

LavaridgeTown_EventScript_HotSpringsTrigger::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_SOUTH, LavaridgeTown_EventScript_EnteredHotSprings
	end

LavaridgeTown_EventScript_EnteredHotSprings::
	incrementgamestat GAME_STAT_ENTERED_HOT_SPRINGS
	end

LavaridgeTown_EventScript_ExpertM::
	msgbox LavaridgeTown_Text_HotSpringsNeverRunDry, MSGBOX_NPC
	end

LavaridgeTown_EventScript_OldMan::
	goto_if_ge VAR_ABYSS_ACT, 1, Abyss_EventScript_Frisco_Old
	msgbox LavaridgeTown_Text_PokemonNippedBackside, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_Twin::
	goto_if_ge VAR_ABYSS_ACT, 1, Abyss_EventScript_Frisco_Twin
	msgbox LavaridgeTown_Text_BatheInHotSpringsEveryDay, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman1::
	msgbox LavaridgeTown_Text_IfPokemonInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman2::
	goto_if_unset FLAG_TEMP_15, LokiQuest_EventScript_RealOldWoman
	msgbox LavaridgeTown_Text_HotSpringsClaims, MSGBOX_NPC
	end

LavaridgeTown_EventScript_ExpertF::
	msgbox LavaridgeTown_Text_OhYouLikeHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_EggWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LAVARIDGE_EGG, LavaridgeTown_EventScript_ReceivedEgg
	msgbox LavaridgeTown_Text_HaveEggWillYouTakeIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_DeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_EventScript_NoRoomForEgg
	msgbox LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_LAVARIDGE_EGG
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_WYNAUT
	release
	end

LavaridgeTown_EventScript_ReceivedEgg::
	msgbox LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NoRoomForEgg::
	msgbox LavaridgeTown_Text_NoRoomForThisEgg, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_DeclineEgg::
	msgbox LavaridgeTown_Text_AsYouWishThen, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TownSign::
	msgbox LavaridgeTown_Text_TownSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_GymSign::
	msgbox LavaridgeTown_Text_GymSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HerbShopSign::
	msgbox LavaridgeTown_Text_HerbShopSign, MSGBOX_SIGN
	end

LavaridgeTown_Text_MayNiceBadgesTakeThis:
	.string "JAMES: {PLAYER}{KUN}! Long time no see!\p"
	.string "Oh? While I visited the hot springs, you\n"
	.string "got the TROPHY of FRISCO SPRINGS.\p"
	.string "You must have collected\n"
	.string "good POKéMON…\l"
	.string "No, I believe you raised some.\p"
	.string "I guess it would be okay for you to\n"
	.string "have this.$"

LavaridgeTown_Text_MayExplainGoGogglesChallengeDad:
	.string "JAMES: With those GO-GOGGLES, you'll\n"
	.string "have no trouble getting through the\l"
	.string "desert near ROUTE 111.\p"
	.string "But, wow, {PLAYER}{KUN}… You're really going\n"
	.string "after the whole BLACKLIST…\p"
	.string "You're trying hard because you don't\n"
	.string "want to lose to me, I bet!\p"
	.string "I'm going to go and challenge DR. OTTO\n"
	.string "in OCTAVIA. Wish me luck.\p"
	.string "See you again!$"

LavaridgeTown_Text_BrendanNiceBadgesTakeThis:
	.string "JAMES: {PLAYER}, hey, it's been a while.\n"
	.string "How's it going?\p"
	.string "Hmm…\n"
	.string "That's a decent collection of TROPHIES.\p"
	.string "All right, then.\n"
	.string "You may as well have this.$"

LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad:
	.string "JAMES: Keep those with you if you're\n"
	.string "going into the desert near\l"
	.string "ROUTE 111.\p"
	.string "There are POKéMON out there you\n"
	.string "won't find anywhere else.\p"
	.string "As for me… I'm going to challenge DR.\n"
	.string "OTTO, the LEADER of OCTAVIA.\p"
	.string "People say he's gotten strange\n"
	.string "lately. I'll let you know.\p"
	.string "See you around!$"

LavaridgeTown_Text_HaveEggWillYouTakeIt:
	.string "I have here an EGG.\p"
	.string "I'd hoped to hatch it by covering it in\n"
	.string "hot sand by the hot springs.\l"
	.string "But that doesn't seem to be enough…\p"
	.string "I've heard it would be best if it were\n"
	.string "kept together with POKéMON and\l"
	.string "carried about.\p"
	.string "You are a TRAINER, yes?\n"
	.string "And your POKéMON radiate vitality.\p"
	.string "So, what say you?\n"
	.string "Will you take this EGG to hatch?$"

LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg:
	.string "Good! I hope you'll walk plenty with\n"
	.string "this here EGG!$"

LavaridgeTown_Text_ReceivedTheEgg:
	.string "{PLAYER} received the EGG.$"

LavaridgeTown_Text_NoRoomForThisEgg:
	.string "Oh? You've too many POKéMON.\n"
	.string "There's no room for this EGG…$"

LavaridgeTown_Text_AsYouWishThen:
	.string "As you wish, then…\p"
	.string "If you have a change of heart about\n"
	.string "hatching this EGG, I will be here.$"

LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare:
	.string "Every so often, an EGG will be found at\n"
	.string "the POKéMON DAY CARE.\p"
	.string "Or at least that's how the rumor goes.$"

LavaridgeTown_Text_HotSpringsNeverRunDry:
	.string "No matter how much we take, the hot\n"
	.string "springs never run dry.\p"
	.string "It's the volcano that heats the water.\n"
	.string "Lately it's been a bit warmer than I'd\l"
	.string "like.$"

LavaridgeTown_Text_PokemonNippedBackside:
	.string "Being buried in this hot sand is…\n"
	.string "Sigh…\p"
	.string "So warm and heavenly…\p"
	.string "Eh? Gyaah! Ouch!\p"
	.string "A POKéMON nipped my backside!$"

LavaridgeTown_Text_OhYouLikeHotSprings:
	.string "Oh, you like hot springs, do you?\n"
	.string "You're young, but you've got the\l"
	.string "shoulders of somebody carrying a lot.\p"
	.string "Get in. It can wait ten minutes.$"

LavaridgeTown_Text_BatheInHotSpringsEveryDay:
	.string "I bathe in the hot springs every day.\p"
	.string "EDDY says he's never seen me before.\n"
	.string "Then he says “We like her.” Weird.$"

LavaridgeTown_Text_IfPokemonInHotSprings:
	.string "One time that EDDY fellow got into the\n"
	.string "hot spring.\p"
	.string "The water turned black, and it said\n"
	.string "“aaaah” all by itself.\l"
	.string "We changed the water. Twice.$"

LavaridgeTown_Text_HotSpringsClaims:
	.string "They say these springs cure sore\n"
	.string "muscles, broken hearts and bad dreams.\p"
	.string "I've had the same dream for a week. A\n"
	.string "hand, and six lights.\l"
	.string "So I'm staying in a bit longer.$"

LavaridgeTown_Text_TownSign:
	.string "FRISCO SPRINGS\p"
	.string "“Hot springs, hot news, and one\n"
	.string "very strange LEADER.”$"

LavaridgeTown_Text_GymSign:
	.string "DO NOT ENTER!\p"
	.string "EDDY's LAIR\n"
	.string "LEADER: EDDY\l"
	.string "“We are not done!”$"

LavaridgeTown_Text_HerbShopSign:
	.string "POKéMON HERB SHOP\n"
	.string "“Bitter taste--better cure!”$"

@ Registones: DR. PIMM (scripts/missions/pimm)
LavaridgeTown_OnWarp:
	map_script_2 VAR_TEMP_C, 0, LavaridgeTown_EventScript_ArriveSmall
	.2byte 0

LavaridgeTown_EventScript_ArriveSmall::
	specialvar VAR_RESULT, DidPlayerLeavePimmsLab
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setvar VAR_TEMP_C, 1
	setvar VAR_0x8004, LOCALID_PLAYER
	setvar VAR_0x8005, 24
	special SetPersonSize
	return

LavaridgeTown_EventScript_GrowBack::
	lockall
	setvar VAR_TEMP_C, 2
	delay 20
	playse SE_M_MINIMIZE
	setvar VAR_0x8004, LOCALID_PLAYER
	setvar VAR_0x8005, 24
	setvar VAR_0x8006, 256
	setvar VAR_0x8007, 48
	special ChangePersonSize
	waitstate
	releaseall
	end

LavaridgeTown_EventScript_TinyHouse::
	lockall
	msgbox LavaridgeTown_Text_TinyHouse, MSGBOX_DEFAULT
	goto_if_unset FLAG_BADGE04_GET, LavaridgeTown_EventScript_TinyClosed
	checkitem ITEM_PYM_PARTICLES
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_TinyAgain
	msgbox LavaridgeTown_Text_TinyHello, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_TinyNo
	goto LavaridgeTown_EventScript_ShrinkAndEnter

LavaridgeTown_EventScript_TinyAgain::
	msgbox LavaridgeTown_Text_TinyUse, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_TinyLeave
LavaridgeTown_EventScript_ShrinkAndEnter::
	closemessage
	playse SE_M_MINIMIZE
	setvar VAR_0x8004, LOCALID_PLAYER
	setvar VAR_0x8005, 256
	setvar VAR_0x8006, 24
	setvar VAR_0x8007, 56
	special ChangePersonSize
	waitstate
	delay 20
	playse SE_DOOR
	warpsilent MAP_FRISCO_SPRINGS_PIMM_LAB, 7, 10
	waitstate
	releaseall
	end

LavaridgeTown_EventScript_TinyClosed::
	msgbox LavaridgeTown_Text_TinyClosed, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_EventScript_TinyNo::
	msgbox LavaridgeTown_Text_TinyNo, MSGBOX_DEFAULT
LavaridgeTown_EventScript_TinyLeave::
	closemessage
	releaseall
	end

LavaridgeTown_Text_TinyHouse:
	.string "It's a house no bigger than a shoe.\n"
	.string "There's smoke coming from the chimney.$"

LavaridgeTown_Text_TinyClosed:
	.string "The door opens, and somebody the size\n"
	.string "of a peanut shakes a fist at you.\p"
	.string "DR. PIMM: We're CLOSED! And mind those\n"
	.string "FEET!\p"
	.string "{NARRATOR}The door slams. It makes a very small\n"
	.string "sound.$"

LavaridgeTown_Text_TinyHello:
	.string "The door opens, and somebody the size\n"
	.string "of a peanut looks all the way up at you.\p"
	.string "DR. PIMM: You're blocking my sun!\p"
	.string "Wait. Is that EDDY's goo? Then you're\n"
	.string "not a salesman. You can fight.\p"
	.string "I need somebody who can fight. I also\n"
	.string "need somebody a lot SHORTER. Hold\l"
	.string "still?$"

LavaridgeTown_Text_TinyNo:
	.string "DR. PIMM: Then get out of the light!$"

LavaridgeTown_Text_TinyUse:
	.string "Use the red PIMM PARTICLES and go in?$"

@ Registones: people in the redrawn town
FriscoTown_EventScript_Conductor::
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, FriscoTown_EventScript_ConductorAfter
	msgbox FriscoTown_Text_Conductor, MSGBOX_NPC
	end

FriscoTown_EventScript_ConductorAfter::
	msgbox FriscoTown_Text_ConductorAfter, MSGBOX_NPC
	end

FriscoTown_Text_Conductor:
	.string "The cable car's shut. Black goo in the\n"
	.string "brakes, black goo in the bell.\p"
	.string "I rang it this morning. It rang BACK.$"

FriscoTown_Text_ConductorAfter:
	.string "All clean! Hop on, hop on!\p"
	.string "…She doesn't go anywhere, mind you.\n"
	.string "But she rings beautifully.$"

FriscoTown_EventScript_Painter::
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, FriscoTown_EventScript_PainterAfter
	msgbox FriscoTown_Text_Painter, MSGBOX_NPC
	end

FriscoTown_EventScript_PainterAfter::
	msgbox FriscoTown_Text_PainterAfter, MSGBOX_NPC
	end

FriscoTown_Text_Painter:
	.string "We painted this street every colour\n"
	.string "there is.\p"
	.string "Then the goo came down the roofs. Now\n"
	.string "we've got one more colour.$"

FriscoTown_Text_PainterAfter:
	.string "Look at them shine! Took one bucket\n"
	.string "and a very brave SWABLU.$"

FriscoTown_EventScript_Bridge::
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, FriscoTown_EventScript_BridgeAfter
	msgbox FriscoTown_Text_Bridge, MSGBOX_NPC
	end

FriscoTown_EventScript_BridgeAfter::
	msgbox FriscoTown_Text_BridgeAfter, MSGBOX_NPC
	end

FriscoTown_Text_Bridge:
	.string "Best view in town, that bridge.\p"
	.string "That puddle by the rail has been\n"
	.string "enjoying it for three days.\p"
	.string "We don't talk much.$"

FriscoTown_Text_BridgeAfter:
	.string "Best view in town, and I've got it to\n"
	.string "myself again.\p"
	.string "…I sort of miss the puddle.$"

