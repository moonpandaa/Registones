@ Registones: the ring of the BATTLE FRONTIER. Written by scripts/missions/frontier/install.py, who comes next is in src/frontier_ring.c
@ FLAG_TEMP_11 hides the boss. VAR_TEMP_2: which boss, VAR_TEMP_3: how many you have beaten
FrontierRing_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FrontierRing_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FrontierRing_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FrontierRing_OnFrame
	.byte 0

FrontierRing_OnTransition:
	setflag FLAG_TEMP_HIDE_FOLLOWER
	setflag FLAG_TEMP_11
	end

FrontierRing_OnWarp:
	map_script_2 VAR_TEMP_1, 0, FrontierRing_EventScript_FaceRight
	.2byte 0

FrontierRing_EventScript_FaceRight::
	turnobject LOCALID_PLAYER, DIR_EAST
	end

FrontierRing_OnFrame:
	map_script_2 VAR_TEMP_1, 0, FrontierRing_EventScript_Begin
	.2byte 0

FrontierRing_EventScript_Begin::
	lockall
	setvar VAR_TEMP_1, 1
	delay 30
	msgbox FrontierRing_Text_Welcome, MSGBOX_DEFAULT
	special ThisWeeksRingRule
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
FrontierRing_EventScript_Next::
	specialvar VAR_TEMP_2, NextRingBoss
	msgbox FrontierRing_Text_Round, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_RING_BOSS
	playse SE_EXIT
	applymovement LOCALID_RING_BOSS, FrontierRing_EventScript_M_ComesIn
	waitmovement LOCALID_RING_BOSS
	delay 10
	special BufferRingBossLine
	msgbox gStringVar4, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_NO_WHITEOUT
	setvar VAR_NO_BAG, 2
	call_if_eq VAR_TEMP_2, 0, FrontierRing_EventScript_Fight0
	call_if_eq VAR_TEMP_2, 1, FrontierRing_EventScript_Fight1
	call_if_eq VAR_TEMP_2, 2, FrontierRing_EventScript_Fight2
	call_if_eq VAR_TEMP_2, 3, FrontierRing_EventScript_Fight3
	call_if_eq VAR_TEMP_2, 4, FrontierRing_EventScript_Fight4
	call_if_eq VAR_TEMP_2, 5, FrontierRing_EventScript_Fight5
	call_if_eq VAR_TEMP_2, 6, FrontierRing_EventScript_Fight6
	call_if_eq VAR_TEMP_2, 7, FrontierRing_EventScript_Fight7
	call_if_eq VAR_TEMP_2, 8, FrontierRing_EventScript_Fight8
	call_if_eq VAR_TEMP_2, 9, FrontierRing_EventScript_Fight9
	call_if_eq VAR_TEMP_2, 10, FrontierRing_EventScript_Fight10
	call_if_eq VAR_TEMP_2, 11, FrontierRing_EventScript_Fight11
	call_if_eq VAR_TEMP_2, 12, FrontierRing_EventScript_Fight12
	call_if_eq VAR_TEMP_2, 13, FrontierRing_EventScript_Fight13
	call_if_eq VAR_TEMP_2, 14, FrontierRing_EventScript_Fight14
	call_if_eq VAR_TEMP_2, 15, FrontierRing_EventScript_Fight15
	call_if_eq VAR_TEMP_2, 16, FrontierRing_EventScript_Fight16
	call_if_eq VAR_TEMP_2, 17, FrontierRing_EventScript_Fight17
	call_if_eq VAR_TEMP_2, 18, FrontierRing_EventScript_Fight18
	call_if_eq VAR_TEMP_2, 19, FrontierRing_EventScript_Fight19
	call_if_eq VAR_TEMP_2, 20, FrontierRing_EventScript_Fight20
	call_if_eq VAR_TEMP_2, 21, FrontierRing_EventScript_Fight21
	call_if_eq VAR_TEMP_2, 22, FrontierRing_EventScript_Fight22
	call_if_eq VAR_TEMP_2, 23, FrontierRing_EventScript_Fight23
	call_if_eq VAR_TEMP_2, 24, FrontierRing_EventScript_Fight24
	call_if_eq VAR_TEMP_2, 25, FrontierRing_EventScript_Fight25
	call_if_eq VAR_TEMP_2, 26, FrontierRing_EventScript_Fight26
	call_if_eq VAR_TEMP_2, 27, FrontierRing_EventScript_Fight27
	call_if_eq VAR_TEMP_2, 28, FrontierRing_EventScript_Fight28
	call_if_eq VAR_TEMP_2, 29, FrontierRing_EventScript_Fight29
	call_if_eq VAR_TEMP_2, 30, FrontierRing_EventScript_Fight30
	call_if_eq VAR_TEMP_2, 31, FrontierRing_EventScript_Fight31
	call_if_eq VAR_TEMP_2, 32, FrontierRing_EventScript_Fight32
	call_if_eq VAR_TEMP_2, 33, FrontierRing_EventScript_Fight33
	call_if_eq VAR_TEMP_2, 34, FrontierRing_EventScript_Fight34
	call_if_eq VAR_TEMP_2, 35, FrontierRing_EventScript_Fight35
	call_if_eq VAR_TEMP_2, 36, FrontierRing_EventScript_Fight36
	call_if_eq VAR_TEMP_2, 37, FrontierRing_EventScript_Fight37
	call_if_eq VAR_TEMP_2, 38, FrontierRing_EventScript_Fight38
	call_if_eq VAR_TEMP_2, 39, FrontierRing_EventScript_Fight39
	clearflag FLAG_NO_WHITEOUT
	setvar VAR_NO_BAG, 0
	lockall
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, FrontierRing_EventScript_Over
	special WonRingRound
	applymovement LOCALID_RING_BOSS, FrontierRing_EventScript_M_GoesOut
	waitmovement LOCALID_RING_BOSS
	removeobject LOCALID_RING_BOSS
	playse SE_APPLAUSE
	msgbox FrontierRing_Text_GoOn, MSGBOX_YESNO
	closemessage
	goto_if_eq VAR_RESULT, YES, FrontierRing_EventScript_Next
	msgbox FrontierRing_Text_Enough, MSGBOX_DEFAULT
	goto FrontierRing_EventScript_Prizes

