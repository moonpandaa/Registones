SootopolisCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SootopolisCity_OnFrame
	.byte 0

SootopolisCity_OnTransition:
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	call EisenCity_EventScript_SetUp
	call Victor_EventScript_SetUpEisen
	call Leader_EventScript_Ring
	end

SootopolisCity_OnResume:
	setdivewarp MAP_UNDERWATER_SOOTOPOLIS_CITY, 9, 6
	end

SootopolisCity_OnFrame:
	map_script_2 VAR_TEMP_1, 1, EisenCity_EventScript_TwoGiants
	map_script_2 VAR_TEMP_1, 2, EisenCity_EventScript_TheSkyOpens
	map_script_2 VAR_TEMP_1, 3, EisenCity_EventScript_TwoDoctors
	map_script_2 VAR_TEMP_3, 1, Leader_EventScript_Call
	map_script_2 VAR_EISEN_SCENE, 1, EisenCity_EventScript_ThreeSpears
	map_script_2 VAR_EISEN_SCENE, 2, EisenCity_EventScript_GeneralsLand
	map_script_2 VAR_EISEN_SCENE, 3, EisenCity_EventScript_GeneralsAgain
	map_script_2 VAR_EISEN_SCENE, 4, EisenCity_EventScript_BackAtTheLake
	.2byte 0

SootopolisCity_EventScript_CaveOfOriginExpert::
	lock
	faceplayer
	goto_if_eq VAR_EISEN_CITY_STATE, 4, EisenCity_EventScript_ExpertFork
	goto_if_ge VAR_EISEN_CITY_STATE, 9, EisenCity_EventScript_ExpertHobby
	goto_if_eq VAR_EISEN_CITY_STATE, 8, EisenCity_EventScript_ExpertFreeAfternoon
	goto_if_eq VAR_EISEN_CITY_STATE, 7, EisenCity_EventScript_ExpertCaveSings
	goto_if_ge VAR_EISEN_CITY_STATE, 5, EisenCity_EventScript_ExpertForkGone
	msgbox SootopolisCity_Text_CaveOfOriginPleaseLeave, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Kiri::
	lock
	faceplayer
	goto SootopolisCity_EventScript_KiriGiveBerry
	msgbox SootopolisCity_Text_BigPokemonFighting, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KIRI, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@ Gives 2 berries daily. First ranges from BERRY_ID_POMEG to BERRY_ID_NOMEL, second is always Figy or Iapapa
SootopolisCity_EventScript_KiriGiveBerry::
	dotimebasedevents
	special GetPlayerBigGuyGirlString
	goto_if_set FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY, SootopolisCity_EventScript_KiriReceivedBerry
	msgbox SootopolisCity_Text_NameIsKiriHaveOneOfThese, MSGBOX_DEFAULT
	giverandomberry BERRY_ID_POMEG, BERRY_ID_NOMEL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY
	msgbox SootopolisCity_Text_GiveYouThisBerryToo, MSGBOX_DEFAULT
	random 2
	goto_if_eq VAR_RESULT, 0, SootopolisCity_EventScript_GiveFigyBerry
	goto_if_eq VAR_RESULT, 1, SootopolisCity_EventScript_GiveIapapaBerry
	end

SootopolisCity_EventScript_GiveFigyBerry::
	giveitem ITEM_FIGY_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Text_WhatKindOfWishInYourName, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_GiveIapapaBerry::
	giveitem ITEM_IAPAPA_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Text_WhatKindOfWishInYourName, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_KiriReceivedBerry::
	msgbox SootopolisCity_Text_LikeSeasonBornIn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SootopolisCity_EventScript_KiriLikeSeasonBornIn
	msgbox SootopolisCity_Text_OhDoesntMatter, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_KiriLikeSeasonBornIn::
	msgbox SootopolisCity_Text_ThenILoveAutumn, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Woman2::
	lock
	faceplayer
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_Woman2SkyClosed
	msgbox EisenCity_Text_Woman2, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_Woman2SkyClosed::
	msgbox EisenCity_Text_Woman2SkyClosed, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Man::
	lock
	faceplayer
	goto_if_eq VAR_EISEN_CITY_STATE, 1, EisenCity_EventScript_ManMacholk
	goto_if_eq VAR_EISEN_CITY_STATE, 2, EisenCity_EventScript_ManAfterwards
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_ManSkyClosed
	goto_if_ge VAR_EISEN_CITY_STATE, 4, EisenCity_EventScript_ManSkyOpen
	msgbox SootopolisCity_Text_NoOrdinaryTourist, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Woman1::
	lock
	faceplayer
	goto_if_eq VAR_EISEN_CITY_STATE, 1, EisenCity_EventScript_Woman1Macholk
	goto_if_eq VAR_EISEN_CITY_STATE, 2, EisenCity_EventScript_Woman1Afterwards
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_Woman1SkyClosed
	msgbox SootopolisCity_Text_SootopolisSkyBeautiful, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_NinjaBoy::
	lockall
	applymovement LOCALID_SOOTOPOLIS_NINJA_BOY, Common_Movement_FacePlayer
	waitmovement 0
	goto SootopolisCity_EventScript_NinjaBoyNormal
	msgbox SootopolisCity_Text_ThisIsWicked, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_NINJA_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SootopolisCity_EventScript_NinjaBoyNormal::
	goto_if_eq VAR_EISEN_CITY_STATE, 1, EisenCity_EventScript_NinjaBoyMacholk
	goto_if_eq VAR_EISEN_CITY_STATE, 2, EisenCity_EventScript_NinjaBoyAfterwards
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_NinjaBoySkyClosed
	msgbox SootopolisCity_Text_WonderWhatWorldIsLike, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Boy1::
	lockall
	applymovement LOCALID_SOOTOPOLIS_BOY_1, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_SYS_GAME_CLEAR, SootopolisCity_EventScript_Boy1GameClear
	goto SootopolisCity_EventScript_Boy1Normal
	msgbox SootopolisCity_Text_GiantPokemonSuddenlyAppeared, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_BOY_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SootopolisCity_EventScript_Boy1GameClear::
	msgbox SootopolisCity_Text_WhereDidLegendariesGo, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Boy1Normal::
	goto_if_eq VAR_EISEN_CITY_STATE, 1, EisenCity_EventScript_Boy1Macholk
	goto_if_eq VAR_EISEN_CITY_STATE, 2, EisenCity_EventScript_Boy1Afterwards
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_Boy1SkyClosed
	msgbox SootopolisCity_Text_PhysicallyFitLivingHere, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_GymSign::
	msgbox SootopolisCity_Text_GymSign, MSGBOX_SIGN
	end

SootopolisCity_EventScript_CitySign::
	msgbox SootopolisCity_Text_CitySign, MSGBOX_SIGN
	end

EventScript_ClosedSootopolisDoor::
	msgbox SootopolisCity_Text_DoorIsClosed, MSGBOX_SIGN
	end

SootopolisCity_EventScript_Boy2::
	lock
	faceplayer
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_Boy2SkyClosed
	msgbox EisenCity_Text_Boy2, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_Boy2SkyClosed::
	msgbox EisenCity_Text_Boy2SkyClosed, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_BlackBelt::
	lock
	faceplayer
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_BlackBeltSkyClosed
	msgbox EisenCity_Text_BlackBelt, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_BlackBeltSkyClosed::
	msgbox EisenCity_Text_BlackBeltSkyClosed, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_GirlSkyClosed
	msgbox EisenCity_Text_Girl, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_GirlSkyClosed::
	msgbox EisenCity_Text_GirlSkyClosed, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Maniac::
	lock
	faceplayer
	goto_if_ge VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_ManiacSkyClosed
	msgbox EisenCity_Text_Maniac, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_ManiacSkyClosed::
	msgbox EisenCity_Text_ManiacSkyClosed, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Text_GymSign:
	.string "DO NOT ENTER!\p"
	.string "MAGNUS's STRONGHOLD\n"
	.string "LEADER: MAGNUS\p"
	.string "“The master of steel.”\n"
	.string "“Please hold on to your keys.”$"

SootopolisCity_Text_CitySign:
	.string "EISEN CITY\p"
	.string "“A home for everybody the world was\n"
	.string "afraid of.”$"

SootopolisCity_Text_DoorIsClosed:
	.string "The door is closed.$"

SootopolisCity_Text_PhysicallyFitLivingHere:
	.string "Two hundred stairs to buy one bottle\n"
	.string "of milk. I asked MAGNUS for an elevator.\p"
	.string "He said, “You have legs.” Then he\n"
	.string "floated away.$"

SootopolisCity_Text_GiantPokemonSuddenlyAppeared:
	.string "These giant POKéMON suddenly appeared\n"
	.string "in the middle of the city!\p"
	.string "And, I've never seen them before!\p"
	.string "Why are they smashing into each\n"
	.string "other like that?\p"
	.string "Why can't they be friends, those\n"
	.string "POKéMON?$"

SootopolisCity_Text_WhereDidLegendariesGo:
	.string "The sea is quiet now. MAGNUS still\n"
	.string "listens to it every night.\p"
	.string "He says iron remembers.$"

SootopolisCity_Text_WonderWhatWorldIsLike:
	.string "I dropped my bike in the lake once.\n"
	.string "MAGNUS lifted it out from up there.\p"
	.string "He didn't even look. He was reading.$"

SootopolisCity_Text_ThisIsWicked:
	.string "Wow!\n"
	.string "This is wicked!$"

SootopolisCity_Text_BigPokemonFighting:
	.string "A big POKéMON is fighting with\n"
	.string "another big POKéMON!\p"
	.string "Please, someone make them stop!$"

SootopolisCity_Text_NoOrdinaryTourist:
	.string "You came all the way down here, under\n"
	.string "the sea, on purpose?\p"
	.string "Then you're lost, or you're different.\n"
	.string "We like both.$"

SootopolisCity_Text_CaveOfOriginPleaseLeave:
	.string "Who might you be?\p"
	.string "This is the CAVE OF ORIGIN.\p"
	.string "The spirits of POKéMON, becalmed at\n"
	.string "MT. VOR, are said to be revived here.\p"
	.string "Please leave.$"

SootopolisCity_Text_SootopolisSkyBeautiful:
	.string "People came here from all over TITAN.\n"
	.string "The gifted ones. The ones somebody\l"
	.string "wanted to study.\p"
	.string "Nobody finds a city at the bottom of a\n"
	.string "crater. That's why MAGNUS picked it.\p"
	.string "And look up. Our sky is a perfect circle.$"

