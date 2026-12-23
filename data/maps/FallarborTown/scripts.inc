FallarborTown_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FallarborTown_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_OnTransition
	.byte 0

FallarborTown_OnLoad:
	@ Registones: the map holds the ruins of the POKéMON CENTER and the MART (scripts/gyms/outsides.py).
	@ They stand whole again once everyone is back.
	call_if_ne VAR_UNUSED_0x40A8, 0, FallarborTown_EventScript_Rebuilt
	end

FallarborTown_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	@ Registones: ZANDAHR is abandoned until the post-game snap brings everyone back.
	@ VAR_UNUSED_0x40A8: 0 = abandoned (doors locked in TryDoorWarp), 1 = everyone is back.
	@ FLAG_UNUSED_0x02A hides the townsfolk while it's abandoned.
	call_if_eq VAR_UNUSED_0x40A8, 0, FallarborTown_EventScript_SetAbandoned
	setvar VAR_CONTEST_HALL_STATE, 0
	clearflag FLAG_CONTEST_SKETCH_CREATED
	end

FallarborTown_EventScript_Rebuilt::
	setmetatile 13, 4, 0x2A0, TRUE
	setmetatile 14, 4, 0x2A1, TRUE
	setmetatile 15, 4, 0x2A2, TRUE
	setmetatile 16, 4, 0x2A3, TRUE
	setmetatile 13, 5, 0x050, TRUE
	setmetatile 14, 5, 0x051, TRUE
	setmetatile 15, 5, 0x052, TRUE
	setmetatile 16, 5, 0x053, TRUE
	setmetatile 13, 6, 0x058, TRUE
	setmetatile 14, 6, 0x059, TRUE
	setmetatile 15, 6, 0x05A, TRUE
	setmetatile 16, 6, 0x05B, TRUE
	setmetatile 13, 7, 0x2A9, TRUE
	setmetatile 14, 7, 0x061, TRUE
	setmetatile 15, 7, 0x062, TRUE
	setmetatile 16, 7, 0x2AA, TRUE
	setmetatile 14, 12, 0x2BB, FALSE
	setmetatile 15, 12, 0x2A8, FALSE
	setmetatile 16, 12, 0x2A8, FALSE
	setmetatile 17, 12, 0x2BC, FALSE
	setmetatile 14, 13, 0x030, TRUE
	setmetatile 15, 13, 0x031, TRUE
	setmetatile 16, 13, 0x032, TRUE
	setmetatile 17, 13, 0x033, TRUE
	setmetatile 14, 14, 0x038, TRUE
	setmetatile 15, 14, 0x039, TRUE
	setmetatile 16, 14, 0x03A, TRUE
	setmetatile 17, 14, 0x03B, TRUE
	setmetatile 14, 15, 0x2A9, TRUE
	setmetatile 15, 15, 0x041, TRUE
	setmetatile 16, 15, 0x042, TRUE
	setmetatile 17, 15, 0x2AB, TRUE
	return

FallarborTown_EventScript_SetAbandoned::
	setflag FLAG_UNUSED_0x02A
	setflag FLAG_HIDE_FALLARBOR_AZURILL
	return

@ Called from TryDoorWarp in src/field_control_avatar.c when a door is locked.
FallarborTown_EventScript_DoorLocked::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8005, 8, FallarborTown_EventScript_NorthDoorLocked
	goto_if_eq VAR_0x8004, 15, FallarborTown_EventScript_MartBoarded
FallarborTown_EventScript_JustLocked::
	msgbox FallarborTown_Text_DoorLocked, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_EventScript_NorthDoorLocked::
	goto_if_ne VAR_0x8004, 14, FallarborTown_EventScript_JustLocked
	msgbox FallarborTown_Text_CenterBoarded, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_EventScript_MartBoarded::
	msgbox FallarborTown_Text_MartBoarded, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_EventScript_Survivor::
	lock
	faceplayer
	goto_if_set FLAG_UNUSED_0x02C, FallarborTown_EventScript_SurvivorHeal
	msgbox FallarborTown_Text_SurvivorStory, MSGBOX_DEFAULT
	setflag FLAG_UNUSED_0x02C
