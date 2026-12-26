@ Registones: post-game act 2, BOB and the VOID. Made by scripts/post/void/install.py (words in words.py)
@ ------------------------------------------------------------------ BROOKLET TOWN: MASTERS rings
Void_EventScript_Call::
	lockall
	setvar VAR_POST_GAME_STATE, 24
	delay 40
	pokenavcall Void_Text_Call
	waitmessage
	delay 20
	releaseall
	end

Void_EventScript_NotHome::
	setflag FLAG_TEMP_11
	return

Void_EventScript_HomeBob::
	msgbox Void_Text_HomeBob, MSGBOX_NPC
	end

Void_EventScript_Board::
	msgbox Void_Text_Board, MSGBOX_SIGN
	end

Void_EventScript_Nate::
	msgbox Void_Text_Living, MSGBOX_DEFAULT
	release
	end

@ ------------------------------------------------------------------ EXPO CITY: TEMP_13 the gold man, 14 JAMES, 18 the hole he left, 19 BOB
Void_EventScript_SetUpTown::
	setvar VAR_TEMP_8, 0
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	goto_if_ne VAR_POST_GAME_STATE, 24, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_14
	goto_if_set FLAG_BOB_IS_BACK, Void_EventScript_SetUpBack
	goto_if_set FLAG_SAW_THE_GARDEN, Void_EventScript_SetUpHole
	clearflag FLAG_TEMP_13
	return

Void_EventScript_SetUpHole::
	clearflag FLAG_TEMP_18
	return

Void_EventScript_SetUpBack::
	clearflag FLAG_TEMP_19
	setvar VAR_TEMP_8, 1
	return

Void_EventScript_PicnicCenturion::
	msgbox Void_Text_Centurion, MSGBOX_NPC
	end

Void_EventScript_PicnicFourth::
	msgbox Void_Text_Fourth, MSGBOX_NPC
	end

Void_EventScript_PicnicSilver::
	msgbox Void_Text_Silver, MSGBOX_NPC
	end

Void_EventScript_PicnicAfter::
	msgbox Void_Text_CenturionAfter, MSGBOX_NPC
	end

Void_EventScript_TownJames::
	msgbox Void_Text_James, MSGBOX_NPC
	end

Void_EventScript_Gold::
	lockall
	applymovement LOCALID_VOID_GOLD, Common_Movement_FacePlayer
	waitmovement LOCALID_VOID_GOLD
	fadeoutbgm 0
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 8
	special ShowStillPicture
	special ShowBobGlowing
	fadescreen FADE_FROM_BLACK
	delay 70
	msgbox Void_Text_Glow, MSGBOX_DEFAULT
	msgbox Void_Text_Oh, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	fadescreen FADE_FROM_BLACK
	msgbox Void_Text_What, MSGBOX_DEFAULT
	msgbox Void_Text_Year, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VOID_GOLD, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_VOID_GOLD
	msgbox Void_Text_Me, MSGBOX_DEFAULT
	msgbox Void_Text_Late, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_VOID_GOLD, Common_Movement_FacePlayer
	waitmovement LOCALID_VOID_GOLD
	msgbox Void_Text_Again, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Void_Text_Front, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Void_Text_Him, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Void_EventScript_SayYes
	call_if_eq VAR_RESULT, NO, Void_EventScript_SayNo
	closemessage
	delay 30
	msgbox Void_Text_Eggs, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadescreen FADE_TO_BLACK
	playbgm MUS_RS_LIGHTS_OUT, FALSE
	setvar VAR_0x8004, 8
	special ShowStillPicture
	special ShowBobGlowing
	fadescreen FADE_FROM_BLACK
	delay 100
	special BobGoesDark
	delay 40
	msgbox Void_Text_Out, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Void_Text_Lie, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Void_Text_Hello, MSGBOX_DEFAULT
	msgbox Void_Text_Bob, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadeoutbgm 1
	fadescreen FADE_TO_BLACK
	special HideStillPicture
	delay 40
	msgbox Void_Text_Fades, MSGBOX_DEFAULT
	closemessage
	delay 20
	warpsilent MAP_THE_VOID, 7, 36
	waitstate
	releaseall
	end

Void_EventScript_SayYes::
	msgbox Void_Text_Yes, MSGBOX_DEFAULT
	return

Void_EventScript_SayNo::
	msgbox Void_Text_No, MSGBOX_DEFAULT
	return

