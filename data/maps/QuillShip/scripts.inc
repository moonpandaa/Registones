@ Registones: aboard QUILL's ship. Written by scripts/missions/quill/story.py
QuillShip_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, QuillShip_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, QuillShip_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, QuillShip_OnWarp
	.byte 0

QuillShip_OnTransition:
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_3
	clearflag FLAG_TEMP_4
	call_if_set FLAG_EGO_GONE, QuillShip_EventScript_NoTrunk
	goto_if_set FLAG_EGO_GONE, QuillShip_EventScript_EverybodyHome
	call_if_set FLAG_SHIP_AT_EGO, QuillShip_EventScript_EverybodyOut
	call_if_set FLAG_EGO_SHOWED, QuillShip_EventScript_EverybodyOut
QuillShip_EventScript_EverybodyHome::
	end

QuillShip_EventScript_NoTrunk::
	setflag FLAG_TEMP_3
	return

QuillShip_EventScript_EverybodyOut::
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_4
	return

QuillShip_OnWarp:
	map_script_2 VAR_TEMP_0, 0, QuillShip_EventScript_LookUp
	.2byte 0

QuillShip_EventScript_LookUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

QuillShip_OnFrame:
	map_script_2 VAR_TEMP_0, 0, QuillShip_EventScript_ComeIn
	.2byte 0

QuillShip_EventScript_ComeIn::
	lockall
	setvar VAR_TEMP_0, 1
	goto_if_unset FLAG_MET_THE_CREW, QuillShip_EventScript_Meet
	goto_if_set FLAG_TRUNK_JOINED, QuillShip_EventScript_Ready
	goto_if_set FLAG_EGO_GONE, QuillShip_EventScript_Afterwards
QuillShip_EventScript_Ready::
	releaseall
	end

QuillShip_EventScript_Meet::
	setflag FLAG_MET_THE_CREW
	setflag FLAG_QUILL_CALLED
	applymovement LOCALID_PLAYER, QuillShip_Movement_ComeIn
	waitmovement 0
	delay 16
	applymovement LOCALID_SHIP_QUILL, QuillShip_Movement_Surprised
	waitmovement 0
	msgbox QuillShip_Text_Welcome, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SHIP_ROCKO, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox QuillShip_Text_Rocko, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	msgbox QuillShip_Text_Rocko2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_SUDOWOODO, CRY_MODE_NORMAL
	applymovement LOCALID_SHIP_TRUNK, QuillShip_Movement_Hop
	waitmovement 0
	msgbox QuillShip_Text_Trunk, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	msgbox QuillShip_Text_Trunk2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox QuillShip_Text_Arthur, MSGBOX_DEFAULT
	msgbox QuillShip_Text_Arthur2, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_SHIP_QUILL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox QuillShip_Text_Letter, MSGBOX_DEFAULT
	msgbox QuillShip_Text_Letter2, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

QuillShip_EventScript_Quill::
	lock
	faceplayer
	goto_if_set FLAG_EGO_GONE, QuillShip_EventScript_QuillAfter
	msgbox QuillShip_Text_Ready, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QuillShip_EventScript_NotYet
	msgbox QuillShip_Text_Go, MSGBOX_DEFAULT
	closemessage
	goto QuillShip_EventScript_FlyToEgo

QuillShip_EventScript_NotYet::
	msgbox QuillShip_Text_NotYet, MSGBOX_DEFAULT
	release
	end

QuillShip_EventScript_FlyToEgo::
	setflag FLAG_SHIP_AT_EGO
	playse SE_M_FLY
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_FLY
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	fadescreen FADE_TO_WHITE
	delay 60
	warpsilent MAP_EGO_GARDEN, 9, 22
	waitstate
	releaseall
	end

