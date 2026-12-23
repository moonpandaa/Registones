AquaHideout_B2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_B2F_OnTransition
	.byte 0

@ Registones: MAJOR STRIKE waits on the dock with the GAMMA STONE until VAR_STRIKES_LAB_STATE is 1
AquaHideout_B2F_OnTransition:
	setflag FLAG_HIDE_LAB_LOGAN
	setflag FLAG_HIDE_LAB_WEAVILE
	setvar VAR_TEMP_1, 0
	goto_if_ge VAR_STRIKES_LAB_STATE, 1, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	end

AquaHideout_B2F_EventScript_StrikeTrigger1::
	lockall
	call AquaHideout_B2F_EventScript_StrikeNotices
	applymovement LOCALID_PLAYER, AquaHideout_B2F_Movement_PlayerToDock1
	goto AquaHideout_B2F_EventScript_StrikeScene
	end

AquaHideout_B2F_EventScript_StrikeTrigger2::
	lockall
	call AquaHideout_B2F_EventScript_StrikeNotices
	applymovement LOCALID_PLAYER, AquaHideout_B2F_Movement_PlayerToDock2
	goto AquaHideout_B2F_EventScript_StrikeScene
	end

AquaHideout_B2F_EventScript_StrikeNotices::
	playse SE_PIN
	applymovement LOCALID_AQUA_HIDEOUT_MATT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_AQUA_HIDEOUT_MATT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox AquaHideout_B2F_Text_StrikeComeCloser, MSGBOX_DEFAULT
	closemessage
	return

AquaHideout_B2F_EventScript_StrikeScene::
	waitmovement 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	delay 20
	msgbox AquaHideout_B2F_Text_StrikeSpeech, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox AquaHideout_B2F_Text_YourHandsShake, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox AquaHideout_B2F_Text_StrikeYouKnewHim, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MATT, AquaHideout_B2F_Text_StrikeDefeat
	bufferleadmonspeciesname STR_VAR_1
	fadeoutbgm 1
	msgbox AquaHideout_B2F_Text_StrikeKeepsTalking, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox AquaHideout_B2F_Text_TheLever, MSGBOX_DEFAULT
	closemessage
	playse SE_BANG
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	playse SE_UNLOCK
	special TurnRoomRed
	delay 60
	msgbox AquaHideout_B2F_Text_CagesOpen, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_CUT
	delay 30
	playse SE_M_CUT
	delay 20
	msgbox AquaHideout_B2F_Text_Shnk, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_LAB_LOGAN
	addobject LOCALID_LAB_LOGAN
	special KeepRoomRed
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_LAB_LOGAN, AquaHideout_B2F_Movement_LoganWalksIn
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox AquaHideout_B2F_Text_LoganAndStrike, MSGBOX_DEFAULT
	giveitem ITEM_GAMMA_STONE
	msgbox AquaHideout_B2F_Text_TwoMoreOpen, MSGBOX_DEFAULT
	closemessage
	playse SE_LEDGE
	applymovement LOCALID_AQUA_HIDEOUT_MATT, AquaHideout_B2F_Movement_StrikeJumpsAboard
	waitmovement 0
	playse SE_DOOR
	removeobject LOCALID_AQUA_HIDEOUT_MATT
	delay 30
	playse SE_M_DIVE
	applymovement LOCALID_AQUA_HIDEOUT_SUBMARINE, AquaHideout_B2F_Movement_SumbarineDepartLeft
	waitmovement 0
	removeobject LOCALID_AQUA_HIDEOUT_SUBMARINE
	special TurnRoomBack
	delay 60
	applymovement LOCALID_LAB_LOGAN, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AquaHideout_B2F_Text_LoganLastWord, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_LAB_WEAVILE
	addobject LOCALID_LAB_WEAVILE
	applymovement LOCALID_LAB_WEAVILE, AquaHideout_B2F_Movement_WeavileWalksIn
	waitmovement 0
	playmoncry SPECIES_WEAVILE, CRY_MODE_NORMAL
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	waitmoncry
	msgbox AquaHideout_B2F_Text_LoganAboutWeavile, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_WEAVILE
	givemon SPECIES_WEAVILE, 38, ITEM_RAZOR_CLAW, move1=MOVE_METAL_CLAW, move2=MOVE_ASSURANCE, move3=MOVE_ICE_SHARD, move4=MOVE_SLASH
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, AquaHideout_B2F_EventScript_WeavileToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, AquaHideout_B2F_EventScript_WeavileToPC
	closemessage
	goto AquaHideout_B2F_EventScript_LoganLeaves
	end

AquaHideout_B2F_EventScript_WeavileToParty::
	call AquaHideout_B2F_EventScript_WeavileFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_B2F_EventScript_LoganLeaves
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto AquaHideout_B2F_EventScript_LoganLeaves
	end

