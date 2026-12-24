FortreeCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

FortreeCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_FORTREE_CITY
	call LokiQuest_EventScript_PlaceYou
	@ Registones: DR. BRUSE waits here with the starter gear after the sixth badge.
	@ FLAG_UNUSED_0x027 hides him, FLAG_UNUSED_0x028 = gear received.
	setflag FLAG_UNUSED_0x027
	goto_if_unset FLAG_BADGE06_GET, FortreeCity_PokemonCenter_1F_EventScript_TransitionEnd
	goto_if_set FLAG_UNUSED_0x028, FortreeCity_PokemonCenter_1F_EventScript_TransitionEnd
	goto_if_ge VAR_SALEM_STATE, 1, FortreeCity_PokemonCenter_1F_EventScript_TransitionEnd
	clearflag FLAG_UNUSED_0x027
FortreeCity_PokemonCenter_1F_EventScript_TransitionEnd:
	end

FortreeCity_PokemonCenter_1F_EventScript_Bruse::
	lock
	faceplayer
	msgbox FortreeCity_PokemonCenter_1F_Text_BruseGearReady, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 1, FortreeCity_PokemonCenter_1F_EventScript_GiveArcCore
	case 2, FortreeCity_PokemonCenter_1F_EventScript_GiveThunderHammer
	giveitem ITEM_STAR_SHIELD
	goto FortreeCity_PokemonCenter_1F_EventScript_BruseLeaves

FortreeCity_PokemonCenter_1F_EventScript_GiveArcCore::
	giveitem ITEM_ARC_CORE
	goto FortreeCity_PokemonCenter_1F_EventScript_BruseLeaves

FortreeCity_PokemonCenter_1F_EventScript_GiveThunderHammer::
	giveitem ITEM_THUNDER_HAMMER
	goto FortreeCity_PokemonCenter_1F_EventScript_BruseLeaves

FortreeCity_PokemonCenter_1F_EventScript_BruseLeaves::
	setflag FLAG_UNUSED_0x028
	msgbox FortreeCity_PokemonCenter_1F_Text_BruseGearUse, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ALPENWALD_BRUSE
	setflag FLAG_UNUSED_0x027
	fadescreen FADE_FROM_BLACK
	release
	end

FortreeCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_FORTREE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

FortreeCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox FortreeCity_PokemonCenter_1F_Text_GoToSafariZone, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_EventScript_Man::
	msgbox FortreeCity_PokemonCenter_1F_Text_RecordCornerIsNeat, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_EventScript_Boy::
	goto_if_unset FLAG_TEMP_15, LokiQuest_EventScript_ScaredBoy
	msgbox FortreeCity_PokemonCenter_1F_Text_DoYouKnowAboutPokenav, MSGBOX_NPC
	end

FortreeCity_PokemonCenter_1F_Text_GoToSafariZone:
	.string "SCHMIDT pays well for old things.\n"
	.string "Cups, spears, books with no words in\l"
	.string "them.\p"
	.string "I asked him what he's collecting for.\n"
	.string "He said, “A better world.” So I gave\l"
	.string "him his money back.$"

FortreeCity_PokemonCenter_1F_Text_RecordCornerIsNeat:
	.string "There's a blue light in SCHMIDT's\n"
	.string "window at night. It hums.\p"
	.string "The birds stopped singing the day he\n"
	.string "turned it on.$"

FortreeCity_PokemonCenter_1F_Text_DoYouKnowAboutPokenav:
	.string "Oh, wow, you have a POKéNAV!\n"
	.string "And it's just like mine!\p"
	.string "Do you know about POKéNAV's\n"
	.string "MATCH CALL system?\p"
	.string "Access it, and you can chat with\n"
	.string "registered TRAINERS anytime.\p"
	.string "It also shows you which TRAINERS\n"
	.string "want a rematch with you.\p"
	.string "It's really nifty! Those TONY TECH guys\n"
	.string "sure know what they're doing!$"

FortreeCity_PokemonCenter_1F_Text_BruseGearReady:
	.string "DR. BRUSE: {PLAYER}! There you are!\p"
	.string "Six TROPHIES! I told you I'd find you.\n"
	.string "Your partner is ready, and so is\l"
	.string "the gear I promised. Here!$"

FortreeCity_PokemonCenter_1F_Text_BruseGearUse:
	.string "DR. BRUSE: Use it on your partner\n"
	.string "from the BAG when you're ready.\p"
	.string "I built one for JAMES, too. He was\n"
	.string "so excited he almost broke it.\p"
	.string "I'd better get back before DR.\n"
	.string "RICHARDS notices I'm gone. Stay calm,\l"
	.string "{PLAYER}. That's my secret.$"