QuillShip_EventScript_FlyHome::
	clearflag FLAG_SHIP_AT_EGO
	playse SE_M_FLY
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 20
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	fadescreen FADE_TO_BLACK
	delay 40
	warpsilent MAP_QUILL_SHIP, 7, 7
	waitstate
	releaseall
	end

QuillShip_EventScript_Rocko::
	lock
	faceplayer
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	waitmoncry
	goto_if_set FLAG_EGO_GONE, QuillShip_EventScript_RockoAfter
	goto_if_set FLAG_SHIP_AT_EGO, QuillShip_EventScript_RockoHome
	goto_if_set FLAG_EGO_SHOWED, QuillShip_EventScript_RockoGo
	msgbox QuillShip_Text_RockoIdle, MSGBOX_DEFAULT
	release
	end

QuillShip_EventScript_RockoAfter::
	msgbox QuillShip_Text_RockoAfter, MSGBOX_DEFAULT
	release
	end

QuillShip_EventScript_RockoGo::
	msgbox QuillShip_Text_RockoGo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QuillShip_EventScript_RockoStay
	closemessage
	goto QuillShip_EventScript_FlyToEgo

QuillShip_EventScript_RockoHome::
	msgbox QuillShip_Text_RockoHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QuillShip_EventScript_RockoStay
	closemessage
	goto QuillShip_EventScript_FlyHome

QuillShip_EventScript_RockoStay::
	msgbox QuillShip_Text_RockoStay, MSGBOX_DEFAULT
	release
	end

QuillShip_EventScript_Trunk::
	lock
	faceplayer
	playmoncry SPECIES_SUDOWOODO, CRY_MODE_NORMAL
	msgbox QuillShip_Text_TrunkFace, MSGBOX_DEFAULT
	waitmoncry
	release
	end

QuillShip_EventScript_Arthur::
	goto_if_set FLAG_EGO_GONE, QuillShip_EventScript_ArthurAfter
	msgbox QuillShip_Text_Arthur2, MSGBOX_NPC
	end

QuillShip_EventScript_ArthurAfter::
	msgbox QuillShip_Text_ArthurAfter, MSGBOX_NPC
	end

QuillShip_EventScript_QuillAfter::
	goto_if_unset FLAG_TRUNK_JOINED, QuillShip_EventScript_GiveTrunk
	msgbox QuillShip_Text_QuillAfter, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox QuillShip_Text_QuillAfter2, MSGBOX_DEFAULT
	release
	end

QuillShip_EventScript_Afterwards::
	fadeoutbgm 1
	delay 40
	msgbox QuillShip_Text_Mask, MSGBOX_DEFAULT
	closemessage
	delay 40
	playbgm MUS_RS_WHAT_IT_COST, TRUE
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 1
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 40
	msgbox QuillShip_Text_Mask2, MSGBOX_DEFAULT
	closemessage
	delay 60
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	fadescreen FADE_FROM_BLACK
	delay 40
	msgbox QuillShip_Text_Quiet, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_SHIP_QUILL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox QuillShip_Text_Father, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox QuillShip_Text_Arrow, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HEAL_BELL
	delay 60
	applymovement LOCALID_SHIP_ROCKO, QuillShip_Movement_Hop
	waitmovement 0
	playbgm MUS_RS_HEROES, TRUE
	msgbox QuillShip_Text_Lights, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 2
	special ShowStillPicture
	fadescreen FADE_FROM_BLACK
	delay 40
	msgbox QuillShip_Text_Lights2, MSGBOX_DEFAULT
	closemessage
	delay 150
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	fadescreen FADE_FROM_BLACK
	delay 50
	msgbox QuillShip_Text_Cough, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SHIP_QUILL, QuillShip_Movement_Surprised
	waitmovement 0
	playmoncry SPECIES_BONSLY, CRY_MODE_NORMAL
	msgbox QuillShip_Text_Twig, MSGBOX_DEFAULT
	closemessage
	waitmoncry
	delay 20
