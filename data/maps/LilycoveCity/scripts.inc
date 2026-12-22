LilycoveCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, LilycoveCity_OnLoad
	.byte 0

LilycoveCity_OnTransition:
	setflag FLAG_VISITED_LILYCOVE_CITY
	setvar VAR_CONTEST_HALL_STATE, 0
	setflag FLAG_HIDE_LILYCOVE_CONTEST_HALL_REPORTER
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	call LilycoveCity_EventScript_SetMaskedBoy
	call LilycoveCity_EventScript_SetBruse
	setflag FLAG_TEMP_11 @ WADE, in front of the school
	call_if_eq VAR_POST_GAME_STATE, 8, LilycoveCity_EventScript_WadeIsKnocking
	end

LilycoveCity_EventScript_WadeIsKnocking::
	clearflag FLAG_TEMP_11
	setvar VAR_TEMP_2, 1
	return

@ Registones: the school doesn't answer, and neither does the door
LilycoveCity_EventScript_WadeAtTheDoor11::
	lockall
	setvar VAR_TEMP_2, 0
	call LilycoveCity_EventScript_Knocking
	applymovement LOCALID_SALEM_WADE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	goto LilycoveCity_EventScript_WadeTalks
	end

LilycoveCity_EventScript_WadeAtTheDoor12::
	lockall
	setvar VAR_TEMP_2, 0
	call LilycoveCity_EventScript_Knocking
	applymovement LOCALID_SALEM_WADE, LilycoveCity_Movement_WadeStepsOver
	waitmovement 0
	goto LilycoveCity_EventScript_WadeTalks
	end

LilycoveCity_EventScript_Knocking::
	playse SE_WALL_HIT
	delay 16
	playse SE_WALL_HIT
	delay 16
	playse SE_WALL_HIT
	delay 30
	msgbox LilycoveCity_Text_WadeKnocks, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_SALEM_WADE, Common_Movement_ExclamationMark
	waitmovement 0
	return

LilycoveCity_EventScript_WadeTalks::
	msgbox LilycoveCity_Text_WadeAgain, MSGBOX_DEFAULT
	msgbox LilycoveCity_Text_WadeSeriousFace, MSGBOX_DEFAULT
	msgbox LilycoveCity_Text_WadeTruck, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LilycoveCity_Text_WadeFoughtThem, MSGBOX_DEFAULT
	msgbox LilycoveCity_Text_WadeClue, MSGBOX_DEFAULT
	closemessage
	delay 10
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_LetWadePast
	applymovement LOCALID_SALEM_WADE, LilycoveCity_Movement_WadeRuns
	waitmovement 0
	removeobject LOCALID_SALEM_WADE
	setvar VAR_POST_GAME_STATE, 9
	setvar VAR_TEMP_2, 0
	releaseall
	end

LilycoveCity_Movement_WadeStepsOver:
	walk_right
	walk_in_place_faster_down
	step_end

LilycoveCity_Movement_LetWadePast:
	lock_facing_direction
	walk_in_place_faster_down
	unlock_facing_direction
	step_end

LilycoveCity_Movement_WadeRuns:
	jump_2_down
	walk_faster_down
	walk_faster_down
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	step_end


@ Registones: DR. BRUSE waits on the beach from the masked boy's attack until he has his GAMMA STONE back
LilycoveCity_EventScript_SetBruse::
	setflag FLAG_HIDE_SALEM_BRUSE
	goto_if_lt VAR_SALEM_STATE, 1, Common_EventScript_NopReturn
	goto_if_ge VAR_STRIKES_LAB_STATE, 2, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_SALEM_BRUSE
	return

@ Registones: JAMES went after the BLACK HAND alone. IVORY sends him back with a mask on.
@ VAR_SALEM_STATE: 0 = the masked boy is waiting (from the sixth badge on), 1 = you know who he is
LilycoveCity_EventScript_SetMaskedBoy::
	setflag FLAG_HIDE_SALEM_MASKED_BOY
	setflag FLAG_HIDE_SALEM_JAMES
	setvar VAR_TEMP_1, 0
	goto_if_unset FLAG_BADGE06_GET, Common_EventScript_NopReturn
	goto_if_ge VAR_SALEM_STATE, 1, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	return