Void_EventScript_Hole::
	lockall
	msgbox Void_Text_Hole, MSGBOX_DEFAULT
	msgbox Void_Text_Retry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Void_EventScript_HoleNo
	closemessage
	fadeoutbgm 0
	playse SE_M_NIGHTMARE
	fadescreen FADE_TO_BLACK
	warpsilent MAP_THE_VOID, 7, 14
	waitstate
	releaseall
	end

Void_EventScript_HoleNo::
	msgbox Void_Text_RetryNo, MSGBOX_DEFAULT
	releaseall
	end

Void_EventScript_WakesUp::
	lockall
	setvar VAR_TEMP_8, 0
	delay 30
	msgbox Void_Text_Sun, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Void_Text_Gap, MSGBOX_DEFAULT
	msgbox Void_Text_Hurt, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ARENA_PICNIC_CENTURION, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_VOID_BOB, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_ARENA_PICNIC_CENTURION
	waitmovement LOCALID_VOID_BOB
	msgbox Void_Text_Second, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Void_Text_Quiet, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Void_Text_His, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_DARKRAI, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_DARKRAI
	givemon SPECIES_DARKRAI, 90, ITEM_BLACK_GLASSES
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Void_EventScript_NoRoom
	call DinnerAtLast_EventScript_GotAPokemon
	setflag FLAG_GOT_DARKRAI
	goto Void_EventScript_WalkHome

Void_EventScript_NoRoom::
	msgbox Void_Text_Full, MSGBOX_DEFAULT
Void_EventScript_WalkHome::
	msgbox Void_Text_Home, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_BOB_IS_BACK
	setvar VAR_POST_GAME_STATE, 25
	applymovement LOCALID_VOID_TOWN_JAMES, Void_EventScript_M_Off
	applymovement LOCALID_VOID_BOB, Void_EventScript_M_OffBob
	waitmovement 0
	removeobject LOCALID_VOID_TOWN_JAMES
	removeobject LOCALID_VOID_BOB
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_19
	delay 50
	pokenavcall Void_Text_MomCall
	waitmessage
	releaseall
	end

@ ------------------------------------------------------------------ inside the VOID. TEMP_1 = what happens next: 1, 3, 5 a lamp, 2, 4 he puts it out, 6 the garden; TEMP_4 1 = just arrived; TEMP_11 hides JAMES
Void_EventScript_SetUp::
	setflag FLAG_TEMP_11
	setvar VAR_TEMP_1, 1
	setvar VAR_TEMP_4, 1
	setflashlevel 5
	goto_if_unset FLAG_SAW_THE_GARDEN, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 6
	setvar VAR_TEMP_4, 0
	setflashlevel 0
	return

Void_EventScript_Facing::
	map_script_2 VAR_TEMP_5, 0, Void_EventScript_FaceUp
	.2byte 0

Void_EventScript_FaceUp::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

Void_EventScript_OnFrame::
	map_script_2 VAR_TEMP_4, 1, Void_EventScript_Arrive
	.2byte 0

Void_EventScript_Arrive::
	lockall
	setvar VAR_TEMP_4, 0
	delay 60
	msgbox Void_Text_Arrive, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Void_EventScript_LampOne::
	lockall
	setvar VAR_TEMP_1, 2
	msgbox Void_Text_PutOn, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	delay 10
	animateflash 0
	setflashlevel 0
	delay 30
	msgbox Void_Text_LampOne, MSGBOX_DEFAULT
	releaseall
	end

Void_EventScript_LampTwo::
	lockall
	setvar VAR_TEMP_1, 4
	msgbox Void_Text_PutOn, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	delay 10
	animateflash 0
	setflashlevel 0
	delay 30
	msgbox Void_Text_LampTwo, MSGBOX_DEFAULT
	releaseall
	end

Void_EventScript_LampThree::
	lockall
	setvar VAR_TEMP_1, 6
	msgbox Void_Text_PutOn, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	delay 10
	animateflash 0
	setflashlevel 0
	delay 30
	msgbox Void_Text_LampThree, MSGBOX_DEFAULT
	releaseall
	end

Void_EventScript_OffOne::
	lockall
	setvar VAR_TEMP_1, 3
	playse SE_CLICK
	delay 6
	animateflash 5
	setflashlevel 5
	delay 40
	msgbox Void_Text_OffOne, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Void_EventScript_OffTwo::
	lockall
	setvar VAR_TEMP_1, 5
	playse SE_CLICK
	delay 6
	animateflash 5
	setflashlevel 5
	delay 40
	msgbox Void_Text_OffTwo, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

