DewfordTown_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DewfordTown_Gym_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, DewfordTown_Gym_OnResume
	.byte 0

DewfordTown_Gym_OnResume:
	special KeepEyesGlowing
	end

DewfordTown_Gym_OnTransition:
	call DewfordTown_Gym_EventScript_WhoIsInTheDark
	call DewfordTown_Gym_EventScript_SetFlashLevel
	end

DewfordTown_Gym_EventScript_SetFlashLevel::
	goto_if_defeated TRAINER_BRAWLY_1, DewfordTown_Gym_EventScript_SetLightsOn
	call DewfordTown_Gym_EventScript_CountTrainersDefeated
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 0, DewfordTown_Gym_EventScript_SetFlashLevel7
	goto_if_eq VAR_0x8000, 1, DewfordTown_Gym_EventScript_SetFlashLevel6
	goto_if_eq VAR_0x8000, 2, DewfordTown_Gym_EventScript_SetFlashLevel5
	goto_if_eq VAR_0x8000, 3, DewfordTown_Gym_EventScript_SetFlashLevel4
	goto_if_eq VAR_0x8000, 4, DewfordTown_Gym_EventScript_SetFlashLevel3
	goto_if_eq VAR_0x8000, 5, DewfordTown_Gym_EventScript_SetFlashLevel2
	goto DewfordTown_Gym_EventScript_SetFlashLevel1

DewfordTown_Gym_EventScript_SetLightsOn::
	setflashlevel 0
	return

@ Brightest
DewfordTown_Gym_EventScript_SetFlashLevel1::
	setflashlevel 1
	return

DewfordTown_Gym_EventScript_SetFlashLevel2::
	setflashlevel 2
	return

DewfordTown_Gym_EventScript_SetFlashLevel3::
	setflashlevel 3
	return

DewfordTown_Gym_EventScript_SetFlashLevel4::
	setflashlevel 4
	return

DewfordTown_Gym_EventScript_SetFlashLevel5::
	setflashlevel 5
	return

DewfordTown_Gym_EventScript_SetFlashLevel6::
	setflashlevel 6
	return

@ Darkest
DewfordTown_Gym_EventScript_SetFlashLevel7::
	setflashlevel 7
	return

DewfordTown_Gym_EventScript_BrightenRoom::
	call DewfordTown_Gym_EventScript_CountTrainersDefeated
	nop1
	goto_if_eq VAR_0x8000, VAR_0x8001, DewfordTown_Gym_EventScript_NoLightChange
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 1, DewfordTown_Gym_EventScript_AnimateFlash1Trainer
	goto_if_eq VAR_0x8000, 2, DewfordTown_Gym_EventScript_AnimateFlash2Trainers
	goto_if_eq VAR_0x8000, 3, DewfordTown_Gym_EventScript_AnimateFlash3Trainers
	goto_if_eq VAR_0x8000, 4, DewfordTown_Gym_EventScript_AnimateFlash4Trainers
	goto_if_eq VAR_0x8000, 5, DewfordTown_Gym_EventScript_AnimateFlash5Trainers
	goto_if_eq VAR_0x8000, 6, DewfordTown_Gym_EventScript_AnimateFlash6Trainers

DewfordTown_Gym_EventScript_NoLightChange::
	return

@ NOTE: A little confusingly, a larger animateflash param value is a smaller flash radius
DewfordTown_Gym_EventScript_AnimateFlash1Trainer::
	playse SE_SWITCH
	animateflash 6
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash2Trainers::
	playse SE_SWITCH
	animateflash 5
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash3Trainers::
	playse SE_SWITCH
	animateflash 4
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash4Trainers::
	playse SE_SWITCH
	animateflash 3
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash5Trainers::
	playse SE_SWITCH
	animateflash 2
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash6Trainers::
	playse SE_SWITCH
	animateflash 1
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlashFullBrightness::
	playse SE_SWITCH
	animateflash 0
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_CountTrainersDefeated::
	setvar VAR_0x8000, 0
	goto_if_not_defeated TRAINER_TAKAO, DewfordTown_Gym_EventScript_CheckJocelyn
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckJocelyn::
	goto_if_not_defeated TRAINER_JOCELYN, DewfordTown_Gym_EventScript_CheckLaura
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckLaura::
	goto_if_not_defeated TRAINER_LAURA, DewfordTown_Gym_EventScript_CheckBrenden
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckBrenden::
	goto_if_not_defeated TRAINER_BRENDEN, DewfordTown_Gym_EventScript_CheckCristian
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckCristian::
	goto_if_not_defeated TRAINER_CRISTIAN, DewfordTown_Gym_EventScript_CheckLilith
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckLilith::
	goto_if_not_defeated TRAINER_LILITH, DewfordTown_Gym_EventScript_StopCountingTrainers
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_StopCountingTrainers::
	return

