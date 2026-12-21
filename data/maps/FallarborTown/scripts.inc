FallarborTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_OnTransition
	.byte 0

FallarborTown_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	@ Registones: ZANDAHR is abandoned until the post-game snap brings everyone back.
	@ VAR_UNUSED_0x40A8: 0 = abandoned (doors locked in TryDoorWarp), 1 = everyone is back.
	@ FLAG_UNUSED_0x02A hides the townsfolk while it's abandoned.
	call_if_eq VAR_UNUSED_0x40A8, 0, FallarborTown_EventScript_SetAbandoned
	setvar VAR_CONTEST_HALL_STATE, 0
	clearflag FLAG_CONTEST_SKETCH_CREATED
	end

FallarborTown_EventScript_SetAbandoned::
	setflag FLAG_UNUSED_0x02A
	setflag FLAG_HIDE_FALLARBOR_AZURILL
	return

@ Called from TryDoorWarp in src/field_control_avatar.c when a door is locked.
FallarborTown_EventScript_DoorLocked::
	lockall
	msgbox FallarborTown_Text_DoorLocked, MSGBOX_DEFAULT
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
	.string "They say METEOR FALLS was gouged out\n"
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
	.string "The girl's grandfather was famous.\n"
	.string "He was one of the ELITE FOUR in the\l"
	.string "POKéMON LEAGUE at one point.\p"
	.string "It wouldn't surprise me to see EDDY\n"
	.string "become a great TRAINER in her own\l"
	.string "right.$"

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
