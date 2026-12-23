@ Registones: "Dinner at Last". DR. RICHARDS's old crew went up in a rocket and was late for dinner.
@ Part 1, BEN in HARBOURTON: he's sure he scares everybody. Three kids in town would love to meet him.
@ The kids' flags hide them where they live. SlateportCity_OnTransition puts them next to BEN instead.

DinnerAtLast_EventScript_PlaceBensKids::
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	goto_if_set FLAG_DINNER_BEN_SAID_YES, Common_EventScript_NopReturn
	call_if_set FLAG_DINNER_KID_TENT, DinnerAtLast_EventScript_ShowTentKid
	call_if_set FLAG_DINNER_KID_MARKET, DinnerAtLast_EventScript_ShowMarketKid
	call_if_set FLAG_DINNER_KID_FAN_CLUB, DinnerAtLast_EventScript_ShowFanClubKid
	return

DinnerAtLast_EventScript_ShowTentKid::
	clearflag FLAG_TEMP_11
	return

DinnerAtLast_EventScript_ShowMarketKid::
	clearflag FLAG_TEMP_12
	return

DinnerAtLast_EventScript_ShowFanClubKid::
	clearflag FLAG_TEMP_13
	return

@ ------------------------------------------------------------------ BEN
DinnerAtLast_EventScript_Ben::
	lock
	goto_if_set FLAG_DINNER_BEN_SAID_YES, DinnerAtLast_EventScript_BenAfter
	goto_if_unset FLAG_DINNER_MET_BEN, DinnerAtLast_EventScript_MeetBen
	goto_if_unset FLAG_DINNER_KID_TENT, DinnerAtLast_EventScript_BenWaits
	goto_if_unset FLAG_DINNER_KID_MARKET, DinnerAtLast_EventScript_BenWaits
	goto_if_unset FLAG_DINNER_KID_FAN_CLUB, DinnerAtLast_EventScript_BenWaits
	goto DinnerAtLast_EventScript_ThreeKids
	end

DinnerAtLast_EventScript_MeetBen::
	msgbox DinnerAtLast_Text_DontLook, MSGBOX_DEFAULT
	closemessage
	delay 30
	faceplayer
	delay 40
	msgbox DinnerAtLast_Text_YouDidntRun, MSGBOX_DEFAULT
	setflag FLAG_DINNER_MET_BEN
	closemessage
	applymovement LOCALID_SLATEPORT_BEN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	release
	end

DinnerAtLast_EventScript_BenWaits::
	call_if_set FLAG_DINNER_KID_TENT, DinnerAtLast_EventScript_BenHeardSomething
	call_if_set FLAG_DINNER_KID_MARKET, DinnerAtLast_EventScript_BenHeardSomething
	call_if_set FLAG_DINNER_KID_FAN_CLUB, DinnerAtLast_EventScript_BenHeardSomething
	goto_if_set FLAG_TEMP_14, DinnerAtLast_EventScript_BenStillWaits
	msgbox DinnerAtLast_Text_NoKidsYet, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_BenHeardSomething::
	setflag FLAG_TEMP_14
	return

DinnerAtLast_EventScript_BenStillWaits::
	msgbox DinnerAtLast_Text_SomebodyBehindMe, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_ThreeKids::
	msgbox DinnerAtLast_Text_GoAhead, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_SLATEPORT_BEN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	playse SE_PIN
	applymovement LOCALID_SLATEPORT_BEN_KID_TENT, DinnerAtLast_Movement_KidExcited
	applymovement LOCALID_SLATEPORT_BEN_KID_MARKET, DinnerAtLast_Movement_KidExcited
	applymovement LOCALID_SLATEPORT_BEN_KID_FAN_CLUB, DinnerAtLast_Movement_KidExcited
	waitmovement 0
	msgbox DinnerAtLast_Text_ItsBen, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_BEN, DinnerAtLast_Movement_BenLooksAround
	waitmovement 0
	msgbox DinnerAtLast_Text_LiftSomething, MSGBOX_DEFAULT
	closemessage
	@ He walks to the edge, unless somebody is standing there
	getplayerxy VAR_TEMP_3, VAR_0x8005
	call_if_le VAR_TEMP_3, 34, DinnerAtLast_EventScript_BenWalksToTheWater
	delay 30
	@ He picks up the end of HARBOURTON
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 24
	setvar VAR_0x8007, 4
	special ShakeCamera
	waitstate
	playse SE_M_EARTHQUAKE
	applymovement LOCALID_PLAYER, DinnerAtLast_Movement_Bounce
	applymovement LOCALID_SLATEPORT_BEN_KID_TENT, DinnerAtLast_Movement_Bounce
	applymovement LOCALID_SLATEPORT_BEN_KID_MARKET, DinnerAtLast_Movement_Bounce
	applymovement LOCALID_SLATEPORT_BEN_KID_FAN_CLUB, DinnerAtLast_Movement_Bounce
	waitmovement 0
	delay 20
	call_if_le VAR_TEMP_3, 34, DinnerAtLast_EventScript_BenComesBack
	msgbox DinnerAtLast_Text_PutItBack, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox DinnerAtLast_Text_SandInMyEye, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SLATEPORT_BEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox DinnerAtLast_Text_TakeTheLittleGuy, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_NACLI
	givemon SPECIES_NACLI, 20, ITEM_HARD_STONE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, DinnerAtLast_EventScript_BenNoRoom
	call DinnerAtLast_EventScript_GotAPokemon
	setflag FLAG_DINNER_BEN_SAID_YES
	msgbox DinnerAtLast_Text_AboutThatDinner, MSGBOX_DEFAULT
	call DinnerAtLast_EventScript_IsThatEverybody
	closemessage
	@ The kids live here, so they go home
	clearflag FLAG_DINNER_KID_TENT
	clearflag FLAG_DINNER_KID_MARKET
	clearflag FLAG_DINNER_KID_FAN_CLUB
	release
	end

