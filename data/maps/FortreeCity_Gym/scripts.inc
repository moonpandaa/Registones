FortreeCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_Gym_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FortreeCity_Gym_OnWarp
	.byte 0

FortreeCity_Gym_OnTransition:
	special RotatingGate_InitPuzzle
	setflag FLAG_TEMP_HIDE_FOLLOWER @ Hide follower bc of rotating gates
	end

FortreeCity_Gym_OnWarp:
	map_script_2 VAR_TEMP_0, VAR_TEMP_0, FortreeCity_Gym_EventScript_InitRotatingGates
	.2byte 0

@ NOTE: This rotating gate puzzle makes use of VAR_TEMP_0 - VAR_TEMP_3
FortreeCity_Gym_EventScript_InitRotatingGates::
	special RotatingGate_InitPuzzleAndGraphics
	end

@ Registones: SCHMIDT (Red Skull). He won't battle until you bring the
@ SPACE STONE back from the ANCIENT TOMB. After you win he tries to take
@ it with his CUBE, shows his real face and teleports away for good.
@ FLAG_UNUSED_0x02B hides him once he's gone.
FortreeCity_Gym_EventScript_Winona::
	lock
	faceplayer
	checkitem ITEM_SPACE_STONE
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Gym_EventScript_SchmidtNotYet
	msgbox FortreeCity_Gym_Text_WinonaIntro, MSGBOX_DEFAULT
	@ Registones gym rule: you can only use as many Pokémon as the leader has.
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_le VAR_RESULT, 5, FortreeCity_Gym_EventScript_SchmidtBattleFull
	msgbox FortreeCity_Gym_Text_GymRule, MSGBOX_DEFAULT
	closemessage
	bringxpicky BXPY_BATTLE_SINGLE, 6, 5, TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaDefeat
	goto FortreeCity_Gym_EventScript_WinonaDefeated

FortreeCity_Gym_EventScript_SchmidtBattleFull::
	trainerbattle_no_intro TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaDefeat
	goto FortreeCity_Gym_EventScript_WinonaDefeated

FortreeCity_Gym_EventScript_SchmidtNotYet::
	msgbox FortreeCity_Gym_Text_SchmidtNotYet, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_WinonaDefeated::
	message FortreeCity_Gym_Text_ReceivedFeatherBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_FORTREE_GYM
	setflag FLAG_BADGE06_GET
	setvar VAR_0x8008, 6
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_CUBE_SHARD
	msgbox FortreeCity_Gym_Text_ExplainCubeShard, MSGBOX_DEFAULT
	call FortreeCity_Gym_EventScript_GiveAerialAce
	closemessage
	delay 30
	call FortreeCity_Gym_EventScript_SchmidtReveal
	setvar VAR_SCOTT_FORTREE_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_FORTREE_GYM
	release
	end

FortreeCity_Gym_EventScript_SchmidtReveal::
	msgbox FortreeCity_Gym_Text_SchmidtMayISee, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, STONE_GLOW_SPACE
	setvar VAR_0x8005, LOCALID_ALPENWALD_SCHMIDT
	playse SE_ORB
	special DoStoneGlowEffect
	waitstate
	msgbox FortreeCity_Gym_Text_CubePulls, MSGBOX_DEFAULT
	closemessage
	playse SE_M_NIGHTMARE
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	waitse
	playse SE_M_PSYBEAM
	fadescreen FADE_TO_WHITE
	setvar VAR_0x8004, LOCALID_ALPENWALD_SCHMIDT
	special SchmidtLosesHisFace
	fadescreen FADE_FROM_WHITE
	waitse
	msgbox FortreeCity_Gym_Text_SkullUnderneath, MSGBOX_DEFAULT
	msgbox FortreeCity_Gym_Text_SchmidtRevealed, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_ALPENWALD_SCHMIDT
	setflag FLAG_UNUSED_0x02B
	delay 30
	fadescreen FADE_FROM_WHITE
	waitse
	msgbox FortreeCity_Gym_Text_SchmidtGone, MSGBOX_DEFAULT
	return

FortreeCity_Gym_EventScript_GiveAerialAce2::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	release
	end