Void_EventScript_Score::
	msgbox Void_Text_Score, MSGBOX_SIGN
	end

Void_EventScript_FenceHole::
	msgbox Void_Text_FenceHole, MSGBOX_SIGN
	end

Void_EventScript_Phone::
	msgbox Void_Text_Phone, MSGBOX_SIGN
	end

Void_EventScript_List::
	msgbox Void_Text_List, MSGBOX_SIGN
	end

Void_EventScript_House::
	msgbox Void_Text_House, MSGBOX_SIGN
	end

Void_EventScript_Corner::
	lockall
	msgbox Void_Text_Corner, MSGBOX_DEFAULT
	call_if_set FLAG_MET_BOB, Void_EventScript_CornerMet
	call_if_unset FLAG_MET_BOB, Void_EventScript_CornerNot
	releaseall
	end

Void_EventScript_CornerMet::
	msgbox Void_Text_CornerMet, MSGBOX_DEFAULT
	return

Void_EventScript_CornerNot::
	msgbox Void_Text_CornerNot, MSGBOX_DEFAULT
	return

Void_EventScript_Garden::
	lockall
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_SAW_THE_GARDEN, Void_EventScript_GardenAgain
	setflag FLAG_SAW_THE_GARDEN
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, Void_EventScript_M_CamUp
	waitmovement 0
	msgbox Void_Text_Lamp, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Void_Text_Garden, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Void_Text_Play, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, Void_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	goto Void_EventScript_Battle

Void_EventScript_GardenAgain::
	msgbox Void_Text_PlayAgain, MSGBOX_DEFAULT
	call BossMemory_EventScript_VoidHoldsThem
	closemessage
Void_EventScript_Battle::
	trainerbattle_no_intro TRAINER_BOBS_SHADOW, Void_Text_Defeat
	lockall
	delay 40
	call BossMemory_EventScript_TheyComeHome
	msgbox Void_Text_End, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Void_EventScript_GoodYes
	call_if_eq VAR_RESULT, NO, Void_EventScript_GoodNo
	closemessage
	delay 40
	msgbox Void_Text_Sits, MSGBOX_DEFAULT
	closemessage
	delay 30
Void_EventScript_Door::
	msgbox Void_Text_Door, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Void_EventScript_SitDown
	closemessage
	delay 30
	msgbox Void_Text_MovesOver, MSGBOX_DEFAULT
	closemessage
	delay 40
	goto Void_EventScript_Door

Void_EventScript_GoodYes::
	msgbox Void_Text_GoodYes, MSGBOX_DEFAULT
	return

Void_EventScript_GoodNo::
	msgbox Void_Text_GoodNo, MSGBOX_DEFAULT
	return

Void_EventScript_SitDown::
	closemessage
	call Void_EventScript_WalkToHim
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_PLAYER
	delay 60
	msgbox Void_Text_Sat, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Void_Text_JamesCalls, MSGBOX_DEFAULT
	closemessage
	delay 30
	clearflag FLAG_TEMP_11
	addobject LOCALID_VOID_JAMES
	applymovement LOCALID_VOID_JAMES, Void_EventScript_M_JamesUp
	waitmovement LOCALID_VOID_JAMES
	msgbox Void_Text_Six, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Void_Text_Wrong, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Void_Text_Asleep, MSGBOX_DEFAULT
	msgbox Void_Text_Who, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Void_Text_Other, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox Void_Text_Where, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Void_Text_Between, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Void_Text_Tally, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Void_Text_Gives, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	delay 50
	playse SE_CLICK
	setflag FLAG_BOB_IS_BACK
	warpwhitefade MAP_RUSTBORO_CITY, 25, 40
	waitstate
	releaseall
	end

@ you sit on his left. You could be standing anywhere along the row
Void_EventScript_WalkToHim::
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
Void_EventScript_WalkSideways::
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_eq VAR_TEMP_2, 6, Void_EventScript_WalkUp
	goto_if_lt VAR_TEMP_2, 6, Void_EventScript_StepRight
	applymovement LOCALID_PLAYER, Void_EventScript_M_StepLeft
	waitmovement LOCALID_PLAYER
	goto Void_EventScript_WalkSideways