DewfordTown_Gym_EventScript_Brawly::
	goto_if_ge VAR_POST_GAME_STATE, 21, Clock_EventScript_ErikAfter
DewfordTown_Gym_EventScript_BrawlyBefore::
	goto_if_defeated TRAINER_BRAWLY_1, DewfordTown_Gym_EventScript_BrawlyBattle
	call_if_unset FLAG_ERIK_STEPPED_OUT, DewfordTown_Gym_EventScript_EyesInTheDark
	@ Registones gym rule: you can only use as many Pokémon as the leader has.
	goto_if_defeated TRAINER_BRAWLY_1, DewfordTown_Gym_EventScript_BrawlyBattle
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_le VAR_RESULT, 3, DewfordTown_Gym_EventScript_BrawlyBattle
	lock
	faceplayer
	msgbox DewfordTown_Gym_Text_BrawlyIntro, MSGBOX_DEFAULT
	msgbox DewfordTown_Gym_Text_GymRule, MSGBOX_DEFAULT
	closemessage
	bringxpicky BXPY_BATTLE_SINGLE, 6, 3, TRAINER_BRAWLY_1, DewfordTown_Gym_Text_BrawlyDefeat
	goto DewfordTown_Gym_EventScript_BrawlyDefeated

DewfordTown_Gym_EventScript_BrawlyBattle::
	trainerbattle_single TRAINER_BRAWLY_1, DewfordTown_Gym_Text_BrawlyIntro, DewfordTown_Gym_Text_BrawlyDefeat, DewfordTown_Gym_EventScript_BrawlyDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_Gym_EventScript_BrawlyRematch
	goto_if_unset FLAG_RECEIVED_TM_BULK_UP, DewfordTown_Gym_EventScript_GiveBulkUp2
	goto_if_unset FLAG_DELIVERED_STEVEN_LETTER, DewfordTown_Gym_EventScript_BrawlyCaveHint
	msgbox DewfordTown_Gym_Text_BrawlyPostBattle, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_BrawlyCaveHint::
	msgbox DewfordTown_Gym_Text_BrawlyCaveHint, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_BrawlyDefeated::
	call DewfordTown_Gym_EventScript_AnimateFlashFullBrightness
	additem ITEM_ERIKS_RING
	message DewfordTown_Gym_Text_ReceivedKnuckleBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox DewfordTown_Gym_Text_ExplainEriksRing, MSGBOX_DEFAULT
	msgbox DewfordTown_Gym_Text_KnuckleBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_DEWFORD_GYM
	setflag FLAG_BADGE02_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 2
	call Common_EventScript_SetGymTrainers
	call DewfordTown_Gym_EventScript_GiveBulkUp
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox DewfordTown_Gym_Text_RegisteredBrawly, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_BRAWLY_MATCH_CALL
	setvar VAR_ROXANNE_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	call_if_unset FLAG_DELIVERED_STEVEN_LETTER, DewfordTown_Gym_EventScript_BrawlyTellAboutCave
	release
	end

DewfordTown_Gym_EventScript_BrawlyTellAboutCave::
	msgbox DewfordTown_Gym_Text_BrawlyCaveHint, MSGBOX_DEFAULT
	return

DewfordTown_Gym_EventScript_GiveBulkUp::
	giveitem ITEM_TM_THIEF
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	msgbox DewfordTown_Gym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	return

DewfordTown_Gym_EventScript_GiveBulkUp2:
	giveitem ITEM_TM_THIEF
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	msgbox DewfordTown_Gym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	release
	end