FortreeCity_Gym_EventScript_GiveAerialAce::
	giveitem ITEM_TM_OVERHEAT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox FortreeCity_Gym_Text_ExplainAerialAce, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	return

FortreeCity_Gym_EventScript_WinonaRematch::
	trainerbattle_rematch_double TRAINER_WINONA_1, FortreeCity_Gym_Text_WinonaPreRematch, FortreeCity_Gym_Text_WinonaRematchDefeat, FortreeCity_Gym_Text_WinonaRematchNeedTwoMons
	msgbox FortreeCity_Gym_Text_WinonaPostRematch, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Jared::
	trainerbattle_single TRAINER_JARED, FortreeCity_Gym_Text_JaredIntro, FortreeCity_Gym_Text_JaredDefeat
	msgbox FortreeCity_Gym_Text_JaredPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Edwardo::
	trainerbattle_single TRAINER_EDWARDO, FortreeCity_Gym_Text_EdwardoIntro, FortreeCity_Gym_Text_EdwardoDefeat
	msgbox FortreeCity_Gym_Text_EdwardoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Flint::
	trainerbattle_single TRAINER_FLINT, FortreeCity_Gym_Text_FlintIntro, FortreeCity_Gym_Text_FlintDefeat
	msgbox FortreeCity_Gym_Text_FlintPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Ashley::
	trainerbattle_single TRAINER_ASHLEY, FortreeCity_Gym_Text_AshleyIntro, FortreeCity_Gym_Text_AshleyDefeat
	msgbox FortreeCity_Gym_Text_AshleyPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Humberto::
	trainerbattle_single TRAINER_HUMBERTO, FortreeCity_Gym_Text_HumbertoIntro, FortreeCity_Gym_Text_HumbertoDefeat
	msgbox FortreeCity_Gym_Text_HumbertoPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_Darius::
	trainerbattle_single TRAINER_DARIUS, FortreeCity_Gym_Text_DariusIntro, FortreeCity_Gym_Text_DariusDefeat
	msgbox FortreeCity_Gym_Text_DariusPostBattle, MSGBOX_AUTOCLOSE
	end

FortreeCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, FortreeCity_Gym_EventScript_GymGuidePostVictory
	msgbox FortreeCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_GymGuidePostVictory::
	msgbox FortreeCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

FortreeCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, FortreeCity_Gym_EventScript_GymStatueCertified
	goto FortreeCity_Gym_EventScript_GymStatue
	end

FortreeCity_Gym_EventScript_GymStatueCertified::
	msgbox FortreeCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_EventScript_GymStatue::
	msgbox FortreeCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

FortreeCity_Gym_Text_SchmidtNotYet:
	.string "SCHMIDT: Ah. A challenger. Welcome.\p"
	.string "Forgive me. Before we battle, I must\n"
	.string "ask a small favor.\p"
	.string "This CUBE was the first relic I ever\n"
	.string "found. Lately it has been… restless.\p"
	.string "It hums toward the east. Toward the\n"
	.string "ANCIENT TOMB on ROUTE 120.\p"
	.string "Something sleeps in there. Something\n"
	.string "this CUBE has been missing.\p"
	.string "Go and see what it is. Then come\n"
	.string "back, and we will have our battle.$"

FortreeCity_Gym_Text_GymRule:
	.string "SCHMIDT: One rule in my STRONGHOLD.\n"
	.string "Order above all.\p"
	.string "I have FIVE POKéMON.\n"
	.string "You will choose FIVE of yours.$"

FortreeCity_Gym_Text_ExplainCubeShard:
	.string "SCHMIDT: A CUBE SHARD. It broke off\n"
	.string "this CUBE long, long ago.\p"
	.string "Let a POKéMON hold it, and its FIRE\n"
	.string "and GHOST moves burn 20% hotter.$"

FortreeCity_Gym_Text_SchmidtMayISee:
	.string "SCHMIDT: Now. May I see it?\p"
	.string "The stone. Just for a moment.$"

FortreeCity_Gym_Text_CubePulls:
	.string "The CUBE in SCHMIDT's hand is\n"
	.string "glowing!\p"
	.string "Something in your bag is pulling\n"
	.string "toward it!$"