@ ------------------------------------------------------------------ Registones: MACHOLK
@ VAR_EISEN_CITY_STATE: 0 = quiet, 1 = MACHOLK stands in front of the gym, 2 = DR. BRUSE is back and MAGNUS talked about the sea
EisenCity_EventScript_SetUp::
	setflag FLAG_TEMP_A
	setflag FLAG_TEMP_B
	setflag FLAG_TEMP_C
	setflag FLAG_TEMP_D
	setflag FLAG_TEMP_F
	setflag FLAG_TEMP_10
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	setflag FLAG_TEMP_1C
	call_if_eq VAR_EISEN_CITY_STATE, 1, EisenCity_EventScript_ResidentsInside
	call_if_between VAR_EISEN_CITY_STATE, 3, 5, EisenCity_EventScript_ResidentsInside
	setvar VAR_TEMP_1, 0
	goto_if_ge VAR_EISEN_CITY_STATE, 8, EisenCity_EventScript_SetUpCaveOpen
	goto_if_eq VAR_EISEN_CITY_STATE, 6, EisenCity_EventScript_SetUpTwoDoctors
	goto_if_eq VAR_EISEN_CITY_STATE, 3, EisenCity_EventScript_SetUpArrival
	goto_if_eq VAR_EISEN_CITY_STATE, 4, EisenCity_EventScript_SetUpSpears
	goto_if_eq VAR_EISEN_CITY_STATE, 5, EisenCity_EventScript_SetUpGenerals
	goto_if_ge VAR_EISEN_CITY_STATE, 2, Common_EventScript_NopReturn
	goto_if_eq VAR_EISEN_CITY_STATE, 1, EisenCity_EventScript_SetUpMacholk
	goto_if_eq VAR_STRIKES_LAB_STATE, 0, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	clearflag FLAG_TEMP_B
EisenCity_EventScript_SetUpMacholk::
	clearflag FLAG_TEMP_A
	return

EisenCity_EventScript_ResidentsInside::
	setflag FLAG_TEMP_1D
	return

@ DR. BRUSE and DR. RICHARDS wait on the island once MAGNUS is beaten
EisenCity_EventScript_SetUpTwoDoctors::
	goto_if_unset FLAG_BADGE08_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_1C
	setvar VAR_TEMP_1, 3
	return

@ The old man doesn't block the CAVE OF ORIGIN anymore
EisenCity_EventScript_SetUpCaveOpen::
	setobjectxyperm LOCALID_SOOTOPOLIS_EXPERT, 30, 18
	return

EisenCity_EventScript_SmallShake::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 6
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

EisenCity_EventScript_BigShake::
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 12
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

EisenCity_EventScript_TwoGiants::
	lockall
	setvar VAR_TEMP_1, 0
	setvar VAR_EISEN_CITY_STATE, 1
	delay 40
	playse SE_M_EARTHQUAKE
	call EisenCity_EventScript_BigShake
	msgbox EisenCity_Text_GetUpTheStairs, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, EisenCity_Movement_CameraToGym
	waitmovement 0
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	applymovement LOCALID_EISEN_MACHOLK, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playmoncry SPECIES_MACHOLK, CRY_MODE_ENCOUNTER
	delay 40
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_ChargeRight1
	waitmovement 0
	playse SE_M_MEGA_KICK
	applymovement LOCALID_EISEN_MACHAMP, EisenCity_Movement_PushedRight1
	call EisenCity_EventScript_SmallShake
	waitmovement 0
	msgbox EisenCity_Text_TwoOfThem, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MACHAMP, CRY_MODE_ENCOUNTER
	delay 30
	applymovement LOCALID_EISEN_MACHAMP, EisenCity_Movement_ChargeLeft2
	waitmovement 0
	playse SE_M_COMET_PUNCH
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_PushedLeft2
	call EisenCity_EventScript_SmallShake
	waitmovement 0
	msgbox EisenCity_Text_GreyOneLaughs, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_0x8004, STONE_GLOW_TIME @ a green one
	setvar VAR_0x8005, LOCALID_EISEN_MACHOLK
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	playmoncry SPECIES_MACHOLK, CRY_MODE_ROAR_1
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_Rage
	waitmovement 0
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_ChargeRight2
	waitmovement 0
	playse SE_M_MEGA_KICK2
	applymovement LOCALID_EISEN_MACHAMP, EisenCity_Movement_ThrownInTheLake
	call EisenCity_EventScript_BigShake
	waitmovement 0
	playse SE_M_DIVE
	removeobject LOCALID_EISEN_MACHAMP
	call EisenCity_EventScript_SmallShake
	delay 40
	fadeoutbgm 1
	msgbox EisenCity_Text_NotComingBackUp, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_BackToTheSteps
	waitmovement 0
	playmoncry SPECIES_MACHOLK, CRY_MODE_ENCOUNTER
	call EisenCity_EventScript_SmallShake
	msgbox EisenCity_Text_OwnName, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, EisenCity_Movement_CameraBack
	waitmovement 0
	special RemoveCameraObject
	fadedefaultbgm
	delay 30
	goto_if_ne VAR_STRIKES_LAB_STATE, 1, EisenCity_EventScript_TornCoat
	playse SE_ORB
	msgbox EisenCity_Text_StoneIsHot, MSGBOX_DEFAULT
EisenCity_EventScript_TornCoat::
	msgbox EisenCity_Text_TornCoat, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

EisenCity_EventScript_Macholk::
	lockall
	applymovement LOCALID_EISEN_MACHOLK, Common_Movement_FacePlayer
	waitmovement 0
	playmoncry SPECIES_MACHOLK, CRY_MODE_ENCOUNTER
	msgbox EisenCity_Text_GoAway, MSGBOX_DEFAULT
	waitmoncry
	msgbox EisenCity_Text_StepCloser, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EisenCity_EventScript_BackAway
	closemessage
	playmoncry SPECIES_MACHOLK, CRY_MODE_ROAR_1
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_StompInPlace
	waitmovement 0
	call EisenCity_EventScript_SmallShake
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setwildbattle SPECIES_MACHOLK, 44
	createmon 1, 0, SPECIES_MACHOLK, 44, abilityNum=0, hpIv=20, atkIv=15, defIv=15, speedIv=15, spAtkIv=15, spDefIv=15, move1=MOVE_BRICK_BREAK, move2=MOVE_ROCK_SLIDE, move3=MOVE_STOMPING_TANTRUM, move4=MOVE_THUNDERCLAP
	special BattleSetup_StartLegendaryBattle
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, EisenCity_EventScript_Lullaby
	msgbox EisenCity_Text_StillStanding, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_EventScript_BackAway::
	msgbox EisenCity_Text_BackAway, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_EventScript_Lullaby::
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_Sway
	waitmovement 0
	msgbox EisenCity_Text_SomebodyHums, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_C
	addobject LOCALID_EISEN_NATASHA
	applymovement LOCALID_EISEN_NATASHA, EisenCity_Movement_NatashaLands
	waitmovement 0
	playse SE_LEDGE
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_EISEN_NATASHA, EisenCity_Movement_NatashaWalksUp
	waitmovement 0
	msgbox EisenCity_Text_HeyBigGuy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_MACHOLK, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox EisenCity_Text_MacholkKnowsHer, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	playse SE_BALL_OPEN
	clearflag FLAG_TEMP_10
	addobject LOCALID_EISEN_JIGGLYPUFF
	applymovement LOCALID_EISEN_JIGGLYPUFF, EisenCity_Movement_JigglypuffHops
	waitmovement 0
	playbgm MUS_RG_JIGGLYPUFF, FALSE
	applymovement LOCALID_EISEN_JIGGLYPUFF, EisenCity_Movement_JigglypuffSings
	applymovement LOCALID_EISEN_MACHOLK, EisenCity_Movement_MacholkListens
	waitmovement 0
	msgbox EisenCity_Text_FistsOpen, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, STONE_GLOW_TIME @ the green goes out of him
	setvar VAR_0x8005, LOCALID_EISEN_MACHOLK
	playse SE_M_MORNING_SUN
	special DoStoneGlowEffect
	waitstate
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_EISEN_MACHOLK
	removeobject LOCALID_EISEN_JIGGLYPUFF
	clearflag FLAG_TEMP_D
	addobject LOCALID_EISEN_BRUSE
	delay 40
	fadescreen FADE_FROM_WHITE
	fadedefaultbgm
	delay 40
	applymovement LOCALID_EISEN_BRUSE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EisenCity_Text_DidIHurtAnybody, MSGBOX_DEFAULT
	applymovement LOCALID_EISEN_BRUSE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EisenCity_Text_SameGlowAsMine, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ MAGNUS comes down over the roof of the gym
	playse SE_M_HARDEN
	msgbox EisenCity_Text_MetalHums, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_F
	addobject LOCALID_EISEN_MAGNUS
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_EISEN_NATASHA, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_EISEN_BRUSE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_EISEN_MAGNUS, EisenCity_Movement_MagnusFloatsDown
	waitmovement 0
	delay 20
	msgbox EisenCity_Text_MagnusCollar, MSGBOX_DEFAULT
	goto_if_ne VAR_STRIKES_LAB_STATE, 1, EisenCity_EventScript_BruseHasStone
	removeitem ITEM_GAMMA_STONE
	setvar VAR_STRIKES_LAB_STATE, 2
	msgbox EisenCity_Text_YouHandOverStone, MSGBOX_DEFAULT
	goto EisenCity_EventScript_StoneToTheVault
	end

EisenCity_EventScript_BruseHasStone::
	msgbox EisenCity_Text_BruseOpensHand, MSGBOX_DEFAULT
EisenCity_EventScript_StoneToTheVault::
	playse SE_M_HARDEN
	msgbox EisenCity_Text_Vault, MSGBOX_DEFAULT
	applymovement LOCALID_EISEN_NATASHA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EisenCity_Text_NatashaBelt, MSGBOX_DEFAULT
	giveitem ITEM_EXPERT_BELT
	msgbox EisenCity_Text_FindYouAShirt, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_EISEN_NATASHA
	removeobject LOCALID_EISEN_BRUSE
	delay 30
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox EisenCity_Text_MagnusTrophies, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox EisenCity_Text_MagnusSea, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_MAGNUS, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	playse SE_M_STRENGTH
	call EisenCity_EventScript_SmallShake
	delay 20
	playse SE_M_HARDEN
	call EisenCity_EventScript_SmallShake
	applymovement LOCALID_EISEN_MAGNUS, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EisenCity_Text_NotParkedAnymore, MSGBOX_DEFAULT
	closemessage
	@ a new object at the landing spot, so he is drawn above the roof again on the way up
	removeobject LOCALID_EISEN_MAGNUS
	setobjectxyperm LOCALID_EISEN_MAGNUS, 31, 33
	clearflag FLAG_TEMP_F
	addobject LOCALID_EISEN_MAGNUS
	applymovement LOCALID_EISEN_MAGNUS, EisenCity_Movement_MagnusFloatsUp
	waitmovement 0
	removeobject LOCALID_EISEN_MAGNUS
	setvar VAR_EISEN_CITY_STATE, 2
	releaseall
	end

EisenCity_Movement_CameraToGym:
	walk_right
	walk_right
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

EisenCity_Movement_CameraBack:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_left
	walk_left
	step_end

EisenCity_Movement_ChargeRight1:
	walk_in_place_fast_right
	walk_faster_right
	step_end