DinnerAtLast_EventScript_BenWalksToTheWater::
	applymovement LOCALID_SLATEPORT_BEN, DinnerAtLast_Movement_BenWalksToTheWater
	waitmovement 0
	return

DinnerAtLast_EventScript_BenComesBack::
	applymovement LOCALID_SLATEPORT_BEN, DinnerAtLast_Movement_BenComesBack
	waitmovement 0
	return

DinnerAtLast_EventScript_BenNoRoom::
	msgbox DinnerAtLast_Text_BenNoRoom, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_BenAfter::
	faceplayer
	msgbox DinnerAtLast_Text_BenAfter, MSGBOX_DEFAULT
	release
	end

@ The gift is in VAR_TEMP_TRANSFERRED_SPECIES, and givemon has just run
DinnerAtLast_EventScript_GotAPokemon::
	copyvar VAR_TEMP_2, VAR_RESULT
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	playfanfare MUS_OBTAIN_ITEM
	message DinnerAtLast_Text_ObtainedPokemon
	waitmessage
	waitfanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DinnerAtLast_EventScript_NoNickname
	goto_if_eq VAR_TEMP_2, MON_GIVEN_TO_PC, DinnerAtLast_EventScript_NameInPC
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

DinnerAtLast_EventScript_NameInPC::
	call Common_EventScript_NameReceivedBoxMon
	call Common_EventScript_TransferredToPC
	return

DinnerAtLast_EventScript_NoNickname::
	call_if_eq VAR_TEMP_2, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	return

@ ------------------------------------------------------------------ the kids, at home
@ Each one is only asked once BEN is looking for them
DinnerAtLast_EventScript_AskTentKid::
	msgbox DinnerAtLast_Text_TentKid, MSGBOX_DEFAULT
	setflag FLAG_DINNER_KID_TENT
	goto DinnerAtLast_EventScript_KidRunsOff

DinnerAtLast_EventScript_AskMarketKid::
	msgbox DinnerAtLast_Text_MarketKid, MSGBOX_DEFAULT
	setflag FLAG_DINNER_KID_MARKET
	goto DinnerAtLast_EventScript_KidRunsOff

DinnerAtLast_EventScript_AskFanClubKid::
	msgbox DinnerAtLast_Text_FanClubKid, MSGBOX_DEFAULT
	setflag FLAG_DINNER_KID_FAN_CLUB
	goto DinnerAtLast_EventScript_KidRunsOff

DinnerAtLast_EventScript_KidRunsOff::
	closemessage
	playse SE_PIN
	applymovement VAR_LAST_TALKED, DinnerAtLast_Movement_KidExcited
	waitmovement 0
	fadescreen FADE_TO_BLACK
	playse SE_EXIT
	removeobject VAR_LAST_TALKED
	call_if_eq VAR_0x8003, 1, DinnerAtLast_EventScript_PlaceBensKids
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox DinnerAtLast_Text_AlreadyGone, MSGBOX_DEFAULT
	releaseall
	end

@ ------------------------------------------------------------------ the kids, next to BEN
DinnerAtLast_EventScript_TentKidWithBen::
	msgbox DinnerAtLast_Text_TentKidWithBen, MSGBOX_NPC
	end

DinnerAtLast_EventScript_MarketKidWithBen::
	msgbox DinnerAtLast_Text_MarketKidWithBen, MSGBOX_NPC
	end

DinnerAtLast_EventScript_FanClubKidWithBen::
	msgbox DinnerAtLast_Text_FanClubKidWithBen, MSGBOX_NPC
	end

DinnerAtLast_Movement_KidExcited:
	emote_exclamation_mark
	delay_16
	delay_16
	jump_in_place_right
	jump_in_place_right
	step_end

DinnerAtLast_Movement_Bounce:
	jump_in_place_right
	step_end

DinnerAtLast_Movement_BenLooksAround:
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_down
	delay_16
	walk_in_place_faster_left
	delay_16
	step_end

DinnerAtLast_Movement_BenWalksToTheWater:
	walk_slow_right
	walk_slow_right
	step_end

DinnerAtLast_Movement_BenComesBack:
	walk_left
	walk_left
	step_end

DinnerAtLast_Text_DontLook:
	.string "???: Hey. Whoever's back there. Don't\n"
	.string "come around the front, okay?\p"
	.string "People see the front, and they run.\n"
	.string "Yesterday a guy dropped his whole\l"
	.string "sandwich.\p"
	.string "…I ate the sandwich. But I felt bad\n"
	.string "about it.$"

DinnerAtLast_Text_YouDidntRun:
	.string "???: …Huh. You didn't run.\p"
	.string "Name's BEN. I went up in a rocket\n"
	.string "once. Came back down like this.\p"
	.string "It's the kids that get me. I used to\n"
	.string "be great with kids!\p"
	.string "Now I'm the thing they check for under\n"
	.string "the bed.\p"
	.string "BEN: Tell you what. You find me THREE\n"
	.string "kids in this town who ain't scared\l"
	.string "of me, and I'll eat my hat.\p"
	.string "I don't even own a hat. That's how\n"
	.string "sure I am.$"

DinnerAtLast_Text_NoKidsYet:
	.string "BEN: No kids, huh? Told ya.\p"
	.string "It's fine. Me and the ocean got a\n"
	.string "good thing going. It never screams.$"