FrontierRing_EventScript_Over::
	special HealPlayerParty
	msgbox FrontierRing_Text_Over, MSGBOX_DEFAULT
FrontierRing_EventScript_Prizes::
	specialvar VAR_TEMP_3, EndFrontierRing
	buffernumberstring STR_VAR_1, VAR_TEMP_3
	buffernumberstring STR_VAR_2, VAR_RING_BEST
	msgbox FrontierRing_Text_Result, MSGBOX_DEFAULT
	call_if_lt VAR_TEMP_3, 2, FrontierRing_EventScript_NoPrize
	call_if_ge VAR_TEMP_3, 2, FrontierRing_EventScript_Prize2
	call_if_ge VAR_TEMP_3, 4, FrontierRing_EventScript_Prize4
	call_if_ge VAR_TEMP_3, 6, FrontierRing_EventScript_Prize6
	call_if_ge VAR_TEMP_3, 8, FrontierRing_EventScript_Prize8
	call_if_ge VAR_TEMP_3, 12, FrontierRing_EventScript_Prize12
	call_if_ge VAR_TEMP_3, 16, FrontierRing_EventScript_Prize16
	call_if_ge VAR_TEMP_3, 10, FrontierRing_EventScript_Ten
	call_if_ge VAR_TEMP_3, 20, FrontierRing_EventScript_Twenty
	msgbox FrontierRing_Text_Again, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	warpsilent MAP_BATTLE_FRONTIER_OUTSIDE_WEST, 22, 67
	waitstate
	releaseall
	end

FrontierRing_EventScript_NoPrize::
	msgbox FrontierRing_Text_NoPrize, MSGBOX_DEFAULT
	return

FrontierRing_EventScript_Prize2::
	giveitem ITEM_RARE_CANDY, 3
	return

FrontierRing_EventScript_Prize4::
	giveitem ITEM_PP_MAX, 2
	return

FrontierRing_EventScript_Prize6::
	giveitem ITEM_ABILITY_PATCH, 1
	return

