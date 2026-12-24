FallarborTown_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FallarborTown_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FallarborTown_OnFrame
	.byte 0

FallarborTown_OnLoad:
	@ Registones: the map holds the ruins of the POKéMON CENTER and the MART (scripts/gyms/outsides.py).
	@ They stand whole again once everyone is back.
	call_if_ne VAR_UNUSED_0x40A8, 0, FallarborTown_EventScript_Rebuilt
	end

FallarborTown_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	call LastQuests_EventScript_SetUpZandahr
	@ Registones: ZANDAHR is abandoned until THANATOS falls (VAR_MT_VOR_STATE 7).
	@ VAR_UNUSED_0x40A8: 0 = abandoned (doors locked in TryDoorWarp), 1 = everyone is back, 2 = you heard them, 3 = you saw the statue.
	call FallarborTown_EventScript_AreTheyBack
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
	goto_if_ge VAR_UNUSED_0x40A8, 3, FallarborTown_EventScript_SurvivorHappy
	goto_if_ge VAR_UNUSED_0x40A8, 1, FallarborTown_EventScript_Unveil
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

FallarborTown_EventScript_Girl::
	msgbox FallarborTown_Text_MyPreciousAzurill, MSGBOX_NPC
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

FallarborTown_Text_MyPreciousAzurill:
	.string "See! Take a look!\n"
	.string "This is my precious AZURILL!\p"
	.string "It's slick and smooth and plushy, too!$"

FallarborTown_Text_Azurill:
	.string "AZURILL: Rooreelooo.$"

FallarborTown_Text_BattleTentSign:
	.string "BATTLE TENT ZANDAHR SITE\n"
	.string "“May the Greatest Teams Gather!”$"

FallarborTown_Text_TownSign:
	.string "ZANDAHR\n"
	.string "“A farm town with small gardens.”\p"
	.string "Somebody still waters the flowers.$"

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

@ ---- ZANDAHR comes back. Written by scripts/missions/zandahr/install.py
FallarborTown_OnFrame:
	map_script_2 VAR_UNUSED_0x40A8, 1, FallarborTown_EventScript_ItIsLoud
	.2byte 0

FallarborTown_EventScript_AreTheyBack::
	goto_if_lt VAR_MT_VOR_STATE, 7, Common_EventScript_NopReturn
	call_if_eq VAR_UNUSED_0x40A8, 0, FallarborTown_EventScript_TheyAreBack
	setobjectxyperm LOCALID_ZANDAHR_SURVIVOR, 4, 13
	setobjectmovementtype LOCALID_ZANDAHR_SURVIVOR, MOVEMENT_TYPE_FACE_DOWN
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_STATUE_SHEET
	call_if_ge VAR_UNUSED_0x40A8, 3, FallarborTown_EventScript_StatueStands
	return

FallarborTown_EventScript_TheyAreBack::
	setvar VAR_UNUSED_0x40A8, 1
	clearflag FLAG_UNUSED_0x02A
	clearflag FLAG_HIDE_FALLARBOR_AZURILL
	return

FallarborTown_EventScript_StatueStands::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_STATUE_BOY
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, Common_EventScript_NopReturn
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_STATUE_GIRL
	return