DinnerAtLast_Text_SomebodyBehindMe:
	.string "BEN: Don't look now, but somebody's\n"
	.string "standin' behind me. Breathin' real\l"
	.string "loud.\p"
	.string "Prob'ly workin' up to a scream.\p"
	.string "That ain't three, anyhow. Three was\n"
	.string "the deal.$"

DinnerAtLast_Text_GoAhead:
	.string "BEN: Okay. That's a lotta breathin'\n"
	.string "back there.\p"
	.string "Let's get it over with. I'm turnin'\n"
	.string "around. Everybody scream on three.\p"
	.string "One. Two…$"

DinnerAtLast_Text_ItsBen:
	.string "KIDS: IT'S BEN!!!\p"
	.string "BOY: You're even BIGGER than the\n"
	.string "poster!\p"
	.string "BEN: …There's a poster?\p"
	.string "BOY: I drew it.$"

DinnerAtLast_Text_LiftSomething:
	.string "GIRL: Lift something! Lift something!\p"
	.string "BEN: Uh. Like what?\p"
	.string "LITTLE GIRL: HARBOURTON.\p"
	.string "BEN: …Kid, that's a whole town.\p"
	.string "LITTLE GIRL: Please.\p"
	.string "BEN: Aw, jeez. She said please.$"

DinnerAtLast_Text_PutItBack:
	.string "A long way off, somebody yells about\n"
	.string "his boat.\p"
	.string "BEN: That's just the one corner. My\n"
	.string "back ain't what it was.\p"
	.string "KIDS: AGAIN! AGAIN!$"

DinnerAtLast_Text_SandInMyEye:
	.string "BEN: …\p"
	.string "BEN: I got somethin' in my eye. It's\n"
	.string "gravel. It's always gravel.$"

DinnerAtLast_Text_TakeTheLittleGuy:
	.string "BEN: You're all right, {PLAYER}.\p"
	.string "Here. This little guy's been followin'\n"
	.string "me around. I think he thinks I'm his\l"
	.string "dad.\p"
	.string "He oughta see the world with somebody\n"
	.string "who's got a neck.$"

DinnerAtLast_Text_BenNoRoom:
	.string "BEN: You got no room for him! Go make\n"
	.string "some. We'll be right here.\p"
	.string "KIDS: AGAIN! AGAIN!$"

DinnerAtLast_Text_ObtainedPokemon:
	.string "{PLAYER} received a {STR_VAR_1}!$"

DinnerAtLast_Text_AboutThatDinner:
	.string "BEN: Y'know, there were four of us on\n"
	.string "that rocket. We said we'd be back in\l"
	.string "time for dinner.\p"
	.string "Nobody ever made the dinner.\p"
	.string "You ever get the other three to sit at\n"
	.string "one table, I'll come. I'll even bring\l"
	.string "my own chair. Regular ones don't hold.\p"
	.string "JONNY's in FRISCO SPRINGS, cookin'\n"
	.string "himself. SUSAN's up in ALPENWALD.\p"
	.string "Good luck spottin' that one.$"

DinnerAtLast_Text_BenAfter:
	.string "BEN: The kids come by every day now.\n"
	.string "One of 'em knitted me a hat.\p"
	.string "So, y'know. I hadda eat it.\p"
	.string "Deal's a deal.$"

DinnerAtLast_Text_TentKid:
	.string "BOY: BEN? You mean BEN, BEN? Big,\n"
	.string "orange, went to SPACE?\p"
	.string "He's HERE? In HARBOURTON? And you're\n"
	.string "only telling me NOW?!$"

DinnerAtLast_Text_MarketKid:
	.string "GIRL: The man made of rocks? He's my\n"
	.string "favorite!\p"
	.string "Everybody else in the rocket got a\n"
	.string "power. BEN got ALL of the rocks.$"

DinnerAtLast_Text_FanClubKid:
	.string "LITTLE GIRL: I only like CUTE things.\p"
	.string "…\p"
	.string "LITTLE GIRL: BEN is the CUTEST. Move.$"

DinnerAtLast_Text_AlreadyGone:
	.string "…Nobody has ever left a conversation\n"
	.string "that fast.$"

DinnerAtLast_Text_TentKidWithBen:
	.string "BOY: Shhh! He's thinking. Look at him\n"
	.string "THINK!$"

DinnerAtLast_Text_MarketKidWithBen:
	.string "GIRL: I had a whole speech, and I\n"
	.string "forgot it. Just look at his ELBOWS!$"

DinnerAtLast_Text_FanClubKidWithBen:
	.string "LITTLE GIRL: I'm going to ask if I can\n"
	.string "keep him.$"

@ ------------------------------------------------------------------ part 2: JONNY
@ He waits at the top of the path down MT. MUSPEL once you have beaten EDDY.
@ VAR_TEMP_1 is 1 during the race, FLAG_NOBODY_IN_THE_WAY keeps trainers and wild POKéMON out of it
DinnerAtLast_EventScript_PlaceJonny::
	setflag FLAG_TEMP_11
	goto_if_unset FLAG_BADGE04_GET, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_11
	return

DinnerAtLast_EventScript_Jonny::
	lock
	faceplayer
	goto_if_set FLAG_DINNER_JONNY_SAID_YES, DinnerAtLast_EventScript_JonnyAfter
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	goto_if_ge VAR_TEMP_4, 11, DinnerAtLast_EventScript_JonnyAtTheBottom
	goto_if_set FLAG_DINNER_JONNY_RACED, DinnerAtLast_EventScript_JonnyFightAgain
	goto_if_set FLAG_DINNER_MET_JONNY, DinnerAtLast_EventScript_JonnyRaceAgain
	msgbox DinnerAtLast_Text_FlameOn, MSGBOX_DEFAULT
	setflag FLAG_DINNER_MET_JONNY
	msgbox DinnerAtLast_Text_RaceMe, MSGBOX_YESNO
	goto DinnerAtLast_EventScript_JonnyRaceAnswer