FrontierRing_EventScript_Prize8::
	giveitem ITEM_GOLD_BOTTLE_CAP, 1
	return

FrontierRing_EventScript_Prize12::
	giveitem ITEM_MASTER_BALL, 1
	return

FrontierRing_EventScript_Prize16::
	giveitem ITEM_RARE_CANDY, 20
	return

FrontierRing_EventScript_Ten::
	goto_if_set FLAG_RING_PRIZE_10, Common_EventScript_NopReturn
	msgbox FrontierRing_Text_Ten, MSGBOX_DEFAULT
	givemon SPECIES_BELDUM, 5, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, FrontierRing_EventScript_NoRoom
	setflag FLAG_RING_PRIZE_10
	playfanfare MUS_OBTAIN_ITEM
	msgbox FrontierRing_Text_GotBeldum, MSGBOX_DEFAULT
	waitfanfare
	return

FrontierRing_EventScript_Twenty::
	goto_if_set FLAG_RING_PRIZE_20, Common_EventScript_NopReturn
	msgbox FrontierRing_Text_Twenty, MSGBOX_DEFAULT
	givemon SPECIES_MEWTWO, 70
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, FrontierRing_EventScript_NoRoom
	setflag FLAG_RING_PRIZE_20
	playfanfare MUS_OBTAIN_ITEM
	msgbox FrontierRing_Text_GotMewtwo, MSGBOX_DEFAULT
	waitfanfare
	return

FrontierRing_EventScript_NoRoom::
	msgbox FrontierRing_Text_NoRoom, MSGBOX_DEFAULT
	return

FrontierRing_EventScript_Fight0::
	trainerbattle_no_intro TRAINER_ROXANNE_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight1::
	trainerbattle_no_intro TRAINER_BRAWLY_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight2::
	trainerbattle_no_intro TRAINER_WATTSON_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight3::
	trainerbattle_no_intro TRAINER_FLANNERY_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight4::
	trainerbattle_no_intro TRAINER_NORMAN_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight5::
	trainerbattle_no_intro TRAINER_GRUNT_UNUSED, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight6::
	trainerbattle_no_intro TRAINER_MAXIE_MT_CHIMNEY, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight7::
	trainerbattle_no_intro TRAINER_TERRY, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight8::
	trainerbattle_no_intro TRAINER_KAYLEE, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight9::
	trainerbattle_no_intro TRAINER_LOKI_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight10::
	trainerbattle_no_intro TRAINER_JONNY, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight11::
	trainerbattle_no_intro TRAINER_WINONA_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight12::
	trainerbattle_no_intro TRAINER_TATE_AND_LIZA_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight13::
	trainerbattle_no_intro TRAINER_JUAN_1, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight14::
	trainerbattle_no_intro TRAINER_MAXIE_MOSSDEEP, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight15::
	trainerbattle_no_intro TRAINER_MATT, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight16::
	trainerbattle_no_intro TRAINER_SIDNEY, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight17::
	trainerbattle_no_intro TRAINER_PHOEBE, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight18::
	trainerbattle_no_intro TRAINER_GLACIA, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight19::
	trainerbattle_no_intro TRAINER_DRAKE, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight20::
	trainerbattle_no_intro TRAINER_WALLACE, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight21::
	trainerbattle_no_intro TRAINER_SILVA, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight22::
	trainerbattle_no_intro TRAINER_NAMOOR, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight23::
	trainerbattle_no_intro TRAINER_SIX_HUNTER, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight24::
	trainerbattle_no_intro TRAINER_SIX_HAWK, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight25::
	trainerbattle_no_intro TRAINER_VENOM_ALONE, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight26::
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_15, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight27::
	trainerbattle_no_intro TRAINER_CAPTAIN_GRANT, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight28::
	trainerbattle_no_intro TRAINER_WILSON, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight29::
	trainerbattle_no_intro TRAINER_NUMBER_TWO, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight30::
	trainerbattle_no_intro TRAINER_COLONEL_STRIKE, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight31::
	trainerbattle_no_intro TRAINER_DR_STERN, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight32::
	trainerbattle_no_intro TRAINER_PHARAOH, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight33::
	trainerbattle_no_intro TRAINER_IMMORTAL, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight34::
	trainerbattle_no_intro TRAINER_CENTURION, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight35::
	trainerbattle_no_intro TRAINER_BOBS_SHADOW, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight36::
	trainerbattle_no_intro TRAINER_CONQUEROR, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight37::
	trainerbattle_no_intro TRAINER_KAISERS_SCARLET, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight38::
	trainerbattle_no_intro TRAINER_KING_VICTOR, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_Fight39::
	trainerbattle_no_intro TRAINER_KAISER_VICTOR, FrontierRing_Text_Lost
	return