QuillShip_EventScript_GiveTrunk::
	msgbox QuillShip_Text_Twig2, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TRUNK
	givemon SPECIES_TRUNK, 36, ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, QuillShip_EventScript_NoRoom
	setflag FLAG_TRUNK_JOINED
	copyvar VAR_TEMP_5, VAR_RESULT
	playfanfare MUS_OBTAIN_ITEM
	message QuillShip_Text_Got
	bufferspeciesname STR_VAR_1, SPECIES_TRUNK
	waitmessage
	waitfanfare
	copyvar VAR_RESULT, VAR_TEMP_5
	call_if_eq VAR_TEMP_5, MON_GIVEN_TO_PARTY, QuillShip_EventScript_NameParty
	call_if_ne VAR_TEMP_5, MON_GIVEN_TO_PARTY, QuillShip_EventScript_NamePC
	msgbox QuillShip_Text_Bye, MSGBOX_DEFAULT
	releaseall
	end

QuillShip_EventScript_NameParty::
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Common_EventScript_NopReturn
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

QuillShip_EventScript_NamePC::
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, QuillShip_EventScript_SentToPC
	call Common_EventScript_NameReceivedBoxMon
QuillShip_EventScript_SentToPC::
	call Common_EventScript_TransferredToPC
	return

QuillShip_EventScript_NoRoom::
	msgbox QuillShip_Text_Full, MSGBOX_DEFAULT
	releaseall
	end

QuillShip_EventScript_Pot::
	goto_if_set FLAG_TRUNK_JOINED, QuillShip_EventScript_PotAfter
	msgbox QuillShip_Text_Pot, MSGBOX_SIGN
	end

QuillShip_EventScript_PotAfter::
	msgbox QuillShip_Text_PotAfter, MSGBOX_SIGN
	end

QuillShip_EventScript_Exit::
	lockall
	playse SE_EXIT
	goto_if_set FLAG_SHIP_AT_EGO, QuillShip_EventScript_ExitToEgo
	warpsilent MAP_RUSTBORO_CITY, 33, 36
	waitstate
	releaseall
	end

QuillShip_EventScript_ExitToEgo::
	warpsilent MAP_EGO_GARDEN, 9, 22
	waitstate
	releaseall
	end

QuillShip_Movement_ComeIn:
	walk_up
	walk_up
	step_end

QuillShip_Movement_Surprised:
	emote_exclamation_mark
	walk_in_place_faster_down
	delay_16
	step_end

QuillShip_Movement_Hop:
	jump_in_place_down
	jump_in_place_down
	step_end

QuillShip_EventScript_Tape::
	msgbox QuillShip_Text_Tape, MSGBOX_SIGN
	end

QuillShip_EventScript_Bench::
	msgbox QuillShip_Text_Bench, MSGBOX_SIGN
	end

QuillShip_EventScript_Window::
	msgbox QuillShip_Text_Window, MSGBOX_SIGN
	end

QuillShip_Text_Welcome:
	.string "QUILL: You came! I mean, obviously you\n"
	.string "came. It's a SPACESHIP.\p"
	.string "Everybody, this is {PLAYER}. {PLAYER},\n"
	.string "this is everybody.$"

QuillShip_Text_Rocko:
	.string "ROCKO looks you up and down. He taps\n"
	.string "the wrench against his other paw.$"

QuillShip_Text_Rocko2:
	.string "QUILL: That's ROCKO. He built half the\n"
	.string "ship and he's blown up the other half.\l"
	.string "Don't say “rodent”.$"

QuillShip_Text_Trunk:
	.string "TRUNK: I am SUDOWOODO.$"

QuillShip_Text_Trunk2:
	.string "QUILL: That's TRUNK. He says he's very\n"
	.string "happy to meet you, and that he likes\l"
	.string "your shoes.$"

QuillShip_Text_Arthur:
	.string "…There's somebody standing by the wall.\n"
	.string "How long has he been there?$"