DinnerAtLast_EventScript_JonnyRaceAgain::
	msgbox DinnerAtLast_Text_RaceAgain, MSGBOX_YESNO
DinnerAtLast_EventScript_JonnyRaceAnswer::
	goto_if_eq VAR_RESULT, NO, DinnerAtLast_EventScript_JonnyScared
	msgbox DinnerAtLast_Text_TheRules, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_JAGGED_PASS_JONNY, Common_Movement_FaceDown
	waitmovement 0
	delay 20
	playse SE_M_FLAME_WHEEL
	setvar VAR_0x8004, TRUE
	setvar VAR_0x8005, LOCALID_JAGGED_PASS_JONNY
	special SetJonnyOnFire
	applymovement LOCALID_JAGGED_PASS_JONNY, DinnerAtLast_Movement_JonnyReady
	waitmovement 0
	playse SE_BALL
	message DinnerAtLast_Text_Three
	waitmessage
	delay 30
	playse SE_BALL
	message DinnerAtLast_Text_Two
	waitmessage
	delay 30
	playse SE_BALL
	message DinnerAtLast_Text_One
	waitmessage
	delay 30
	playse SE_M_FLAMETHROWER
	message DinnerAtLast_Text_Go
	waitmessage
	delay 15
	closemessage
	setflag FLAG_NOBODY_IN_THE_WAY
	setvar VAR_TEMP_1, 1
	savebgm MUS_ENCOUNTER_COOL
	playbgm MUS_ENCOUNTER_COOL, FALSE
	release
	@ After release, which stops every movement a script has started
	applymovement LOCALID_JAGGED_PASS_JONNY, DinnerAtLast_Movement_JonnyFlies
	end

DinnerAtLast_EventScript_JonnyScared::
	msgbox DinnerAtLast_Text_Scared, MSGBOX_DEFAULT
	release
	end

@ He lands at the bottom whether you are there or not
DinnerAtLast_EventScript_JonnyAtTheBottom::
	msgbox DinnerAtLast_Text_WantALift, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DinnerAtLast_EventScript_JonnyScared
	goto DinnerAtLast_EventScript_Lift

DinnerAtLast_EventScript_FinishLine::
	lockall
	setvar VAR_TEMP_1, 0
	clearflag FLAG_NOBODY_IN_THE_WAY
	applymovement LOCALID_PLAYER, DinnerAtLast_Movement_LookUp
	waitmovement LOCALID_PLAYER
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	call_if_eq VAR_TEMP_3, 16, DinnerAtLast_EventScript_OutOfTheHikersWay
	setvar VAR_0x8005, LOCALID_JAGGED_PASS_JONNY
	specialvar VAR_RESULT, IsJonnyAtTheBottom
	goto_if_eq VAR_RESULT, TRUE, DinnerAtLast_EventScript_JonnyWon
	@ You were faster
	playfanfare MUS_OBTAIN_BADGE
	message DinnerAtLast_Text_YouWon
	waitmessage
	waitfanfare
	closemessage
	savebgm MUS_DUMMY
	fadedefaultbgm
	waitmovement LOCALID_JAGGED_PASS_JONNY
	setobjectxy LOCALID_JAGGED_PASS_JONNY, VAR_TEMP_3, 30
	playse SE_FALL
	applymovement LOCALID_JAGGED_PASS_JONNY, DinnerAtLast_Movement_JonnyArrives
	waitmovement 0
	call DinnerAtLast_EventScript_JonnyFlameOff
	msgbox DinnerAtLast_Text_NoWay, MSGBOX_DEFAULT
	special GetPlayerAvatarBike
	call_if_ne VAR_RESULT, 0, DinnerAtLast_EventScript_ABike
	setflag FLAG_DINNER_JONNY_RACED
	msgbox DinnerAtLast_Text_NowFight, MSGBOX_DEFAULT
	goto DinnerAtLast_EventScript_JonnyBattle

@ A hiker stands above the last tile of the finish line, and JONNY wants that spot
DinnerAtLast_EventScript_OutOfTheHikersWay::
	applymovement LOCALID_PLAYER, DinnerAtLast_Movement_StepLeft
	waitmovement LOCALID_PLAYER
	setvar VAR_TEMP_3, 15
	return

DinnerAtLast_EventScript_ABike::
	msgbox DinnerAtLast_Text_ABike, MSGBOX_DEFAULT
	return

DinnerAtLast_EventScript_JonnyWon::
	savebgm MUS_DUMMY
	fadedefaultbgm
	subvar VAR_TEMP_3, 12
DinnerAtLast_EventScript_JonnyComesOver::
	applymovement LOCALID_JAGGED_PASS_JONNY, DinnerAtLast_Movement_StepRight
	waitmovement 0
	subvar VAR_TEMP_3, 1
	goto_if_ne VAR_TEMP_3, 0, DinnerAtLast_EventScript_JonnyComesOver
	applymovement LOCALID_JAGGED_PASS_JONNY, Common_Movement_FaceDown
	waitmovement 0
	call DinnerAtLast_EventScript_JonnyFlameOff
	msgbox DinnerAtLast_Text_IWon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DinnerAtLast_EventScript_JonnyGloats
	goto DinnerAtLast_EventScript_Lift

DinnerAtLast_EventScript_JonnyGloats::
	msgbox DinnerAtLast_Text_FindMe, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

DinnerAtLast_EventScript_JonnyFlameOff::
	playse SE_M_EMBER
	setvar VAR_0x8004, FALSE
	setvar VAR_0x8005, LOCALID_JAGGED_PASS_JONNY
	special SetJonnyOnFire
	delay 20
	return

