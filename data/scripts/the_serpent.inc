@ Registones: RAYQUAZA, and the man who wanted something. Made by scripts/missions/serpent/install.py (words in words.py)
Serpent_EventScript_End::
	releaseall
	end

@ ------------------------------------------------------------------ the old picture, in three pieces
Serpent_EventScript_StoneBed::
	lockall
	msgbox Serpent_Text_S1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MOONLIGHT
	fadescreenspeed FADE_TO_BLACK, 1
	setvar VAR_0x8004, 16
	special ShowStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	delay 50
	msgbox Serpent_Text_V1, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadescreenspeed FADE_TO_BLACK, 1
	special HideStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	delay 20
	msgbox Serpent_Text_C1, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SERPENT_STONE_BED
	goto Serpent_EventScript_AllThree

Serpent_EventScript_StoneDesert::
	lockall
	msgbox Serpent_Text_S2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MOONLIGHT
	fadescreenspeed FADE_TO_BLACK, 1
	setvar VAR_0x8004, 17
	special ShowStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	delay 50
	msgbox Serpent_Text_V2, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadescreenspeed FADE_TO_BLACK, 1
	special HideStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	delay 20
	msgbox Serpent_Text_C2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SERPENT_STONE_DESERT
	goto Serpent_EventScript_AllThree

Serpent_EventScript_StoneOrigin::
	lockall
	msgbox Serpent_Text_S3, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MOONLIGHT
	fadescreenspeed FADE_TO_BLACK, 1
	setvar VAR_0x8004, 18
	special ShowStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	delay 50
	msgbox Serpent_Text_V3, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadescreenspeed FADE_TO_BLACK, 1
	special HideStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	delay 20
	msgbox Serpent_Text_C3, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SERPENT_STONE_ORIGIN
	goto Serpent_EventScript_AllThree

Serpent_EventScript_AllThree::
	goto_if_ge VAR_THE_SERPENT, 1, Serpent_EventScript_End
	goto_if_unset FLAG_SERPENT_STONE_BED, Serpent_EventScript_End
	goto_if_unset FLAG_SERPENT_STONE_DESERT, Serpent_EventScript_End
	goto_if_unset FLAG_SERPENT_STONE_ORIGIN, Serpent_EventScript_End
	setvar VAR_THE_SERPENT, 1
	delay 40
	msgbox Serpent_Text_Whole, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 1
	fadescreenspeed FADE_TO_BLACK, 2
	setvar VAR_0x8004, 19
	special ShowStillPicture
	fadescreenspeed FADE_FROM_BLACK, 2
	playbgm MUS_RS_SERPENT, FALSE
	delay 100
	msgbox Serpent_Text_Whole2, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox Serpent_Text_Whole3, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadeoutbgm 1
	fadescreenspeed FADE_TO_BLACK, 1
	special HideStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	fadedefaultbgm
	delay 20
	goto_if_set FLAG_SILVA_BEATEN, Serpent_EventScript_End
	msgbox Serpent_Text_Silva, MSGBOX_DEFAULT
	goto Serpent_EventScript_End

@ ------------------------------------------------------------------ on top of SKY PILLAR. TEMP_12 = the man in the green cloak, VAR_TEMP_7 1 = the place is waiting for you
Serpent_EventScript_SetUpTop::
	setflag FLAG_TEMP_12
	setvar VAR_TEMP_7, 0
	savebgm MUS_DUMMY
	goto_if_unset FLAG_SILVA_BEATEN, Common_EventScript_NopReturn
	goto_if_ge VAR_POST_GAME_STATE, 40, Serpent_EventScript_SetUpAfter
	goto_if_ne VAR_THE_SERPENT, 1, Common_EventScript_NopReturn
	setvar VAR_TEMP_7, 1
	savebgm MUS_RS_SERPENT
	return

Serpent_EventScript_SetUpAfter::
	goto_if_set FLAG_SERPENT_SETTLED, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	savebgm MUS_RS_SERPENT
	return