EisenCity_Movement_ChargeRight2:
	walk_faster_right
	walk_faster_right
	step_end

EisenCity_Movement_ChargeLeft2:
	walk_faster_left
	walk_faster_left
	step_end

EisenCity_Movement_PushedRight1:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

EisenCity_Movement_PushedLeft2:
	lock_facing_direction
	walk_faster_left
	walk_fast_left
	unlock_facing_direction
	step_end

EisenCity_Movement_ThrownInTheLake:
	lock_facing_direction
	jump_2_right
	jump_2_right
	set_invisible
	step_end

EisenCity_Movement_Rage:
	jump_in_place_right
	jump_in_place_right
	step_end

EisenCity_Movement_BackToTheSteps:
	delay_16
	walk_left
	face_down
	delay_16
	step_end

EisenCity_Movement_StompInPlace:
	walk_in_place_faster_down
	walk_in_place_faster_down
	face_player
	step_end

EisenCity_Movement_Sway:
	walk_in_place_slow_left
	walk_in_place_slow_right
	walk_in_place_slow_left
	face_down
	delay_16
	step_end

EisenCity_Movement_NatashaLands:
	jump_2_down
	step_end

EisenCity_Movement_NatashaWalksUp:
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

EisenCity_Movement_JigglypuffHops:
	jump_in_place_left
	delay_16
	step_end

EisenCity_Movement_JigglypuffSings:
	walk_in_place_slow_left
	walk_in_place_slow_left
	walk_in_place_slow_down
	walk_in_place_slow_left
	walk_in_place_slow_left
	walk_in_place_slow_down
	walk_in_place_slow_left
	step_end

EisenCity_Movement_MacholkListens:
	delay_16
	delay_16
	walk_in_place_slow_right
	delay_16
	delay_16
	walk_in_place_slow_down
	delay_16
	delay_16
	walk_in_place_slow_down
	step_end

EisenCity_Movement_MagnusFloatsDown:
	face_down
	disable_anim
	set_fixed_priority
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	clear_fixed_priority
	restore_anim
	step_end

EisenCity_Movement_MagnusFloatsUp:
	face_down
	disable_anim
	set_fixed_priority
	lock_facing_direction
	walk_slow_up
	walk_slow_up
	walk_slow_up
	walk_up
	walk_up
	walk_up
	walk_up
	unlock_facing_direction
	clear_fixed_priority
	restore_anim
	step_end

EisenCity_Text_GetUpTheStairs:
	.string "The whole lake jumps.\p"
	.string "SOMEBODY: Get up the stairs! They're at\n"
	.string "the STRONGHOLD!$"

EisenCity_Text_TwoOfThem:
	.string "SOMEBODY: There are TWO of them?!$"

EisenCity_Text_GreyOneLaughs:
	.string "The grey one has spikes growing out of\n"
	.string "its arms, and a steel collar.\p"
	.string "It's laughing.$"

EisenCity_Text_NotComingBackUp:
	.string "The grey MACHAMP went under. It isn't\n"
	.string "coming back up.$"

EisenCity_Text_OwnName:
	.string "MACHOLK: {HUGE}MACHOLK!!\p"
	.string "SOMEBODY: Did he just yell his own\n"
	.string "name?\p"
	.string "SOMEBODY ELSE: They all do that. That\n"
	.string "isn't the part I'm worried about.$"

EisenCity_Text_StoneIsHot:
	.string "The GAMMA STONE in your BAG is burning\n"
	.string "hot.$"

EisenCity_Text_TornCoat:
	.string "A torn white lab coat floats past you.\p"
	.string "There's a name tag on it.\p"
	.string "DR. BRUSE.$"

EisenCity_Text_GoAway:
	.string "MACHOLK: Small. Go. AWAY.\p"
	.string "{NARRATOR}His hands are shaking. His eyes are\n"
	.string "bright yellow.\p"
	.string "Somewhere in there is DR. BRUSE.$"

EisenCity_Text_StepCloser:
	.string "Do you step closer?$"

EisenCity_Text_BackAway:
	.string "You take one slow step back. He lets\n"
	.string "you.$"

EisenCity_Text_StillStanding:
	.string "MACHOLK is still standing there.$"

EisenCity_Text_SomebodyHums:
	.string "MACHOLK sways, but he doesn't fall. He\n"
	.string "picks up a piece of the steps.\p"
	.string "…Somebody is humming.$"

EisenCity_Text_HeyBigGuy:
	.string "???: Hey, big guy.\p"
	.string "???: It's getting late.$"

EisenCity_Text_MacholkKnowsHer:
	.string "MACHOLK: …NATASHA?$"

EisenCity_Text_FistsOpen:
	.string "JIGGLYPUFF sings something slow.\p"
	.string "MACHOLK puts the piece of the steps\n"
	.string "down. His fists open, one finger at a\l"
	.string "time.$"

EisenCity_Text_DidIHurtAnybody:
	.string "DR. BRUSE: …Did I hurt anybody?\p"
	.string "NATASHA: One MACHAMP. He had it coming.\p"
	.string "DR. BRUSE: …Where are my clothes?\p"
	.string "NATASHA: Most of them are in the lake.$"

EisenCity_Text_SameGlowAsMine:
	.string "DR. BRUSE: {PLAYER}. That was you? I\n"
	.string "remember somebody small who didn't run.\p"
	.string "The grey one got here before me. He had\n"
	.string "the same glow I get. The same one.\p"
	.string "Somebody copied my stone.$"

EisenCity_Text_MetalHums:
	.string "Every spoon, nail and bicycle in the\n"
	.string "city starts to hum.$"

EisenCity_Text_MagnusCollar:
	.string "MAGNUS: You broke my steps.\p"
	.string "DR. BRUSE: I'm so sorry. I can pay for…\p"
	.string "MAGNUS: Quiet, please.\p"
	.string "{NARRATOR}A steel collar floats up out of the lake\n"
	.string "and stops above his hand.\p"
	.string "MAGNUS: STRIKE's steel. I would know it\n"
	.string "anywhere.\p"
	.string "He made a copy of you, doctor. A cruel\n"
	.string "one.$"

EisenCity_Text_YouHandOverStone:
	.string "{PLAYER} handed over the GAMMA STONE.$"

EisenCity_Text_BruseOpensHand:
	.string "DR. BRUSE opens his fist. The GAMMA\n"
	.string "STONE has been in there the whole time.$"

EisenCity_Text_Vault:
	.string "MAGNUS: The real one goes in my vault.\n"
	.string "The walls are as thick as a house.\p"
	.string "There is no key. There's only me.$"

EisenCity_Text_NatashaBelt:
	.string "NATASHA: You stood in front of that\n"
	.string "and kept your feet. Not many people do.\p"
	.string "Here. It was supposed to hold his pants\n"
	.string "up.$"

EisenCity_Text_FindYouAShirt:
	.string "NATASHA: Come on, big guy. Let's find\n"
	.string "you a shirt.\p"
	.string "DR. BRUSE: Something with some stretch\n"
	.string "in it.$"

EisenCity_Text_MagnusTrophies:
	.string "MAGNUS: And you. I can hear seven\n"
	.string "TROPHIES in your BAG. You want mine.\p"
	.string "Not today.$"

EisenCity_Text_MagnusSea:
	.string "MAGNUS: Something woke up under the\n"
	.string "sea. Every compass in my city points at\l"
	.string "it.\p"
	.string "It's under ROUTE 128, in a cave on the\n"
	.string "bottom. STRIKE's submarine is parked in\l"
	.string "the door.$"

EisenCity_Text_NotParkedAnymore:
	.string "MAGNUS: …It isn't parked there anymore.\p"
	.string "Go and see what is calling. Then come\n"
	.string "back, and I will show you what I'm made\l"
	.string "of.$"

EisenCity_EventScript_Woman1Macholk::
	msgbox EisenCity_Text_Woman1Macholk, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_Woman1Macholk:
	.string "There's a green giant on the steps of\n"
	.string "our STRONGHOLD.\p"
	.string "He isn't smashing anything. He's just\n"
	.string "standing there, breathing.$"

EisenCity_EventScript_Woman1Afterwards::
	msgbox EisenCity_Text_Woman1Afterwards, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_Woman1Afterwards:
	.string "MAGNUS let somebody put a rock in his\n"
	.string "vault.\p"
	.string "I've lived here ten years. He won't even\n"
	.string "tell me which wall the vault is in.$"

EisenCity_EventScript_NinjaBoyMacholk::
	msgbox EisenCity_Text_NinjaBoyMacholk, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_NinjaBoyMacholk:
	.string "The green one threw the grey one! All\n"
	.string "the way into the lake!\p"
	.string "Do you think he signs things?$"

EisenCity_EventScript_NinjaBoyAfterwards::
	msgbox EisenCity_Text_NinjaBoyAfterwards, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_NinjaBoyAfterwards:
	.string "That scientist walked past me in purple\n"
	.string "shorts. He waved.\p"
	.string "Best day ever.$"

EisenCity_EventScript_Boy1Macholk::
	msgbox EisenCity_Text_Boy1Macholk, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_Boy1Macholk:
	.string "I saw his eyes from up here. He isn't\n"
	.string "angry. He's scared.\p"
	.string "Half this city used to look like that.$"

EisenCity_EventScript_Boy1Afterwards::
	msgbox EisenCity_Text_Boy1Afterwards, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_Boy1Afterwards:
	.string "My compass doesn't point north\n"
	.string "anymore.\p"
	.string "It points at the sea. Everybody's does.$"

EisenCity_EventScript_ManMacholk::
	msgbox EisenCity_Text_ManMacholk, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_ManMacholk:
	.string "MAGNUS told us to stay up here and not\n"
	.string "to throw anything.\p"
	.string "So nobody has thrown anything. That's\n"
	.string "how things work with MAGNUS.$"

EisenCity_EventScript_ManAfterwards::
	msgbox EisenCity_Text_ManAfterwards, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_Text_ManAfterwards:
	.string "He pulled a whole submarine out of a\n"
	.string "cave without leaving his front door.\p"
	.string "He looked a little bored.$"

@ ---------------------------------------------------------------- the invasion
EisenCity_EventScript_SetUpArrival::
	setvar VAR_TEMP_1, 2
	return

EisenCity_EventScript_SetUpShore::
	setflag FLAG_TEMP_11 @ everybody is hiding inside
	clearflag FLAG_TEMP_12
	clearflag FLAG_TEMP_13
	clearflag FLAG_TEMP_1A
	return

EisenCity_EventScript_SetUpSpears::
	call EisenCity_EventScript_SetUpShore
	call_if_eq VAR_EISEN_SCENE, 1, EisenCity_EventScript_JamesIsLate
	clearflag FLAG_TEMP_17
	clearflag FLAG_TEMP_18
	clearflag FLAG_TEMP_19
	call EisenCity_EventScript_CountSpears
	return

EisenCity_EventScript_JamesIsLate::
	setflag FLAG_TEMP_13
	return