@ Nobody can climb back up there on foot
DinnerAtLast_EventScript_Lift::
	msgbox DinnerAtLast_Text_HoldOn, MSGBOX_DEFAULT
	closemessage
	playse SE_M_FLAMETHROWER
	setvar VAR_0x8004, TRUE
	setvar VAR_0x8005, LOCALID_JAGGED_PASS_JONNY
	special SetJonnyOnFire
	delay 30
	playse SE_M_FLY
	warpsilent MAP_JAGGED_PASS, 15, 8
	waitstate
	releaseall
	end

DinnerAtLast_EventScript_JonnyFightAgain::
	@ Beaten already, but there was no room for the present
	goto_if_defeated TRAINER_JONNY, DinnerAtLast_EventScript_JonnyGift
	msgbox DinnerAtLast_Text_FightAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DinnerAtLast_EventScript_JonnyScared
DinnerAtLast_EventScript_JonnyBattle::
	closemessage
	cleartrainerflag TRAINER_JONNY
	trainerbattle_no_intro TRAINER_JONNY, DinnerAtLast_Text_JonnyDefeat
	msgbox DinnerAtLast_Text_JonnyLost, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox DinnerAtLast_Text_MissedDinner, MSGBOX_DEFAULT
	goto DinnerAtLast_EventScript_JonnyGift

DinnerAtLast_EventScript_JonnyGift::
	msgbox DinnerAtLast_Text_ThisOne, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHARMANDER
	givemon SPECIES_CHARMANDER, 20, ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, DinnerAtLast_EventScript_JonnyNoRoom
	call DinnerAtLast_EventScript_GotAPokemon
	setflag FLAG_DINNER_JONNY_SAID_YES
	msgbox DinnerAtLast_Text_TellHimYes, MSGBOX_DEFAULT
	call DinnerAtLast_EventScript_IsThatEverybody
	closemessage
	releaseall
	end

DinnerAtLast_EventScript_JonnyNoRoom::
	msgbox DinnerAtLast_Text_JonnyNoRoom, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

DinnerAtLast_EventScript_JonnyAfter::
	msgbox DinnerAtLast_Text_JonnyAfter, MSGBOX_DEFAULT
	call_if_set FLAG_DINNER_DONE, DinnerAtLast_EventScript_WhyAFive
	release
	end

DinnerAtLast_EventScript_WhyAFive::
	msgbox DinnerAtLast_Text_WhyAFive, MSGBOX_DEFAULT
	return

DinnerAtLast_Movement_JonnyReady:
	jump_in_place_down
	jump_in_place_down
	step_end

@ Down the mountain in his own way: he can't pass a hiker or a ledge without showing off
DinnerAtLast_Movement_JonnyFlies:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	jump_in_place_down
	jump_in_place_down
	emote_heart
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_right
	walk_faster_right
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	jump_in_place_up
	emote_heart
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	jump_in_place_down
	jump_in_place_down
	emote_heart
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	face_right
	step_end

DinnerAtLast_Movement_JonnyArrives:
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	walk_faster_down
	jump_in_place_down
	step_end

DinnerAtLast_Movement_LookUp:
	walk_in_place_faster_up
	step_end

DinnerAtLast_Movement_StepLeft:
	walk_left
	walk_in_place_faster_up
	step_end

DinnerAtLast_Movement_StepRight:
	walk_right
	step_end

DinnerAtLast_Text_FlameOn:
	.string "???: Hey! You're the kid with the blue\n"
	.string "suit guy! I'm JONNY!\p"
	.string "JONNY: I went up in the same rocket.\n"
	.string "He got stretchy. I got THIS.\p"
	.string "Watch my hand. Wait for it…\p"
	.string "Fwoosh! See? Ladies love it.\n"
	.string "Hikers, not so much.$"

DinnerAtLast_Text_RaceMe:
	.string "JONNY: You want something. Everybody\n"
	.string "who climbs up here wants something.\p"
	.string "Beat me to the bottom, and I'll listen.\n"
	.string "Deal?$"

DinnerAtLast_Text_RaceAgain:
	.string "JONNY: You're back! Same deal. First\n"
	.string "one to the bottom. Ready?$"

DinnerAtLast_Text_TheRules:
	.string "JONNY: No rules! Hop the ledges, dodge\n"
	.string "the hikers, try to keep up.\p"
	.string "I'll even stop and pose, so you get a\n"
	.string "good look at me. FLAME ON!$"

DinnerAtLast_Text_Three:
	.string "JONNY: Three…$"

DinnerAtLast_Text_Two:
	.string "JONNY: Two…$"

DinnerAtLast_Text_One:
	.string "JONNY: One…$"

DinnerAtLast_Text_Go:
	.string "JONNY: GO!$"

DinnerAtLast_Text_Scared:
	.string "JONNY: Too hot for you? I get that a\n"
	.string "lot.$"

DinnerAtLast_Text_YouWon:
	.string "{PLAYER} won the race!$"

DinnerAtLast_Text_NoWay:
	.string "JONNY: No. No way. I only stopped to\n"
	.string "wave at somebody!\p"
	.string "…Okay, twice. I waved twice.$"

DinnerAtLast_Text_ABike:
	.string "JONNY: And is that a BIKE?!\p"
	.string "…I was flying. I guess we're even.$"

DinnerAtLast_Text_NowFight:
	.string "JONNY: Fine, you're fast. But are you\n"
	.string "any good? One battle. Come on!$"

DinnerAtLast_Text_IWon:
	.string "JONNY: Oh, there you are! I had time to\n"
	.string "do my hair.\p"
	.string "It's on fire. I had to do it four times.\p"
	.string "Want to go again?$"

