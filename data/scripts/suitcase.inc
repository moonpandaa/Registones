@ The Suitcase holds the player's outfits. New ones arrive as the story goes on.
EventScript_Suitcase::
	lockall
	message Suitcase_Text_WhichOutfit
	waitmessage
	special PushOwnedOutfits
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Suitcase_EventScript_Close
	goto_if_eq VAR_RESULT, VAR_OUTFIT, Suitcase_EventScript_AlreadyWearing
	copyvar VAR_OUTFIT, VAR_RESULT
	playse SE_M_METRONOME
	fadescreen FADE_TO_BLACK
	special ReloadFieldInNewOutfit
	waitstate
	special BufferWornOutfit
	msgbox Suitcase_Text_ChangedOutfit, MSGBOX_DEFAULT
Suitcase_EventScript_Close::
	releaseall
	end

Suitcase_EventScript_AlreadyWearing::
	msgbox Suitcase_Text_AlreadyWearing, MSGBOX_DEFAULT
	releaseall
	end

Suitcase_Text_WhichOutfit:
	.string "The SUITCASE clicks open. Which\n"
	.string "outfit?$"

Suitcase_Text_ChangedOutfit:
	.string "{PLAYER} changed into the {STR_VAR_1}\n"
	.string "outfit!$"

Suitcase_Text_AlreadyWearing:
	.string "You're already wearing that one!$"
