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