Serpent_EventScript_Stand::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox Serpent_Text_Place, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	closemessage
	goto_if_ne VAR_RESULT, YES, Serpent_EventScript_End
	goto_if_ge VAR_POST_GAME_STATE, 32, Serpent_EventScript_Late
	msgbox Serpent_Text_Rule, MSGBOX_DEFAULT
	closemessage
	hidefollowernpc
	setflag FLAG_TEMP_HIDE_FOLLOWER
	fadeoutbgm 2
	setvar VAR_0x8004, 180
	special StandVeryStill
	waitstate
	goto_if_eq VAR_RESULT, FALSE, Serpent_EventScript_Moved
	playse SE_M_GUST
	setvar VAR_0x8004, 150
	special StandVeryStill
	waitstate
	goto_if_eq VAR_RESULT, FALSE, Serpent_EventScript_Moved
	setweather WEATHER_SHADE
	doweather
	playse SE_M_GUST2
	setvar VAR_0x8004, 170
	special StandVeryStill
	waitstate
	goto_if_eq VAR_RESULT, FALSE, Serpent_EventScript_Moved
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_WEAK
	setvar VAR_0x8004, 200
	special StandVeryStill
	waitstate
	goto_if_eq VAR_RESULT, FALSE, Serpent_EventScript_Moved
	playse SE_M_FLY
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 0
	setvar VAR_0x8006, 10
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	setvar VAR_0x8004, 150
	special StandVeryStill
	waitstate
	goto_if_eq VAR_RESULT, FALSE, Serpent_EventScript_Moved
	setvar VAR_TEMP_7, 0
	setobjectxyperm LOCALID_RAYQUAZA_SLEEPING, 14, 0
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	addobject LOCALID_RAYQUAZA_SLEEPING
	applymovement LOCALID_RAYQUAZA_SLEEPING, Serpent_EventScript_M_ComesDown
	playbgm MUS_RS_SERPENT, FALSE
	waitmovement LOCALID_RAYQUAZA_SLEEPING
	resetweather
	doweather
	delay 90
	fadescreenspeed FADE_TO_BLACK, 2
	setvar VAR_0x8004, 20
	special ShowStillPicture
	fadescreenspeed FADE_FROM_BLACK, 2
	delay 120
	msgbox Serpent_Text_Eye1, MSGBOX_DEFAULT
	closemessage
	delay 70
	msgbox Serpent_Text_Eye2, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox Serpent_Text_Eye3, MSGBOX_DEFAULT
	closemessage
	delay 80
	fadescreenspeed FADE_TO_BLACK, 1
	special HideStillPicture
	fadescreenspeed FADE_FROM_BLACK, 1
	delay 40
	fadeoutbgm 2
	msgbox Serpent_Text_M1, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_12
	addobject LOCALID_SERPENT_MAN
	applymovement LOCALID_SERPENT_MAN, Serpent_EventScript_M_Arrives
	waitmovement LOCALID_SERPENT_MAN
	delay 20
	msgbox Serpent_Text_M2, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Serpent_Text_M3, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Serpent_Text_M4, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_SERPENT_MAN, Serpent_EventScript_M_BesideYou
	waitmovement LOCALID_SERPENT_MAN
	delay 30
	msgbox Serpent_Text_M5, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_BALL_THROW
	delay 20
	fadescreenspeed FADE_TO_WHITE, 0
	playse SE_BALL_OPEN
	removeobject LOCALID_RAYQUAZA_SLEEPING
	setvar VAR_0x8004, 21
	special ShowStillPicture
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_FAINT
	fadescreenspeed FADE_FROM_WHITE, 3
	delay 120
	msgbox Serpent_Text_B1, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox Serpent_Text_B2, MSGBOX_DEFAULT
	closemessage
	delay 60
	fadescreenspeed FADE_TO_BLACK, 2
	special HideStillPicture
	fadescreenspeed FADE_FROM_BLACK, 2
	playse SE_BALL
	delay 50
	playse SE_BALL
	delay 50
	playse SE_CLICK
	delay 50
	playbgm MUS_RS_PURPLE_MEN, FALSE
	msgbox Serpent_Text_A1, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_SERPENT_MAN, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Serpent_Text_A2, MSGBOX_DEFAULT
	msgbox Serpent_Text_Ask, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	closemessage
	goto_if_eq VAR_RESULT, YES, Serpent_EventScript_Fight
	msgbox Serpent_Text_No, MSGBOX_DEFAULT
	closemessage
	goto Serpent_EventScript_Leaves

Serpent_EventScript_Fight::
	msgbox Serpent_Text_Go, MSGBOX_DEFAULT
	closemessage
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setflag FLAG_NO_WHITEOUT
	call_if_unset FLAG_SYS_GAME_CLEAR, Serpent_EventScript_Early
	call_if_set FLAG_SYS_GAME_CLEAR, Serpent_EventScript_Later
	setvar VAR_0x8004, 5
	special StartSentinelBattle
	waitstate
	clearflag FLAG_NO_WHITEOUT
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	specialvar VAR_TEMP_1, GetBattleOutcome
	lockall
	special HealPlayerParty
	playbgm MUS_RS_PURPLE_MEN, FALSE
	delay 30
	goto_if_eq VAR_TEMP_1, B_OUTCOME_WON, Serpent_EventScript_Won
	msgbox Serpent_Text_Lost, MSGBOX_DEFAULT
	closemessage
	goto Serpent_EventScript_Leaves