LilycoveCity_OnLoad:
	call_if_unset FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_SetWailmerMetatiles
	end

LilycoveCity_EventScript_SetWailmerMetatiles::
	setmetatile 76, 12, METATILE_Lilycove_Wailmer0, TRUE
	setmetatile 77, 12, METATILE_Lilycove_Wailmer1, TRUE
	setmetatile 76, 13, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 13, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 76, 14, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 77, 14, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 76, 15, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 77, 15, METATILE_Lilycove_Wailmer3, TRUE
	setmetatile 77, 16, METATILE_Lilycove_Wailmer0_Alt, TRUE
	setmetatile 78, 16, METATILE_Lilycove_Wailmer1_Alt, TRUE
	setmetatile 77, 17, METATILE_Lilycove_Wailmer2, TRUE
	setmetatile 78, 17, METATILE_Lilycove_Wailmer3, TRUE
	return

LilycoveCity_EventScript_BerryGentleman::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_LILYCOVE_RECEIVED_BERRY, LilycoveCity_EventScript_ReceivedBerry
	msgbox LilycoveCity_Text_BerrySuitsYou, MSGBOX_DEFAULT
	giverandomberry BERRY_ID_CHERI, BERRY_ID_SITRUS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_LILYCOVE_RECEIVED_BERRY
	msgbox LilycoveCity_Text_BecauseYoureTrainer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ReceivedBerry::
	msgbox LilycoveCity_Text_PokeblocksSuitPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man3::
	msgbox LilycoveCity_Text_ContestHallInTown, MSGBOX_NPC
	end

LilycoveCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_GirlAquaGone
	msgbox LilycoveCity_Text_StrangeCaveInCove, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_GirlAquaGone::
	msgbox LilycoveCity_Text_GoingToMoveDeleterForHMs, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_RichBoy::
	msgbox LilycoveCity_Text_ImFromKanto, MSGBOX_NPC
	end

LilycoveCity_EventScript_Sailor2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Sailor2AquaGone
	msgbox LilycoveCity_Text_TeamAquaBeenTrainingWailmer, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor2AquaGone::
	msgbox LilycoveCity_Text_SomeonePuntedTeamAquaOut, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_Woman2AquaGone
	msgbox LilycoveCity_Text_SomeoneStoleMyPokemon, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Woman2AquaGone::
	msgbox LilycoveCity_Text_MissingPokemonCameBack, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Man2::
	msgbox LilycoveCity_Text_ImArtDealer, MSGBOX_NPC
	end

LilycoveCity_EventScript_ExpertM1::
	msgbox LilycoveCity_Text_SeaRemainsForeverYoung, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertF::
	msgbox LilycoveCity_Text_SixtyYearsAgoHusbandProposed, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ExpertM2::
	lock
	faceplayer
	goto_if_set FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE, LilycoveCity_EventScript_ExpertM2AquaGone
	msgbox LilycoveCity_Text_TeamAquaRenovatedCavern, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_ExpertM2AquaGone::
	msgbox LilycoveCity_Text_TeamAquaLotGoneForGood, MSGBOX_DEFAULT
	release
	end

LilycoveCity_EventScript_Sailor1::
	msgbox LilycoveCity_Text_HeardTowerCalledSkyPillar, MSGBOX_NPC
	end

LilycoveCity_EventScript_FatMan::
	msgbox LilycoveCity_Text_SawTallTowerOnRoute131, MSGBOX_NPC
	end

LilycoveCity_EventScript_Man1::
	lockall
	msgbox LilycoveCity_Text_JustArrivedAndSawRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_MAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_Woman1::
	lockall
	msgbox LilycoveCity_Text_HoneymoonVowToSeeRarePokemon, MSGBOX_NPC
	applymovement LOCALID_LILYCOVE_WOMAN_1, Common_Movement_FaceOriginalDirection
	end