FortreeCity_Gym_Text_SkullUnderneath:
	.string "When the light fades…\p"
	.string "Where SCHMIDT's face was, there is\n"
	.string "only a grinning red skull.$"

FortreeCity_Gym_Text_SchmidtRevealed:
	.string "SCHMIDT: Hhh… Stubborn little thing.\n"
	.string "It wouldn't come.\p"
	.string "No matter. A taste will do.\p"
	.string "… … …\p"
	.string "Ah. You're staring.\p"
	.string "I suppose the face came off, didn't\n"
	.string "it? It was only ever a mask.\p"
	.string "The BLACK HAND think they are\n"
	.string "hunting the stones. Fools.\p"
	.string "The stones were always meant\n"
	.string "for me.\p"
	.string "Let them fight over the scraps.\n"
	.string "I will be waiting at the end.\p"
	.string "Now… let's see where this\n"
	.string "takes me.$"

FortreeCity_Gym_Text_SchmidtGone:
	.string "The CUBE flashed, and SCHMIDT\n"
	.string "was gone.\p"
	.string "The SPACE STONE is still in your bag.\n"
	.string "It's hot to the touch.$"

FortreeCity_Gym_Text_GymGuideAdvice:
	.string "Yo, {PLAYER}! Welcome to SCHMIDT's\n"
	.string "STRONGHOLD.\p"
	.string "LEADER SCHMIDT uses FIRE-type\n"
	.string "POKéMON. Some of them are part GHOST,\l"
	.string "so they burn even after they're gone.\p"
	.string "He collects old relics, too. The\n"
	.string "trainers here are his students.\p"
	.string "He's waiting behind the rotating\n"
	.string "doors. Go get 'em!$"

FortreeCity_Gym_Text_GymGuidePostVictory:
	.string "Our LEADER was… a skull?\p"
	.string "I've worked at this STRONGHOLD for TWO\n"
	.string "YEARS. He bought me lunch!$"

FortreeCity_Gym_Text_JaredIntro:
	.string "SCHMIDT says fire burns away\n"
	.string "what's weak. Let's see what's left!$"

FortreeCity_Gym_Text_JaredDefeat:
	.string "Burned out…$"

FortreeCity_Gym_Text_JaredPostBattle:
	.string "SCHMIDT takes in anyone with a\n"
	.string "spark. He says the world needs a\l"
	.string "new order.\p"
	.string "Sounds nice, right?$"

FortreeCity_Gym_Text_EdwardoIntro:
	.string "Every relic in this STRONGHOLD was\n"
	.string "found by SCHMIDT himself.\p"
	.string "Touch nothing! Battle me!$"

FortreeCity_Gym_Text_EdwardoDefeat:
	.string "Ow… My pride is singed.$"

FortreeCity_Gym_Text_EdwardoPostBattle:
	.string "Some of the relics hum at night.\n"
	.string "SCHMIDT says it's just the pipes.$"

FortreeCity_Gym_Text_FlintIntro:
	.string "Cut off one head, and two more\n"
	.string "shall take its place!\p"
	.string "…It's just a saying around here.$"

FortreeCity_Gym_Text_FlintDefeat:
	.string "Ack! Both heads lost!$"

FortreeCity_Gym_Text_FlintPostBattle:
	.string "SCHMIDT taught us that saying.\n"
	.string "I don't know where it's from.\p"
	.string "Kind of creepy, now that I think\n"
	.string "about it.$"

FortreeCity_Gym_Text_AshleyIntro:
	.string "Ufufu… My GHOSTS can tell you're\n"
	.string "carrying something warm.\p"
	.string "Something that hums…$"

FortreeCity_Gym_Text_AshleyDefeat:
	.string "Ufufu… They're scared of you now.$"

FortreeCity_Gym_Text_AshleyPostBattle:
	.string "The LEADER's blue CUBE hums the\n"
	.string "same way.\p"
	.string "Ufufu… They want to be together.$"

FortreeCity_Gym_Text_HumbertoIntro:
	.string "I dig up ruins for SCHMIDT!\p"
	.string "He pays well, and he never asks\n"
	.string "where I found anything!$"

