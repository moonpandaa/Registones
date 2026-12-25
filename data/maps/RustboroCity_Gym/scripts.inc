RustboroCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_Gym_OnTransition
	.byte 0

@ Registones: MASTERS copies everybody. Until you talk to him, the one at the end of the hall looks exactly like you.
RustboroCity_Gym_OnTransition:
	call RustboroCity_Gym_EventScript_WhoStandsThere
	end

RustboroCity_Gym_EventScript_WhoStandsThere:
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MASTERS
	goto_if_set FLAG_DEFEATED_RUSTBORO_GYM, Common_EventScript_NopReturn
	goto_if_set FLAG_MASTERS_UNMASKED, Common_EventScript_NopReturn
	special DressUpAsPlayer
	return

RustboroCity_Gym_EventScript_Copycat:
	lockall
	msgbox RustboroCity_Gym_Text_CopycatYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_QuestionMark
	waitmovement 0
	msgbox RustboroCity_Gym_Text_CopycatTrick, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_M_DOUBLE_TEAM
	applymovement LOCALID_EXPO_GYM_MASTERS, RustboroCity_Gym_Movement_Spin
	waitmovement 0
	setvar VAR_0x8004, LOCALID_EXPO_GYM_MASTERS
	setvar VAR_0x8005, OBJ_EVENT_GFX_MASTERS
	special TakeOffDisguise
	playse SE_M_REFLECT
	applymovement LOCALID_EXPO_GYM_MASTERS, RustboroCity_Gym_Movement_LastSpin
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	setflag FLAG_MASTERS_UNMASKED
	delay 24
	return

RustboroCity_Gym_Movement_Spin:
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	face_left
	delay_2
	face_up
	delay_2
	face_right
	delay_2
	face_down
	delay_2
	face_left
	delay_1
	face_up
	step_end

RustboroCity_Gym_Movement_LastSpin:
	face_right
	delay_2
	face_down
	jump_in_place_down
	step_end

RustboroCity_Gym_Text_CopycatYou:
	.string "???: Hey. I'm {PLAYER}.$"

RustboroCity_Gym_Text_CopycatTrick:
	.string "???: That's how you stand. That's how\n"
	.string "you blink, too.\p"
	.string "It took me about four seconds.$"


RustboroCity_Gym_EventScript_Roxanne::
	goto_if_ge VAR_POST_GAME_STATE, 22, Arena_EventScript_MastersAfter
RustboroCity_Gym_EventScript_RoxanneBefore::
	goto_if_defeated TRAINER_ROXANNE_1, RustboroCity_Gym_EventScript_RoxanneBattle
	call_if_unset FLAG_MASTERS_UNMASKED, RustboroCity_Gym_EventScript_Copycat
	@ Registones gym rule: you can only use as many Pokémon as the leader has.
	goto_if_defeated TRAINER_ROXANNE_1, RustboroCity_Gym_EventScript_RoxanneBattle
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_le VAR_RESULT, 3, RustboroCity_Gym_EventScript_RoxanneBattle
	lock
	faceplayer
	msgbox RustboroCity_Gym_Text_RoxanneIntro, MSGBOX_DEFAULT
	msgbox RustboroCity_Gym_Text_GymRule, MSGBOX_DEFAULT
	closemessage
	bringxpicky BXPY_BATTLE_SINGLE, 6, 3, TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxanneDefeat
	goto RustboroCity_Gym_EventScript_RoxanneDefeated

RustboroCity_Gym_EventScript_RoxanneBattle::
	trainerbattle_single TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxanneIntro, RustboroCity_Gym_Text_RoxanneDefeat, RustboroCity_Gym_EventScript_RoxanneDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Gym_EventScript_RoxanneRematch
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, RustboroCity_Gym_EventScript_GiveRockTomb
	msgbox RustboroCity_Gym_Text_RoxannePostBattle, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneDefeated::
	additem ITEM_MASTERS_MASK
	message RustboroCity_Gym_Text_ReceivedStoneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox RustboroCity_Gym_Text_ExplainMastersMask, MSGBOX_DEFAULT
	msgbox RustboroCity_Gym_Text_StoneBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	goto RustboroCity_Gym_EventScript_GiveRockTomb
	end