LilycoveCity_EventScript_CitySign::
	msgbox LilycoveCity_Text_CitySign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_ContestHallSign::
	msgbox LilycoveCity_Text_ContestHallSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MotelSign::
	msgbox LilycoveCity_Text_MotelSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MuseumSign::
	lockall
	specialvar VAR_0x8004, CountPlayerMuseumPaintings
	switch VAR_0x8004
	case 0, LilycoveCity_EventScript_MuseumSignNoPaintings
	msgbox LilycoveCity_Text_MuseumSignPlayersExhibit, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_MuseumSignNoPaintings::
	msgbox LilycoveCity_Text_MuseumSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSign::
	lockall
	goto_if_set FLAG_SYS_GAME_CLEAR, LilycoveCity_EventScript_HarborSignFerryReady
	msgbox LilycoveCity_Text_HarborSignUnderConstruction, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_HarborSignFerryReady::
	msgbox LilycoveCity_Text_HarborSign, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_TrainerFanClubSign::
	msgbox LilycoveCity_Text_TrainerFanClubSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_DepartmentStoreSign::
	msgbox LilycoveCity_Text_DepartmentStoreSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_MoveDeletersHouseSign::
	msgbox LilycoveCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	end

LilycoveCity_EventScript_WailmerTrainerGrunt::
	lockall
	goto_if_set FLAG_MET_WAILMER_TRAINER, LilycoveCity_EventScript_MetWailmerTrainer
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LilycoveCity_Text_GetLostMessingUpTraining, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setflag FLAG_MET_WAILMER_TRAINER
	releaseall
	end

LilycoveCity_EventScript_MetWailmerTrainer::
	msgbox LilycoveCity_Text_WailmerLeapOutOfWater, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_EventScript_AquaGrunt1::
	msgbox LilycoveCity_Text_MovedLootIntoHideoutToday, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt2::
	msgbox LilycoveCity_Text_ChanceToDoBigThings, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt3::
	msgbox LilycoveCity_Text_DontGoNearCaveInCove, MSGBOX_NPC
	end

LilycoveCity_EventScript_AquaGrunt4::
	msgbox LilycoveCity_Text_IfWorldBecomesOurs, MSGBOX_NPC
	end

LilycoveCity_EventScript_Bruse::
	lock
	faceplayer
	goto_if_unset FLAG_UNUSED_0x028, LilycoveCity_EventScript_BruseGearFirst
	goto LilycoveCity_EventScript_BruseStone
	end

@ You walked past him in ALPENWALD: he hands over your starter's gear here
LilycoveCity_EventScript_BruseGearFirst::
	msgbox LilycoveCity_Text_BruseGearFirst, MSGBOX_DEFAULT
	call LilycoveCity_EventScript_BruseGivesGear
	setflag FLAG_UNUSED_0x028
	setflag FLAG_UNUSED_0x027
	msgbox LilycoveCity_Text_BruseGearUse, MSGBOX_DEFAULT
LilycoveCity_EventScript_BruseStone::
	goto_if_ge VAR_STRIKES_LAB_STATE, 1, LilycoveCity_EventScript_BruseGetsStone
	msgbox LilycoveCity_Text_BruseRobbed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SALEM_BRUSE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

LilycoveCity_EventScript_BruseGivesGear::
	switch VAR_STARTER_MON
	case 1, LilycoveCity_EventScript_BruseGivesArcCore
	case 2, LilycoveCity_EventScript_BruseGivesThunderHammer
	giveitem ITEM_STAR_SHIELD
	return

LilycoveCity_EventScript_BruseGivesArcCore::
	giveitem ITEM_ARC_CORE
	return

LilycoveCity_EventScript_BruseGivesThunderHammer::
	giveitem ITEM_THUNDER_HAMMER
	return

LilycoveCity_EventScript_BruseGetsStone::
	msgbox LilycoveCity_Text_BruseYouGotIt, MSGBOX_DEFAULT
	removeitem ITEM_GAMMA_STONE
	playse SE_M_HARDEN
	msgbox LilycoveCity_Text_HandedOverStone, MSGBOX_DEFAULT
	closemessage
	setvar VAR_STRIKES_LAB_STATE, 2
	delay 40
	playse SE_M_HARDEN
	applymovement LOCALID_SALEM_BRUSE, LilycoveCity_Movement_BruseShivers
	waitmovement 0
	delay 20
	msgbox LilycoveCity_Text_BruseIsFine, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SALEM_BRUSE
	setflag FLAG_HIDE_SALEM_BRUSE
	delay 20
	fadescreen FADE_FROM_BLACK
	release
	end

