LavaridgeTown_Gym_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_Gym_1F_OnTransition
	.byte 0

LavaridgeTown_Gym_1F_OnTransition:
	call LavaridgeTown_Gym_1F_EventScript_WhoIsInThePuddle
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	call LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers
	special HideTrainersInGoo
	end

@ Unclear where/if these temp vars are getting checked
LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars::
	setvar VAR_TEMP_B, 0
	setvar VAR_TEMP_C, 0
	setvar VAR_TEMP_D, 0
	setvar VAR_TEMP_E, 0
	setvar VAR_TEMP_F, 0
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar
	setvar VAR_TEMP_B, 1
LavaridgeTown_Gym_1F_EventScript_SetGeraldTempVar::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar
	setvar VAR_TEMP_C, 1
LavaridgeTown_Gym_1F_EventScript_SetAxleTempVar::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar
	setvar VAR_TEMP_D, 1
LavaridgeTown_Gym_1F_EventScript_SetDanielleTempVar::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars
	setvar VAR_TEMP_E, 1
LavaridgeTown_Gym_1F_EventScript_EndSetTrainerTempVars::
	return

LavaridgeTown_Gym_1F_EventScript_CheckBuryTrainers::
	goto_if_defeated TRAINER_COLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald
	setobjectmovementtype LOCALID_COLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryGerald::
	goto_if_defeated TRAINER_GERALD, LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle
	setobjectmovementtype LOCALID_GERALD, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryAxle::
	goto_if_defeated TRAINER_AXLE, LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle
	setobjectmovementtype LOCALID_AXLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_CheckBuryDanielle::
	goto_if_defeated TRAINER_DANIELLE, LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers
	setobjectmovementtype LOCALID_DANIELLE, MOVEMENT_TYPE_BURIED
LavaridgeTown_Gym_1F_EventScript_EndCheckBuryTrainers::
	return

LavaridgeTown_Gym_1F_EventScript_Flannery::
	call_if_unset FLAG_EDDY_STOOD_UP, LavaridgeTown_Gym_1F_EventScript_PuddleStandsUp
	@ Registones gym rule: you can only use as many Pokémon as the leader has.
	goto_if_defeated TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_EventScript_FlanneryBattle
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_le VAR_RESULT, 4, LavaridgeTown_Gym_1F_EventScript_FlanneryBattle
	lock
	faceplayer
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryIntro, MSGBOX_DEFAULT
	msgbox LavaridgeTown_Gym_1F_Text_GymRule, MSGBOX_DEFAULT
	closemessage
	bringxpicky BXPY_BATTLE_SINGLE, 6, 4, TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryDefeat
	goto LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated

LavaridgeTown_Gym_1F_EventScript_FlanneryBattle::
	trainerbattle_single TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryIntro, LavaridgeTown_Gym_1F_Text_FlanneryDefeat, LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_Gym_1F_EventScript_FlanneryRematch
	goto_if_unset FLAG_RECEIVED_TM_OVERHEAT, LavaridgeTown_Gym_1F_EventScript_GiveOverheat2
	goto_if_set FLAG_CARNAGE_BEATEN, LastQuests_EventScript_EddyHome
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostBattle, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_FlanneryDefeated::
	additem ITEM_SYMBIOTE_GOO
	message LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox LavaridgeTown_Gym_1F_Text_ExplainSymbioteGoo, MSGBOX_DEFAULT
	msgbox LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_WHITEOUT_TO_LAVARIDGE
	setflag FLAG_DEFEATED_LAVARIDGE_GYM
	setflag FLAG_BADGE04_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 4
	call Common_EventScript_SetGymTrainers
	setflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	setvar VAR_LAVARIDGE_TOWN_STATE, 1
	call LavaridgeTown_Gym_1F_EventScript_GiveOverheat
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox LavaridgeTown_Gym_1F_Text_RegisteredFlannery, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_FLANNERY_MATCH_CALL
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat2::
	giveitem ITEM_TM_SLUDGE_BOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GiveOverheat::
	giveitem ITEM_TM_SLUDGE_BOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox LavaridgeTown_Gym_1F_Text_ExplainOverheat, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_OVERHEAT
	return

LavaridgeTown_Gym_1F_EventScript_FlanneryRematch::
	trainerbattle_rematch_double TRAINER_FLANNERY_1, LavaridgeTown_Gym_1F_Text_FlanneryPreRematch, LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat, LavaridgeTown_Gym_1F_Text_FlanneryRematchNeedTwoMons
	msgbox LavaridgeTown_Gym_1F_Text_FlanneryPostRematch, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Cole::
	trainerbattle_lavaridge LOCALID_COLE, TRAINER_COLE, LavaridgeTown_Gym_1F_Text_ColeIntro, LavaridgeTown_Gym_1F_Text_ColeDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	end