DewfordTown_Gym_EventScript_BrawlyRematch::
	trainerbattle_rematch_double TRAINER_BRAWLY_1, DewfordTown_Gym_Text_BrawlyPreRematch, DewfordTown_Gym_Text_BrawlyRematchDefeat, DewfordTown_Gym_Text_BrawlyRematchNeedTwoMons
	msgbox DewfordTown_Gym_Text_BrawlyPostRematch, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_Takao::
	trainerbattle_single TRAINER_TAKAO, DewfordTown_Gym_Text_TakaoIntro, DewfordTown_Gym_Text_TakaoDefeat, DewfordTown_Gym_EventScript_TakaoBrightenRoom
	msgbox DewfordTown_Gym_Text_TakaoPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_TakaoBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Jocelyn::
	trainerbattle_single TRAINER_JOCELYN, DewfordTown_Gym_Text_JocelynIntro, DewfordTown_Gym_Text_JocelynDefeat, DewfordTown_Gym_EventScript_JocelynBrightenRoom
	msgbox DewfordTown_Gym_Text_JocelynPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_JocelynBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Laura::
	trainerbattle_single TRAINER_LAURA, DewfordTown_Gym_Text_LauraIntro, DewfordTown_Gym_Text_LauraDefeat, DewfordTown_Gym_EventScript_LauraBrightenRoom
	msgbox DewfordTown_Gym_Text_LauraPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_LauraBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Brenden::
	trainerbattle_single TRAINER_BRENDEN, DewfordTown_Gym_Text_BrendenIntro, DewfordTown_Gym_Text_BrendenDefeat, DewfordTown_Gym_EventScript_BrendenBrightenRoom
	msgbox DewfordTown_Gym_Text_BrendenPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_BrendenBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Cristian::
	trainerbattle_single TRAINER_CRISTIAN, DewfordTown_Gym_Text_CristianIntro, DewfordTown_Gym_Text_CristianDefeat, DewfordTown_Gym_EventScript_CristianBrightenRoom
	msgbox DewfordTown_Gym_Text_CristianPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_CristianBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Lilith::
	trainerbattle_single TRAINER_LILITH, DewfordTown_Gym_Text_LilithIntro, DewfordTown_Gym_Text_LilithDefeat, DewfordTown_Gym_EventScript_LilithBrightenRoom
	msgbox DewfordTown_Gym_Text_LilithPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_LilithBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_DEWFORD_GYM, DewfordTown_Gym_EventScript_GymGuidePostVictory
	msgbox DewfordTown_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_GymGuidePostVictory::
	msgbox DewfordTown_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, DewfordTown_Gym_EventScript_GymStatueCertified
	goto DewfordTown_Gym_EventScript_GymStatue
	end

DewfordTown_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, DewfordTown_Gym_EventScript_GymStatueCertified
	goto DewfordTown_Gym_EventScript_GymStatue
	end

DewfordTown_Gym_EventScript_GymStatueCertified::
	msgbox DewfordTown_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Gym_EventScript_GymStatue::
	msgbox DewfordTown_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Gym_Text_GymGuideAdvice:
	.string "Hey, how's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "OAKTOWN's LEADER ERIK commands\n"
	.string "DARK-type POKéMON.\p"
	.string "PSYCHIC-type POKéMON can't even\n"
	.string "touch them, so leave those at home.\p"
	.string "FIGHTING, BUG and FAIRY moves are\n"
	.string "your best bet. Try the MAKUHITA and\l"
	.string "TIMBURR in MORROW CAVE!\p"
	.string "And ERIK likes it dark. Real dark.\n"
	.string "The lights come on as you beat\l"
	.string "the TRAINERS in your way.\p"
	.string "Hey, okay, go for it!$"

DewfordTown_Gym_Text_GymGuidePostVictory:
	.string "Whoah! The lights are all on!\p"
	.string "ERIK hates that. Your future is\n"
	.string "bright, though!$"

DewfordTown_Gym_Text_TakaoIntro:
	.string "In the dark, you can't run\n"
	.string "from what you can't see!$"