AquaHideout_B2F_EventScript_WeavileToPC::
	call AquaHideout_B2F_EventScript_WeavileFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_B2F_EventScript_WeavileSentToPC
	call Common_EventScript_NameReceivedBoxMon
AquaHideout_B2F_EventScript_WeavileSentToPC::
	call Common_EventScript_TransferredToPC
	goto AquaHideout_B2F_EventScript_LoganLeaves
	end

AquaHideout_B2F_EventScript_WeavileFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_WEAVILE
	removeobject LOCALID_LAB_WEAVILE
	playfanfare MUS_OBTAIN_ITEM
	message AquaHideout_B2F_Text_WeavileJoined
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_WEAVILE
	return

AquaHideout_B2F_EventScript_LoganLeaves::
	closemessage
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox AquaHideout_B2F_Text_LoganAboutTheBoy, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox AquaHideout_B2F_Text_HeGaveThemYours, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox AquaHideout_B2F_Text_GoGetHim, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAB_LOGAN, AquaHideout_B2F_Movement_LoganWalksOut
	waitmovement 0
	removeobject LOCALID_LAB_LOGAN
	setflag FLAG_HIDE_LAB_LOGAN
	setflag FLAG_HIDE_LAB_WEAVILE
	setvar VAR_STRIKES_LAB_STATE, 1
	setvar VAR_TEMP_1, 0
	setflag FLAG_TEAM_AQUA_ESCAPED_IN_SUBMARINE
	setflag FLAG_HIDE_AQUA_HIDEOUT_B2F_SUBMARINE_SHADOW
	setflag FLAG_HIDE_AQUA_HIDEOUT_GRUNTS
	setflag FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS
	delay 40
	playmoncry SPECIES_WAILMER, CRY_MODE_NORMAL
	msgbox AquaHideout_B2F_Text_WailmerSing, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadedefaultbgm
	releaseall
	end

AquaHideout_B2F_Movement_PlayerToDock1:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

AquaHideout_B2F_Movement_PlayerToDock2:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

AquaHideout_B2F_Movement_LoganWalksIn:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

AquaHideout_B2F_Movement_LoganWalksOut:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	step_end

AquaHideout_B2F_Movement_WeavileWalksIn:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

AquaHideout_B2F_Movement_StrikeJumpsAboard:
	jump_2_left
	face_left
	step_end

AquaHideout_B2F_Movement_SumbarineDepartLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

AquaHideout_B2F_EventScript_Aron::
	lock
	waitse
	playmoncry SPECIES_ARON, CRY_MODE_NORMAL
	msgbox AquaHideout_B2F_Text_Aron, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AquaHideout_B2F_EventScript_PurpleHand::
	msgbox AquaHideout_B2F_Text_PurpleHand, MSGBOX_SIGN
	end

AquaHideout_B2F_EventScript_TheChair::
	msgbox AquaHideout_B2F_Text_TheChair, MSGBOX_SIGN
	end

AquaHideout_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_4, AquaHideout_B2F_Text_Grunt4Intro, AquaHideout_B2F_Text_Grunt4Defeat, AquaHideout_B2F_EventScript_Grunt4Defeated
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt4Defeated::
	msgbox AquaHideout_B2F_Text_Grunt4PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_B2F_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_6, AquaHideout_B2F_Text_Grunt6Intro, AquaHideout_B2F_Text_Grunt6Defeat
	msgbox AquaHideout_B2F_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_8, AquaHideout_B2F_Text_Grunt8Intro, AquaHideout_B2F_Text_Grunt8Defeat
	msgbox AquaHideout_B2F_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_B2F_Text_StrikeComeCloser:
	.string "STRIKE: Ah! The one from the reports.\n"
	.string "Come closer. I don't bite.$"

AquaHideout_B2F_Text_StrikeSpeech:
	.string "STRIKE: MAJOR STRIKE. I'd shake your hand, but\n"
	.string "it's been busy knocking out my staff.\p"
	.string "Do you know what a GIFTED POKéMON is?\n"
	.string "It's an accident.\p"
	.string "One in ten thousand is born able to do\n"
	.string "something it shouldn't.\p"
	.string "People look at that and get scared. I\n"
	.string "look at that and get a budget.\p"
	.string "The pale man understood. He brought me\n"
	.string "a broken boy with one arm. I sent him\l"
	.string "home with two.$"

AquaHideout_B2F_Text_YourHandsShake:
	.string "Your hands are shaking.$"

AquaHideout_B2F_Text_StrikeYouKnewHim:
	.string "STRIKE: Oh! You knew him. How wonderful.\p"
	.string "Let's see what that does to a TRAINER.$"

AquaHideout_B2F_Text_StrikeDefeat:
	.string "Magnificent. Do that again! …No? Pity.$"