LavaridgeTown_Gym_EventScript_CheckTrainerScript::
	call LavaridgeTown_Gym_1F_EventScript_SetTrainerTempVars
	release
	special ShouldTryGetTrainerScript
	goto_if_eq VAR_RESULT, 1, EventScript_GotoTrainerScript
	end

LavaridgeTown_Gym_1F_EventScript_Axle::
	trainerbattle_lavaridge LOCALID_AXLE, TRAINER_AXLE, LavaridgeTown_Gym_1F_Text_AxleIntro, LavaridgeTown_Gym_1F_Text_AxleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_AxlePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Keegan::
	trainerbattle_lavaridge LOCALID_KEEGAN, TRAINER_KEEGAN, LavaridgeTown_Gym_B1F_Text_KeeganIntro, LavaridgeTown_Gym_B1F_Text_KeeganDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_KeeganPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Danielle::
	trainerbattle_lavaridge LOCALID_DANIELLE, TRAINER_DANIELLE, LavaridgeTown_Gym_1F_Text_DanielleIntro, LavaridgeTown_Gym_1F_Text_DanielleDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_DaniellePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_Gerald::
	trainerbattle_lavaridge LOCALID_GERALD, TRAINER_GERALD, LavaridgeTown_Gym_1F_Text_GeraldIntro, LavaridgeTown_Gym_1F_Text_GeraldDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_1F_Text_GeraldPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jace::
	trainerbattle_lavaridge LOCALID_JACE, TRAINER_JACE, LavaridgeTown_Gym_B1F_Text_JaceIntro, LavaridgeTown_Gym_B1F_Text_JaceDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JacePostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Jeff::
	trainerbattle_lavaridge LOCALID_JEFF, TRAINER_JEFF, LavaridgeTown_Gym_B1F_Text_JeffIntro, LavaridgeTown_Gym_B1F_Text_JeffDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_JeffPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_B1F_EventScript_Eli::
	trainerbattle_lavaridge LOCALID_ELI, TRAINER_ELI, LavaridgeTown_Gym_B1F_Text_EliIntro, LavaridgeTown_Gym_B1F_Text_EliDefeat, LavaridgeTown_Gym_EventScript_CheckTrainerScript
	msgbox LavaridgeTown_Gym_B1F_Text_EliPostBattle, MSGBOX_AUTOCLOSE
	end

LavaridgeTown_Gym_1F_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory
	msgbox LavaridgeTown_Gym_1F_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_GymGuidePostVictory::
	msgbox LavaridgeTown_Gym_1F_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Gym_1F_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE04_GET, LavaridgeTown_Gym_1F_EventScript_GymStatueCertified
	goto LavaridgeTown_Gym_1F_EventScript_GymStatue
	end

LavaridgeTown_Gym_1F_EventScript_GymStatueCertified::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_EventScript_GymStatue::
	msgbox LavaridgeTown_Gym_1F_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

LavaridgeTown_Gym_1F_Text_GymGuideAdvice:
	.string "Hey, how's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "FRISCO SPRINGS's LEADER EDDY uses\n"
	.string "POISON-type POKéMON.\p"
	.string "He used to be a reporter. Then\n"
	.string "something happened to him, and now\l"
	.string "he talks to himself. A lot.\p"
	.string "GROUND and PSYCHIC moves hit his\n"
	.string "team hard. Good luck!$"

LavaridgeTown_Gym_1F_Text_GymGuidePostVictory:
	.string "Whoa! You beat EDDY AND whatever\n"
	.string "lives in that MUK of his!$"

LavaridgeTown_Gym_1F_Text_ColeIntro:
	.string "Mmm, this hot goo is so relaxing…\n"
	.string "Hey! Don't splash it on me!$"

LavaridgeTown_Gym_1F_Text_ColeDefeat:
	.string "Ugh, now I'm all sticky…$"

LavaridgeTown_Gym_1F_Text_ColePostBattle:
	.string "EDDY says a mud bath is good for\n"
	.string "you. I think he just likes goo.$"

LavaridgeTown_Gym_1F_Text_AxleIntro:
	.string "I'm trying to relax in here!\n"
	.string "Don't come along and stress me out!$"

LavaridgeTown_Gym_1F_Text_AxleDefeat:
	.string "I hope EDDY eats you alive!\n"
	.string "…Not literally. I hope.$"