EisenCity_EventScript_SetUpGenerals::
	call EisenCity_EventScript_SetUpShore
	goto_if_eq VAR_EISEN_SCENE, 2, Common_EventScript_NopReturn
	setobjectxyperm LOCALID_EISEN_JAMES, 42, 39
	clearflag FLAG_TEMP_14
	clearflag FLAG_TEMP_15
	return

@ A spear is gone once both of its guards let go of it. VAR_TEMP_2 = how many are gone
EisenCity_EventScript_CountSpears::
	setvar VAR_TEMP_2, 0
	call EisenCity_EventScript_CheckSpear1
	call EisenCity_EventScript_CheckSpear2
	call EisenCity_EventScript_CheckSpear3
	return

EisenCity_EventScript_CheckSpear1::
	goto_if_not_defeated TRAINER_GRUNT_MAGMA_HIDEOUT_5, Common_EventScript_NopReturn
	goto_if_not_defeated TRAINER_GRUNT_MAGMA_HIDEOUT_6, Common_EventScript_NopReturn
	setflag FLAG_TEMP_17
	addvar VAR_TEMP_2, 1
	return

EisenCity_EventScript_CheckSpear2::
	goto_if_not_defeated TRAINER_GRUNT_MAGMA_HIDEOUT_7, Common_EventScript_NopReturn
	goto_if_not_defeated TRAINER_GRUNT_MAGMA_HIDEOUT_8, Common_EventScript_NopReturn
	setflag FLAG_TEMP_18
	addvar VAR_TEMP_2, 1
	return

EisenCity_EventScript_CheckSpear3::
	goto_if_not_defeated TRAINER_GRUNT_MAGMA_HIDEOUT_9, Common_EventScript_NopReturn
	goto_if_not_defeated TRAINER_GRUNT_MAGMA_HIDEOUT_10, Common_EventScript_NopReturn
	setflag FLAG_TEMP_19
	addvar VAR_TEMP_2, 1
	return

EisenCity_EventScript_TheSkyOpens::
	lockall
	setvar VAR_TEMP_1, 0
	setrespawn HEAL_LOCATION_SOOTOPOLIS_CITY
	delay 40
	playse SE_M_EARTHQUAKE
	call EisenCity_EventScript_BigShake
	msgbox EisenCity_Text_BirdsStop, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	setvar VAR_EISEN_CITY_STATE, 4
	setvar VAR_EISEN_SCENE, 0
	setflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN @ SCARLET is on her way here
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, FALSE
	special Script_DoHoleInTheSkyScene
	waitstate
	delay 30
	playse SE_M_EARTHQUAKE
	call EisenCity_EventScript_SmallShake
	msgbox EisenCity_Text_DownToTheLake, MSGBOX_DEFAULT
	closemessage
	setvar VAR_EISEN_SCENE, 1
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warp MAP_SOOTOPOLIS_CITY, 43, 39
	waitstate
	end

EisenCity_EventScript_ThreeSpears::
	lockall
	setvar VAR_EISEN_SCENE, 0
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_EISEN_MAGNUS_SHORE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox EisenCity_Text_HoleInMySky, MSGBOX_DEFAULT
	msgbox EisenCity_Text_ScarletHoldsIt, MSGBOX_DEFAULT
	msgbox EisenCity_Text_NailedOpen, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_STARAPTOR, CRY_MODE_NORMAL
	delay 40
	clearflag FLAG_TEMP_13
	addobject LOCALID_EISEN_JAMES
	applymovement LOCALID_EISEN_JAMES, EisenCity_Movement_FlyDown
	waitmovement 0
	playse SE_LEDGE
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox EisenCity_Text_JamesDontLook, MSGBOX_DEFAULT
	msgbox EisenCity_Text_ScarletYoureYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox EisenCity_Text_WhereTheyAre, MSGBOX_DEFAULT
	msgbox EisenCity_Text_JamesStays, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_MAGNUS_SHORE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	releaseall
	end

EisenCity_EventScript_MagnusShore::
	lock
	faceplayer
	goto_if_eq VAR_EISEN_CITY_STATE, 5, EisenCity_EventScript_MagnusHasTheirBoots
	msgbox EisenCity_Text_WhereTheyAre, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_MagnusHasTheirBoots::
	msgbox EisenCity_Text_MagnusBoots, MSGBOX_DEFAULT
	goto EisenCity_EventScript_FightGenerals
	end

EisenCity_EventScript_Scarlet::
	lock
	goto_if_eq VAR_EISEN_CITY_STATE, 5, EisenCity_EventScript_ScarletHurry
	msgbox EisenCity_Text_ScarletCantMove, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_ScarletHurry::
	msgbox EisenCity_Text_ScarletHurry, MSGBOX_DEFAULT
	goto EisenCity_EventScript_FightGenerals
	end

EisenCity_EventScript_James::
	lock
	faceplayer
	goto_if_eq VAR_EISEN_CITY_STATE, 5, EisenCity_EventScript_JamesReady
	msgbox EisenCity_Text_JamesGuards, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_JamesReady::
	msgbox EisenCity_Text_JamesYouOkay, MSGBOX_DEFAULT
	goto EisenCity_EventScript_FightGenerals
	end

EisenCity_EventScript_Generals::
	lock
	msgbox EisenCity_Text_GeneralsStuck, MSGBOX_DEFAULT
	goto EisenCity_EventScript_FightGenerals
	end

EisenCity_EventScript_FightGenerals::
	msgbox EisenCity_Text_FightThem, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, EisenCity_EventScript_FightGeneralsYes
	msgbox EisenCity_Text_NotYet, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_EventScript_FightGeneralsYes::
	closemessage
	setvar VAR_EISEN_SCENE, 3
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warpsilent MAP_SOOTOPOLIS_CITY, 43, 39
	waitstate
	end

@ ---- the spears
EisenCity_EventScript_Spear::
	msgbox EisenCity_Text_SpearHums, MSGBOX_SIGN
	end

EisenCity_EventScript_SpearGuard1::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_5, EisenCity_Text_Guard1Intro, EisenCity_Text_Guard1Defeat, EisenCity_EventScript_LetGo1
	msgbox EisenCity_Text_Guard1Post, MSGBOX_AUTOCLOSE
	end

EisenCity_EventScript_SpearGuard2::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_6, EisenCity_Text_Guard2Intro, EisenCity_Text_Guard2Defeat, EisenCity_EventScript_LetGo1
	msgbox EisenCity_Text_Guard2Post, MSGBOX_AUTOCLOSE
	end

EisenCity_EventScript_SpearGuard3::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_7, EisenCity_Text_Guard3Intro, EisenCity_Text_Guard3Defeat, EisenCity_EventScript_LetGo2
	msgbox EisenCity_Text_Guard3Post, MSGBOX_AUTOCLOSE
	end

EisenCity_EventScript_SpearGuard4::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_8, EisenCity_Text_Guard4Intro, EisenCity_Text_Guard4Defeat, EisenCity_EventScript_LetGo2
	msgbox EisenCity_Text_Guard4Post, MSGBOX_AUTOCLOSE
	end

EisenCity_EventScript_SpearGuard5::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_9, EisenCity_Text_Guard5Intro, EisenCity_Text_Guard5Defeat, EisenCity_EventScript_LetGo3
	msgbox EisenCity_Text_Guard5Post, MSGBOX_AUTOCLOSE
	end

EisenCity_EventScript_SpearGuard6::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_10, EisenCity_Text_Guard6Intro, EisenCity_Text_Guard6Defeat, EisenCity_EventScript_LetGo3
	msgbox EisenCity_Text_Guard6Post, MSGBOX_AUTOCLOSE
	end

EisenCity_EventScript_LetGo1::
	call EisenCity_EventScript_CountSpears
	goto_if_unset FLAG_TEMP_17, EisenCity_EventScript_StillHeld
	setvar VAR_0x8008, LOCALID_EISEN_SPEAR_1
	setvar VAR_0x8009, LOCALID_EISEN_GUARD_1
	setvar VAR_0x800A, LOCALID_EISEN_GUARD_2
	goto EisenCity_EventScript_PullSpear
	end

EisenCity_EventScript_LetGo2::
	call EisenCity_EventScript_CountSpears
	goto_if_unset FLAG_TEMP_18, EisenCity_EventScript_StillHeld
	setvar VAR_0x8008, LOCALID_EISEN_SPEAR_2
	setvar VAR_0x8009, LOCALID_EISEN_GUARD_3
	setvar VAR_0x800A, LOCALID_EISEN_GUARD_4
	goto EisenCity_EventScript_PullSpear
	end

EisenCity_EventScript_LetGo3::
	call EisenCity_EventScript_CountSpears
	goto_if_unset FLAG_TEMP_19, EisenCity_EventScript_StillHeld
	setvar VAR_0x8008, LOCALID_EISEN_SPEAR_3
	setvar VAR_0x8009, LOCALID_EISEN_GUARD_5
	setvar VAR_0x800A, LOCALID_EISEN_GUARD_6
	goto EisenCity_EventScript_PullSpear
	end

EisenCity_EventScript_StillHeld::
	msgbox EisenCity_Text_StillHeld, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_PullSpear::
	lockall
	delay 20
	playse SE_M_HARDEN
	call EisenCity_EventScript_ShakeAgain
	msgbox EisenCity_Text_SpearShakes, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8009, Common_Movement_ExclamationMark
	applymovement VAR_0x800A, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	playse SE_M_STRENGTH
	call EisenCity_EventScript_ShakeAgain
	playse SE_M_EXPLOSION
	applymovement VAR_0x8008, EisenCity_Movement_FlyUp
	call EisenCity_EventScript_ShakeAgain
	waitmovement VAR_0x8008
	removeobject VAR_0x8008
	delay 20
	msgbox EisenCity_Text_WorkingForHim, MSGBOX_DEFAULT
	closemessage
	playse SE_FLEE
	fadescreen FADE_TO_BLACK
	removeobject VAR_0x8009
	removeobject VAR_0x800A
	delay 20
	fadescreen FADE_FROM_BLACK
	switch VAR_TEMP_2
	case 1, EisenCity_EventScript_OneSpear
	case 2, EisenCity_EventScript_TwoSpears
	goto EisenCity_EventScript_AllSpears
	end

@ ShakeCamera uses VAR_0x8004-0x8007, so the spear and its guards are safe in 0x8008-0x800A
EisenCity_EventScript_ShakeAgain::
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	return

EisenCity_EventScript_OneSpear::
	msgbox EisenCity_Text_MagnusOne, MSGBOX_DEFAULT
	goto EisenCity_EventScript_StaraptorRide
	end

EisenCity_EventScript_TwoSpears::
	msgbox EisenCity_Text_MagnusTwo, MSGBOX_DEFAULT
EisenCity_EventScript_StaraptorRide::
	closemessage
	playmoncry SPECIES_STARAPTOR, CRY_MODE_NORMAL
	msgbox EisenCity_Text_StaraptorRide, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, YES, EisenCity_EventScript_StaraptorCarriesYou
	releaseall
	end