FallarborTown_EventScript_SurvivorHeal::
	msgbox FallarborTown_Text_SurvivorOfferHeal, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox FallarborTown_Text_SurvivorHealed, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_EventScript_ExpertMNormal
	msgbox FallarborTown_Text_ShadyCharactersCozmosHome, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_ExpertMNormal::
	msgbox FallarborTown_Text_RegionKnownForMeteors, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_Girl::
	msgbox FallarborTown_Text_MyPreciousAzurill, MSGBOX_NPC
	end

FallarborTown_EventScript_Gentleman::
	msgbox FallarborTown_Text_HaveYouChallengedFlannery, MSGBOX_NPC
	end

FallarborTown_EventScript_Azurill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	msgbox FallarborTown_Text_Azurill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FallarborTown_EventScript_BattleTentSign::
	msgbox FallarborTown_Text_BattleTentSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_TownSign::
	msgbox FallarborTown_Text_TownSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_MoveTutorSign::
	msgbox FallarborTown_Text_MoveTutorSign, MSGBOX_SIGN
	end

FallarborTown_Text_ShadyCharactersCozmosHome:
	.string "Something's happening,\n"
	.string "and I don't like it!\p"
	.string "I've seen shady characters wandering\n"
	.string "in and out of PROF. COZMO's home…$"

FallarborTown_Text_RegionKnownForMeteors:
	.string "This region's been known for meteors\n"
	.string "since the olden days.\p"
	.string "They say ULKA HOLLOW was gouged out\n"
	.string "by a falling meteorite long ago.$"

FallarborTown_Text_MyPreciousAzurill:
	.string "See! Take a look!\n"
	.string "This is my precious AZURILL!\p"
	.string "It's slick and smooth and plushy, too!$"

FallarborTown_Text_Azurill:
	.string "AZURILL: Rooreelooo.$"

FallarborTown_Text_HaveYouChallengedFlannery:
	.string "Have you already challenged EDDY,\n"
	.string "the LEADER of FRISCO SPRINGS GYM?\p"
	.string "He was a reporter once. He talks to\n"
	.string "himself a lot, and I'd swear that\l"
	.string "something answers.$"

FallarborTown_Text_BattleTentSign:
	.string "BATTLE TENT ZANDAHR SITE\n"
	.string "“May the Greatest Teams Gather!”$"

FallarborTown_Text_TownSign:
	.string "ZANDAHR\n"
	.string "“A farm community with small gardens.”$"

FallarborTown_Text_MoveTutorSign:
	.string "MOVE TUTOR'S HOUSE\n"
	.string "“New moves taught to POKéMON.”$"

FallarborTown_Text_DoorLocked:
	.string "The door is locked.\p"
	.string "There's dust on the handle. Nobody\n"
	.string "has opened it in a long time.$"

FallarborTown_Text_CenterBoarded:
	.string "Planks are nailed across the door of\n"
	.string "the POKéMON CENTER.\p"
	.string "Half the roof is on the floor. The\n"
	.string "healing machine is still blinking,\l"
	.string "waiting for somebody.$"

FallarborTown_Text_MartBoarded:
	.string "The MART is boarded up. Something\n"
	.string "fell straight through the roof.\p"
	.string "There's a note on the counter: “Back\n"
	.string "in five minutes.”$"

FallarborTown_Text_SurvivorStory:
	.string "Oh! A person!\n"
	.string "You're the first one in weeks.\p"
	.string "Everyone's gone. My neighbors, the\n"
	.string "shopkeeper, the nurse… all of them.\p"
	.string "You want to know who did it?\p"
	.string "… … …\p"
	.string "People talk about him like a story.\n"
	.string "Something you tell kids so they\l"
	.string "behave.\p"
	.string "He's not a story.\p"
	.string "He came down out of the sky like he\n"
	.string "owned it. He didn't shout. He\l"
	.string "didn't fight. He didn't have to.\p"
	.string "He raised his hand… and then it was\n"
	.string "just me.\p"
	.string "The ones in black still walk the\n"
	.string "roads at night, looking for\l"
	.string "something.\p"
	.string "If you ever see him… …\n"
	.string "No. Pray you never do.$"

FallarborTown_Text_SurvivorOfferHeal:
	.string "The POKéMON CENTER's closed. There's\n"
	.string "nobody left to run it.\p"
	.string "But I can still look after your\n"
	.string "POKéMON. Here, let me.$"

FallarborTown_Text_SurvivorHealed:
	.string "There. Good as new.\p"
	.string "Come back any time. It's nice to\n"
	.string "have someone to talk to.$"