QuillShip_Text_Arthur2:
	.string "ARTHUR: I have been standing so\n"
	.string "incredibly still that I became invisible\l"
	.string "to the eye.\p"
	.string "QUILL: We can see you, ARTHUR.\p"
	.string "ARTHUR: …No.$"

QuillShip_Text_Letter:
	.string "QUILL: So here's the thing. I never met\n"
	.string "my dad. Mom used to say he was an angel,\l"
	.string "made of pure light.\p"
	.string "And then I get this letter. No stamp. It\n"
	.string "was just… there, in my tape player.\p"
	.string "“My son. I have looked for you among all\n"
	.string "the stars. Come home. EGO.”\p"
	.string "He says he's a planet. YONDER laughed\n"
	.string "at that. YONDER didn't laugh for very\l"
	.string "long, though.$"

QuillShip_Text_Letter2:
	.string "QUILL: Tell me when you're ready. We\n"
	.string "leave on the chorus.$"

QuillShip_Text_Ready:
	.string "QUILL: Got your POKéMON fed and\n"
	.string "everything? It's a long way, and dad's\l"
	.string "place doesn't have a POKéMON CENTER.\p"
	.string "Ready to go?$"

QuillShip_Text_NotYet:
	.string "QUILL: No, yeah, totally. I've only\n"
	.string "waited my entire life.$"

QuillShip_Text_Go:
	.string "QUILL: Okay. Okay okay okay. ROCKO, hit\n"
	.string "it!$"

QuillShip_Text_RockoGo:
	.string "ROCKO is already warming up the\n"
	.string "engines. He isn't tapping his wrench\l"
	.string "now.\p"
	.string "The others are still down there. Fly\n"
	.string "back to EGO's planet?$"

QuillShip_Text_RockoHome:
	.string "ROCKO has the key in the ignition. He\n"
	.string "never takes it out.\p"
	.string "Fly back to EXPO CITY?$"

QuillShip_Text_RockoStay:
	.string "ROCKO shrugs, and goes on welding\n"
	.string "something that should not be welded.$"

QuillShip_Text_RockoIdle:
	.string "ROCKO is building something out of\n"
	.string "three toasters and a lamp. It's ticking.\p"
	.string "He holds a wire out to you. Red or blue?\n"
	.string "He's grinning. You don't take the wire.$"

QuillShip_Text_RockoAfter:
	.string "ROCKO has a very big spare battery on\n"
	.string "his bench. He keeps looking at the\l"
	.string "empty hook by the door, where a long\l"
	.string "coat used to hang.\p"
	.string "He wipes his nose with an oily paw and\n"
	.string "pretends it's the oil.$"

QuillShip_Text_ArthurAfter:
	.string "ARTHUR: They all think I don't\n"
	.string "understand jokes.\p"
	.string "But YONDER once told me that he looked\n"
	.string "like a flying nanny with an umbrella,\l"
	.string "and that this was cool. I laughed for\l"
	.string "one whole day.\p"
	.string "I miss him greatly.$"

QuillShip_Text_QuillAfter:
	.string "QUILL: Hey. I've got a new tape in. It\n"
	.string "was in YONDER's coat, wrapped up, with\l"
	.string "my name on it. He'd been saving it for my\l"
	.string "birthday.\p"
	.string "Sit down for a song. Your POKéMON look\n"
	.string "like they need one, too.$"

QuillShip_Text_QuillAfter2:
	.string "QUILL: I still talk to him sometimes. Is\n"
	.string "that weird?\p"
	.string "…How's TRUNK? Is he eating his\n"
	.string "sunlight?$"

QuillShip_Text_TrunkFace:
	.string "TRUNK: I am SUDOWOODO?\p"
	.string "{NARRATOR}He holds out a flower. It grew out of\n"
	.string "his finger just now.$"