RustboroCity_Gym_EventScript_GiveRockTomb::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox RustboroCity_Gym_Text_ExplainRockTomb, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneRematch::
	trainerbattle_rematch_double TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxannePreRematch, RustboroCity_Gym_Text_RoxanneRematchDefeat, RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons
	msgbox RustboroCity_Gym_Text_RoxannePostRematch, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Josh::
	trainerbattle_single TRAINER_JOSH, RustboroCity_Gym_Text_JoshIntro, RustboroCity_Gym_Text_JoshDefeat
	msgbox RustboroCity_Gym_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Tommy::
	trainerbattle_single TRAINER_TOMMY, RustboroCity_Gym_Text_TommyIntro, RustboroCity_Gym_Text_TommyDefeat
	msgbox RustboroCity_Gym_Text_TommyPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Marc::
	trainerbattle_single TRAINER_MARC, RustboroCity_Gym_Text_MarcIntro, RustboroCity_Gym_Text_MarcDefeat
	msgbox RustboroCity_Gym_Text_MarcPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_RUSTBORO_GYM, RustboroCity_Gym_EventScript_GymGuidePostVictory
	msgbox RustboroCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_GymGuidePostVictory::
	msgbox RustboroCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_GymStatueCertified::
	msgbox RustboroCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_GymStatue::
	msgbox RustboroCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_RegisterRoxanne::
	lockall
	pokenavcall RustboroCity_Gym_Text_RoxanneRegisterCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Gym_Text_RegisteredRoxanne, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_ROXANNE_MATCH_CALL
	clearflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	releaseall
	end

RustboroCity_Gym_Text_GymGuideAdvice:
	.string "Psst. You. You're here for MASTERS,\n"
	.string "aren't you?\p"
	.string "He's NUMBER 8 on the BLACKLIST. He was\n"
	.string "NUMBER 9 until he copied NUMBER 8.\p"
	.string "He uses NORMAL-type POKéMON that hit\n"
	.string "you with your own moves.\p"
	.string "FIGHTING-type moves hurt him. And don't\n"
	.string "use the same trick twice. He takes\l"
	.string "notes.\p"
	.string "Come see me afterwards, if you can\n"
	.string "still walk.$"

RustboroCity_Gym_Text_GymGuidePostVictory:
	.string "You beat him? You BEAT him?!\p"
	.string "Look at your TRAINER CARD. His MASK is\n"
	.string "on it.\p"
	.string "There are eight spaces for TROPHIES on\n"
	.string "that card. That's not a coincidence.\p"
	.string "Seven names to go. They already know\n"
	.string "yours, by the way.$"

RustboroCity_Gym_Text_JoshIntro:
	.string "Don't take us MASTERS's TRAINERS\n"
	.string "lightly! I'll show you why we're better!$"

RustboroCity_Gym_Text_JoshDefeat:
	.string "You were too good for me…$"

RustboroCity_Gym_Text_JoshPostBattle:
	.string "MASTERS watched our whole battle.\n"
	.string "He's probably copying you already.$"

RustboroCity_Gym_Text_TommyIntro:
	.string "If you can't beat me, you won't stand\n"
	.string "a chance against MASTERS!$"

RustboroCity_Gym_Text_TommyDefeat:
	.string "Wow! You've got some potential!$"

RustboroCity_Gym_Text_TommyPostBattle:
	.string "MASTERS is stronger than me by\n"
	.string "several times.\p"
	.string "You'd better be on your guard!$"

RustboroCity_Gym_Text_MarcIntro:
	.string "MASTERS taught me everything!\n"
	.string "Well, he copied it from someone first.$"

RustboroCity_Gym_Text_MarcDefeat:
	.string "Oh, man oh man!\n"
	.string "Our challenger is one feisty customer!$"

RustboroCity_Gym_Text_MarcPostBattle:
	.string "Nobody knows where MASTERS learned\n"
	.string "to fight. Maybe from everyone.$"