EisenCity_EventScript_StaraptorCarriesYou::
	playse SE_M_FLY
	setvar VAR_EISEN_SCENE, 4
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warpsilent MAP_SOOTOPOLIS_CITY, 43, 39
	waitstate
	end

@ No scene, only the name of the city that shouldn't pop up twice
EisenCity_EventScript_BackAtTheLake::
	setvar VAR_EISEN_SCENE, 0
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	end

EisenCity_EventScript_AllSpears::
	msgbox EisenCity_Text_MagnusThree, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_STARAPTOR, CRY_MODE_ENCOUNTER
	msgbox EisenCity_Text_StaraptorGrabsYou, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FLY
	setvar VAR_EISEN_CITY_STATE, 5
	setvar VAR_EISEN_SCENE, 2
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warpsilent MAP_SOOTOPOLIS_CITY, 43, 39
	waitstate
	end

@ ---- PROXY and CORBYS
EisenCity_EventScript_GeneralsLand::
	lockall
	setvar VAR_EISEN_SCENE, 0
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_EISEN_MAGNUS_SHORE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	msgbox EisenCity_Text_SkyIsLoose, MSGBOX_DEFAULT
	closemessage
	playse SE_FALL
	delay 30
	applymovement LOCALID_EISEN_JAMES, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	msgbox EisenCity_Text_SomethingComing, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject @ one step down, so the text box does not cover the generals
	applymovement LOCALID_CAMERA, Common_Movement_WalkDown
	waitmovement 0
	clearflag FLAG_TEMP_14
	addobject LOCALID_EISEN_PROXY
	applymovement LOCALID_EISEN_PROXY, EisenCity_Movement_FlyDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_EISEN_PROXY
	playse SE_M_MEGA_KICK
	clearflag FLAG_TEMP_15
	addobject LOCALID_EISEN_CORBYS
	applymovement LOCALID_EISEN_CORBYS, EisenCity_Movement_FlyDown
	call EisenCity_EventScript_SmallShake
	waitmovement 0
	playse SE_M_MEGA_KICK
	applymovement LOCALID_EISEN_JAMES, EisenCity_Movement_JamesStepsIn
	call EisenCity_EventScript_BigShake
	waitmovement 0
	msgbox EisenCity_Text_ProxyThreeSpears, MSGBOX_DEFAULT
	msgbox EisenCity_Text_IvoryInMyPocket, MSGBOX_DEFAULT
	msgbox EisenCity_Text_CorbysTheWitch, MSGBOX_DEFAULT
	msgbox EisenCity_Text_HandsFull, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Common_Movement_WalkUp
	waitmovement 0
	special RemoveCameraObject
	delay 20
	msgbox EisenCity_Text_ScarletGives, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	applymovement LOCALID_EISEN_JAMES, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox EisenCity_Text_BehindYourHouse, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_JAMES, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EisenCity_Text_PickThree, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, EisenCity_EventScript_ChooseThree
	goto EisenCity_EventScript_GoGetReady
	end

EisenCity_EventScript_GoGetReady::
	msgbox EisenCity_Text_GoGetReady, MSGBOX_DEFAULT
	releaseall
	end

EisenCity_EventScript_GeneralsAgain::
	lockall
	setvar VAR_EISEN_SCENE, 0
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EisenCity_Text_LetGoOfTheirBoots, MSGBOX_DEFAULT
	closemessage
EisenCity_EventScript_ChooseThree::
	closemessage
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_ne VAR_RESULT, 0, EisenCity_EventScript_TagBattle
	special LoadPlayerParty
	goto EisenCity_EventScript_GoGetReady
	end

EisenCity_EventScript_TagBattle::
	switch VAR_STARTER_MON
	case 0, EisenCity_EventScript_TagBattleArmarouge
	case 1, EisenCity_EventScript_TagBattleEmpoleon
	case 2, EisenCity_EventScript_TagBattleChesnaught
	end

EisenCity_EventScript_TagBattleArmarouge::
	multi_2_vs_2 TRAINER_MAXIE_MAGMA_HIDEOUT, EisenCity_Text_ProxyDefeat, TRAINER_TABITHA_MAGMA_HIDEOUT, EisenCity_Text_CorbysDefeat, PARTNER_JAMES_ARMAROUGE
	goto EisenCity_EventScript_AfterTagBattle
	end

EisenCity_EventScript_TagBattleEmpoleon::
	multi_2_vs_2 TRAINER_MAXIE_MAGMA_HIDEOUT, EisenCity_Text_ProxyDefeat, TRAINER_TABITHA_MAGMA_HIDEOUT, EisenCity_Text_CorbysDefeat, PARTNER_JAMES_EMPOLEON
	goto EisenCity_EventScript_AfterTagBattle
	end

EisenCity_EventScript_TagBattleChesnaught::
	multi_2_vs_2 TRAINER_MAXIE_MAGMA_HIDEOUT, EisenCity_Text_ProxyDefeat, TRAINER_TABITHA_MAGMA_HIDEOUT, EisenCity_Text_CorbysDefeat, PARTNER_JAMES_CHESNAUGHT
	goto EisenCity_EventScript_AfterTagBattle
	end

EisenCity_EventScript_AfterTagBattle::
	switch VAR_RESULT
	case 1, EisenCity_EventScript_WeDidIt
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

EisenCity_EventScript_WeDidIt::
	lockall
	delay 30
	applymovement LOCALID_EISEN_JAMES, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox EisenCity_Text_DidYouSeeThat, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject @ one step down, so the text box does not cover the generals
	applymovement LOCALID_CAMERA, Common_Movement_WalkDown
	waitmovement 0
	fadeoutbgm 1
	applymovement LOCALID_EISEN_CORBYS, EisenCity_Movement_CorbysSneaks
	waitmovement 0
	msgbox EisenCity_Text_BehindYou, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_16
	addobject LOCALID_EISEN_DAUGHTER
	playse SE_M_RAZOR_WIND
	applymovement LOCALID_EISEN_DAUGHTER, EisenCity_Movement_DaughterRuns
	waitmovement 0
	playse SE_M_CUT
	applymovement LOCALID_EISEN_CORBYS, EisenCity_Movement_CorbysFlies
	waitmovement 0
	playse SE_M_DIVE
	removeobject LOCALID_EISEN_CORBYS
	applymovement LOCALID_EISEN_JAMES, EisenCity_Movement_JamesTurns
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_EISEN_PROXY, Common_Movement_WalkInPlaceFasterLeft
	call EisenCity_EventScript_SmallShake
	waitmovement 0
	delay 40
	msgbox EisenCity_Text_InTheLake, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_DAUGHTER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EisenCity_Text_SwordAndAList, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	applymovement LOCALID_EISEN_PROXY, EisenCity_Movement_FlyUp
	waitmovement 0
	removeobject LOCALID_EISEN_PROXY
	delay 30
	applymovement LOCALID_EISEN_DAUGHTER, EisenCity_Movement_DaughterWalksUp
	waitmovement 0
	msgbox EisenCity_Text_SupposedToFinishYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_JAMES, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox EisenCity_Text_BadMask, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Common_Movement_WalkUp
	waitmovement 0
	special RemoveCameraObject
	playse SE_M_EARTHQUAKE
	call EisenCity_EventScript_BigShake
	msgbox EisenCity_Text_WontCloseByItself, MSGBOX_DEFAULT
	msgbox EisenCity_Text_RedStone, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox EisenCity_Text_StoneIsWarm, MSGBOX_DEFAULT
EisenCity_EventScript_AreYouSure::
	msgbox EisenCity_Text_AreYouSure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, EisenCity_EventScript_ImSure
	msgbox EisenCity_Text_SmallPrint, MSGBOX_DEFAULT
	goto EisenCity_EventScript_AreYouSure
	end

EisenCity_EventScript_ImSure::
	closemessage
	setvar VAR_EISEN_CITY_STATE, 6
	playse SE_M_COSMIC_POWER
	special TurnRoomRed
	delay 40
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, TRUE
	special Script_DoHoleInTheSkyScene
	waitstate
	delay 40
	msgbox EisenCity_Text_ItsClosed, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ half a ship is still coming down
	playse SE_FALL
	delay 30
	applymovement LOCALID_EISEN_JAMES, EisenCity_Movement_JamesPoints
	waitmovement 0
	msgbox EisenCity_Text_HalfAShip, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_EISEN_MAGNUS_SHORE, EisenCity_Movement_MagnusTurns
	waitmovement 0
	msgbox EisenCity_Text_OneHand, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, EisenCity_Movement_CameraToCenter
	waitmovement 0
	playse SE_FALL
	delay 30
	clearflag FLAG_TEMP_1B
	addobject LOCALID_EISEN_HALF_SHIP
	applymovement LOCALID_EISEN_HALF_SHIP, EisenCity_Movement_FlyDown
	waitmovement 0
	playse SE_M_STRENGTH
	call EisenCity_EventScript_BigShake
	delay 30
	msgbox EisenCity_Text_PaintedRoof, MSGBOX_DEFAULT
	closemessage
	playse SE_M_VICEGRIP
	applymovement LOCALID_EISEN_HALF_SHIP, Common_Movement_WalkInPlaceFasterLeft
	call EisenCity_EventScript_SmallShake
	delay 16
	playse SE_M_VICEGRIP
	applymovement LOCALID_EISEN_HALF_SHIP, Common_Movement_WalkInPlaceFasterRight
	call EisenCity_EventScript_SmallShake
	delay 16
	playse SE_M_VICEGRIP
	applymovement LOCALID_EISEN_HALF_SHIP, Common_Movement_WalkInPlaceFasterUp
	call EisenCity_EventScript_SmallShake
	delay 40
	playse SE_M_RAZOR_WIND
	applymovement LOCALID_EISEN_HALF_SHIP, EisenCity_Movement_IntoTheLake
	waitmovement 0
	removeobject LOCALID_EISEN_HALF_SHIP
	playse SE_M_DIVE
	call EisenCity_EventScript_SmallShake
	delay 20
	applymovement LOCALID_CAMERA, EisenCity_Movement_CameraFromCenter
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_EISEN_MAGNUS_SHORE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EisenCity_Text_TeachMeThat, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_JAMES, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	msgbox EisenCity_Text_LastStone, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox EisenCity_Text_LookedAtMe, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox EisenCity_Text_MySister, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_DAUGHTER, EisenCity_Movement_DaughterLeaves
	waitmovement 0
	removeobject LOCALID_EISEN_DAUGHTER
	applymovement LOCALID_EISEN_JAMES, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox EisenCity_Text_JamesGoesHome, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_STARAPTOR, CRY_MODE_NORMAL
	applymovement LOCALID_EISEN_JAMES, EisenCity_Movement_FlyUp
	waitmovement 0
	removeobject LOCALID_EISEN_JAMES
	delay 20
	applymovement LOCALID_EISEN_SCARLET, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EisenCity_Text_ScarletGoesHome, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox EisenCity_Text_MagnusInvites, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HARDEN
	delay 40
	clearflag FLAG_HIDE_WESTVILLE_GYM_SCARLET
	setflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_EISEN_SCENE, 4
	warpsilent MAP_SOOTOPOLIS_CITY, 43, 39
	waitstate
	end