DewfordTown_Gym_Text_TakaoDefeat:
	.string "I didn't see that coming…$"

DewfordTown_Gym_Text_TakaoPostBattle:
	.string "ERIK trained us himself.\n"
	.string "He's been through a lot worse\l"
	.string "than the dark.$"

DewfordTown_Gym_Text_JocelynIntro:
	.string "There's no need for ERIK to be\n"
	.string "involved!\p"
	.string "I'll take you down myself!$"

DewfordTown_Gym_Text_JocelynDefeat:
	.string "But… How?\n"
	.string "How could I lose so easily?$"

DewfordTown_Gym_Text_JocelynPostBattle:
	.string "I'm not going to waste this loss.\n"
	.string "I'll use it to motivate me to train!\p"
	.string "One day I'll become a LEADER…\p"
	.string "No, I'll become the POKéMON LEAGUE\n"
	.string "CHAMPION!$"

DewfordTown_Gym_Text_LauraIntro:
	.string "Don't you dare brush me off!\n"
	.string "It's not my fault if you cry!$"

DewfordTown_Gym_Text_LauraDefeat:
	.string "Waaaaaaah!\n"
	.string "I lost!$"

DewfordTown_Gym_Text_LauraPostBattle:
	.string "I battle in the dark to make my heart\n"
	.string "stronger.\p"
	.string "But because it's so dark, I've never\n"
	.string "really seen ERIK's face…\p"
	.string "Only his gold ring, shining.$"

DewfordTown_Gym_Text_LilithIntro:
	.string "Ufufu…\n"
	.string "Are you stumbling around in the dark?$"

DewfordTown_Gym_Text_LilithDefeat:
	.string "Oh, you…\n"
	.string "I don't want to know you!$"

DewfordTown_Gym_Text_LilithPostBattle:
	.string "You deserve to stay lost and end up\n"
	.string "back at the entrance again!$"

DewfordTown_Gym_Text_BrendenIntro:
	.string "My POKéMON bites harder\n"
	.string "than the sea!$"

DewfordTown_Gym_Text_BrendenDefeat:
	.string "How'd this happen?\n"
	.string "It's not like me to lose this way!$"

DewfordTown_Gym_Text_BrendenPostBattle:
	.string "Oh, aye! You're worthy of seeing our\n"
	.string "LEADER.$"

DewfordTown_Gym_Text_CristianIntro:
	.string "ERIK says only the strongest\n"
	.string "get to sit on top.\p"
	.string "You have to go through me!$"

DewfordTown_Gym_Text_CristianDefeat:
	.string "Grrrrr!\n"
	.string "Vastly overpowered!$"

DewfordTown_Gym_Text_CristianPostBattle:
	.string "You win…\n"
	.string "ERIK is going to love this.$"

DewfordTown_Gym_Text_BrawlyIntro:
	.string "ERIK: So you're the kid everybody's\n"
	.string "talking about.\p"
	.string "I'm ERIK, OAKTOWN's LEADER.\p"
	.string "I grew up in this town with nothing.\n"
	.string "No family, no help. Just me and my\l"
	.string "POKéMON in the dark.\p"
	.string "I fought my way up from the bottom, and\n"
	.string "I took this STRONGHOLD by challenge.\p"
	.string "Now you want what I earned?\n"
	.string "Then show me you can take it!$"

DewfordTown_Gym_Text_BrawlyDefeat:
	.string "…Huh.\p"
	.string "Nobody's knocked me down like\n"
	.string "that in a long time.\p"
	.string "Fine. You earned it. Take my RING.$"

DewfordTown_Gym_Text_ReceivedKnuckleBadge:
	.string "{PLAYER} won the TROPHY of ERIK,\n"
	.string "ERIK's RING!$"

DewfordTown_Gym_Text_KnuckleBadgeInfoTakeThis:
	.string "ERIK: POKéMON up to Level 30 will obey\n"
	.string "whoever carries it.\p"
	.string "And you can use FLASH outside of\n"
	.string "battle. Not that you need light\l"
	.string "to win, apparently.\p"
	.string "Here, take this, too.$"