LilycoveCity_Movement_BruseShivers:
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	walk_in_place_faster_down
	face_player
	step_end

LilycoveCity_EventScript_MaskedBoyTrigger1::
	lockall
	call LilycoveCity_EventScript_SomethingLands
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_PlayerToRoad1
	goto LilycoveCity_EventScript_MaskedBoyScene
	end

LilycoveCity_EventScript_MaskedBoyTrigger2::
	lockall
	call LilycoveCity_EventScript_SomethingLands
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_PlayerToRoad2
	goto LilycoveCity_EventScript_MaskedBoyScene
	end

LilycoveCity_EventScript_MaskedBoyTrigger3::
	lockall
	call LilycoveCity_EventScript_SomethingLands
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_PlayerToRoad3
	goto LilycoveCity_EventScript_MaskedBoyScene
	end

LilycoveCity_EventScript_MaskedBoyTrigger4::
	lockall
	call LilycoveCity_EventScript_SomethingLands
	applymovement LOCALID_PLAYER, LilycoveCity_Movement_PlayerToRoad4
	goto LilycoveCity_EventScript_MaskedBoyScene
	end

LilycoveCity_EventScript_SomethingLands::
	fadeoutbgm 1
	playse SE_M_EXPLOSION
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	return

LilycoveCity_EventScript_MaskedBoyScene::
	waitmovement 0
	msgbox LilycoveCity_Text_SomethingLanded, MSGBOX_DEFAULT
	closemessage
	playse SE_M_SELF_DESTRUCT
	fadescreenspeed FADE_TO_WHITE, 2
	clearflag FLAG_HIDE_SALEM_MASKED_BOY
	addobject LOCALID_SALEM_MASKED_BOY
	delay 20
	fadescreenspeed FADE_FROM_WHITE, 2
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	delay 40
	msgbox LilycoveCity_Text_BoyInAMask, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SALEM_MASKED_BOY, LilycoveCity_Movement_MaskedBoyComesCloser
	waitmovement 0
	delay 20
	msgbox LilycoveCity_Text_TargetFound, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, LilycoveCity_EventScript_BattleMaskedBoyTreecko
	case 1, LilycoveCity_EventScript_BattleMaskedBoyTorchic
	case 2, LilycoveCity_EventScript_BattleMaskedBoyMudkip
	end

LilycoveCity_EventScript_BattleMaskedBoyTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TREECKO, LilycoveCity_Text_MaskedBoyDefeat
	bufferspeciesname STR_VAR_1, SPECIES_ARMAROUGE
	goto LilycoveCity_EventScript_MaskFalls
	end

LilycoveCity_EventScript_BattleMaskedBoyTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_TORCHIC, LilycoveCity_Text_MaskedBoyDefeat
	bufferspeciesname STR_VAR_1, SPECIES_EMPOLEON
	goto LilycoveCity_EventScript_MaskFalls
	end

LilycoveCity_EventScript_BattleMaskedBoyMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_LILYCOVE_MUDKIP, LilycoveCity_Text_MaskedBoyDefeat
	bufferspeciesname STR_VAR_1, SPECIES_CHESNAUGHT
	goto LilycoveCity_EventScript_MaskFalls
	end