Void_EventScript_StepRight::
	applymovement LOCALID_PLAYER, Void_EventScript_M_StepRight
	waitmovement LOCALID_PLAYER
	goto Void_EventScript_WalkSideways

Void_EventScript_WalkUp::
	applymovement LOCALID_PLAYER, Void_EventScript_M_StepUp
	waitmovement LOCALID_PLAYER
	return


Void_EventScript_M_CamUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

Void_EventScript_M_CamDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

Void_EventScript_M_StepLeft:
	walk_left
	step_end

Void_EventScript_M_StepRight:
	walk_right
	step_end

Void_EventScript_M_StepUp:
	walk_up
	walk_up
	step_end

Void_EventScript_M_JamesUp:
	walk_up
	walk_up
	walk_up
	step_end

Void_EventScript_M_Off:
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	step_end

Void_EventScript_M_OffBob:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Void_Text_Centurion:
	.string "CENTURION: He beat me. I came SECOND.\p"
	.string "CENTURION: I thought that I'd like it.\n"
	.string "It's not as good in the dark.$"

Void_Text_Fourth:
	.string "FOURTH: He said “sorry” every time that\n"
	.string "he hit us. EVERY time. I counted. I\l"
	.string "didn't have anything else to do.$"

Void_Text_Silver:
	.string "SILVER: Don't look at him. Look at\n"
	.string "what's behind him.$"

Void_Text_James:
	.string "JAMES: It's BOB! From behind the FENCE!\n"
	.string "He won't look at me. He keeps saying\l"
	.string "that he isn't finished.$"

Void_Text_Glow:
	.string "He's glowing. His shoes aren't touching\n"
	.string "the ground. He hasn't noticed.$"

Void_Text_Oh:
	.string "BOB: Oh. {PLAYER}. Hi.$"

Void_Text_What:
	.string "JAMES: BOB, man. What did you DO?$"

Void_Text_Year:
	.string "BOB: You were gone for a year, JAMES.\n"
	.string "Nobody would say where.\p"
	.string "BOB: There was a man at ABYSS with a\n"
	.string "little bottle. He said that it had the\l"
	.string "SUN in it. He said that heroes drink it.\p"
	.string "BOB: So I thought, if I'm a hero, I can\n"
	.string "go and get him.$"

Void_Text_Me:
	.string "JAMES: …You did that for ME?$"

Void_Text_Late:
	.string "BOB: It didn't work. Not for ages. And\n"
	.string "then {PLAYER} got you back, so I didn't\l"
	.string "like to say.\p"
	.string "BOB: It works now.$"

Void_Text_Again:
	.string "BOB: I did the PHARAOH again. And the\n"
	.string "IMMORTAL. I know that you'd done them\l"
	.string "already. I wanted to be sure.\p"
	.string "BOB: There's one left. He's sixteen. He's\n"
	.string "in your bedroom.$"

Void_Text_Front:
	.string "You don't move.$"

Void_Text_Him:
	.string "BOB: But he turns into HIM. It was in\n"
	.string "the book. If I stop him now, then\l"
	.string "everybody's safe for ever. That's what\l"
	.string "a hero does.\p"
	.string "BOB: Isn't it?$"

Void_Text_Yes:
	.string "BOB: …Then why doesn't it feel nice?$"

Void_Text_No:
	.string "BOB: …No. I didn't think so, either.$"

Void_Text_Eggs:
	.string "BOB: He's having eggs. I can hear him\n"
	.string "from here. He's laughing.\p"
	.string "BOB: JAMES, I can't. I can't do it. I\n"
	.string "don't want to be the…$"

Void_Text_Out:
	.string "… … …$"

Void_Text_Lie:
	.string "It's all right, BOB. You have a lie-down.\p"
	.string "I'll do it.$"

Void_Text_Hello:
	.string "Hello, {PLAYER}.\p"
	.string "He never lets me play. And now look.\n"
	.string "There's nobody left to say no.$"

Void_Text_Bob:
	.string "JAMES: BOB? BOB!$"

Void_Text_Fades:
	.string "JAMES sounds as though he's a long way\n"
	.string "away.\p"
	.string "Then he sounds as though he's never\n"
	.string "been here.$"

Void_Text_Hole:
	.string "There's a hole in the air, where BOB was.\n"
	.string "It's got eyes.$"

Void_Text_Retry:
	.string "Everybody goes home in the middle.\p"
	.string "Shall we go on from where we were?$"