Serpent_EventScript_Won::
	msgbox Serpent_Text_Won, MSGBOX_DEFAULT
	giveitem ITEM_LIFE_ORB
	closemessage
Serpent_EventScript_Leaves::
	delay 30
	msgbox Serpent_Text_P1, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox Serpent_Text_P2, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadeoutbgm 2
	applymovement LOCALID_SERPENT_MAN, Serpent_EventScript_M_Leaves
	waitmovement LOCALID_SERPENT_MAN
	removeobject LOCALID_SERPENT_MAN
	setflag FLAG_TEMP_12
	setvar VAR_THE_SERPENT, 2
	delay 60
	msgbox Serpent_Text_P3, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Serpent_Text_P4, MSGBOX_DEFAULT
	giveitem ITEM_DRAGON_FANG
	closemessage
	savebgm MUS_DUMMY
	clearflag FLAG_TEMP_HIDE_FOLLOWER
	fadedefaultbgm
	releaseall
	end

Serpent_EventScript_Early::
	setwildbattle SPECIES_RAYQUAZA, 60, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_RAYQUAZA, 60, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=20, defIv=20, speedIv=20, spAtkIv=20, spDefIv=20, move1=MOVE_DRAGON_CLAW, move2=MOVE_EXTREME_SPEED, move3=MOVE_CRUNCH, move4=MOVE_AIR_SLASH
	return

Serpent_EventScript_Later::
	setwildbattle SPECIES_RAYQUAZA, 92, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_RAYQUAZA, 92, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=20, defIv=20, speedIv=20, spAtkIv=20, spDefIv=20, move1=MOVE_DRAGON_CLAW, move2=MOVE_EXTREME_SPEED, move3=MOVE_CRUNCH, move4=MOVE_AIR_SLASH
	return

Serpent_EventScript_Moved::
	playse SE_M_GUST2
	resetweather
	doweather
	delay 30
	msgbox Serpent_Text_Moved, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_HIDE_FOLLOWER
	playbgm MUS_RS_SERPENT, FALSE
	releaseall
	end

Serpent_EventScript_Late::
	delay 200
	msgbox Serpent_Text_Late, MSGBOX_DEFAULT
	releaseall
	end

@ ------------------------------------------------------------------ VICTOR keeps his word
Serpent_EventScript_Remember::
	goto_if_lt VAR_THE_SERPENT, 2, Common_EventScript_NopReturn
	msgbox Serpent_Text_Remember, MSGBOX_DEFAULT
	closemessage
	return

Serpent_EventScript_Fence::
	goto_if_set FLAG_SERPENT_SETTLED, Common_EventScript_NopReturn
	goto_if_unset FLAG_SILVA_BEATEN, Common_EventScript_NopReturn
	goto_if_lt VAR_THE_SERPENT, 2, Serpent_EventScript_FenceNew
	msgbox Serpent_Text_Fence, MSGBOX_DEFAULT
	return

Serpent_EventScript_FenceNew::
	msgbox Serpent_Text_FenceNew, MSGBOX_DEFAULT
	return

Serpent_EventScript_Dragon::
	lockall
	goto_if_set FLAG_SERPENT_CARD, Serpent_EventScript_DragonAgain
	setflag FLAG_SERPENT_CARD
	goto_if_lt VAR_THE_SERPENT, 2, Serpent_EventScript_DragonNew
	msgbox Serpent_Text_Card, MSGBOX_DEFAULT
	closemessage
	goto Serpent_EventScript_DragonFight

Serpent_EventScript_DragonNew::
	msgbox Serpent_Text_CardNew, MSGBOX_DEFAULT
	closemessage
	goto Serpent_EventScript_DragonFight

Serpent_EventScript_DragonAgain::
	msgbox Serpent_Text_Again, MSGBOX_DEFAULT
	closemessage
Serpent_EventScript_DragonFight::
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_RAYQUAZA, 95, ITEM_LEFTOVERS
	createmon 1, 0, SPECIES_RAYQUAZA, 95, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=20, defIv=20, speedIv=20, spAtkIv=20, spDefIv=20, move1=MOVE_DRAGON_CLAW, move2=MOVE_EXTREME_SPEED, move3=MOVE_CRUNCH, move4=MOVE_AIR_SLASH
	setvar VAR_0x8004, 5
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartSentinelBattle
	waitstate
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Serpent_EventScript_Yours
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_RAYQUAZA_AWAKE
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox Serpent_Text_Away, MSGBOX_DEFAULT
	releaseall
	end