RustboroCity_Gym_Text_RoxanneIntro:
	.string "MASTERS: So you're the new challenger.\p"
	.string "I'm MASTERS. I've studied every\n"
	.string "TRAINER who ever walked in here.\p"
	.string "Every move they made, I learned.\n"
	.string "Every trick, I copied.\p"
	.string "Go ahead. Show me how you fight…\n"
	.string "so I can fight just like you.$"

RustboroCity_Gym_Text_RoxanneDefeat:
	.string "Huh…\n"
	.string "You changed it up on me.\p"
	.string "Can't copy what you can't predict.\n"
	.string "Fine. You earned this.\p"
	.string "Take it. Wear it well.$"

RustboroCity_Gym_Text_ReceivedStoneBadge:
	.string "{PLAYER} won the TROPHY of MASTERS,\n"
	.string "MASTERS's MASK!$"

RustboroCity_Gym_Text_StoneBadgeInfoTakeThis:
	.string "MASTERS: It goes on your TRAINER CARD,\n"
	.string "too. People look at those.\p"
	.string "And the more TROPHIES you have, the\n"
	.string "stronger the POKéMON that will listen\l"
	.string "to you.\p"
	.string "Take this with you as well.$"

RustboroCity_Gym_Text_ExplainRockTomb:
	.string "MASTERS: That TECHNICAL MACHINE, TM39,\n"
	.string "contains ROCK TOMB.\p"
	.string "It not only inflicts damage by dropping\n"
	.string "rocks, it also lowers SPEED.\p"
	.string "TMs never run out, so teach it\n"
	.string "to as many POKéMON as you like.$"

RustboroCity_Gym_Text_RoxannePostBattle:
	.string "MASTERS: I'll be studying that fight for\n"
	.string "a long time.\p"
	.string "Next time we meet, I'll know\n"
	.string "all your moves. Count on it.$"

RustboroCity_Gym_Text_GymStatue:
	.string "MASTERS's HIDEOUT$"

RustboroCity_Gym_Text_GymStatueCertified:
	.string "MASTERS's HIDEOUT\p"
	.string "MASTERS'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

RustboroCity_Gym_Text_RoxanneRegisterCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "MASTERS: It's MASTERS. Don't ask how I\n"
	.string "got this number. I copied it.\p"
	.string "ERIK says you're next on his list.\n"
	.string "He keeps a list of people on a list.\p"
	.string "I've watched our fight 40 times now.\n"
	.string "You blink before you switch. Fix that.\p"
	.string "When the hideout is ready for round\n"
	.string "two, I'll call. Bring something new.\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

RustboroCity_Gym_Text_RegisteredRoxanne:
	.string "Registered LEADER MASTERS in the\n"
	.string "POKéNAV.$"

RustboroCity_Gym_Text_RoxannePreRematch:
	.string "MASTERS: I practiced against you every\n"
	.string "night. Well, against me being you.\p"
	.string "I won 212 times. You won 9.\p"
	.string "Let's see which one of us walked in\n"
	.string "today.$"

RustboroCity_Gym_Text_RoxanneRematchDefeat:
	.string "That one…\n"
	.string "That one wasn't in my notes.$"

RustboroCity_Gym_Text_RoxannePostRematch:
	.string "MASTERS: You never fight the same way\n"
	.string "twice. Do you know how rude that is?\p"
	.string "Come back when I've got a clean\n"
	.string "notebook.$"

RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons:
	.string "MASTERS: I practiced against you every\n"
	.string "night. Well, against me being you.\p"
	.string "I won 212 times. You won 9.\p"
	.string "But this is a double battle, and you\n"
	.string "have one POKéMON that can fight.\p"
	.string "Bring two. I already copied one.$"

RustboroCity_Gym_Text_ExplainMastersMask:
	.string "MASTERS: Everybody on the BLACKLIST has\n"
	.string "a TROPHY. Beat us and it's yours.\p"
	.string "That's my MASK. A POKéMON that holds it\n"
	.string "hits its target 20% more often.\p"
	.string "Copied that trick from a sniper.$"

RustboroCity_Gym_Text_GymRule:
	.string "MASTERS: House rule. I've got THREE\n"
	.string "POKéMON, so you get THREE too.\p"
	.string "Pick the three you trust most.$"