Void_Text_RetryNo:
	.string "I'll wait. I'm good at that.$"

Void_Text_Sun:
	.string "The sun's out. It hadn't gone anywhere.\n"
	.string "It was behind BOB.$"

Void_Text_Gap:
	.string "BOB: …Hi. Did I have a gap?\p"
	.string "JAMES: Bit of a one.$"

Void_Text_Hurt:
	.string "BOB: Did I hurt anybody?$"

Void_Text_Second:
	.string "CENTURION: You BEAT me! I came SECOND!\n"
	.string "Out of EVERYBODY! Can we do it AGAIN?$"

Void_Text_Quiet:
	.string "BOB: He's gone quiet. He's never quiet.\p"
	.string "BOB: I think that he's asleep. He's\n"
	.string "never been asleep before. He always\l"
	.string "waits up.$"

Void_Text_His:
	.string "BOB: This one's his. It only gives people\n"
	.string "bad dreams because nobody's ever\l"
	.string "stayed till the morning.\p"
	.string "BOB: I think that it'd like to go with\n"
	.string "somebody.$"

Void_Text_Full:
	.string "BOB: You haven't got any room. That's\n"
	.string "okay. I'll keep it company until you\l"
	.string "have.$"

Void_Text_Home:
	.string "JAMES: Come on, then. I'm walking you\n"
	.string "home.\p"
	.string "BOB: It's two HOURS, JAMES.\p"
	.string "JAMES: I KNOW it is.$"

Void_Text_CenturionAfter:
	.string "CENTURION: SECOND! I've had it FRAMED!$"

Void_Text_Arrive:
	.string "It's dark. It isn't the sort that you\n"
	.string "get at night.\p"
	.string "Somebody has drawn a garden on it, in\n"
	.string "chalk.$"

Void_Text_LampOne:
	.string "Don't. I've only just got that one off.\p"
	.string "He used to watch you two through the\n"
	.string "hole in that fence. I used to watch HIM.\p"
	.string "Nobody ever asked who that was.$"

Void_Text_LampTwo:
	.string "He drank it for JAMES. The whole bottle.\n"
	.string "All that light.\p"
	.string "Nobody told him what you get BEHIND\n"
	.string "you, when you stand in front of a light\l"
	.string "that big.$"

Void_Text_LampThree:
	.string "That's nine. There are ten. I've got the\n"
	.string "last one.\p"
	.string "Come and get it.$"

Void_Text_OffOne:
	.string "Click.\p"
	.string "That's better.$"

Void_Text_OffTwo:
	.string "Click.$"

Void_Text_Score:
	.string "JAMES, fifteen. {PLAYER}, nineteen. You\n"
	.string "were ahead by four.\p"
	.string "There's a nought underneath. It\n"
	.string "doesn't say whose it is.$"

Void_Text_FenceHole:
	.string "There's somebody on the other side. He\n"
	.string "isn't looking at you. He's looking at the\l"
	.string "game.$"

Void_Text_Phone:
	.string "“You have a hundred and eleven\n"
	.string "messages.”\p"
	.string "“Hi, JAMES. It's BOB. It's SUNDAY. It's\n"
	.string "dark here. …Okay. Bye.”$"

Void_Text_List:
	.string "It's all of the messages, written out.\n"
	.string "They're all the weather.\p"
	.string "The last one says “Dark. Dark. Bit of\n"
	.string "sun at about four. Dark.”$"

Void_Text_Corner:
	.string "Two people in a corner, looking at their\n"
	.string "shoes. One of them has got a cape on.$"

Void_Text_CornerMet:
	.string "It's you. You sat with him once. He's\n"
	.string "drawn it very carefully.$"

Void_Text_CornerNot:
	.string "He's left the other face blank, in case\n"
	.string "somebody comes.$"

Void_Text_House:
	.string "A house with one light on. It says\n"
	.string "“MINE”.\p"
	.string "It's the only window that he's ever\n"
	.string "coloured in.$"

Void_Text_Lamp:
	.string "He's got BOB's night light. He's holding\n"
	.string "it in both hands, as though somebody\l"
	.string "might want it back.$"

Void_Text_Garden:
	.string "This is where you played. I used to lie\n"
	.string "on the grass. By teatime I was as long\l"
	.string "as the fence.$"

Void_Text_Play:
	.string "Let's play Hero and Villain.\p"
	.string "You be the hero. You're ALWAYS the\n"
	.string "hero.\p"
	.string "I'll be the one that nobody wants to be.$"