Serpent_EventScript_Yours::
	setflag FLAG_SERPENT_SETTLED
	setflag FLAG_DEFEATED_RAYQUAZA
	savebgm MUS_DUMMY
	msgbox Serpent_Text_Yours, MSGBOX_DEFAULT
	fadedefaultbgm
	releaseall
	end

Serpent_EventScript_M_ComesDown:
	walk_in_place_right
	lock_anim
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	unlock_anim
	step_end

Serpent_EventScript_M_Arrives:
	walk_slow_up
	walk_slow_right
	walk_slow_right
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

Serpent_EventScript_M_BesideYou:
	walk_slow_left
	walk_slow_up
	walk_slow_up
	walk_in_place_faster_up
	step_end

Serpent_EventScript_M_Leaves:
	walk_down
	walk_down
	walk_right
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	step_end

Serpent_Text_S1:
	.string "An old stone, broken off on one side.\n"
	.string "There's something on it, and it's still\l"
	.string "green.$"

Serpent_Text_V1:
	.string "“IT COMES DOWN ONCE IN A THOUSAND\n"
	.string "YEARS.\p"
	.string "IT SLEEPS. IT LEAVES A LITTLE OF\n"
	.string "ITSELF BEHIND. IT GOES BACK UP.”$"

Serpent_Text_C1:
	.string "Somebody's left a card on top of the\n"
	.string "stone. It's very good paper.\p"
	.string "“NEARLY. There are two more pieces: in\n"
	.string "the HOURGLASS RUINS on ROUTE 111, and\l"
	.string "in the CAVE OF ORIGIN under EISEN\l"
	.string "CITY.”\p"
	.string "It isn't signed.$"

Serpent_Text_S2:
	.string "A piece of a much bigger picture.\n"
	.string "Something long and green goes right\l"
	.string "across it.$"

Serpent_Text_V2:
	.string "“THE STRONG WENT UP TO CATCH IT. THE\n"
	.string "RICH WENT UP TO BUY IT.\p"
	.string "IT DIDN'T COME.”$"

Serpent_Text_C2:
	.string "There's a card on the stone, on very\n"
	.string "good paper.\p"
	.string "“I am strong AND rich. How rude.”$"

Serpent_Text_S3:
	.string "A piece of a much bigger picture. This\n"
	.string "one's got the head.$"

Serpent_Text_V3:
	.string "“A CHILD WENT UP, AND WANTED NOTHING,\n"
	.string "AND STOOD STILL.\p"
	.string "IT CAME.”$"

Serpent_Text_C3:
	.string "There's a card on the stone, on very\n"
	.string "good paper.\p"
	.string "“A CHILD. Of course.”$"

Serpent_Text_Whole:
	.string "You hold the three pieces next to each\n"
	.string "other in your head.$"

Serpent_Text_Whole2:
	.string "It's one great big serpent. It's older\n"
	.string "than the towns. It's older than the\l"
	.string "SEA.\p"
	.string "There's a tower in the water, and\n"
	.string "somebody very small on top of it, not\l"
	.string "moving at all.$"

Serpent_Text_Whole3:
	.string "A tower in the sea. That's SKY PILLAR,\n"
	.string "on ROUTE 131.$"

Serpent_Text_Silva:
	.string "Isn't there somebody standing on it\n"
	.string "already?$"

Serpent_Text_Place:
	.string "Two rows of stones, and a gap between\n"
	.string "them. This is where the child in the\l"
	.string "picture was standing.\p"
	.string "Stand here, and don't move?$"

Serpent_Text_Rule:
	.string "You stand very, very still.\p"
	.string "(Take your hands OFF the buttons.\n"
	.string "Don't press anything until it's over.)$"

Serpent_Text_Moved:
	.string "You moved.\p"
	.string "Whatever it was, it's gone back up. Take\n"
	.string "a breath, and try again.$"

Serpent_Text_Late:
	.string "You stand very still, for a long time.\p"
	.string "Nothing comes. There's a card between\n"
	.string "the stones.\p"
	.string "“Too late. My apologies.”$"

Serpent_Text_Eye1:
	.string "It's looking at you.$"

Serpent_Text_Eye2:
	.string "It isn't angry. It isn't hungry.\p"
	.string "It's only been a very long time since\n"
	.string "anybody waited.$"