DinnerAtLast_Text_FindMe:
	.string "JONNY: I'll be up top. Bring water.$"

DinnerAtLast_Text_WantALift:
	.string "JONNY: The race starts at the TOP.\n"
	.string "Want a lift?$"

DinnerAtLast_Text_HoldOn:
	.string "JONNY: Hold on to my belt. NOT the\n"
	.string "hot part!$"

DinnerAtLast_Text_FightAgain:
	.string "JONNY: You already won the race. You\n"
	.string "still owe me a battle! Now?$"

DinnerAtLast_Text_JonnyDefeat:
	.string "JONNY: And… flame off.$"

DinnerAtLast_Text_JonnyLost:
	.string "JONNY: Ha! You're all right, kid.\p"
	.string "So what does RICHARDS want? Did he send\n"
	.string "you to say sorry for him?\p"
	.string "He wants to have DINNER?$"

DinnerAtLast_Text_MissedDinner:
	.string "JONNY: You know what I said before we\n"
	.string "took off? “Back in time for dinner!”\p"
	.string "It was MY joke. RICHARDS even wrote it\n"
	.string "on the photo.\p"
	.string "I make a lot of jokes, so nobody asks\n"
	.string "how I'm doing.$"

DinnerAtLast_Text_ThisOne:
	.string "JONNY: Here. This little guy keeps\n"
	.string "following me. He thinks I'm his DAD.\p"
	.string "He'll fly too, when he's big. Go and\n"
	.string "show him the world.$"

DinnerAtLast_Text_TellHimYes:
	.string "JONNY: Tell RICHARDS I'm in. If he\n"
	.string "cooks, I'm bringing pizza.\p"
	.string "My sister? SUSAN's up in ALPENWALD.\n"
	.string "Good luck SEEING her!$"

DinnerAtLast_Text_JonnyNoRoom:
	.string "JONNY: You've got no room for him!\n"
	.string "Clear some space and come see me.$"

DinnerAtLast_Text_WhyAFive:
	.string "JONNY: Oh, the 5? That's how many of us\n"
	.string "there are.\p"
	.string "You haven't met FRANKLIN? He's in the\n"
	.string "lab. Don't let him near your fingers.$"

DinnerAtLast_Text_JonnyAfter:
	.string "JONNY: How's the little guy? Is he on\n"
	.string "fire yet? His tail doesn't count.$"

@ ------------------------------------------------------------------ part 3: SUSAN
@ She is invisible. Her footprints (src/crew_trail.c) lead to where she stands
DinnerAtLast_EventScript_PlaceSusan::
	callnative PlaceSusan
	goto_if_unset FLAG_DINNER_SUSAN_SAID_YES, Common_EventScript_NopReturn
	setobjectmovementtype LOCALID_FORTREE_SUSAN, MOVEMENT_TYPE_FACE_DOWN
	return

DinnerAtLast_EventScript_SusansTrail::
	goto_if_set FLAG_DINNER_SUSAN_SAID_YES, Common_EventScript_NopReturn
	callnative LeaveSusansTrail
	return

DinnerAtLast_EventScript_Susan::
	lockall
	goto_if_set FLAG_DINNER_SUSAN_SAID_YES, DinnerAtLast_EventScript_SusanAfter
	goto_if_set FLAG_DINNER_SUSAN_FOUND_3, DinnerAtLast_EventScript_SusanGivesUp
	goto_if_set FLAG_DINNER_SUSAN_FOUND_2, DinnerAtLast_EventScript_SusanThirdTime
	goto_if_set FLAG_DINNER_SUSAN_FOUND_1, DinnerAtLast_EventScript_SusanSecondTime
	playse SE_WALL_HIT
	msgbox DinnerAtLast_Text_ThatWasMyEye, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DINNER_SUSAN_FOUND_1
	applymovement LOCALID_FORTREE_GAMEBOY_KID, DinnerAtLast_Movement_GetsPushed
	callnative SusanRuns
	waitstate
	waitmovement 0
	msgbox DinnerAtLast_Text_IWasWinning, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

DinnerAtLast_EventScript_SusanSecondTime::
	playse SE_WALL_HIT
	msgbox DinnerAtLast_Text_NotPlayingTag, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DINNER_SUSAN_FOUND_2
	applymovement LOCALID_FORTREE_BOY, DinnerAtLast_Movement_FeelsTheBridge
	callnative SusanRuns
	waitstate
	waitmovement 0
	releaseall
	end

DinnerAtLast_EventScript_SusanThirdTime::
	playse SE_WALL_HIT
	msgbox DinnerAtLast_Text_JonnyToldYou, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DINNER_SUSAN_FOUND_3
	callnative SusanRuns
	waitstate
	releaseall
	end

DinnerAtLast_EventScript_SusanGivesUp::
	msgbox DinnerAtLast_Text_OutOfBreath, MSGBOX_DEFAULT
	closemessage
	playse SE_M_MORNING_SUN
	applymovement LOCALID_FORTREE_SUSAN, DinnerAtLast_Movement_SusanAppears
	waitmovement 0
	callnative CleanUpSusansTrail
	applymovement LOCALID_FORTREE_SUSAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox DinnerAtLast_Text_ImSusan, MSGBOX_DEFAULT
	msgbox DinnerAtLast_Text_NobodyLooked, MSGBOX_DEFAULT
	msgbox DinnerAtLast_Text_TakeTheVeil, MSGBOX_DEFAULT
	giveitem ITEM_VANISHING_VEIL
	msgbox DinnerAtLast_Text_HowItWorks, MSGBOX_DEFAULT
	setflag FLAG_DINNER_SUSAN_SAID_YES
	setobjectmovementtype LOCALID_FORTREE_SUSAN, MOVEMENT_TYPE_FACE_DOWN
	msgbox DinnerAtLast_Text_TellHimSeven, MSGBOX_DEFAULT
	call DinnerAtLast_EventScript_IsThatEverybody
	closemessage
	releaseall
	end