FrontierRing_EventScript_M_ComesIn:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

FrontierRing_EventScript_M_GoesOut:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ ------------------------------------------------------------------ SCOTT on the pier
FrontierRing_EventScript_Scott::
	lock
	faceplayer
	goto_if_set FLAG_MET_RING_SCOTT, FrontierRing_EventScript_ScottAgain
	setflag FLAG_MET_RING_SCOTT
	msgbox FrontierRing_Text_Scott, MSGBOX_DEFAULT
	msgbox FrontierRing_Text_Rules, MSGBOX_DEFAULT
FrontierRing_EventScript_ScottAsk::
	msgbox FrontierRing_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FrontierRing_EventScript_ScottNo
	msgbox FrontierRing_Text_Go, MSGBOX_DEFAULT
	closemessage
	special HealPlayerParty
	special SavePlayerParty
	special StartFrontierRing
	playse SE_EXIT
	fadescreen FADE_TO_BLACK
	warpsilent MAP_FRONTIER_RING, 6, 6
	waitstate
	releaseall
	end

FrontierRing_EventScript_ScottAgain::
	buffernumberstring STR_VAR_2, VAR_RING_BEST
	msgbox FrontierRing_Text_ScottAgain, MSGBOX_DEFAULT
	special ThisWeeksRingRule
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto FrontierRing_EventScript_ScottAsk

FrontierRing_EventScript_ScottNo::
	msgbox FrontierRing_Text_ScottNo, MSGBOX_DEFAULT
	release
	end

FrontierRing_Text_Scott::
	.string "SCOTT: There you are! I KNEW you'd come!\n"
	.string "Welcome to the BATTLE FRONTIER!\p"
	.string "SCOTT: I built it for people like you. Well.\n"
	.string "For you. I only know one of you.$"

FrontierRing_Text_Rules::
	.string "SCOTT: It's simple. You, your POKéMON, and one\n"
	.string "boss after another!\p"
	.string "SCOTT: No doctor. No BAG. What they've got\n"
	.string "left is what they've got left.\p"
	.string "SCOTT: You go on until nobody's standing. The\n"
	.string "further you get, the harder it gets,\l"
	.string "and the better the prize!$"

FrontierRing_Text_ScottAgain::
	.string "SCOTT: Your record is {STR_VAR_2} in a row! I tell\n"
	.string "everybody I know you.$"

FrontierRing_Text_Ask::
	.string "SCOTT: Do you want to go in the ring?$"

FrontierRing_Text_ScottNo::
	.string "SCOTT: No hurry! They've got sandwiches back\n"
	.string "there. They'll wait.$"

FrontierRing_Text_Go::
	.string "SCOTT: THAT'S the spirit! Everybody's rested.\n"
	.string "Off you go!$"

FrontierRing_Text_Welcome::
	.string "SCOTT: LADIES AND GENTLEMEN! In THIS corner:\n"
	.string "{PLAYER}!$"

FrontierRing_Text_RuleNone::
	.string "SCOTT: This week's rule is that there isn't\n"
	.string "one. Boring! I like it.$"

FrontierRing_Text_RuleTrickRoom::
	.string "SCOTT: It's SLOW WEEK! Whoever is slowest\n"
	.string "goes first!$"

FrontierRing_Text_RuleElectric::
	.string "SCOTT: It's SHOCK WEEK! The floor's on, and\n"
	.string "nobody can fall asleep on it!$"