Serpent_Text_Eye3:
	.string "You can see yourself in there. You're\n"
	.string "tiny.\p"
	.string "It doesn't seem to mind.$"

Serpent_Text_M1:
	.string "???: Please don't turn round.\p"
	.string "???: It's looking at you. It would be a\n"
	.string "pity to waste it.$"

Serpent_Text_M2:
	.string "???: I've climbed this tower nineteen\n"
	.string "times. I brought it gold. I brought it a\l"
	.string "string quartet.\p"
	.string "???: I stood exactly where you're\n"
	.string "standing. I stood VERY well.$"

Serpent_Text_M3:
	.string "???: It never came. It could tell, you\n"
	.string "see. I wanted something.$"

Serpent_Text_M4:
	.string "???: So I stopped looking for the\n"
	.string "serpent, and I started looking for you.\p"
	.string "???: I do hope that you liked my cards.$"

Serpent_Text_M5:
	.string "???: Excuse me.$"

Serpent_Text_B1:
	.string "…$"

Serpent_Text_B2:
	.string "It didn't fight. It could have.\p"
	.string "It was looking at you the whole time.$"

Serpent_Text_A1:
	.string "???: There. It's older than the sea, and\n"
	.string "it goes in a pocket.\p"
	.string "???: I thought that I'd feel something.$"

Serpent_Text_A2:
	.string "???: You're angry with me. Good. You\n"
	.string "ought to be.$"

Serpent_Text_Ask:
	.string "???: Would you like to try and take it\n"
	.string "back? Nobody will be hurt. I'd see to\l"
	.string "that. I only want to see what it does.$"

Serpent_Text_No:
	.string "???: No. You wouldn't want it to have to\n"
	.string "fight you.\p"
	.string "???: …That's exactly why it came.$"

Serpent_Text_Go:
	.string "???: Then I beg your pardon in advance.$"

Serpent_Text_Won:
	.string "???: You BEAT it.\p"
	.string "???: You beat it, and now you're worried\n"
	.string "that you hurt it. How extraordinary.\p"
	.string "???: I always pay for what I break.\n"
	.string "Here.$"

Serpent_Text_Lost:
	.string "???: It was being gentle. Did you\n"
	.string "notice? I told it not to be.\p"
	.string "???: Hold still. There. They're all as\n"
	.string "good as new.$"

Serpent_Text_P1:
	.string "???: I need it for something. When I've\n"
	.string "finished, there won't be anything left\l"
	.string "to be angry about.\p"
	.string "???: And when it's done, you shall have\n"
	.string "it back. You've got my word.$"

Serpent_Text_P2:
	.string "???: I've never broken it. My word, I\n"
	.string "mean. I've broken nearly everything\l"
	.string "else.$"

Serpent_Text_P3:
	.string "He goes down the stairs. All of them.\n"
	.string "You can hear his boots for a long time.$"

Serpent_Text_P4:
	.string "Something's lying between the stones.\n"
	.string "It must have come off when it bent\l"
	.string "down to look at you.$"

Serpent_Text_Remember:
	.string "VICTOR: Somebody in here has been\n"
	.string "asking after you. It's green, and it's\l"
	.string "rather large.$"

Serpent_Text_Fence:
	.string "VICTOR: That reminds me. I've left\n"
	.string "something of yours on top of SKY\l"
	.string "PILLAR.\p"
	.string "VICTOR: I gave you my word. Do take a\n"
	.string "good ball.$"

Serpent_Text_FenceNew:
	.string "VICTOR: That reminds me. I borrowed\n"
	.string "something from the top of SKY PILLAR,\l"
	.string "and I've put it back.\p"
	.string "VICTOR: It's green. I think that it\n"
	.string "would like you. Do take a good ball.$"

Serpent_Text_Card:
	.string "There's a card between the stones, on\n"
	.string "very good paper.\p"
	.string "“AS PROMISED. V.”\p"
	.string "It bends down to look at you. It\n"
	.string "remembers.$"

Serpent_Text_CardNew:
	.string "There's a card between the stones, on\n"
	.string "very good paper.\p"
	.string "“WITH MY APOLOGIES TO THE SKY. V.”\p"
	.string "It bends down to look at you.$"

Serpent_Text_Again:
	.string "It's waiting for you.$"

Serpent_Text_Away:
	.string "It isn't hurt. It's only gone up for a lie\n"
	.string "down.\p"
	.string "It'll be here when you come back.$"

Serpent_Text_Yours:
	.string "It could go anywhere in the whole sky.\p"
	.string "It's going with you.$"