LilycoveCity_EventScript_MaskFalls::
	fadeoutbgm 1
	delay 20
	msgbox LilycoveCity_Text_YouKnowThatPokemon, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_ICE_CRACK
	applymovement LOCALID_SALEM_MASKED_BOY, LilycoveCity_Movement_MaskCracks
	waitmovement 0
	msgbox LilycoveCity_Text_MaskCracks, MSGBOX_DEFAULT
	closemessage
	playse SE_ICE_BREAK
	clearflag FLAG_HIDE_SALEM_JAMES
	addobject LOCALID_SALEM_JAMES
	removeobject LOCALID_SALEM_MASKED_BOY
	setflag FLAG_HIDE_SALEM_MASKED_BOY
	delay 60
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox LilycoveCity_Text_ItsJames, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox LilycoveCity_Text_WhosJames, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_M_CONFUSE_RAY
	applymovement LOCALID_SALEM_JAMES, LilycoveCity_Movement_JamesHearsIvory
	waitmovement 0
	msgbox LilycoveCity_Text_SoftVoice, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	fadescreenspeed FADE_TO_WHITE, 2
	removeobject LOCALID_SALEM_JAMES
	setflag FLAG_HIDE_SALEM_JAMES
	setvar VAR_SALEM_STATE, 1
	setvar VAR_TEMP_1, 0
	call LilycoveCity_EventScript_SetBruse
	delay 20
	fadescreenspeed FADE_FROM_WHITE, 2
	fadedefaultbgm
	delay 90
	pokenavcall LilycoveCity_Text_RichardsCall
	waitmessage
	releaseall
	end

LilycoveCity_Movement_PlayerToRoad1:
	walk_down
	walk_in_place_faster_right
	step_end

LilycoveCity_Movement_PlayerToRoad2:
	walk_in_place_faster_right
	step_end

LilycoveCity_Movement_PlayerToRoad3:
	walk_up
	walk_in_place_faster_right
	step_end

LilycoveCity_Movement_PlayerToRoad4:
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

LilycoveCity_Movement_MaskedBoyComesCloser:
	walk_left
	walk_left
	walk_left
	step_end

LilycoveCity_Movement_MaskCracks:
	walk_in_place_faster_left
	walk_in_place_faster_left
	step_end

LilycoveCity_Movement_JamesHearsIvory:
	walk_in_place_faster_up
	walk_in_place_faster_right
	step_end

LilycoveCity_EventScript_SchoolKidM::
	lock
	faceplayer
	msgbox LilycoveCity_Text_DoYouKnowAboutBerryBlender, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, LilycoveCity_EventScript_KnowAboutBerryBlender
	call_if_eq VAR_RESULT, NO, LilycoveCity_EventScript_DontKnowAboutBerryBlender
	release
	end

LilycoveCity_EventScript_KnowAboutBerryBlender::
	msgbox LilycoveCity_Text_FasterSpinBetterPokeblocks, MSGBOX_DEFAULT
	return

LilycoveCity_EventScript_DontKnowAboutBerryBlender::
	msgbox LilycoveCity_Text_ExplainBerryBlender, MSGBOX_DEFAULT
	return

LilycoveCity_Text_BruseGearFirst:
	.string "DR. BRUSE: {PLAYER}! You walked right\n"
	.string "past me in ALPENWALD!\p"
	.string "Six BADGES. A promise is a promise. This\n"
	.string "is for your partner.$"

LilycoveCity_Text_BruseGearUse:
	.string "DR. BRUSE: Use it on your partner from\n"
	.string "the BAG when you're ready.$"

LilycoveCity_Text_BruseRobbed:
	.string "DR. BRUSE: {PLAYER}! Don't worry about\n"
	.string "me. I'm calm. I'm so calm.\p"
	.string "Somebody took my GAMMA STONE. Right\n"
	.string "out of my bag. I closed my eyes for one\l"
	.string "minute!\p"
	.string "They took it into that cave across the\n"
	.string "water. A man called MAJOR STRIKE runs a\l"
	.string "lab in there.\p"
	.string "I can't go in. It's all glass and\n"
	.string "shouting. If I get upset in a room like\l"
	.string "that…\p"
	.string "Please don't make me finish that\n"
	.string "sentence.$"

LilycoveCity_Text_BruseYouGotIt:
	.string "DR. BRUSE: You're back! Did you… you\n"
	.string "did! You got it!$"

LilycoveCity_Text_HandedOverStone:
	.string "{PLAYER} handed over the GAMMA STONE.$"

LilycoveCity_Text_BruseIsFine:
	.string "DR. BRUSE: Huh. It's warm. It's never\n"
	.string "been warm before.\p"
	.string "No, no, I'm fine. I'm taking it to EISEN\n"
	.string "CITY. MAGNUS has a vault with walls as\l"
	.string "thick as a house.\p"
	.string "Thank you, {PLAYER}. Go find SCARLET.\n"
	.string "The sea's open now.\p"
	.string "…Is this shirt getting smaller?$"