FrontierRing_Text_RuleInverse::
	.string "SCOTT: It's UPSIDE DOWN WEEK! Strong is weak,\n"
	.string "and weak is strong!$"

FrontierRing_Text_RuleGrassy::
	.string "SCOTT: It's GRASS WEEK! We forgot to mow the\n"
	.string "ring. Everybody heals a bit!$"

FrontierRing_Text_RuleTailwind::
	.string "SCOTT: It's WINDY WEEK! And the wind is on\n"
	.string "YOUR side!$"

FrontierRing_Text_Round::
	.string "SCOTT: ROUND {STR_VAR_2}! It's {STR_VAR_1}!$"

FrontierRing_Text_Boss0::
	.string "MASTERS: Round and round it goes, and\n"
	.string "round and round you go, too.$"

FrontierRing_Text_Boss1::
	.string "ERIK: ANOTHER! …Oh. It's you. Good!\n"
	.string "ANOTHER!$"

FrontierRing_Text_Boss2::
	.string "FLINT: There's sand in here already.\n"
	.string "That's a nice touch.$"

FrontierRing_Text_Boss3::
	.string "EDDY: This is off the record. All of\n"
	.string "it. WE mean it.$"

FrontierRing_Text_Boss4::
	.string "OTTO: I have six arms' worth of plans\n"
	.string "and only four arms.$"

FrontierRing_Text_Boss5::
	.string "ONYX: They told me there'd be things\n"
	.string "to break.$"

FrontierRing_Text_Boss6::
	.string "PROXY: Hear me, and be glad. You get\n"
	.string "to lose in front of a crowd.$"

FrontierRing_Text_Boss7::
	.string "CORBYS: One cut. That's all I ever\n"
	.string "need.$"

FrontierRing_Text_Boss8::
	.string "NUCLEA: No HIM. No orders. Just this.\n"
	.string "I like it here.$"

FrontierRing_Text_Boss9::
	.string "LOKI: You look just like somebody I\n"
	.string "was yesterday.$"

FrontierRing_Text_Boss10::
	.string "JONNY: They let me be ON FIRE in here!\n"
	.string "Officially!$"

FrontierRing_Text_Boss11::
	.string "SCHMIDT: You will clap when it's over.\n"
	.string "Everybody claps.$"

FrontierRing_Text_Boss12::
	.string "SCARLET: Let's do the version where\n"
	.string "nobody gets hurt. …Much.$"

FrontierRing_Text_Boss13::
	.string "MAGNUS: You're wearing a zip. How\n"
	.string "careless.$"

FrontierRing_Text_Boss14::
	.string "IVORY: I already know who you'll send\n"
	.string "out. I'll act surprised.$"

FrontierRing_Text_Boss15::
	.string "STRIKE: I don't do crowds. I'll make\n"
	.string "this quick.$"

FrontierRing_Text_Boss16::
	.string "CAIN: I was told there'd be a door. I\n"
	.string "used the wall.$"

FrontierRing_Text_Boss17::
	.string "HELA: Everybody ends up with me. You're\n"
	.string "only early.$"

FrontierRing_Text_Boss18::
	.string "ARMAGEDDON: I was old when they built\n"
	.string "the first ring.$"

FrontierRing_Text_Boss19::
	.string "ROTRON: I've already won this one. In\n"
	.string "all the versions I kept.$"

FrontierRing_Text_Boss20::
	.string "NATHANIEL: I've seen this one. I bought\n"
	.string "a ticket anyway.$"

FrontierRing_Text_Boss21::
	.string "SILVA: I've crossed the dark between the\n"
	.string "stars. This is louder.$"

FrontierRing_Text_Boss22::
	.string "NAMOOR: You've built an arena by the\n"
	.string "sea and didn't ask the SEA?!$"

FrontierRing_Text_Boss23::
	.string "HUNTER: The cat on my shoulders says\n"
	.string "you're nervous.$"

FrontierRing_Text_Boss24::
	.string "HAWK: Mind the ceiling, he says. What\n"
	.string "does HE know.$"