EisenCity_Movement_FlyDown:
	fly_down
	step_end

EisenCity_Movement_FlyUp:
	fly_up
	set_invisible
	step_end

EisenCity_Movement_CameraToCenter:
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

EisenCity_Movement_CameraFromCenter:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

@ facing up is its smallest picture
EisenCity_Movement_IntoTheLake:
	lock_facing_direction
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	set_invisible
	step_end

EisenCity_Movement_JamesStepsIn:
	walk_faster_down
	step_end

EisenCity_Movement_JamesTurns:
	jump_in_place_down
	emote_exclamation_mark
	delay_16
	step_end

EisenCity_Movement_JamesPoints:
	emote_exclamation_mark
	delay_16
	walk_in_place_faster_up
	step_end

EisenCity_Movement_MagnusTurns:
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_up
	step_end

EisenCity_Movement_CorbysSneaks:
	walk_slow_up
	delay_16
	step_end

EisenCity_Movement_CorbysFlies:
	lock_facing_direction
	jump_2_left
	unlock_facing_direction
	set_invisible
	step_end

EisenCity_Movement_DaughterRuns:
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_up
	step_end

EisenCity_Movement_DaughterWalksUp:
	walk_right
	walk_up
	step_end

EisenCity_Movement_DaughterLeaves:
	walk_fast_down
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end

EisenCity_EventScript_ManSkyOpen::
	msgbox EisenCity_Text_ManSkyOpen, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_ManSkyClosed::
	msgbox EisenCity_Text_ManSkyClosed, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_Woman1SkyClosed::
	msgbox EisenCity_Text_Woman1SkyClosed, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_NinjaBoySkyClosed::
	msgbox EisenCity_Text_NinjaBoySkyClosed, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_Boy1SkyClosed::
	msgbox EisenCity_Text_Boy1SkyClosed, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_ExpertFork::
	msgbox EisenCity_Text_ExpertFork, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_ExpertForkGone::
	msgbox EisenCity_Text_ExpertForkGone, MSGBOX_DEFAULT
	release
	end

EisenCity_Text_BirdsStop:
	.string "Every WINGULL in the city goes quiet at\n"
	.string "the same time.$"

EisenCity_Text_DownToTheLake:
	.string "A voice comes up through the ground,\n"
	.string "the railings and your belt buckle.\p"
	.string "MAGNUS: Everybody inside! Lock your\n"
	.string "doors!\p"
	.string "MAGNUS: Not you, {PLAYER}. Down to the\n"
	.string "lake. Now.$"

EisenCity_Text_HoleInMySky:
	.string "MAGNUS: There you are.\p"
	.string "Somebody put a hole in my sky.$"

EisenCity_Text_ScarletHoldsIt:
	.string "SCARLET: I can't close it! I can only\n"
	.string "stop it from getting any bigger!$"

EisenCity_Text_NailedOpen:
	.string "MAGNUS: Three spears came through\n"
	.string "before she got here. They landed in my\l"
	.string "streets, and they are nailing the sky\l"
	.string "open.\p"
	.string "They're metal. I could pull them out\n"
	.string "from here with one hand.\p"
	.string "But there are people holding on to\n"
	.string "them, and they won't let go.\p"
	.string "I'd rather not throw people into space.\n"
	.string "I have been working on that.$"

EisenCity_Text_JamesDontLook:
	.string "JAMES: Sorry I'm late! I stopped to look\n"
	.string "at it.\p"
	.string "Don't look at it. It looks back.$"

EisenCity_Text_ScarletYoureYou:
	.string "SCARLET: JAMES? …You're you.\p"
	.string "JAMES: I'm me. I'm really, really sorry\n"
	.string "about the SPACE CENTER.\p"
	.string "SCARLET: Later! Hold my bag!$"

EisenCity_Text_WhereTheyAre:
	.string "MAGNUS: One spear is up the hill on this\n"
	.string "side of the lake.\p"
	.string "One is on the grass, straight across\n"
	.string "the water.\p"
	.string "The last one is in front of the cave.\n"
	.string "Take the long way around, past the\l"
	.string "MART.\p"
	.string "Make them let go. I will do the rest.$"

EisenCity_Text_JamesStays:
	.string "JAMES: I'll stay with SCARLET. If she\n"
	.string "falls over, the sky falls in.\p"
	.string "STARAPTOR will come and get you when a\n"
	.string "spear is out.\p"
	.string "JAMES: And {PLAYER}? Thanks for coming\n"
	.string "to get me.$"

EisenCity_Text_JamesGuards:
	.string "JAMES: Nobody's getting past me.\p"
	.string "SCARLET's bag is really heavy. I think\n"
	.string "there's a frying pan in it.$"

EisenCity_Text_ScarletCantMove:
	.string "Both of her hands are up, and her\n"
	.string "fingers are shaking.\p"
	.string "SCARLET: The POKéMON CENTER is still\n"
	.string "open. Go there if you need it.\p"
	.string "I'll be right here. I really can't be\n"
	.string "anywhere else.$"

EisenCity_Text_ScarletHurry:
	.string "SCARLET: I can't hold the sky AND watch\n"
	.string "my back!$"

EisenCity_Text_MagnusBoots:
	.string "MAGNUS: I have hold of their boots.\n"
	.string "Metal boots, in MY city.\p"
	.string "They can't take a step until I let go.$"

EisenCity_Text_JamesYouOkay:
	.string "JAMES: You okay? Good. Me too. Mostly.$"

EisenCity_Text_GeneralsStuck:
	.string "PROXY: Tell him to let go of our boots!\p"
	.string "CORBYS: …Mine are stuck too.$"

EisenCity_Text_FightThem:
	.string "Fight PROXY and CORBYS with JAMES?$"

EisenCity_Text_NotYet:
	.string "JAMES: Okay. They're not going\n"
	.string "anywhere.$"

EisenCity_Text_LetGoOfTheirBoots:
	.string "MAGNUS: I am letting go of their boots.\n"
	.string "Three. Two. One.$"

EisenCity_Text_SpearHums:
	.string "The spear hums. Red light runs up\n"
	.string "through it and into the sky.\p"
	.string "It's still being held in place.$"

EisenCity_Text_StillHeld:
	.string "The spear is still humming. Somebody\n"
	.string "else is holding on to it.$"

EisenCity_Text_SpearShakes:
	.string "The spear stops humming.\p"
	.string "Then it starts to shake.$"

EisenCity_Text_WorkingForHim:
	.string "GRUNT: …Do you have any idea what HE is\n"
	.string "going to say about this?\p"
	.string "GRUNT: I vote we never find out.$"

EisenCity_Text_MagnusOne:
	.string "MAGNUS's voice comes up through the\n"
	.string "ground.\p"
	.string "MAGNUS: One. That leaves two.$"

EisenCity_Text_MagnusTwo:
	.string "MAGNUS's voice comes up through the\n"
	.string "ground.\p"
	.string "MAGNUS: Two. The hole is starting to\n"
	.string "pull at the edges. One more.$"

EisenCity_Text_MagnusThree:
	.string "MAGNUS's voice comes up through the\n"
	.string "ground.\p"
	.string "MAGNUS: Three. Come back to the lake.\n"
	.string "Quickly, please.$"

EisenCity_Text_StaraptorRide:
	.string "JAMES's STARAPTOR lands next to you.\p"
	.string "Ride back to the lake?$"

EisenCity_Text_StaraptorGrabsYou:
	.string "JAMES's STARAPTOR doesn't land. It\n"
	.string "grabs you by the BAG and keeps flying.$"

EisenCity_Text_Guard1Intro:
	.string "HE said to hold the spear. HE didn't say\n"
	.string "anything about kids on the stairs.$"

EisenCity_Text_Guard1Defeat:
	.string "I'm still holding it. A little.$"

EisenCity_Text_Guard1Post:
	.string "I've decided I'm on a break.$"

EisenCity_Text_Guard2Intro:
	.string "It's too high up here, it's too bright,\n"
	.string "and now there's YOU.$"

EisenCity_Text_Guard2Defeat:
	.string "Okay. Okay! Letting go!$"

EisenCity_Text_Guard2Post:
	.string "I let go. My friend by the stairs didn't.$"

EisenCity_Text_Guard3Intro:
	.string "Nice grass. HE wants half of it.$"

EisenCity_Text_Guard3Defeat:
	.string "I was only here for the grass.$"

EisenCity_Text_Guard3Post:
	.string "Tell HIM I fought really hard.$"

EisenCity_Text_Guard4Intro:
	.string "This spear is as old as a star. Standing\n"
	.string "next to it is my whole job.$"

EisenCity_Text_Guard4Defeat:
	.string "I just lost my whole job.$"

EisenCity_Text_Guard4Post:
	.string "What do I do now? I only know spears.$"

EisenCity_Text_Guard5Intro:
	.string "Half of this town, half of the next one.\n"
	.string "HE is very fair about it.$"

EisenCity_Text_Guard5Defeat:
	.string "That was more than half of my team!$"

EisenCity_Text_Guard5Post:
	.string "You didn't leave me half of anything.$"

EisenCity_Text_Guard6Intro:
	.string "That old man won't stop talking. PLEASE\n"
	.string "fight me.$"

EisenCity_Text_Guard6Defeat:
	.string "Finally. Some quiet.$"

EisenCity_Text_Guard6Post:
	.string "Now he is telling me about his knees.$"

EisenCity_Text_SkyIsLoose:
	.string "SCARLET: It's moving! It's closing! I've\n"
	.string "got it. I've got it…$"

EisenCity_Text_SomethingComing:
	.string "JAMES: Something's coming through!$"

EisenCity_Text_ProxyThreeSpears:
	.string "PROXY: Three spears. Do you know how\n"
	.string "long it takes to make ONE?\p"
	.string "CORBYS: It takes a star.\p"
	.string "PROXY: It takes a STAR, {PLAYER}.$"

EisenCity_Text_IvoryInMyPocket:
	.string "PROXY: First IVORY stops answering.\n"
	.string "Now this. Where is he?\p"
	.string "JAMES: He's in my pocket.\p"
	.string "CORBYS: …What does that mean?\p"
	.string "JAMES: It means he's in my pocket.$"

EisenCity_Text_CorbysTheWitch:
	.string "CORBYS: The witch is the last thing\n"
	.string "holding that door.\p"
	.string "Take her, and the whole army comes\n"
	.string "through.$"

EisenCity_Text_HandsFull:
	.string "SCARLET: I can't let go!\p"
	.string "MAGNUS: I have three spears hanging\n"
	.string "over my own roof. My hands are full.\p"
	.string "MAGNUS: JAMES. {PLAYER}. They're yours.$"