QuillShip_Text_Tape:
	.string "It's an old tape deck with a\n"
	.string "hand-written label. “AWESOME SONGS FOR\l"
	.string "MY STAR. LOVE, MOM.”$"

QuillShip_Text_Bench:
	.string "ROCKO's workbench. There are three\n"
	.string "things here that say BOMB and one that\l"
	.string "says LUNCH.\p"
	.string "They look exactly the same.$"

QuillShip_Text_Pot:
	.string "It's an empty flowerpot under a warm\n"
	.string "lamp. The label says “TRUNK. BACKUP.”$"

QuillShip_Text_PotAfter:
	.string "It's an empty flowerpot under a warm\n"
	.string "lamp. There's a fresh fingerprint in the\l"
	.string "soil, no bigger than a pea.$"

QuillShip_Text_Window:
	.string "Out there is everything.$"

QuillShip_Text_Mask:
	.string "The planet came apart like a dandelion.\p"
	.string "When you wake up, you are on the floor\n"
	.string "of the ship, and there are leaves in\l"
	.string "your hair.$"

QuillShip_Text_Mask2:
	.string "There was only one mask, and there was\n"
	.string "no air out there at all. YONDER put it on\l"
	.string "QUILL.\p"
	.string "He held on to him the whole way up.\n"
	.string "“That thing may be your blood, boy,” he\l"
	.string "said. “It was never your dad.”\p"
	.string "“I got most of it wrong. But I'm so\n"
	.string "lucky you were mine.”$"

QuillShip_Text_Quiet:
	.string "Nobody says anything for a long time.\n"
	.string "Even the tape has stopped.$"

QuillShip_Text_Father:
	.string "QUILL: I spent my whole life waiting for\n"
	.string "a man made of light.\p"
	.string "And the whole time there was this old\n"
	.string "blue guy who taught me to whistle, and\l"
	.string "to fly, and to say I'm sorry.\p"
	.string "He yelled at me every single day. I\n"
	.string "thought that was just him being mean.$"

QuillShip_Text_Arrow:
	.string "QUILL takes something out of his\n"
	.string "jacket. It's a little red arrow. He\l"
	.string "whistles, very softly.\p"
	.string "The arrow lifts off his palm, and glows.$"

QuillShip_Text_Lights:
	.string "ROCKO tugs at his sleeve and points\n"
	.string "out of the window.$"

QuillShip_Text_Lights2:
	.string "There are ships out there. Ten. Fifty. A\n"
	.string "hundred, in every color there is.\l"
	.string "Everybody YONDER ever flew with, or\l"
	.string "stole from, or both.\p"
	.string "One after another, they turn their\n"
	.string "lights on for him.$"

QuillShip_Text_Cough:
	.string "A very small cough comes from the\n"
	.string "flowerpot.$"

QuillShip_Text_Twig:
	.string "TRUNK: i am sudowoodo.$"

QuillShip_Text_Twig2:
	.string "QUILL: Would you look at that. We\n"
	.string "planted the one twig we could find.\p"
	.string "He's not really the same TRUNK, you\n"
	.string "know. He's TRUNK's kid. But he's got the\l"
	.string "eyes.\p"
	.string "…He's reaching for you. He wants to go\n"
	.string "and see things. And I think we need to\l"
	.string "sit still for a while, all of us.\p"
	.string "Take him with you? And talk to him. He\n"
	.string "only knows the one sentence, but he\l"
	.string "hears all of yours.$"

QuillShip_Text_Got:
	.string "{PLAYER} received TRUNK!$"

QuillShip_Text_Full:
	.string "QUILL: No room? No stress. He'll be\n"
	.string "right here in his pot. Just talk to me.$"

QuillShip_Text_Bye:
	.string "QUILL: Water, sunlight, and music.\n"
	.string "Nothing slow. He cries.\p"
	.string "Thank you, {PLAYER}. For going down\n"
	.string "there with me. Come by whenever you\l"
	.string "want. There's always a seat.$"