LilycoveCity_Text_MovedLootIntoHideoutToday:
	.string "GUARD: We moved a heavy one tonight. It\n"
	.string "bent the truck from the inside.\p"
	.string "…I mean, hello. I am a normal citizen.\n"
	.string "With a normal helmet.$"

LilycoveCity_Text_ChanceToDoBigThings:
	.string "GUARD: Don't talk to me. I'm a tree.$"

LilycoveCity_Text_DontGoNearCaveInCove:
	.string "GUARD: The cove is closed. Gas leak.\p"
	.string "What kind of gas? The kind that makes\n"
	.string "people stop asking.$"

LilycoveCity_Text_IfWorldBecomesOurs:
	.string "GUARD: The MAJOR says they aren't\n"
	.string "POKéMON. They're assets.\p"
	.string "You have to write ASSET on the form, or\n"
	.string "he sends it back.$"

LilycoveCity_Text_WailmerLeapOutOfWater:
	.string "GUARD: Hold the line, WAILMER! Nobody\n"
	.string "sails past a wall of WAILMER!$"

LilycoveCity_Text_GetLostMessingUpTraining:
	.string "What? Go away! If they fall asleep,\n"
	.string "they float off.\p"
	.string "And if they float off, I lose my job!$"

LilycoveCity_Text_ContestHallInTown:
	.string "There's a POKéMON CONTEST HALL\n"
	.string "right in this here town. \p"
	.string "That means well-raised POKéMON will\n"
	.string "come from all over the country.\p"
	.string "My heart swells with excitement!$"

LilycoveCity_Text_StrangeCaveInCove:
	.string "Don't swim near the cave in the cove. My\n"
	.string "cousin did.\p"
	.string "A man in a helmet wrote down her name.$"

LilycoveCity_Text_GoingToMoveDeleterForHMs:
	.string "The men in the helmets all ran past my\n"
	.string "house last night.\p"
	.string "One of them was crying. I waved.$"

LilycoveCity_Text_ImFromKanto:
	.string "I came from KANTO.\p"
	.string "The TITAN region is beautiful with\n"
	.string "all its water and verdant nature.\p"
	.string "Hunh? Wait a second…\p"
	.string "Could there be rare POKéMON that live\n"
	.string "only in this area?$"

LilycoveCity_Text_TeamAquaBeenTrainingWailmer:
	.string "Nobody's sailing east. Those guards\n"
	.string "made a wall out of WAILMER.\p"
	.string "The poor things haven't slept in days.\n"
	.string "There's a noise under the water, and\l"
	.string "it's coming from that cave.$"

LilycoveCity_Text_SomeonePuntedTeamAquaOut:
	.string "The noise stopped, and the WAILMER\n"
	.string "rolled over and swam off singing!\p"
	.string "The way to WESTVILLE is open. Whoever\n"
	.string "did that, I owe them a boat.$"

LilycoveCity_Text_SomeoneStoleMyPokemon:
	.string "Somebody took my POKéMON right off\n"
	.string "the porch.\p"
	.string "It can hear me from three streets away.\n"
	.string "I thought that was cute.\p"
	.string "I guess somebody else thought it was\n"
	.string "useful.$"

LilycoveCity_Text_MissingPokemonCameBack:
	.string "It came home! It walked in the front\n"
	.string "door with a tag on its ear and slept for\l"
	.string "a whole day.\p"
	.string "I'm never going to ask what happened in\n"
	.string "there. But if it was you, thank you.$"

LilycoveCity_Text_ImArtDealer:
	.string "I'm an ART DEALER.\p"
	.string "I am a buyer and seller of fine art,\n"
	.string "especially paintings.\p"
	.string "They say the school on the hill has a\n"
	.string "whole floor of them. In a SCHOOL!$"

LilycoveCity_Text_SeaRemainsForeverYoung:
	.string "Even as we grow old and wrinkled,\n"
	.string "the sea remains forever young with\l"
	.string "the vivid brilliance of life…\p"
	.string "Fwohoho fwohohohoho…$"