EisenCity_Text_ScarletGives:
	.string "A little red light runs down from the\n"
	.string "sky, through SCARLET, and into your\l"
	.string "POKé BALLS.\p"
	.string "SCARLET: That's all I can spare!$"

EisenCity_Text_BehindYourHouse:
	.string "JAMES: You and me. Just like behind your\n"
	.string "house, with the sticks.\p"
	.string "JAMES: We're a lot better at it now.$"

EisenCity_Text_PickThree:
	.string "JAMES: Pick three. Ready?$"

EisenCity_Text_GoGetReady:
	.string "JAMES: Then go, fast! We'll keep them\n"
	.string "busy!\p"
	.string "MAGNUS: They're wearing metal boots.\n"
	.string "They will be very busy.$"

EisenCity_Text_ProxyDefeat:
	.string "Get UP, CORBYS! Get up!$"

EisenCity_Text_CorbysDefeat:
	.string "…Not… by… children…$"

EisenCity_Text_DidYouSeeThat:
	.string "JAMES: We did it! Did you see that? Did\n"
	.string "you SEE that? We just…$"

EisenCity_Text_BehindYou:
	.string "SCARLET: JAMES! Behind you!$"

EisenCity_Text_InTheLake:
	.string "PROXY: …You threw CORBYS in the lake.\p"
	.string "HIS DAUGHTER: He'll float. He's mostly\n"
	.string "cape.$"

EisenCity_Text_SwordAndAList:
	.string "PROXY: HE gave you everything!\p"
	.string "HIS DAUGHTER: HE gave me a sword and a\n"
	.string "list.\p"
	.string "I'm done with the list.\p"
	.string "PROXY: You know HE will come down here\n"
	.string "HIMSELF now.\p"
	.string "HIS DAUGHTER: I know.$"

EisenCity_Text_SupposedToFinishYou:
	.string "HIS DAUGHTER: I was supposed to finish\n"
	.string "you today.\p"
	.string "I've had a lot of time to think about it.\n"
	.string "About four hours.\p"
	.string "My name is MORA. HE picked it. I like it\n"
	.string "anyway.$"

EisenCity_Text_BadMask:
	.string "JAMES: I know that voice. When IVORY\n"
	.string "had me, somebody kept loosening my\l"
	.string "mask at night.\p"
	.string "JAMES: That was you.\p"
	.string "MORA: …It was a bad mask.$"

EisenCity_Text_WontCloseByItself:
	.string "SCARLET: This is so nice! Please hurry!\n"
	.string "It won't close by itself!$"

EisenCity_Text_RedStone:
	.string "MORA: You have the red stone. It makes\n"
	.string "a thing true, if you mean it.\p"
	.string "MORA: So hold it up, and tell the sky\n"
	.string "that it was never open.$"

EisenCity_Text_StoneIsWarm:
	.string "You hold up the red stone.\p"
	.string "It gets warm. It wants to know\n"
	.string "something.$"

EisenCity_Text_AreYouSure:
	.string "Are you sure?$"

EisenCity_Text_SmallPrint:
	.string "MAGNUS: This is not the time to read the\n"
	.string "small print!$"

EisenCity_Text_ItsClosed:
	.string "SCARLET: …It's closed.\p"
	.string "SCARLET: I'm going to sit down now.\n"
	.string "Nobody talk to me for a minute.$"

EisenCity_Text_HalfAShip:
	.string "JAMES: Um. One of those ships was\n"
	.string "halfway through when it closed.\p"
	.string "JAMES: HALF OF IT IS STILL COMING!$"

EisenCity_Text_OneHand:
	.string "MAGNUS sighs, and holds up one hand.$"

EisenCity_Text_PaintedRoof:
	.string "Half of a spaceship stops in the air,\n"
	.string "one foot above the POKéMON CENTER.\p"
	.string "MAGNUS: I just had that roof painted.$"

EisenCity_Text_TeachMeThat:
	.string "JAMES: …Can you teach me that?\p"
	.string "MAGNUS: No.$"

EisenCity_Text_LastStone:
	.string "MORA: There is one stone left. The\n"
	.string "orange one. HE knows where it is.\p"
	.string "HE only ever told us one thing about it.\n"
	.string "It costs something you love.$"

EisenCity_Text_LookedAtMe:
	.string "MORA: And then HE looked at me.\p"
	.string "That was the night I started loosening\n"
	.string "masks.$"

EisenCity_Text_MySister:
	.string "MORA: I'm going back for my sister. Bad\n"
	.string "temper, metal arm.\p"
	.string "If you see her before I do, duck.$"

EisenCity_Text_JamesGoesHome:
	.string "JAMES: I should go home. Somebody has\n"
	.string "to tell my mom I'm not dead.\p"
	.string "And your mom. Yours is scarier.\p"
	.string "You've got one TROPHY to go. Then it's\n"
	.string "the POKéMON LEAGUE. Like we said.\p"
	.string "JAMES: Race you there!$"

EisenCity_Text_ScarletGoesHome:
	.string "SCARLET: I'll walk home. I've had enough\n"
	.string "sky for one day.\p"
	.string "There are two boys and a husband in my\n"
	.string "STRONGHOLD, and nobody is watching the\l"
	.string "stove.$"

EisenCity_Text_MagnusInvites:
	.string "MAGNUS: Now. You have seven TROPHIES,\n"
	.string "and you saved my city.\p"
	.string "If I went easy on you after that, it\n"
	.string "would be an insult.\p"
	.string "The STRONGHOLD is open. It was never\n"
	.string "locked, you know. I was holding the\l"
	.string "door.$"

EisenCity_Text_ManSkyOpen:
	.string "I came up here for the view. I'm not\n"
	.string "going to miss THIS.$"

EisenCity_Text_ManSkyClosed:
	.string "I saw the whole thing! A hole in the sky,\n"
	.string "a ship folded in half, and a lady with a\l"
	.string "sword!\p"
	.string "Best trip of my life.$"

EisenCity_Text_Woman1SkyClosed:
	.string "My laundry was outside the whole time.\n"
	.string "It came back pink.$"

EisenCity_Text_NinjaBoySkyClosed:
	.string "Somebody with green skin ran past our\n"
	.string "house! She was SO fast!\p"
	.string "I'm going to be green when I grow up.$"

EisenCity_Text_Boy1SkyClosed:
	.string "MAGNUS folded up a SPACESHIP! With one\n"
	.string "hand!\p"
	.string "I tried it with a spoon. The spoon won.$"

EisenCity_Text_ExpertFork:
	.string "I have watched this cave for sixty\n"
	.string "years. I'm not leaving because\l"
	.string "somebody stuck a fork in front of it.$"

EisenCity_Text_ExpertForkGone:
	.string "Good. The fork is gone.\p"
	.string "Who eats with a fork that big?$"

@ ------------------------------------------------------------------ Registones: the two doctors after gym 8
EisenCity_EventScript_TwoDoctors::
	lockall
	setvar VAR_TEMP_1, 0
	special StorePlayerCoordsInVars
	goto_if_ne VAR_0x8004, 31, EisenCity_EventScript_TwoDoctorsWait
	goto_if_ne VAR_0x8005, 33, EisenCity_EventScript_TwoDoctorsWait
	delay 30
	playse SE_PIN
	applymovement LOCALID_EISEN_BRUSE_LUNCH, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox EisenCity_Text_EightOutOfEight, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EISEN_BRUSE_LUNCH, EisenCity_Movement_BruseToPlayer
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	goto EisenCity_EventScript_TwoDoctorsScene

@ The player came back another way: they wait to be talked to
EisenCity_EventScript_TwoDoctorsWait::
	releaseall
	end

EisenCity_EventScript_TwoDoctorsTalk::
	lockall
	applymovement LOCALID_EISEN_BRUSE_LUNCH, Common_Movement_FacePlayer
	applymovement LOCALID_EISEN_RICHARDS, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EisenCity_Text_EightOutOfEight, MSGBOX_DEFAULT
EisenCity_EventScript_TwoDoctorsScene::
	msgbox EisenCity_Text_Shawarma, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_STRENGTH
	msgbox EisenCity_Text_VeryLongArm, MSGBOX_DEFAULT
	closemessage
	call EisenCity_EventScript_RichardsWalksOver
	msgbox EisenCity_Text_HoldThemUp, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 20
	playse SE_NOTE_C
	delay 16
	playse SE_NOTE_E
	delay 16
	playse SE_NOTE_G
	delay 16
	playse SE_NOTE_C_HIGH
	delay 16
	playse SE_NOTE_C_HIGH
	delay 40
	msgbox EisenCity_Text_SameNote, MSGBOX_DEFAULT
	closemessage
	special StorePlayerCoordsInVars
	call_if_eq VAR_0x8004, 31, EisenCity_EventScript_LookAtTheCave
	msgbox EisenCity_Text_TwentyYears, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1C
	removeobject LOCALID_EISEN_BRUSE_LUNCH
	removeobject LOCALID_EISEN_RICHARDS
	setvar VAR_EISEN_CITY_STATE, 7
	playse SE_EXIT
	delay 40
	fadeinbgm 1
	fadescreen FADE_FROM_BLACK
	releaseall
	end

EisenCity_EventScript_RichardsWalksOver::
	special StorePlayerCoordsInVars
	goto_if_ne VAR_0x8004, 31, Common_EventScript_NopReturn
	goto_if_ne VAR_0x8005, 33, Common_EventScript_NopReturn
	applymovement LOCALID_EISEN_RICHARDS, EisenCity_Movement_RichardsToPlayer
	waitmovement 0
	return

@ Only from the gym door, where the way up to the cave is a straight line
EisenCity_EventScript_LookAtTheCave::
	goto_if_ne VAR_0x8005, 33, Common_EventScript_NopReturn
	copyobjectxytoperm LOCALID_EISEN_BRUSE_LUNCH
	copyobjectxytoperm LOCALID_EISEN_RICHARDS
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, EisenCity_Movement_CameraToCave
	waitmovement 0
	delay 20
	playse SE_NOTE_C_HIGH
	delay 30
	playse SE_PIN
	applymovement LOCALID_SOOTOPOLIS_EXPERT, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	applymovement LOCALID_CAMERA, EisenCity_Movement_CameraFromCave
	waitmovement 0
	special RemoveCameraObject
	return

EisenCity_Movement_BruseToPlayer:
	walk_right
	walk_up
	step_end

EisenCity_Movement_RichardsToPlayer:
	walk_left
	walk_up
	walk_up
	step_end

EisenCity_Movement_CameraToCave:
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

EisenCity_Movement_CameraFromCave:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	step_end

