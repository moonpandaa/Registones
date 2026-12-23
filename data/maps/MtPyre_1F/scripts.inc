MtPyre_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_1F_OnTransition
	.byte 0

@ Nobody visits a grave while HE is on the mountain. The old lady stays: she has been here sixty years
MtPyre_1F_OnTransition:
	call_if_eq VAR_MT_VOR_STATE, 0, MtPyre_1F_EventScript_NoOnyx
	call_if_eq VAR_MT_VOR_STATE, 1, MtPyre_1F_EventScript_NoOnyx
	goto_if_ge VAR_MT_VOR_STATE, 7, MtPyre_1F_EventScript_OnyxSweeps
	goto_if_ge VAR_MT_VOR_STATE, 2, MtPyre_1F_EventScript_NoVisitors
	end

MtPyre_1F_EventScript_NoOnyx::
	setflag FLAG_TEMP_12
	return

MtPyre_1F_EventScript_NoVisitors::
	setflag FLAG_TEMP_11
	end

MtPyre_1F_EventScript_OnyxSweeps::
	setobjectxyperm LOCALID_MT_VOR_ONYX, 19, 2
	end

MtPyre_1F_EventScript_MeetOnyx::
	lockall
	setvar VAR_MT_VOR_CLIMB, 2
	setrespawn HEAL_LOCATION_MT_VOR
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_VOR_ONYX, Common_Movement_ExclamationMark
	waitmovement 0
	delay 40
	msgbox MtPyre_1F_Text_OnyxPebble, MSGBOX_DEFAULT
	msgbox MtPyre_1F_Text_OnyxThatsAll, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox MtPyre_1F_Text_OnyxTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_ROCKY_HELMET
	goto_if_eq VAR_RESULT, FALSE, MtPyre_1F_EventScript_OnyxBagFull
	setflag FLAG_ONYX_GIFT
	msgbox MtPyre_1F_Text_OnyxCrushSomething, MSGBOX_DEFAULT
	releaseall
	end

MtPyre_1F_EventScript_OnyxBagFull::
	msgbox MtPyre_1F_Text_OnyxNoRoom, MSGBOX_DEFAULT
	releaseall
	end

MtPyre_1F_EventScript_Onyx::
	lockall
	applymovement LOCALID_MT_VOR_ONYX, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_unset FLAG_ONYX_GIFT, MtPyre_1F_EventScript_OnyxTryAgain
	goto_if_ge VAR_MT_VOR_STATE, 7, MtPyre_1F_EventScript_OnyxLikesIt
	msgbox MtPyre_1F_Text_OnyxBiscuit, MSGBOX_DEFAULT
	releaseall
	end

MtPyre_1F_EventScript_OnyxTryAgain::
	msgbox MtPyre_1F_Text_OnyxStillHere, MSGBOX_DEFAULT
	giveitem ITEM_ROCKY_HELMET
	goto_if_eq VAR_RESULT, FALSE, MtPyre_1F_EventScript_OnyxBagFull
	setflag FLAG_ONYX_GIFT
	msgbox MtPyre_1F_Text_OnyxCrushSomething, MSGBOX_DEFAULT
	releaseall
	end

MtPyre_1F_EventScript_OnyxLikesIt::
	msgbox MtPyre_1F_Text_OnyxSweeping, MSGBOX_DEFAULT
	releaseall
	end

@ Lose a battle up there and this is where you wake up
MtPyre_1F_EventScript_AfterWhiteOut::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_MT_VOR_OLD_LADY, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox MtPyre_1F_Text_OldLadyThereYouAre, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox MtPyre_1F_Text_OldLadyUpYouGo, MSGBOX_DEFAULT
	call_if_set FLAG_VOID_TOOK_SOMEBODY, BossMemory_EventScript_WhoIsMissing
	fadedefaultbgm
	releaseall
	end

MtPyre_1F_EventScript_OldLadyLooksAfterYou::
	msgbox MtPyre_1F_Text_OldLadySitDown, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	setrespawn HEAL_LOCATION_MT_VOR
	msgbox MtPyre_1F_Text_OldLadyThere, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_EventScript_CleanseTagWoman::
	lock
	faceplayer
	setvar VAR_RESULT, FALSE
	call_if_ge VAR_MT_VOR_STATE, 2, MtPyre_1F_EventScript_IsHeStillUpThere
	goto_if_eq VAR_RESULT, TRUE, MtPyre_1F_EventScript_OldLadyLooksAfterYou
	goto_if_set FLAG_RECEIVED_CLEANSE_TAG, MtPyre_1F_EventScript_ReceivedCleanseTag
	msgbox MtPyre_1F_Text_TakeThisForYourOwnGood, MSGBOX_DEFAULT
	giveitem ITEM_CLEANSE_TAG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CLEANSE_TAG
	release
	end