FallarborTown_EventScript_ItIsLoud::
	lockall
	setvar VAR_UNUSED_0x40A8, 2
	delay 30
	msgbox FallarborTown_Text_ItIsLoud, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_EventScript_Unveil::
	setvar VAR_UNUSED_0x40A8, 2
	applymovement LOCALID_ZANDAHR_SURVIVOR, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	delay 30
	msgbox FallarborTown_Text_YouCameBack, MSGBOX_DEFAULT
	msgbox FallarborTown_Text_MyNeighbours, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ZANDAHR_BOY, FallarborTown_Movement_BoyJumps
	waitmovement 0
	msgbox FallarborTown_Text_BoyCannotWait, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ZANDAHR_SURVIVOR, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox FallarborTown_Text_WeMadeSomething, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	delay 20
	playbgm MUS_RS_HEROES, FALSE
	delay 40
	setvar VAR_0x8004, LOCALID_ZANDAHR_STATUE
	setvar VAR_0x8005, OBJ_EVENT_GFX_STATUE_SLIP_BOY
	checkplayergender
	call_if_eq VAR_RESULT, FEMALE, FallarborTown_EventScript_SlipGirl
	playse SE_M_FLY
	special ChangeObjectLook
	delay 14
	call FallarborTown_EventScript_StatueStands
	copyvar VAR_0x8005, VAR_OBJ_GFX_ID_0
	special ChangeObjectLook
	delay 70
	applymovement LOCALID_ZANDAHR_BOY, FallarborTown_Movement_BoyJumps
	applymovement LOCALID_ZANDAHR_AZURILL, FallarborTown_Movement_BoyJumps
	applymovement LOCALID_ZANDAHR_GIRL, FallarborTown_Movement_BoyJumps
	waitmovement 0
	delay 30
	msgbox FallarborTown_Text_ItIsYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ZANDAHR_KEEPER, FallarborTown_Movement_KeeperNods
	waitmovement 0
	msgbox FallarborTown_Text_KeeperNose, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ZANDAHR_SURVIVOR, Common_Movement_FacePlayer
	waitmovement 0
	delay 20
	msgbox FallarborTown_Text_ForOne, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_EventScript_NoRoomForSoup
	msgbox FallarborTown_Text_TheTableIsSet, MSGBOX_DEFAULT
	setvar VAR_UNUSED_0x40A8, 3
	closemessage
	fadedefaultbgm
	release
	end

FallarborTown_EventScript_SlipGirl::
	setvar VAR_0x8005, OBJ_EVENT_GFX_STATUE_SLIP_GIRL
	return

@ The bag is full: the statue stays, the soup waits (FLAG_UNUSED_0x1E3)
FallarborTown_EventScript_NoRoomForSoup::
	setvar VAR_UNUSED_0x40A8, 3
	setflag FLAG_ZANDAHR_SOUP_WAITS
	msgbox FallarborTown_Text_NoRoomForSoup, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	release
	end

FallarborTown_EventScript_SurvivorHappy::
	goto_if_set FLAG_ZANDAHR_SOUP_WAITS, FallarborTown_EventScript_SoupAgain
	msgbox FallarborTown_Text_SurvivorHappy, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	fadescreen FADE_FROM_BLACK
	msgbox FallarborTown_Text_SurvivorHappy2, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_SoupAgain::
	msgbox FallarborTown_Text_SoupAgain, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_EventScript_StillNoRoom
	clearflag FLAG_ZANDAHR_SOUP_WAITS
	release
	end

FallarborTown_EventScript_StillNoRoom::
	msgbox FallarborTown_Text_NoRoomForSoup, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_Statue::
	lockall
	goto_if_lt VAR_UNUSED_0x40A8, 3, FallarborTown_EventScript_NoPeeking
	msgbox FallarborTown_Text_Plaque, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_EventScript_NoPeeking::
	msgbox FallarborTown_Text_NoPeeking, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_EventScript_Boy::
	goto_if_lt VAR_UNUSED_0x40A8, 3, FallarborTown_EventScript_BoySecret
	msgbox FallarborTown_Text_Boy, MSGBOX_NPC
	end

FallarborTown_EventScript_BoySecret::
	msgbox FallarborTown_Text_BoySecret, MSGBOX_NPC
	end

FallarborTown_EventScript_Keeper::
	msgbox FallarborTown_Text_Keeper, MSGBOX_NPC
	end

FallarborTown_EventScript_Woman::
	msgbox FallarborTown_Text_Woman, MSGBOX_NPC
	end

FallarborTown_Movement_BoyJumps:
	jump_in_place_down
	jump_in_place_down
	step_end

FallarborTown_Movement_KeeperNods:
	walk_in_place_faster_left
	step_end