LavaridgeTown_Gym_1F_Text_AxlePostBattle:
	.string "Haaah… Whew…\p"
	.string "Sometimes I hear EDDY arguing with\n"
	.string "someone in his office. He's always\l"
	.string "alone in there.$"

LavaridgeTown_Gym_B1F_Text_KeeganIntro:
	.string "You must be getting tired by now.\n"
	.string "You'd like to rest in the goo,\l"
	.string "wouldn't you?$"

LavaridgeTown_Gym_B1F_Text_KeeganDefeat:
	.string "Play with poison, and get stung…$"

LavaridgeTown_Gym_B1F_Text_KeeganPostBattle:
	.string "Your skill is real…\n"
	.string "But our LEADER EDDY is something\l"
	.string "else. Something… hungry.$"

LavaridgeTown_Gym_1F_Text_GeraldIntro:
	.string "Can your POKéMON handle a little\n"
	.string "poison? Let's find out!$"

LavaridgeTown_Gym_1F_Text_GeraldDefeat:
	.string "My toxins weren't strong enough…$"

LavaridgeTown_Gym_1F_Text_GeraldPostBattle:
	.string "POISON types aren't just about\n"
	.string "toxins. They never, ever give up.\p"
	.string "Just like EDDY.$"

LavaridgeTown_Gym_1F_Text_DanielleIntro:
	.string "Um…\n"
	.string "Okay, I'll battle with you.$"

LavaridgeTown_Gym_1F_Text_DanielleDefeat:
	.string "Oh, but you're too strong.$"

LavaridgeTown_Gym_1F_Text_DaniellePostBattle:
	.string "EDDY saved me from a mugger once.\n"
	.string "He was SO fast. And kind of scary.$"

LavaridgeTown_Gym_B1F_Text_JaceIntro:
	.string "Come on, get with it!\n"
	.string "My POKéMON are itching to fight!$"

LavaridgeTown_Gym_B1F_Text_JaceDefeat:
	.string "My venom wasn't quick enough…$"

LavaridgeTown_Gym_B1F_Text_JacePostBattle:
	.string "The way you battle, you may stand\n"
	.string "a chance against our LEADER.$"

LavaridgeTown_Gym_B1F_Text_JeffIntro:
	.string "See how the goo bubbles? It's\n"
	.string "excited to meet you!$"

LavaridgeTown_Gym_B1F_Text_JeffDefeat:
	.string "Something didn't go right.$"

LavaridgeTown_Gym_B1F_Text_JeffPostBattle:
	.string "Well, so what? I say so what?\n"
	.string "I can swim in sludge!\p"
	.string "…Don't even think about trying it!$"

LavaridgeTown_Gym_B1F_Text_EliIntro:
	.string "As much as I love mountains,\n"
	.string "I especially love toxic caves.$"

LavaridgeTown_Gym_B1F_Text_EliDefeat:
	.string "Well, it seems to me I lost without\n"
	.string "ever being in control.$"

LavaridgeTown_Gym_B1F_Text_EliPostBattle:
	.string "I stay here because I'm a fan of\n"
	.string "EDDY. He's a real antihero!$"

LavaridgeTown_Gym_1F_Text_FlanneryIntro:
	.string "EDDY: Hey! {PLAYER}! You made it.\p"
	.string "Thanks for the help on MT. MUSPEL.\n"
	.string "Don't think that means we'll go\l"
	.string "easy on you, though.\p"
	.string "…Yeah, I said we. Don't ask.\p"
	.string "I'm EDDY, the LEADER here. I was a\n"
	.string "reporter, until I dug too deep into a\l"
	.string "story and something dug right back.\p"
	.string "Now we're POISON types. We're\n"
	.string "sticky, we're mean, and we're\l"
	.string "very, very hungry.\p"
	.string "Let's do this!$"

LavaridgeTown_Gym_1F_Text_FlanneryDefeat:
	.string "Whoa… You beat us.\p"
	.string "Huh? No, we're NOT done! WE are\n"
	.string "not… Okay. Okay, we're done.\p"
	.string "Sorry. He gets worked up.\p"
	.string "You earned this, kid.$"

LavaridgeTown_Gym_1F_Text_ReceivedHeatBadge:
	.string "{PLAYER} won the TROPHY of EDDY,\n"
	.string "the SYMBIOTE GOO!$"

LavaridgeTown_Gym_1F_Text_ExplainHeatBadgeTakeThis:
	.string "EDDY: Oh, and the level cap goes up\n"
	.string "again.\p"
	.string "Here, take this, too.$"

