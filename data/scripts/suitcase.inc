@ The Suitcase holds the player's outfits. New ones arrive as the story goes on.
EventScript_Suitcase::
	lockall
	message Suitcase_Text_WhichOutfit
	waitmessage
	dynmultipush Suitcase_Text_Classic, OUTFIT_CLASSIC
	dynmultipush Suitcase_Text_Shield, OUTFIT_SHIELD
	dynmultipush Suitcase_Text_Armor, OUTFIT_ARMOR
	dynmultipush Suitcase_Text_Thunder, OUTFIT_THUNDER
	call_if_set FLAG_BADGE02_GET, Suitcase_EventScript_PushPanther
	call_if_set FLAG_BADGE03_GET, Suitcase_EventScript_PushWeb
	call_if_set FLAG_BADGE04_GET, Suitcase_EventScript_PushSlime
	call_if_set FLAG_BADGE05_GET, Suitcase_EventScript_PushGamma
	call_if_set FLAG_GOT_CREW_OUTFIT, Suitcase_EventScript_PushCrew
	call_if_set FLAG_DINNER_DONE, Suitcase_EventScript_PushFamily
	call_if_set FLAG_GOT_LEGEND_OUTFIT, Suitcase_EventScript_PushLegend
	call_if_set FLAG_GOT_MERC_OUTFIT, Suitcase_EventScript_PushMerc
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Suitcase_EventScript_Close
	goto_if_eq VAR_RESULT, VAR_OUTFIT, Suitcase_EventScript_AlreadyWearing
	copyvar VAR_OUTFIT, VAR_RESULT
	playse SE_M_METRONOME
	fadescreen FADE_TO_BLACK
	special ReloadFieldInNewOutfit
	waitstate
	call Suitcase_EventScript_BufferOutfit
	msgbox Suitcase_Text_ChangedOutfit, MSGBOX_DEFAULT
Suitcase_EventScript_Close::
	releaseall
	end

Suitcase_EventScript_AlreadyWearing::
	msgbox Suitcase_Text_AlreadyWearing, MSGBOX_DEFAULT
	releaseall
	end

Suitcase_EventScript_PushPanther:
	dynmultipush Suitcase_Text_Panther, OUTFIT_PANTHER
	return

Suitcase_EventScript_PushWeb:
	dynmultipush Suitcase_Text_Web, OUTFIT_WEB
	return

Suitcase_EventScript_PushSlime:
	dynmultipush Suitcase_Text_Slime, OUTFIT_SLIME
	return

Suitcase_EventScript_PushGamma:
	dynmultipush Suitcase_Text_Gamma, OUTFIT_GAMMA
	return

Suitcase_EventScript_PushCrew:
	dynmultipush Suitcase_Text_Crew, OUTFIT_CREW
	return

Suitcase_EventScript_PushMerc:
	dynmultipush Suitcase_Text_Merc, OUTFIT_MERC
	return

Suitcase_EventScript_PushLegend:
	dynmultipush Suitcase_Text_Legend, OUTFIT_LEGEND
	return

Suitcase_EventScript_PushFamily:
	dynmultipush Suitcase_Text_Family, OUTFIT_FAMILY
	return

Suitcase_EventScript_BufferOutfit:
	call_if_eq VAR_OUTFIT, OUTFIT_CLASSIC, Suitcase_EventScript_BufferClassic
	call_if_eq VAR_OUTFIT, OUTFIT_SHIELD, Suitcase_EventScript_BufferShield
	call_if_eq VAR_OUTFIT, OUTFIT_ARMOR, Suitcase_EventScript_BufferArmor
	call_if_eq VAR_OUTFIT, OUTFIT_THUNDER, Suitcase_EventScript_BufferThunder
	call_if_eq VAR_OUTFIT, OUTFIT_PANTHER, Suitcase_EventScript_BufferPanther
	call_if_eq VAR_OUTFIT, OUTFIT_WEB, Suitcase_EventScript_BufferWeb
	call_if_eq VAR_OUTFIT, OUTFIT_SLIME, Suitcase_EventScript_BufferSlime
	call_if_eq VAR_OUTFIT, OUTFIT_GAMMA, Suitcase_EventScript_BufferGamma
	call_if_eq VAR_OUTFIT, OUTFIT_CREW, Suitcase_EventScript_BufferCrew
	call_if_eq VAR_OUTFIT, OUTFIT_FAMILY, Suitcase_EventScript_BufferFamily
	call_if_eq VAR_OUTFIT, OUTFIT_LEGEND, Suitcase_EventScript_BufferLegend
	call_if_eq VAR_OUTFIT, OUTFIT_MERC, Suitcase_EventScript_BufferMerc
	return

Suitcase_EventScript_BufferClassic:
	bufferstring STR_VAR_1, Suitcase_Text_Classic
	return

Suitcase_EventScript_BufferShield:
	bufferstring STR_VAR_1, Suitcase_Text_Shield
	return

Suitcase_EventScript_BufferArmor:
	bufferstring STR_VAR_1, Suitcase_Text_Armor
	return

Suitcase_EventScript_BufferThunder:
	bufferstring STR_VAR_1, Suitcase_Text_Thunder
	return

Suitcase_EventScript_BufferPanther:
	bufferstring STR_VAR_1, Suitcase_Text_Panther
	return

Suitcase_EventScript_BufferWeb:
	bufferstring STR_VAR_1, Suitcase_Text_Web
	return

Suitcase_EventScript_BufferSlime:
	bufferstring STR_VAR_1, Suitcase_Text_Slime
	return

Suitcase_EventScript_BufferGamma:
	bufferstring STR_VAR_1, Suitcase_Text_Gamma
	return

Suitcase_EventScript_BufferCrew:
	bufferstring STR_VAR_1, Suitcase_Text_Crew
	return

Suitcase_EventScript_BufferMerc:
	bufferstring STR_VAR_1, Suitcase_Text_Merc
	return

Suitcase_EventScript_BufferLegend:
	bufferstring STR_VAR_1, Suitcase_Text_Legend
	return

Suitcase_EventScript_BufferFamily:
	bufferstring STR_VAR_1, Suitcase_Text_Family
	return

Suitcase_Text_Classic:
	.string "CLASSIC$"

Suitcase_Text_Shield:
	.string "SHIELD$"

Suitcase_Text_Armor:
	.string "ARMOR$"

Suitcase_Text_Thunder:
	.string "THUNDER$"

Suitcase_Text_Panther:
	.string "PANTHER$"

Suitcase_Text_Web:
	.string "WEB$"

Suitcase_Text_Slime:
	.string "SLIME$"

Suitcase_Text_Gamma:
	.string "GAMMA$"

Suitcase_Text_Crew:
	.string "CREW$"

Suitcase_Text_Merc:
	.string "MERC$"

Suitcase_Text_Legend:
	.string "LEGEND$"

Suitcase_Text_Family:
	.string "FAMILY$"

Suitcase_Text_WhichOutfit:
	.string "The SUITCASE clicks open. Which\n"
	.string "outfit?$"

Suitcase_Text_ChangedOutfit:
	.string "{PLAYER} changed into the {STR_VAR_1}\n"
	.string "outfit!$"

Suitcase_Text_AlreadyWearing:
	.string "You're already wearing that one!$"