DinnerAtLast_EventScript_SusanAfter::
	applymovement LOCALID_FORTREE_SUSAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox DinnerAtLast_Text_SusanAfter, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ After each of the three says yes
DinnerAtLast_EventScript_IsThatEverybody::
	goto_if_unset FLAG_DINNER_BEN_SAID_YES, Common_EventScript_NopReturn
	goto_if_unset FLAG_DINNER_JONNY_SAID_YES, Common_EventScript_NopReturn
	goto_if_unset FLAG_DINNER_SUSAN_SAID_YES, Common_EventScript_NopReturn
	playfanfare MUS_OBTAIN_ITEM
	message DinnerAtLast_Text_ThatsEverybody
	waitmessage
	waitfanfare
	return

@ What people in ALPENWALD say while she is running around
DinnerAtLast_EventScript_AlpenwaldOldMan::
	msgbox DinnerAtLast_Text_ExcuseMe, MSGBOX_NPC
	end

DinnerAtLast_EventScript_AlpenwaldGameboyKid::
	msgbox DinnerAtLast_Text_NobodyPushedMe, MSGBOX_NPC
	end

DinnerAtLast_EventScript_AlpenwaldBoy::
	msgbox DinnerAtLast_Text_TheBridgeBounced, MSGBOX_NPC
	end

DinnerAtLast_EventScript_AlpenwaldGirl::
	msgbox DinnerAtLast_Text_FootprintsUnderTheBridge, MSGBOX_NPC
	end

DinnerAtLast_Movement_GetsPushed:
	delay_16
	delay_8
	jump_in_place_down
	emote_exclamation_mark
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_right
	delay_16
	face_down
	step_end

DinnerAtLast_Movement_FeelsTheBridge:
	delay_16
	delay_16
	delay_16
	jump_in_place_right
	emote_question_mark
	step_end

DinnerAtLast_Movement_SusanAppears:
	face_player
	set_visible
	delay_2
	set_invisible
	delay_16
	set_visible
	delay_4
	set_invisible
	delay_8
	set_visible
	delay_8
	set_invisible
	delay_4
	set_visible
	delay_16
	set_invisible
	delay_2
	set_visible
	delay_16
	step_end

DinnerAtLast_Text_ThatWasMyEye:
	.string "There's nobody here.\p"
	.string "You poke the nobody.\p"
	.string "???: OW! That was my EYE!\p"
	.string "How did you find me? I'm INVISIBLE!\p"
	.string "…The footprints. Nine years, and I\n"
	.string "ALWAYS forget the footprints.\p"
	.string "You saw nothing. Goodbye!$"

DinnerAtLast_Text_IWasWinning:
	.string "GAMER: HEY! Who pushed me?!\n"
	.string "I was WINNING!$"

DinnerAtLast_Text_NotPlayingTag:
	.string "???: Eep! You again?\p"
	.string "I'm not playing tag with you. I'm a\n"
	.string "grown woman, and I'm very busy.\p"
	.string "…With standing here. How are you with\n"
	.string "ladders?$"

DinnerAtLast_Text_JonnyToldYou:
	.string "???: Oh, come ON.\p"
	.string "It was JONNY, wasn't it? “Good luck\n"
	.string "SEEING her!” He's told that joke for\l"
	.string "nine years.\p"
	.string "Did he set himself on fire? He did,\n"
	.string "didn't he. I'm leaving!$"

DinnerAtLast_Text_OutOfBreath:
	.string "The nobody is out of breath.\p"
	.string "???: Okay… okay! You win.\p"
	.string "You're as stubborn as RICHARDS.\n"
	.string "Hold on. I haven't done this in a\l"
	.string "while.$"

DinnerAtLast_Text_ImSusan:
	.string "SUSAN: There. I'm SUSAN.\n"
	.string "Is my hair okay? I can't check.\p"
	.string "He sent you about the dinner, right?\n"
	.string "I SET that table. I ironed napkins.\p"
	.string "Then we came home on four stretchers,\n"
	.string "and nobody was hungry.$"

DinnerAtLast_Text_NobodyLooked:
	.string "SUSAN: People stared at BEN. They took\n"
	.string "pictures of JONNY.\p"
	.string "And RICHARDS shut the door of his lab\n"
	.string "and tried to fix us. All day. Every\l"
	.string "day.\p"
	.string "I stood right next to him once for an\n"
	.string "hour. I wasn't even invisible.\p"
	.string "So I stopped showing up. You're the\n"
	.string "first one who came looking.$"

DinnerAtLast_Text_TakeTheVeil:
	.string "SUSAN: Here. I made this so I could\n"
	.string "sleep outside.\p"
	.string "I think I'm done hiding.$"

DinnerAtLast_Text_HowItWorks:
	.string "SUSAN: Wear it, and wild POKéMON walk\n"
	.string "right past you. Take it off when you\l"
	.string "want them back.\p"
	.string "It does nothing about footprints.$"

DinnerAtLast_Text_TellHimSeven:
	.string "SUSAN: Tell RICHARDS I'll come.\n"
	.string "Dinner is at SEVEN.\p"
	.string "If he's late, I'll disappear. And I'm\n"
	.string "extremely good at it.$"

DinnerAtLast_Text_SusanAfter:
	.string "SUSAN: A man just said good morning to\n"
	.string "me. I almost fell over.$"

DinnerAtLast_Text_ThatsEverybody:
	.string "BEN, JONNY and SUSAN all said yes!\n"
	.string "DR. RICHARDS should hear about this!$"