LavaridgeTown_Gym_1F_Text_ExplainOverheat:
	.string "EDDY: That TM contains SLUDGE BOMB.\p"
	.string "It hits hard and can poison the\n"
	.string "target. Don't play with it.$"

LavaridgeTown_Gym_1F_Text_RegisteredFlannery:
	.string "Registered LEADER EDDY in the POKéNAV.$"

LavaridgeTown_Gym_1F_Text_FlanneryPostBattle:
	.string "EDDY: Those aliens on the mountain…\n"
	.string "They're after stones. Big ones.\p"
	.string "I've got a reporter's nose, and\n"
	.string "this is the biggest story yet.\p"
	.string "Watch your back, {PLAYER}.\n"
	.string "We'll be watching it, too.$"

LavaridgeTown_Gym_1F_Text_GymStatue:
	.string "EDDY's LAIR$"

LavaridgeTown_Gym_1F_Text_GymStatueCertified:
	.string "EDDY's LAIR\p"
	.string "EDDY'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

LavaridgeTown_Gym_1F_Text_FlanneryPreRematch:
	.string "EDDY: You again! He missed you.\n"
	.string "I didn't. Okay, I did a little.\p"
	.string "He says we should eat you. I said we\n"
	.string "battle first. We compromised.\p"
	.string "We battle first.$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchDefeat:
	.string "Don't look at me!\n"
	.string "It was HIS strategy!$"

LavaridgeTown_Gym_1F_Text_FlanneryPostRematch:
	.string "EDDY: He's sulking now. Great. You don't\n"
	.string "have to share a body with that.\p"
	.string "Do you have any chocolate? It's the\n"
	.string "only thing that helps.$"

LavaridgeTown_Gym_1F_Text_FlanneryRematchNeedTwoMons:
	.string "EDDY: You again! He missed you.\n"
	.string "I didn't. Okay, I did a little.\p"
	.string "He says we should eat you. I said we\n"
	.string "battle first. We compromised.\p"
	.string "But there are two of us, so it has to\n"
	.string "be a double battle.\p"
	.string "Come back with two POKéMON that can\n"
	.string "fight. He hates leftovers.$"

LavaridgeTown_Gym_1F_Text_GymRule:
	.string "EDDY: House rule. We've got FOUR\n"
	.string "POKéMON, so you get FOUR too.\p"
	.string "Pick the four you trust most.$"

LavaridgeTown_Gym_1F_Text_ExplainSymbioteGoo:
	.string "EDDY: That's SYMBIOTE GOO. A little piece\n"
	.string "of… well, of us.\p"
	.string "Have a POKéMON hold it, and its\n"
	.string "POISON moves hit 15% harder.\p"
	.string "If it's a POISON type, the goo heals\n"
	.string "it a little every turn, too.$"

@ Registones: until you talk to it, EDDY is a black puddle with two small white eyes.
LavaridgeTown_Gym_1F_EventScript_WhoIsInThePuddle:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EDDY
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, Common_EventScript_NopReturn
	goto_if_set FLAG_EDDY_STOOD_UP, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EDDYS_GOO
	return

LavaridgeTown_Gym_1F_EventScript_PuddleStandsUp:
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, Common_EventScript_NopReturn
	lockall
	msgbox LavaridgeTown_Gym_1F_Text_APuddle, MSGBOX_DEFAULT
	msgbox LavaridgeTown_Gym_1F_Text_ItTalks, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_BUBBLE
	setvar VAR_0x8004, LOCALID_FRISCO_GYM_EDDY
	special PuddleStandsUp
	delay 44
	playse SE_M_BUBBLE
	delay 34
	playse SE_M_FAINT_ATTACK
	setvar VAR_0x8004, LOCALID_FRISCO_GYM_EDDY
	setvar VAR_0x8005, OBJ_EVENT_GFX_EDDY
	special TakeOffDisguise
	applymovement LOCALID_FRISCO_GYM_EDDY, LavaridgeTown_Gym_1F_Movement_ShakeOff
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	setflag FLAG_EDDY_STOOD_UP
	delay 16
	return

LavaridgeTown_Gym_1F_Movement_ShakeOff:
	face_down
	jump_in_place_down
	step_end

LavaridgeTown_Gym_1F_Text_APuddle:
	.string "A black puddle, right where the leader\n"
	.string "should be standing.\p"
	.string "It smells like chocolate.\p"
	.string "It's looking at you.$"

LavaridgeTown_Gym_1F_Text_ItTalks:
	.string "???: Is that them?\p"
	.string "It's them. They look small.\p"
	.string "We were small once, too. Get up.$"