LilycoveCity_Text_SixtyYearsAgoHusbandProposed:
	.string "It was sixty years ago that my husband\n"
	.string "proposed to me here.\l"
	.string "The sea remains as beautiful as ever.\p"
	.string "Mufufufu mufufufufufu…$"

LilycoveCity_Text_TeamAquaRenovatedCavern:
	.string "I've fished that cove for fifty years.\n"
	.string "It used to be a cave.\p"
	.string "Now it has a door. The door has a guard.\n"
	.string "And the guard has a guard.$"

LilycoveCity_Text_TeamAquaLotGoneForGood:
	.string "The cave's quiet again. Just water and\n"
	.string "wind.\p"
	.string "They say somebody opened all the cages\n"
	.string "at once. Good.$"

LilycoveCity_Text_CitySign:
	.string "SALEM CITY\p"
	.string "“Where the land ends and the\n"
	.string "sea begins.”$"

LilycoveCity_Text_ContestHallSign:
	.string "POKéMON CONTEST HALL\n"
	.string "“The gathering place for TRAINERS!”$"

LilycoveCity_Text_MotelSign:
	.string "COVE LILY MOTEL\p"
	.string "“Remember us as COVE LILY of\n"
	.string "SALEM CITY.”$"

LilycoveCity_Text_MuseumSign:
	.string "SALEM SCHOOL\p"
	.string "“Everybody is good at something.”$"

LilycoveCity_Text_MuseumSignPlayersExhibit:
	.string "SALEM SCHOOL\p"
	.string "“Everybody is good at something.”\p"
	.string "“Upstairs in the ART ROOM this week:\n"
	.string "{PLAYER}'s POKéMON!”$"

LilycoveCity_Text_HarborSignUnderConstruction:
	.string "SALEM CITY HARBOR\p"
	.string "“The ferry S.S. TIDAL is under\n"
	.string "construction in HARBOURTON.\p"
	.string "“Service is scheduled to begin\n"
	.string "shortly.”$"

LilycoveCity_Text_HarborSign:
	.string "SALEM CITY HARBOR\p"
	.string "“Enjoy a delightful cruise on\n"
	.string "the ferry S.S. TIDAL.”$"

LilycoveCity_Text_TrainerFanClubSign:
	.string "POKéMON TRAINER FAN CLUB\p"
	.string "The names of TRAINERS are scribbled\n"
	.string "all over the sign…$"

LilycoveCity_Text_DepartmentStoreSign:
	.string "SALEM DEPARTMENT STORE\p"
	.string "“Overflowing with great merchandise\n"
	.string "and excitement!\p"
	.string "“A great place to find that something\n"
	.string "you need!”$"

LilycoveCity_Text_MoveDeletersHouseSign:
	.string "MOVE DELETER'S HOUSE\p"
	.string "“Unwanted POKéMON moves deleted.”$"

LilycoveCity_Text_DoYouKnowAboutBerryBlender:
	.string "Do you know about the machine\n"
	.string "BERRY BLENDER?$"

LilycoveCity_Text_FasterSpinBetterPokeblocks:
	.string "People have to work together to get it\n"
	.string "to spin faster.\p"
	.string "The faster you can make it spin, the\n"
	.string "better {POKEBLOCK}S you can get, I've heard.$"

LilycoveCity_Text_ExplainBerryBlender:
	.string "It's used for making a kind of candy\n"
	.string "called a {POKEBLOCK}.\p"
	.string "If you give a good {POKEBLOCK} to a POKéMON,\n"
	.string "its condition will improve by a lot.$"

LilycoveCity_Text_HeardTowerCalledSkyPillar:
	.string "I heard there's a tower somewhere out\n"
	.string "on the sea routes.\p"
	.string "It's called the SKY PILLAR, I hear.$"

LilycoveCity_Text_SawTallTowerOnRoute131:
	.string "I saw this tall tower somewhere\n"
	.string "around ROUTE 131.\p"
	.string "Could that possibly be…?$"

LilycoveCity_Text_JustArrivedAndSawRarePokemon:
	.string "We just arrived here on our\n"
	.string "honeymoon vacation.\p"
	.string "We happened to see a DRAGON-type\n"
	.string "POKéMON flying way up in the sky.\p"
	.string "Do cool POKéMON like that live in\n"
	.string "the TITAN region?$"