FortreeCity_Gym_Text_HumbertoDefeat:
	.string "Buried!$"

FortreeCity_Gym_Text_HumbertoPostBattle:
	.string "Last month he sent me to the\n"
	.string "ANCIENT TOMB. I didn't go in.\p"
	.string "The air in there felt… folded.$"

FortreeCity_Gym_Text_DariusIntro:
	.string "A gentleman never raises his voice.\n"
	.string "SCHMIDT taught me that. Shall we?$"

FortreeCity_Gym_Text_DariusDefeat:
	.string "How rude of you. Well played.$"

FortreeCity_Gym_Text_DariusPostBattle:
	.string "SCHMIDT is a perfect gentleman.\p"
	.string "Mind you, I've never once seen him\n"
	.string "smile with his eyes.$"

FortreeCity_Gym_Text_WinonaIntro:
	.string "SCHMIDT: You went to the tomb.\p"
	.string "Yes… I can feel it from here.\n"
	.string "The CUBE is singing.\p"
	.string "I am SCHMIDT, and you are standing in\n"
	.string "my STRONGHOLD.\p"
	.string "Fire burns away what is weak.\n"
	.string "What is left behind is pure.\p"
	.string "Let us see what is left of you!$"

FortreeCity_Gym_Text_WinonaDefeat:
	.string "… … …\p"
	.string "Remarkable. Truly.\p"
	.string "Take your BADGE. You have earned it.$"

FortreeCity_Gym_Text_ReceivedFeatherBadge:
	.string "{PLAYER} received the FEATHER BADGE\n"
	.string "from SCHMIDT.$"

FortreeCity_Gym_Text_ExplainFeatherBadgeTakeThis:
	.string "SCHMIDT: With that BADGE, the level\n"
	.string "cap goes up again, and POKéMON can\l"
	.string "use FLY outside of battle.\p"
	.string "And these, for your collection.$"

FortreeCity_Gym_Text_ExplainAerialAce:
	.string "SCHMIDT: TM50 is OVERHEAT.\p"
	.string "All of your power, at once.\n"
	.string "Then nothing left.\p"
	.string "A lesson in what happens when you\n"
	.string "give everything.$"

FortreeCity_Gym_Text_RegisteredWinona:
	.string "Registered LEADER SCHMIDT in the\n"
	.string "POKéNAV.$"

FortreeCity_Gym_Text_WinonaPostBattle:
	.string "SCHMIDT is gone.$"

FortreeCity_Gym_Text_GymStatue:
	.string "SCHMIDT's STRONGHOLD$"

FortreeCity_Gym_Text_GymStatueCertified:
	.string "SCHMIDT's STRONGHOLD\p"
	.string "SCHMIDT'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

FortreeCity_Gym_Text_WinonaPreRematch:
	.string "WINONA: We humans can never escape\n"
	.string "gravity's pull on the ground.\p"
	.string "But by striving for excellence,\n"
	.string "we have the power to soar!\p"
	.string "You have scaled the pinnacle as\n"
	.string "the reigning CHAMPION.\p"
	.string "Please, allow me to see your power\n"
	.string "at full flight!$"

FortreeCity_Gym_Text_WinonaRematchDefeat:
	.string "I failed to reach your height again…$"

FortreeCity_Gym_Text_WinonaPostRematch:
	.string "WINONA: Even though I have lost,\n"
	.string "the wings of my heart remain unbroken.\p"
	.string "I can rise and soar again and\n"
	.string "yet again.\p"
	.string "I am convinced of it!$"

FortreeCity_Gym_Text_WinonaRematchNeedTwoMons:
	.string "WINONA: We humans can never escape\n"
	.string "gravity's pull on the ground.\p"
	.string "But by striving for excellence,\n"
	.string "we have the power to soar!\p"
	.string "You have scaled the pinnacle as\n"
	.string "the reigning CHAMPION.\p"
	.string "Please, allow me to see your power\n"
	.string "at full flight!\p"
	.string "Oh, no… Do you have but one\n"
	.string "POKéMON with you?\p"
	.string "Please return with two POKéMON\n"
	.string "at the very least.$"