DewfordTown_Gym_Text_ExplainBulkUp:
	.string "ERIK: That TM46 contains THIEF.\p"
	.string "It's a DARK move that swipes the\n"
	.string "item your foe is holding.\p"
	.string "Sometimes you have to take back\n"
	.string "what should have been yours.$"

DewfordTown_Gym_Text_RegisteredBrawly:
	.string "Registered LEADER ERIK in the POKéNAV.$"

DewfordTown_Gym_Text_BrawlyCaveHint:
	.string "ERIK: Something big walked into MORROW\n"
	.string "CAVE. The ground shook when it did.\p"
	.string "The BLACK HAND, my people say. It's on\n"
	.string "ROUTE 106, up along the beach.\p"
	.string "It's dark in there. My RING lets your\n"
	.string "POKéMON use FLASH.$"

DewfordTown_Gym_Text_BrawlyPostBattle:
	.string "ERIK: Everybody wants to sit on top.\n"
	.string "Most can't handle the climb.\p"
	.string "Keep climbing, {PLAYER}.\n"
	.string "I'll be watching.$"

DewfordTown_Gym_Text_GymStatue:
	.string "ERIK's STRONGHOLD$"

DewfordTown_Gym_Text_GymStatueCertified:
	.string "ERIK's STRONGHOLD\p"
	.string "ERIK'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

DewfordTown_Gym_Text_BrawlyPreRematch:
	.string "ERIK: You came back.\p"
	.string "Good. I've been waiting for\n"
	.string "another shot at you.\p"
	.string "This time, I'm taking it all!$"

DewfordTown_Gym_Text_BrawlyRematchDefeat:
	.string "Again?!\n"
	.string "…Respect.$"

DewfordTown_Gym_Text_BrawlyPostRematch:
	.string "ERIK: Losing to you twice…\n"
	.string "That's the kind of fight that\l"
	.string "makes you stronger.$"

DewfordTown_Gym_Text_BrawlyRematchNeedTwoMons:
	.string "ERIK: You came back.\p"
	.string "Good. I've been waiting for\n"
	.string "another shot at you.\p"
	.string "Oh? You only have one POKéMON\n"
	.string "that can battle.\p"
	.string "Come back with at least two.\n"
	.string "I want a real fight.$"

DewfordTown_Gym_Text_ExplainEriksRing:
	.string "ERIK: Whoever holds it lands critical\n"
	.string "hits a lot more often.\p"
	.string "It was my father's. Don't lose it.$"

DewfordTown_Gym_Text_GymRule:
	.string "ERIK: House rule. I've got THREE\n"
	.string "POKéMON, so you get THREE too.\p"
	.string "Pick the three you trust most.$"

@ Registones: until you talk to ERIK, all you see of him is a pair of purple eyes.
DewfordTown_Gym_EventScript_WhoIsInTheDark:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ERIK
	goto_if_set FLAG_DEFEATED_DEWFORD_GYM, Common_EventScript_NopReturn
	goto_if_set FLAG_ERIK_STEPPED_OUT, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_ERIKS_EYES
	return

DewfordTown_Gym_EventScript_EyesInTheDark:
	lockall
	msgbox DewfordTown_Gym_Text_TwoEyes, MSGBOX_DEFAULT
	msgbox DewfordTown_Gym_Text_WalkedRightBy, MSGBOX_DEFAULT
	closemessage
	delay 30
	playse SE_M_FAINT_ATTACK
	setvar VAR_0x8004, LOCALID_OAKTOWN_GYM_ERIK
	setvar VAR_0x8005, OBJ_EVENT_GFX_ERIK
	special TakeOffDisguise
	applymovement LOCALID_OAKTOWN_GYM_ERIK, DewfordTown_Gym_Movement_OutOfTheDark
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	setflag FLAG_ERIK_STEPPED_OUT
	delay 16
	return

DewfordTown_Gym_Movement_OutOfTheDark:
	face_down
	jump_in_place_down
	step_end

DewfordTown_Gym_Text_TwoEyes:
	.string "Two purple eyes are watching you.\p"
	.string "They've been on you since you\n"
	.string "opened the door.$"

DewfordTown_Gym_Text_WalkedRightBy:
	.string "???: I heard you trip on the stairs.\p"
	.string "And on the rug.$"