FallarborTown_Text_ItIsLoud:
	.string "ZANDAHR is… loud?\p"
	.string "Somebody is hammering. Somebody is\n"
	.string "laughing. Somebody is shouting about\l"
	.string "soup.$"

FallarborTown_Text_YouCameBack:
	.string "… … …\n"
	.string "It's you.\p"
	.string "It's you! Everybody! Everybody, come\n"
	.string "and look who it is!$"

FallarborTown_Text_MyNeighbours:
	.string "It happened in the morning. I had put\n"
	.string "out one cup, the way I do. I turned\l"
	.string "around, and the whole street was\l"
	.string "standing there.\p"
	.string "My neighbors. The nurse. They were in\n"
	.string "the middle of the same words they went\l"
	.string "away on.\p"
	.string "They thought it was still that day. I\n"
	.string "had to tell them how long I'd been\l"
	.string "talking to the wall.$"

FallarborTown_Text_BoyCannotWait:
	.string "Show them! Show them! Show them!$"

FallarborTown_Text_WeMadeSomething:
	.string "All right, all right!\p"
	.string "I told them who sat with me when there\n"
	.string "was nobody else. I told them who\l"
	.string "climbed that mountain.\p"
	.string "So the whole town made you something.\n"
	.string "Don't blink.$"

FallarborTown_Text_ItIsYou:
	.string "That's you, {PLAYER}.\p"
	.string "We had stone from the crater, and we\n"
	.string "had forty people who couldn't sleep.\p"
	.string "It's watching the road you left by.\n"
	.string "That was my idea.$"

FallarborTown_Text_KeeperNose:
	.string "I did the nose.$"

FallarborTown_Text_ForOne:
	.string "And this is only from me.\p"
	.string "Every night I cooked for the whole\n"
	.string "street. I knew nobody would come. I set\l"
	.string "the tables all the same.\p"
	.string "I never once found the bottom of that\n"
	.string "pot. Take some. It keeps.$"

FallarborTown_Text_TheTableIsSet:
	.string "There's a chair with your name on it\n"
	.string "now, at every table in this town.\p"
	.string "You'll never eat alone here. I know what\n"
	.string "that's worth.$"

FallarborTown_Text_NoRoomForSoup:
	.string "Your BAG is full! Make some room and\n"
	.string "come back. The pot isn't going\l"
	.string "anywhere.$"

FallarborTown_Text_SoupAgain:
	.string "There you are! I kept yours warm.$"

FallarborTown_Text_SurvivorHappy:
	.string "The nurse is back, so nobody needs me\n"
	.string "to look after POKéMON anymore.\p"
	.string "… … …\n"
	.string "Let me do it anyway?$"

FallarborTown_Text_SurvivorHappy2:
	.string "There. Good as new.\p"
	.string "It was quiet here once. I don't mind the\n"
	.string "hammering at all.$"

FallarborTown_Text_Plaque:
	.string "It's a statue of you.\p"
	.string "“{PLAYER}.\n"
	.string "Who came back.”\p"
	.string "Somebody has left a bowl of soup by its\n"
	.string "feet.$"

FallarborTown_Text_NoPeeking:
	.string "Something tall is standing under a\n"
	.string "bedsheet.\p"
	.string "Somebody is watching you very closely\n"
	.string "to see if you'll peek.$"

FallarborTown_Text_BoySecret:
	.string "There's nothing under the sheet! It\n"
	.string "isn't a statue! I didn't say anything!$"

FallarborTown_Text_Boy:
	.string "I touch its shoe every morning. It's for\n"
	.string "luck.\p"
	.string "I'm going to be a statue when I grow up.$"

FallarborTown_Text_Keeper:
	.string "I left a note on the counter. “Back in\n"
	.string "five minutes.”\p"
	.string "The milk says it was longer.$"

FallarborTown_Text_Woman:
	.string "I was pulling up a carrot. I sneezed.\n"
	.string "When I opened my eyes the carrot had\l"
	.string "flowers on it.\p"
	.string "I don't remember being gone. I think\n"
	.string "that's the worst part. I think it's the\l"
	.string "best part, too.$"