@ ------------------------------------------------------------------ Registones: the old man lets you in
EisenCity_EventScript_ExpertCaveSings::
	msgbox EisenCity_Text_NobodyGoesIn, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 20
	playse SE_NOTE_C
	delay 16
	playse SE_NOTE_E
	delay 16
	playse SE_NOTE_G
	delay 16
	playse SE_NOTE_C_HIGH
	delay 60
	playse SE_NOTE_C
	delay 24
	playse SE_NOTE_E
	delay 24
	playse SE_NOTE_G
	delay 24
	playse SE_NOTE_C_HIGH
	delay 40
	playse SE_PIN
	applymovement LOCALID_SOOTOPOLIS_EXPERT, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox EisenCity_Text_ItSings, MSGBOX_DEFAULT
	closemessage
	special StorePlayerCoordsInVars
	call_if_eq VAR_0x8004, 30, EisenCity_EventScript_ExpertStepsRight
	call_if_ne VAR_0x8004, 30, EisenCity_EventScript_ExpertStepsLeft
	setvar VAR_EISEN_CITY_STATE, 8
	fadeinbgm 1
	msgbox EisenCity_Text_DontKeepItWaiting, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_ExpertStepsLeft::
	applymovement LOCALID_SOOTOPOLIS_EXPERT, EisenCity_Movement_ExpertStepsLeft
	waitmovement 0
	copyobjectxytoperm LOCALID_SOOTOPOLIS_EXPERT
	return

EisenCity_EventScript_ExpertStepsRight::
	applymovement LOCALID_SOOTOPOLIS_EXPERT, EisenCity_Movement_ExpertStepsRight
	waitmovement 0
	copyobjectxytoperm LOCALID_SOOTOPOLIS_EXPERT
	return

EisenCity_Movement_ExpertStepsLeft:
	walk_left
	walk_in_place_faster_down
	step_end

EisenCity_Movement_ExpertStepsRight:
	walk_right
	walk_in_place_faster_down
	step_end

EisenCity_EventScript_ExpertFreeAfternoon::
	msgbox EisenCity_Text_FreeAfternoon, MSGBOX_DEFAULT
	release
	end

EisenCity_EventScript_ExpertHobby::
	msgbox EisenCity_Text_Hobby, MSGBOX_DEFAULT
	release
	end

EisenCity_Text_EightOutOfEight:
	.string "DR. BRUSE: {PLAYER}! Eight out of eight!\p"
	.string "DR. BRUSE: I'd clap, but my hands are\n"
	.string "full.$"

EisenCity_Text_Shawarma:
	.string "DR. BRUSE is eating a SHAWARMA. He\n"
	.string "looks like he hasn't slept since the sky\l"
	.string "closed.\p"
	.string "DR. BRUSE: There's a place behind the\n"
	.string "POKéMART. You save a city, you sit down,\l"
	.string "and you eat.\p"
	.string "DR. BRUSE: I've had it nine times.$"

EisenCity_Text_VeryLongArm:
	.string "An arm reaches over DR. BRUSE's\n"
	.string "shoulder and takes a napkin.\p"
	.string "It's a very long arm. It keeps going.\p"
	.string "DR. RICHARDS is on the other end of it,\n"
	.string "standing much too far away.$"

EisenCity_Text_HoldThemUp:
	.string "DR. RICHARDS: {PLAYER}! BRUSE called me\n"
	.string "about your stones. I ran the whole way.\p"
	.string "DR. RICHARDS: Well, my legs did. The rest\n"
	.string "of me caught up around ROUTE 128.\p"
	.string "DR. RICHARDS: Would you hold them up\n"
	.string "for me? All five, please.$"

EisenCity_Text_SameNote:
	.string "The five stones hum. It's the same\n"
	.string "note, five times.\p"
	.string "DR. BRUSE: My teeth hurt.\p"
	.string "DR. RICHARDS: Yours too? Good! Then I'm\n"
	.string "not imagining it.\p"
	.string "DR. RICHARDS: Turn around, {PLAYER}.\n"
	.string "Slowly… There! It's louder toward the\l"
	.string "north.\p"
	.string "DR. RICHARDS: They aren't singing.\n"
	.string "They're pointing.$"

EisenCity_Text_TwentyYears:
	.string "DR. BRUSE: That's the CAVE OF ORIGIN.\n"
	.string "The man in front of it told me to go\l"
	.string "away. I said please. He told me to go\l"
	.string "away again.\p"
	.string "DR. RICHARDS: Something in there is\n"
	.string "humming back.\p"
	.string "DR. RICHARDS: I've looked for it for\n"
	.string "twenty years, {PLAYER}. In deserts. In\l"
	.string "oceans. Once in my wife's garden. She\l"
	.string "still brings that up.\p"
	.string "DR. RICHARDS: Every REGI you met was\n"
	.string "built around a stone. If I'm right,\l"
	.string "there's one more. And it was built\l"
	.string "around nothing.\p"
	.string "DR. RICHARDS: We'll go on ahead. My arms\n"
	.string "are already halfway there.\p"
	.string "DR. BRUSE: I'll bring lunch.$"

EisenCity_Text_NobodyGoesIn:
	.string "This is the CAVE OF ORIGIN. Nobody goes\n"
	.string "in until it sings.\p"
	.string "My father stood here. His mother stood\n"
	.string "here before him. It never sang. Not one\l"
	.string "note.\p"
	.string "Two doctors came by. I told them the\n"
	.string "same thing. One of them went around me.\p"
	.string "He didn't walk around me. He just sort\n"
	.string "of… went.\p"
	.string "The other one said sorry about it for\n"
	.string "ten minutes, so I let him in too.\p"
	.string "But you, young one, you'll have to wait\n"
	.string "until…$"

EisenCity_Text_ItSings:
	.string "The five stones hum in your BAG.\p"
	.string "Deep inside the cave, something hums\n"
	.string "back.\p"
	.string "…\p"
	.string "Sixty years. Sixty years I've stood\n"
	.string "here.\p"
	.string "And I was about to go to lunch.$"

EisenCity_Text_DontKeepItWaiting:
	.string "Go on! Don't keep it waiting. This family\n"
	.string "has done enough of that.$"

EisenCity_Text_FreeAfternoon:
	.string "I have the whole afternoon free. It's\n"
	.string "the first one since I was nine.\p"
	.string "What do people do?$"

EisenCity_Text_Hobby:
	.string "I heard it walk past me. It nodded. I\n"
	.string "nodded. It was a good moment.\p"
	.string "They tell me I should find a hobby. So\n"
	.string "this morning I went and watched a\l"
	.string "different cave.$"

@ ------------------------------------------------------------------ Registones: people who live here
EisenCity_Text_Woman2:
	.string "I can hear through walls. It sounds like\n"
	.string "fun, doesn't it?\p"
	.string "My neighbor is learning the trumpet.$"

EisenCity_Text_Woman2SkyClosed:
	.string "When the sky closed, nobody in this\n"
	.string "city made a sound for a whole hour.\p"
	.string "It was the best hour of my life.$"

EisenCity_Text_Maniac:
	.string "I've got eyes in the back of my head.\n"
	.string "Two of them.\p"
	.string "It's not all fun. Do you know what two\n"
	.string "pairs of glasses cost?$"

EisenCity_Text_ManiacSkyClosed:
	.string "I watched the ship come down and the\n"
	.string "guards run away.\p"
	.string "At the same time. In opposite\n"
	.string "directions.$"

EisenCity_Text_Girl:
	.string "My hair changes color when I'm happy.\p"
	.string "It never did that before we moved here.$"

EisenCity_Text_GirlSkyClosed:
	.string "My hair went white when the spears\n"
	.string "came down.\p"
	.string "MAGNUS says it looks good on me. He's\n"
	.string "got white hair, too.$"

EisenCity_Text_BlackBelt:
	.string "I can lift a WAILORD over my head.\p"
	.string "The WAILORD doesn't like it, so I\n"
	.string "stopped.$"

EisenCity_Text_BlackBeltSkyClosed:
	.string "I held up one of the spears with my\n"
	.string "bare hands!\p"
	.string "MAGNUS says he was already holding it.\n"
	.string "We held it together. That's teamwork.$"

EisenCity_Text_Boy2:
	.string "I can walk on the ceiling!\p"
	.string "I just can't get down again. My mom\n"
	.string "uses a broom.$"

EisenCity_Text_Boy2SkyClosed:
	.string "I was on the ceiling when it happened.\p"
	.string "You all saw the sky open. I saw the\n"
	.string "floor open.$"

@ Registones: people in the redrawn town
Eisen_EventScript_Welder::
	goto_if_set FLAG_BADGE08_GET, Eisen_EventScript_WelderAfter
	msgbox Eisen_Text_Welder, MSGBOX_NPC
	end

Eisen_EventScript_WelderAfter::
	msgbox Eisen_Text_WelderAfter, MSGBOX_NPC
	end

Eisen_Text_Welder:
	.string "Four times this week I've screwed that\n"
	.string "lamp back on. Four times!\p"
	.string "He walks by, and it follows him down the\n"
	.string "street like a puppy.$"

Eisen_Text_WelderAfter:
	.string "That lamp hasn't moved in days!\p"
	.string "I almost miss it. Almost.$"

Eisen_EventScript_Tram::
	goto_if_set FLAG_BADGE08_GET, Eisen_EventScript_TramAfter
	msgbox Eisen_Text_Tram, MSGBOX_NPC
	end

Eisen_EventScript_TramAfter::
	msgbox Eisen_Text_TramAfter, MSGBOX_NPC
	end

Eisen_Text_Tram:
	.string "I'm waiting for the tram. It's a little\n"
	.string "late.\p"
	.string "You can see it from here. It's the red\n"
	.string "one, over the lake.$"

Eisen_Text_TramAfter:
	.string "The tram is back on the ground!\p"
	.string "It smells like fish now. All the fish\n"
	.string "smell like tram.$"

Eisen_EventScript_Coins::
	goto_if_set FLAG_BADGE08_GET, Eisen_EventScript_CoinsAfter
	msgbox Eisen_Text_Coins, MSGBOX_NPC
	end

Eisen_EventScript_CoinsAfter::
	msgbox Eisen_Text_CoinsAfter, MSGBOX_NPC
	end

Eisen_Text_Coins:
	.string "Never carry coins in EISEN CITY!\p"
	.string "My whole allowance flew out of my\n"
	.string "pocket. It's orbiting a church bell.$"

Eisen_Text_CoinsAfter:
	.string "MAGNUS brought my allowance back! With\n"
	.string "interest! It was a very small bag.$"

Eisen_EventScript_Buttons::
	goto_if_set FLAG_BADGE08_GET, Eisen_EventScript_ButtonsAfter
	msgbox Eisen_Text_Buttons, MSGBOX_NPC
	end

Eisen_EventScript_ButtonsAfter::
	msgbox Eisen_Text_ButtonsAfter, MSGBOX_NPC
	end

Eisen_Text_Buttons:
	.string "See my coat? Wooden buttons. My teeth?\n"
	.string "Also wood.\p"
	.string "I've lived here for sixty years, dear. I\n"
	.string "know how to dress.$"

Eisen_Text_ButtonsAfter:
	.string "I bought a coat with a ZIPPER today.\p"
	.string "What a time to be alive!$"