AquaHideout_B2F_Text_StrikeKeepsTalking:
	.string "STRIKE: I've been shut down by better\n"
	.string "people than you. Shall I tell you what\l"
	.string "they all forgot?$"

AquaHideout_B2F_Text_TheLever:
	.string "{STR_VAR_1} isn't listening. It's\n"
	.string "looking at the big red lever on the wall.\p"
	.string "The one marked CAGES.$"

AquaHideout_B2F_Text_CagesOpen:
	.string "Every cage in the building opens at\n"
	.string "once.\p"
	.string "STRIKE: …That. They all forgot that.$"

AquaHideout_B2F_Text_Shnk:
	.string "{HUGE}SHNK!$"

AquaHideout_B2F_Text_LoganAndStrike:
	.string "STRIKE: LOGAN! You look terrible. The\n"
	.string "claws. Do they still hurt?\p"
	.string "LOGAN: Every time.\p"
	.string "STRIKE: Mine come off at night.\p"
	.string "STRIKE: We should catch up. But I have\n"
	.string "a boat waiting.\p"
	.string "Here, kid. Keep the rock. We finished\n"
	.string "copying it this morning.$"

AquaHideout_B2F_Text_TwoMoreOpen:
	.string "STRIKE: You shut one lab, and two more\n"
	.string "open. Remember that.\p"
	.string "They'll make me a COLONEL for tonight!$"

AquaHideout_B2F_Text_LoganLastWord:
	.string "LOGAN: Fifteen years. And he still gets\n"
	.string "the last word.\p"
	.string "…You're the one who opened the cages?\n"
	.string "You did good, kid.$"

AquaHideout_B2F_Text_LoganAboutWeavile:
	.string "LOGAN: They put steel on her claws.\n"
	.string "Same as they did to me.\p"
	.string "I came here to take her home. She keeps\n"
	.string "walking over to you instead.\p"
	.string "Nobody owns her. She goes where she\n"
	.string "wants. Looks like she wants to see what\l"
	.string "you'll do next.$"

AquaHideout_B2F_Text_WeavileJoined:
	.string "WEAVILE decided to come with you!$"

AquaHideout_B2F_Text_LoganAboutTheBoy:
	.string "LOGAN: One more thing. The boy with the\n"
	.string "arm. I was in the vents. I heard it.\p"
	.string "They kept asking for his name, so they\n"
	.string "could scrub it out of him.\p"
	.string "He never gave it to them.$"

AquaHideout_B2F_Text_HeGaveThemYours:
	.string "LOGAN: He gave them yours.$"

AquaHideout_B2F_Text_GoGetHim:
	.string "LOGAN: “{PLAYER}.” Over and over. Like if he\n"
	.string "could only keep one thing, that was it.\p"
	.string "He's still in there. Go get him.$"

AquaHideout_B2F_Text_WailmerSing:
	.string "Far above you, the WAILMER are singing.\n"
	.string "The noise under the sea has stopped.$"

AquaHideout_B2F_Text_Aron:
	.string "The tag says: ARON. EATS CAGES.\p"
	.string "There is no cage around ARON.$"

AquaHideout_B2F_Text_PurpleHand:
	.string "A crate the size of a car. There's a\n"
	.string "giant purple hand inside, made of metal.\p"
	.string "The label only has one letter on it. “V.”$"

AquaHideout_B2F_Text_TheChair:
	.string "A steel chair with straps on it.\p"
	.string "The left strap is three times as thick\n"
	.string "as the right one.$"

AquaHideout_B2F_Text_Grunt4Intro:
	.string "The MAJOR leaves tonight, and the\n"
	.string "green rock goes with him. You're not on\l"
	.string "the guest list!$"

AquaHideout_B2F_Text_Grunt4Defeat:
	.string "You're on it now…$"

AquaHideout_B2F_Text_Grunt4PostBattle:
	.string "It came out of some doctor's bag. It\n"
	.string "glows if you shout near it.\p"
	.string "So of course everybody shouts near it.$"

AquaHideout_B2F_Text_Grunt6Intro:
	.string "Have you seen a MASTER BALL? Round?\n"
	.string "Purple? Worth more than my house?$"

AquaHideout_B2F_Text_Grunt6Defeat:
	.string "That's not it either…$"

AquaHideout_B2F_Text_Grunt6PostBattle:
	.string "I put it down for one second.\p"
	.string "If the MAJOR asks, you never met me,\n"
	.string "and I never lost anything.$"

AquaHideout_B2F_Text_Grunt8Intro:
	.string "Nobody's ever made it this far! I don't\n"
	.string "even know what I'm supposed to say!$"

AquaHideout_B2F_Text_Grunt8Defeat:
	.string "I should have practiced something.$"

AquaHideout_B2F_Text_Grunt8PostBattle:
	.string "The dock is through that pad. He's\n"
	.string "loading the boat himself.\p"
	.string "He smiles the whole time. I hate it.$"