Void_Text_PlayAgain:
	.string "You came back. Nobody comes back.\p"
	.string "You're the hero. Go.$"

Void_Text_Defeat:
	.string "…Oh. Is that the end?$"

Void_Text_End:
	.string "I've never got to the end before. He\n"
	.string "always puts the light on.\p"
	.string "… … …\p"
	.string "Was I good?$"

Void_Text_GoodYes:
	.string "I was trying really hard.$"

Void_Text_GoodNo:
	.string "No. I was trying to be the good kind of\n"
	.string "bad.$"

Void_Text_Sits:
	.string "He sits down in the middle of the\n"
	.string "garden. He isn't very big, sitting down.$"

Void_Text_Door:
	.string "You'd better go, then. Shut the door. He\n"
	.string "always shuts the door.\p"
	.string "Sit down next to him?$"

Void_Text_MovesOver:
	.string "He doesn't say anything. He moves over\n"
	.string "a bit.$"

Void_Text_Sat:
	.string "You sat down next to him. You both\n"
	.string "looked at your shoes.\p"
	.string "He hasn't got any shoes. He looked at\n"
	.string "yours.\p"
	.string "… … …\p"
	.string "It was nice.$"

Void_Text_JamesCalls:
	.string "JAMES: BOB?$"

Void_Text_Six:
	.string "JAMES: BOB! It's six o'clock!$"

Void_Text_Wrong:
	.string "JAMES: I KNOW. I know that it's the\n"
	.string "wrong six o'clock. I said I'd walk you\l"
	.string "home. I'm walking you home.$"

Void_Text_Asleep:
	.string "BOB's asleep.$"

Void_Text_Who:
	.string "JAMES: Oh. Hi. Who are you?$"

Void_Text_Other:
	.string "… … …\p"
	.string "I'm the other one.$"

Void_Text_Where:
	.string "JAMES: Do you live at BOB's?\p"
	.string "I live BEHIND him.\p"
	.string "JAMES: Well, that's on the way.$"

Void_Text_Between:
	.string "It's dark between here and there.\p"
	.string "JAMES: Yeah. There's four of us, though.$"

Void_Text_Tally:
	.string "Will you tell me the score?\p"
	.string "JAMES: Nineteen, fifteen… one.\p"
	.string "One?\p"
	.string "JAMES: You got all the way to the end,\n"
	.string "man. That counts.$"

Void_Text_Gives:
	.string "He gives JAMES the night light to hold.$"

Void_Text_PutOn:
	.string "You put the lamp on.$"

Void_Text_HomeBob:
	.string "BOB: JAMES rang. It isn't even SUNDAY.\p"
	.string "BOB: I leave the night light off on\n"
	.string "TUESDAYS now. It's his turn.$"

Void_Text_Board:
	.string "MISSIONS. The hole has gone. Somebody\n"
	.string "has drawn round where it was, in chalk,\l"
	.string "and written “SORRY”.\p"
	.string "There's a new picture next to it. It's a\n"
	.string "purple helmet. Nobody remembers\l"
	.string "putting it up.$"

Void_Text_Living:
	.string "NATE: There was somebody downstairs. I\n"
	.string "heard him wipe his feet. I KNOW those\l"
	.string "feet.\p"
	.string "NATE: I've put the armour under your\n"
	.string "bed. Just in case. Don't kick it.$"

Void_Text_Call:
	.string "MASTERS: {PLAYER}! It's MASTERS!\n"
	.string "Our picnic's gone dark!\p"
	.string "MASTERS: The gold man's here. By the\n"
	.string "fountain. He did the CENTURION in\l"
	.string "FOUR MINUTES. He did ME!\p"
	.string "MASTERS: He's got a list, {PLAYER}.\n"
	.string "He keeps looking at BROOKLET TOWN.$"

Void_Text_MomCall:
	.string "MOM: {PLAYER}, love? You had\n"
	.string "ANOTHER visitor. A blue one. Ever so\l"
	.string "polite. He wiped his feet.\p"
	.string "MOM: I said you were out. He said, “I\n"
	.string "know. I'll come back when they\l"
	.string "aren't.”\p"
	.string "MOM: He'd already written the time\n"
	.string "on the calendar. It's in HIS writing,\l"
	.string "but it's OLD, love. It's FADED.$"