LilycoveCity_Text_HoneymoonVowToSeeRarePokemon:
	.string "On our honeymoon, we vowed to see as\n"
	.string "many rare POKéMON as we can.\p"
	.string "So we were delighted to see a rare\n"
	.string "POKéMON as soon as we arrived.\p"
	.string "I mean, we are totally happy!$"

LilycoveCity_Text_SomethingLanded:
	.string "Something just hit the road!\p"
	.string "Every window in the street is shaking.\n"
	.string "Somebody screams.$"

LilycoveCity_Text_BoyInAMask:
	.string "A boy in a mask gets up out of the\n"
	.string "smoke. His left arm is solid metal.\p"
	.string "He isn't running anywhere. He's\n"
	.string "looking at you.$"

LilycoveCity_Text_TargetFound:
	.string "???: … … …\p"
	.string "Target found.$"

LilycoveCity_Text_MaskedBoyDefeat:
	.string "… … …$"

LilycoveCity_Text_YouKnowThatPokemon:
	.string "You know that {STR_VAR_1}.\p"
	.string "You were standing right there on the\n"
	.string "day he picked it.$"

LilycoveCity_Text_MaskCracks:
	.string "The mask cracks down the middle.$"

LilycoveCity_Text_ItsJames:
	.string "It's JAMES.\p"
	.string "You shout his name!$"

LilycoveCity_Text_WhosJames:
	.string "???: …Who's JAMES?$"

LilycoveCity_Text_SoftVoice:
	.string "A soft voice comes out of nowhere.\p"
	.string "“That's enough noise for one day,\n"
	.string "soldier. Come back to me.”$"

LilycoveCity_Text_RichardsCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "DR. RICHARDS: {PLAYER}! It's on\n"
	.string "every channel! Are you hurt?\p"
	.string "… … …\p"
	.string "JAMES? No. No, that can't be right.\p"
	.string "He went after the BLACK HAND on\n"
	.string "his own. I kept telling everybody\l"
	.string "he was just cooling off.\p"
	.string "I should have listened to him.\p"
	.string "… … …\p"
	.string "{PLAYER}, if somebody got into his\n"
	.string "head, somebody can get him out.\p"
	.string "There's a woman in WESTVILLE,\n"
	.string "across the sea. SCARLET.\p"
	.string "They say she can hear what people\n"
	.string "are thinking.\p"
	.string "Find her. And please, be careful.\p"
	.string "And if you see BRUSE on the beach,\n"
	.string "be gentle with him.\p"
	.string "Somebody robbed him, and he is\n"
	.string "trying very hard to stay calm.\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

LilycoveCity_Text_WadeKnocks:
	.string "WADE: Hello? Little pig, little pig? Room\n"
	.string "service? Girl Scouts?$"


LilycoveCity_Text_WadeAgain:
	.string "WADE: Oh, GOOD. The main character!\p"
	.string "WADE: I've been standing here since you\n"
	.string "unplugged that TV. That was AGES ago.\l"
	.string "Did you go FISHING?$"


LilycoveCity_Text_WadeSeriousFace:
	.string "WADE: Okay. Serious face. You can't see\n"
	.string "it, but I'm doing it.\p"
	.string "WADE: STRIKE is back. He's a COLONEL\n"
	.string "now. New hat. Same everything.$"


LilycoveCity_Text_WadeTruck:
	.string "WADE: He came at breakfast, with a\n"
	.string "truck. The big kids are off camping, so\l"
	.string "he took all of the little ones.\p"
	.string "WADE: And the bald man with the wheels.$"


LilycoveCity_Text_WadeFoughtThem:
	.string "WADE: I did fight them. All of them, on\n"
	.string "my own. It was really cool, and you\l"
	.string "missed it.\p"
	.string "WADE: …I lost. I've grown most of it\n"
	.string "back.$"


LilycoveCity_Text_WadeClue:
	.string "WADE: You go in and look for a clue.\n"
	.string "There's always one. I'll find a door and\l"
	.string "kick it.\p"
	.string "WADE: Save first! I always save first.\n"
	.string "It took me four tries to get this\l"
	.string "speech right.$"