DinnerAtLast_Text_ExcuseMe:
	.string "Somebody just told me “Excuse me!”\n"
	.string "Very polite. Very not there.\p"
	.string "But look at the ground, will you?\n"
	.string "Those are FOOTPRINTS!$"

DinnerAtLast_Text_NobodyPushedMe:
	.string "Nobody pushed me! I mean it! I turned\n"
	.string "around, and it was NOBODY!$"

DinnerAtLast_Text_TheBridgeBounced:
	.string "The long bridge just went boing, boing,\n"
	.string "boing, all the way EAST!\p"
	.string "And there was nobody on it!$"

DinnerAtLast_Text_FootprintsUnderTheBridge:
	.string "Footprints! They went right past me,\n"
	.string "under the bridge and up the hill!\p"
	.string "One of them said “sorry.”$"

@ ------------------------------------------------------------------ the finale. The dinner itself is in data/maps/Lab_Dinner
@ Called first when you talk to DR. RICHARDS in his lab
DinnerAtLast_EventScript_TryDinner::
	goto_if_set FLAG_DINNER_DONE, Common_EventScript_NopReturn
	goto_if_unset FLAG_DINNER_BEN_SAID_YES, Common_EventScript_NopReturn
	goto_if_unset FLAG_DINNER_JONNY_SAID_YES, Common_EventScript_NopReturn
	goto_if_unset FLAG_DINNER_SUSAN_SAID_YES, Common_EventScript_NopReturn
	msgbox DinnerAtLast_Text_AllThree, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	delay 50
	msgbox DinnerAtLast_Text_WhatTimeIsIt, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 4
	fadescreen FADE_TO_BLACK
	warpsilent MAP_LAB_DINNER, 7, 10
	waitstate
	end

DinnerAtLast_EventScript_TheNewPhoto::
	msgbox DinnerAtLast_Text_TheNewPhoto, MSGBOX_DEFAULT
	return

DinnerAtLast_Text_AllThree:
	.string "DR. RICHARDS: You saw BEN? He's well?\n"
	.string "And JONNY? And…\p"
	.string "You found SUSAN? How did you… Never\n"
	.string "mind. How IS she?\p"
	.string "They want to have DINNER?\p"
	.string "All of them? With ME?$"

DinnerAtLast_Text_WhatTimeIsIt:
	.string "DR. RICHARDS: Wait. When? At SEVEN?\n"
	.string "What time is it now?\p"
	.string "…Ten to SEVEN.\p"
	.string "I can weigh a star, {PLAYER}. I have\n"
	.string "never once cooked rice.$"

DinnerAtLast_Text_TheNewPhoto:
	.string "Next to it is a new one. Five people\n"
	.string "around a table, and too much pizza.\p"
	.string "On the back, someone wrote: “Nine years\n"
	.string "late.”$"

@ ------------------------------------------------------------------ the fifth one. He can't do anything
DinnerAtLast_EventScript_PlaceFranklin::
	clearflag FLAG_TEMP_1C
	return

DinnerAtLast_EventScript_Franklin::
	lock
	goto_if_unset FLAG_MET_FRANKLIN, DinnerAtLast_EventScript_MeetFranklin
	random 5
	switch VAR_RESULT
	case 0, DinnerAtLast_EventScript_FranklinFinger
	case 1, DinnerAtLast_EventScript_FranklinBall
	case 2, DinnerAtLast_EventScript_FranklinSleeps
	case 3, DinnerAtLast_EventScript_FranklinShoe
	msgbox DinnerAtLast_Text_FranklinBa, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_MeetFranklin::
	msgbox DinnerAtLast_Text_ABaby, MSGBOX_DEFAULT
	setflag FLAG_MET_FRANKLIN
	goto_if_set FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH, DinnerAtLast_EventScript_FranklinBa
	msgbox DinnerAtLast_Text_ThatsFranklin, MSGBOX_DEFAULT
DinnerAtLast_EventScript_FranklinBa::
	msgbox DinnerAtLast_Text_FranklinBa, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_FranklinFinger::
	msgbox DinnerAtLast_Text_FranklinFinger, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_FranklinBall::
	msgbox DinnerAtLast_Text_FranklinBall, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_FranklinSleeps::
	msgbox DinnerAtLast_Text_FranklinSleeps, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_EventScript_FranklinShoe::
	msgbox DinnerAtLast_Text_FranklinShoe, MSGBOX_DEFAULT
	release
	end

DinnerAtLast_Text_ABaby:
	.string "It's a baby in a tiny blue suit.\p"
	.string "There's a note pinned to him. “Back at\n"
	.string "six. He bites. Love, SUSAN.”$"

DinnerAtLast_Text_ThatsFranklin:
	.string "DR. RICHARDS: That's FRANKLIN. He's\n"
	.string "number five.\p"
	.string "He can't do anything yet. I've checked\n"
	.string "twice.\p"
	.string "He's my favorite person in this whole\n"
	.string "building.$"

DinnerAtLast_Text_FranklinBa:
	.string "FRANKLIN: Ba.$"

DinnerAtLast_Text_FranklinFinger:
	.string "FRANKLIN holds on to your finger.\p"
	.string "He won't give it back.$"

DinnerAtLast_Text_FranklinBall:
	.string "FRANKLIN looks at your POKéBALL.\p"
	.string "He puts it in his mouth. It doesn't fit.\n"
	.string "He doesn't mind.$"

DinnerAtLast_Text_FranklinSleeps:
	.string "FRANKLIN fell asleep sitting up.\p"
	.string "You know better than to move.$"

DinnerAtLast_Text_FranklinShoe:
	.string "FRANKLIN is only wearing one shoe.\p"
	.string "He has had it with the other one.$"