FrontierRing_Text_Boss25::
	.string "VILE: WE are hungry. WE were promised\n"
	.string "a snack bar.$"

FrontierRing_Text_Boss26::
	.string "THANATOS: I only wanted quiet. And here\n"
	.string "I am, with a crowd.$"

FrontierRing_Text_Boss27::
	.string "CAPTAIN: No shield tricks. All right.\n"
	.string "ONE shield trick.$"

FrontierRing_Text_Boss28::
	.string "WILSON: This is a nice place you've got.\n"
	.string "It'd be a shame to own it.$"

FrontierRing_Text_Boss29::
	.string "TWO: I'd like it written down that I\n"
	.string "came first.$"

FrontierRing_Text_Boss30::
	.string "STRIKE: This time I brought the metal\n"
	.string "arm.$"

FrontierRing_Text_Boss31::
	.string "DR. STERN: My head's too big for the\n"
	.string "helmet they gave me. As usual.$"

FrontierRing_Text_Boss32::
	.string "TUT: Kneel! …Or sit. The seats look\n"
	.string "comfortable.$"

FrontierRing_Text_Boss33::
	.string "IMMORTAL: I've time for one more. I've\n"
	.string "time for ALL of them.$"

FrontierRing_Text_Boss34::
	.string "NATHANIEL: THIS is more like it! Listen\n"
	.string "to them ROAR!$"

FrontierRing_Text_Boss35::
	.string "The lamps go out, one after another.\p"
	.string "BOB: Sorry! He really wanted a turn!$"

FrontierRing_Text_Boss36::
	.string "NATHANIEL: I've ended worlds in less\n"
	.string "time than they took to sell popcorn.$"

FrontierRing_Text_Boss37::
	.string "SCARLET: The nice version was earlier.\n"
	.string "This is the other one.$"

FrontierRing_Text_Boss38::
	.string "VICTOR: I'm here for the soup stand.\n"
	.string "But as we're both here…$"

FrontierRing_Text_Boss39::
	.string "KAISER: Everybody in this room used to\n"
	.string "work for me.$"

FrontierRing_Text_Lost::
	.string "…Fine. Next, please.$"

FrontierRing_Text_GoOn::
	.string "SCOTT: WHAT A FIGHT! The next one's already\n"
	.string "warming up!\p"
	.string "SCOTT: Do you go on?$"

FrontierRing_Text_Enough::
	.string "SCOTT: Clever! Always leave while they're still\n"
	.string "clapping!$"

FrontierRing_Text_Over::
	.string "SCOTT: And that's IT! Everybody's out! Give\n"
	.string "{PLAYER} a hand!$"

FrontierRing_Text_Result::
	.string "SCOTT: Bosses beaten: {STR_VAR_1}!\p"
	.string "SCOTT: Your record: {STR_VAR_2}!$"

FrontierRing_Text_NoPrize::
	.string "SCOTT: The prizes start at two. I don't make\n"
	.string "the rules. …I do make the rules.$"

FrontierRing_Text_Ten::
	.string "SCOTT: TEN! Nobody's ever done TEN! Hold on,\n"
	.string "I've got something in the back!\p"
	.string "SCOTT: It's a BELDUM. It's supposed to be blue.\n"
	.string "I think it's better like this.$"

FrontierRing_Text_GotBeldum::
	.string "{NARRATOR}{PLAYER} received a shiny BELDUM!$"

FrontierRing_Text_Twenty::
	.string "SCOTT: …Twenty.\p"
	.string "SCOTT: All right. Somebody left this one with\n"
	.string "me and never came back. It doesn't\l"
	.string "like anybody.\p"
	.string "SCOTT: It's been watching you all day.$"

FrontierRing_Text_GotMewtwo::
	.string "{NARRATOR}MEWTWO nods at {PLAYER}, once.\p"
	.string "MEWTWO joined {PLAYER}!$"

FrontierRing_Text_NoRoom::
	.string "SCOTT: You've got no room for it! I'll keep it\n"
	.string "until you win that many again.$"

FrontierRing_Text_Again::
	.string "SCOTT: Come back whenever you like. There's\n"
	.string "a new rule every week!$"