MtPyre_1F_EventScript_IsHeStillUpThere::
	goto_if_ge VAR_MT_VOR_STATE, 7, Common_EventScript_NopReturn
	setvar VAR_RESULT, TRUE
	return

MtPyre_1F_EventScript_ReceivedCleanseTag::
	msgbox MtPyre_1F_Text_ExplainCleanseTag, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_EventScript_PokefanF::
	msgbox MtPyre_1F_Text_ComeToPayRespects, MSGBOX_NPC
	end

MtPyre_1F_EventScript_Man::
	msgbox MtPyre_1F_Text_RestingPlaceOfZigzagoon, MSGBOX_NPC
	end

MtPyre_1F_Text_TakeThisForYourOwnGood:
	.string "All sorts of beings wander the slopes\n"
	.string "of MT. VOR…\p"
	.string "There is no telling what may happen.\n"
	.string "Take this. It's for your own good.$"

MtPyre_1F_Text_ExplainCleanseTag:
	.string "Have a POKéMON hold that\n"
	.string "CLEANSE TAG.\p"
	.string "It will help ward off wild POKéMON.$"

MtPyre_1F_Text_ComeToPayRespects:
	.string "Did you come to pay your respect\n"
	.string "to the spirits of departed POKéMON?\p"
	.string "You must care for your POKéMON a lot.$"

MtPyre_1F_Text_RestingPlaceOfZigzagoon:
	.string "This is the final resting place of my\n"
	.string "ZIGZAGOON. I cherished it…$"

MtPyre_1F_Text_OnyxPebble:
	.string "???: …Pebble. Is that you?\p"
	.string "ONYX: Don't get ready to fight. I'm not\n"
	.string "going to stand up.$"

MtPyre_1F_Text_OnyxThatsAll:
	.string "ONYX: I walked up here with HIM this\n"
	.string "morning. I carried HIS chair.\p"
	.string "ONYX: HE looked at the top of the\n"
	.string "mountain. Then HE looked at us.\p"
	.string "ONYX: HE said, “Thank you. That's all.”\n"
	.string "And HE was gone.\p"
	.string "ONYX: That's ALL, pebble! I crushed\n"
	.string "ARMIES! On a HUNDRED WORLDS! “That's\l"
	.string "ALL”!\p"
	.string "ONYX: …I don't know where to go. I've\n"
	.string "never had a day off.$"

MtPyre_1F_Text_OnyxTakeThis:
	.string "ONYX: Here. Take my helmet. It was a\n"
	.string "gift from HIM.\p"
	.string "ONYX: It never fit. I told HIM it did.$"

MtPyre_1F_Text_OnyxCrushSomething:
	.string "ONYX: HE isn't angry up there. HE's\n"
	.string "never angry. HE says please.\p"
	.string "ONYX: Be careful of that, pebble.$"

MtPyre_1F_Text_OnyxNoRoom:
	.string "ONYX: Your BAG is full. Hm. You carry a\n"
	.string "lot, for a pebble. Come back when\l"
	.string "there's room.$"

MtPyre_1F_Text_OnyxStillHere:
	.string "ONYX: Still here. I still have the\n"
	.string "helmet, too.$"

MtPyre_1F_Text_OnyxBiscuit:
	.string "ONYX: The old lady gave me a biscuit.\p"
	.string "ONYX: …Nobody ever gave me a biscuit.$"

MtPyre_1F_Text_OnyxSweeping:
	.string "ONYX: I live here now. I sweep.\p"
	.string "ONYX: These are the cleanest graves on\n"
	.string "a hundred worlds, pebble.$"

MtPyre_1F_Text_OldLadyThereYouAre:
	.string "There you are, dear. The big grey fellow\n"
	.string "found you on the stairs. He carried you\l"
	.string "like an egg.$"

MtPyre_1F_Text_OldLadyUpYouGo:
	.string "Good as new. I won't tell you not to go\n"
	.string "back up. I can see it wouldn't help.$"

MtPyre_1F_Text_OldLadySitDown:
	.string "You look tired, dear. Everybody else\n"
	.string "has run home. Sit down with me for a\l"
	.string "minute.$"

MtPyre_1F_Text_OldLadyThere:
	.string "There. Whatever is up there, it can wait\n"
	.string "until you've had a rest.\p"
	.string "If it goes badly, I'll be right here.$"
