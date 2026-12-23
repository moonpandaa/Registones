@ Registones: act 3, the Pit. Made by scripts/post/victor/install_c.py (words in words.py)
@ TEMP_11 to 14 who is in the ring, 15 to 18 who is in the cell, 19 MACHOLK, 1A the red TYRANTRUM, 1B DR. BRUSE. VAR_TEMP_4 1 = you wake up, 2 = somebody new is here
ThePit_EventScript_SetUp::
	setflag FLAG_TEMP_HIDE_FOLLOWER
	setflag FLAG_TEMP_11
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	setflag FLAG_TEMP_16
	setflag FLAG_TEMP_17
	setflag FLAG_TEMP_18
	setflag FLAG_TEMP_19
	setflag FLAG_TEMP_1A
	setflag FLAG_TEMP_1B
	clearflag FLAG_SYS_POKEMON_GET
	goto_if_eq VAR_THE_PIT, 0, ThePit_EventScript_SetUpWake
	call_if_ge VAR_THE_PIT, 2, ThePit_EventScript_Has1
	call_if_ge VAR_THE_PIT, 3, ThePit_EventScript_Has2
	call_if_ge VAR_THE_PIT, 4, ThePit_EventScript_Has3
	call_if_ge VAR_THE_PIT, 5, ThePit_EventScript_Has4
	goto_if_unset FLAG_PIT_NEWS, Common_EventScript_NopReturn
	setvar VAR_TEMP_4, 2
	return

ThePit_EventScript_SetUpWake::
	setvar VAR_TEMP_4, 1
	return

ThePit_EventScript_Has1::
	clearflag FLAG_TEMP_15
	return

ThePit_EventScript_Has2::
	clearflag FLAG_TEMP_16
	return

ThePit_EventScript_Has3::
	clearflag FLAG_TEMP_17
	return

ThePit_EventScript_Has4::
	clearflag FLAG_TEMP_18
	return

ThePit_EventScript_Facing::
	map_script_2 VAR_TEMP_4, 1, ThePit_EventScript_FaceRight
	map_script_2 VAR_TEMP_4, 2, ThePit_EventScript_FaceRight
	map_script_2 VAR_TEMP_4, 0, ThePit_EventScript_FaceRight
	.2byte 0

ThePit_EventScript_FaceRight::
	turnobject LOCALID_PLAYER, DIR_EAST
	end

ThePit_EventScript_OnFrame::
	map_script_2 VAR_TEMP_4, 1, ThePit_EventScript_Wake
	map_script_2 VAR_TEMP_4, 2, ThePit_EventScript_News
	.2byte 0

ThePit_EventScript_Wake::
	lockall
	setvar VAR_TEMP_4, 0
	delay 50
	msgbox ThePit_Text_Black, MSGBOX_DEFAULT
	msgbox ThePit_Text_Wake, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox ThePit_Text_Where, MSGBOX_DEFAULT
	msgbox ThePit_Text_Hand, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox ThePit_Text_Why, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox ThePit_Text_James, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox ThePit_Text_Tubes, MSGBOX_DEFAULT
	msgbox ThePit_Text_Rules, MSGBOX_DEFAULT
	msgbox ThePit_Text_Lose, MSGBOX_DEFAULT
	closemessage
	delay 10
	msgbox ThePit_Text_Go, MSGBOX_DEFAULT
	closemessage
	setvar VAR_THE_PIT, 1
	releaseall
	end

ThePit_EventScript_News::
	lockall
	setvar VAR_TEMP_4, 0
	clearflag FLAG_PIT_NEWS
	delay 40
	call_if_eq VAR_THE_PIT, 2, ThePit_EventScript_News2
	call_if_eq VAR_THE_PIT, 3, ThePit_EventScript_News3
	call_if_eq VAR_THE_PIT, 4, ThePit_EventScript_News4
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_News5
	releaseall
	end

ThePit_EventScript_News2::
	msgbox ThePit_Text_N1, MSGBOX_DEFAULT
	closemessage
	msgbox ThePit_Text_J1, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_News3::
	msgbox ThePit_Text_N2, MSGBOX_DEFAULT
	closemessage
	msgbox ThePit_Text_J2, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_News4::
	msgbox ThePit_Text_N3, MSGBOX_DEFAULT
	closemessage
	msgbox ThePit_Text_J3, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_News5::
	msgbox ThePit_Text_N4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PIT_CENTURION, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PIT_CENTURION
	msgbox ThePit_Text_J4, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox ThePit_Text_J4b, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_Talk1::
	lock
	faceplayer
	msgbox ThePit_Text_T1, MSGBOX_DEFAULT
	release
	end

ThePit_EventScript_Talk2::
	lock
	faceplayer
	msgbox ThePit_Text_T2, MSGBOX_DEFAULT
	release
	end

ThePit_EventScript_Talk3::
	lock
	faceplayer
	msgbox ThePit_Text_T3, MSGBOX_DEFAULT
	release
	end

ThePit_EventScript_Talk4::
	lock
	faceplayer
	msgbox ThePit_Text_T4, MSGBOX_DEFAULT
	release
	end

ThePit_EventScript_Wade::
	lock
	faceplayer
	goto_if_ge VAR_POST_GAME_STATE, 40, Kaiser_EventScript_PitWade
	call_if_eq VAR_THE_PIT, 1, ThePit_EventScript_Now1
	call_if_eq VAR_THE_PIT, 2, ThePit_EventScript_Now2
	call_if_eq VAR_THE_PIT, 3, ThePit_EventScript_Now3
	call_if_eq VAR_THE_PIT, 4, ThePit_EventScript_Now4
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_Now5
	msgbox ThePit_Text_Go, MSGBOX_DEFAULT
	release
	end

ThePit_EventScript_Table::
	lockall
	call_if_eq VAR_THE_PIT, 1, ThePit_EventScript_Now1
	call_if_eq VAR_THE_PIT, 2, ThePit_EventScript_Now2
	call_if_eq VAR_THE_PIT, 3, ThePit_EventScript_Now3
	call_if_eq VAR_THE_PIT, 4, ThePit_EventScript_Now4
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_Now5
	releaseall
	end

ThePit_EventScript_Now1::
	msgbox ThePit_Text_Table1, MSGBOX_DEFAULT
	return

ThePit_EventScript_Now2::
	msgbox ThePit_Text_Table2, MSGBOX_DEFAULT
	return

ThePit_EventScript_Now3::
	msgbox ThePit_Text_Table3, MSGBOX_DEFAULT
	return

ThePit_EventScript_Now4::
	msgbox ThePit_Text_Table4, MSGBOX_DEFAULT
	return

ThePit_EventScript_Now5::
	msgbox ThePit_Text_Table5, MSGBOX_DEFAULT
	return

ThePit_EventScript_Tube::
	msgbox ThePit_Text_Tube, MSGBOX_SIGN
	end

ThePit_EventScript_Bunk::
	msgbox ThePit_Text_Bunk, MSGBOX_SIGN
	end

ThePit_EventScript_Days::
	msgbox ThePit_Text_Days, MSGBOX_SIGN
	end

@ ------------------------------------------------------------------ the gate: pick three, walk up, fight, give the real team back. All in one go
ThePit_EventScript_Gate::
	lockall
	msgbox ThePit_Text_Ask, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	yesnobox 20, 8
	goto_if_eq VAR_RESULT, NO, ThePit_EventScript_NotYet
	msgbox ThePit_Text_Pick, MSGBOX_DEFAULT
	closemessage
	special SavePlayerParty
	special EmptyPlayerParty
	call_if_eq VAR_THE_PIT, 1, ThePit_EventScript_Lend1
	call_if_eq VAR_THE_PIT, 2, ThePit_EventScript_Lend2
	call_if_eq VAR_THE_PIT, 3, ThePit_EventScript_Lend3
	call_if_eq VAR_THE_PIT, 4, ThePit_EventScript_Lend4
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_Lend5
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8005, 3
	special ChoosePartyForBattle
	waitstate
	lockall
	goto_if_eq VAR_RESULT, FALSE, ThePit_EventScript_PutBack
	special ReducePlayerPartyToSelectedMons
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_CountThem
	goto_if_eq VAR_TEMP_6, 1, ThePit_EventScript_OnlyOne
	call ThePit_EventScript_WalkUp
	call_if_eq VAR_THE_PIT, 1, ThePit_EventScript_Ring1
	call_if_eq VAR_THE_PIT, 2, ThePit_EventScript_Ring2
	call_if_eq VAR_THE_PIT, 3, ThePit_EventScript_Ring3
	call_if_eq VAR_THE_PIT, 4, ThePit_EventScript_Ring4
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_Ring5
	setflag FLAG_NO_WHITEOUT
	call_if_eq VAR_THE_PIT, 1, ThePit_EventScript_Fight1
	call_if_eq VAR_THE_PIT, 2, ThePit_EventScript_Fight2
	call_if_eq VAR_THE_PIT, 3, ThePit_EventScript_Fight3
	call_if_eq VAR_THE_PIT, 4, ThePit_EventScript_Fight4
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_Fight5
	clearflag FLAG_NO_WHITEOUT
	lockall
	specialvar VAR_RESULT, GetBattleOutcome
	copyvar VAR_TEMP_7, VAR_RESULT
	special LoadPlayerParty
	goto_if_ne VAR_TEMP_7, B_OUTCOME_WON, ThePit_EventScript_Lost
	goto_if_eq VAR_THE_PIT, 5, ThePit_EventScript_Free
	delay 30
	call_if_eq VAR_THE_PIT, 1, ThePit_EventScript_Won1
	call_if_eq VAR_THE_PIT, 2, ThePit_EventScript_Won2
	call_if_eq VAR_THE_PIT, 3, ThePit_EventScript_Won3
	call_if_eq VAR_THE_PIT, 4, ThePit_EventScript_Won4
	call_if_eq VAR_THE_PIT, 5, ThePit_EventScript_Won5
	addvar VAR_THE_PIT, 1
	setflag FLAG_PIT_NEWS
	fadescreen FADE_TO_BLACK
	warpsilent MAP_THE_PIT, 3, 27
	waitstate
	releaseall
	end

ThePit_EventScript_CountThem::
	setvar VAR_TEMP_6, 0
	getpartysize
	goto_if_ge VAR_RESULT, 2, Common_EventScript_NopReturn
	setvar VAR_TEMP_6, 1
	return

ThePit_EventScript_OnlyOne::
	setvar VAR_TEMP_6, 0
	special LoadPlayerParty
	msgbox ThePit_Text_Two, MSGBOX_DEFAULT
	closemessage
	goto ThePit_EventScript_StepBack

ThePit_EventScript_PutBack::
	special LoadPlayerParty
	goto ThePit_EventScript_StepBack

ThePit_EventScript_NotYet::
	closemessage
ThePit_EventScript_StepBack::
	applymovement LOCALID_PLAYER, ThePit_EventScript_M_Down
	waitmovement LOCALID_PLAYER
	releaseall
	end

ThePit_EventScript_Lost::
	fadeoutbgm 0
	fadescreen FADE_TO_BLACK
	msgbox ThePit_Text_Carry, MSGBOX_DEFAULT
	msgbox ThePit_Text_CarryW, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	warpsilent MAP_THE_PIT, 3, 27
	waitstate
	releaseall
	end

ThePit_EventScript_WalkUp::
	getplayerxy VAR_0x8006, VAR_0x8007
	call_if_eq VAR_0x8006, 6, ThePit_EventScript_Right1
	call_if_eq VAR_0x8006, 8, ThePit_EventScript_Left1
	playse SE_M_STRENGTH
	applymovement LOCALID_PLAYER, ThePit_EventScript_M_Walk
	waitmovement LOCALID_PLAYER
	return

ThePit_EventScript_Right1::
	applymovement LOCALID_PLAYER, ThePit_EventScript_M_Right1
	waitmovement LOCALID_PLAYER
	return

ThePit_EventScript_Left1::
	applymovement LOCALID_PLAYER, ThePit_EventScript_M_Left1
	waitmovement LOCALID_PLAYER
	return

ThePit_EventScript_Lend1::
	createmon 0, 0, SPECIES_QUAGSIRE, 100, item=ITEM_LEFTOVERS, nature=NATURE_RELAXED, abilityNum=2, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_EARTHQUAKE, move2=MOVE_LIQUIDATION, move3=MOVE_RECOVER, move4=MOVE_YAWN
	createmon 0, 1, SPECIES_RHYPERIOR, 100, item=ITEM_ASSAULT_VEST, nature=NATURE_ADAMANT, abilityNum=1, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_ROCK_SLIDE, move2=MOVE_EARTHQUAKE, move3=MOVE_ICE_PUNCH, move4=MOVE_HAMMER_ARM
	createmon 0, 2, SPECIES_MILOTIC, 100, item=ITEM_SITRUS_BERRY, nature=NATURE_MODEST, abilityNum=0, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_SURF, move2=MOVE_ICE_BEAM, move3=MOVE_RECOVER, move4=MOVE_MIRROR_COAT
	createmon 0, 3, SPECIES_RAICHU, 100, item=ITEM_FOCUS_SASH, nature=NATURE_TIMID, abilityNum=2, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_THUNDERBOLT, move2=MOVE_SURF, move3=MOVE_NASTY_PLOT, move4=MOVE_FAKE_OUT
	createmon 0, 4, SPECIES_AERODACTYL, 100, item=ITEM_LIFE_ORB, nature=NATURE_JOLLY, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_STONE_EDGE, move2=MOVE_DUAL_WINGBEAT, move3=MOVE_EARTHQUAKE, move4=MOVE_ICE_FANG
	createmon 0, 5, SPECIES_ALTARIA, 100, item=ITEM_LUM_BERRY, nature=NATURE_ADAMANT, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_DRAGON_DANCE, move2=MOVE_DRAGON_CLAW, move3=MOVE_EARTHQUAKE, move4=MOVE_ROOST
	return

ThePit_EventScript_Lend2::
	createmon 0, 0, SPECIES_CORVIKNIGHT, 100, item=ITEM_LEFTOVERS, nature=NATURE_IMPISH, abilityNum=2, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_BRAVE_BIRD, move2=MOVE_IRON_HEAD, move3=MOVE_ROOST, move4=MOVE_BULK_UP
	createmon 0, 1, SPECIES_STEELIX, 100, item=ITEM_SITRUS_BERRY, nature=NATURE_ADAMANT, abilityNum=1, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_EARTHQUAKE, move2=MOVE_STONE_EDGE, move3=MOVE_HEAVY_SLAM, move4=MOVE_CURSE
	createmon 0, 2, SPECIES_TALONFLAME, 100, item=ITEM_SHARP_BEAK, nature=NATURE_JOLLY, abilityNum=2, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_BRAVE_BIRD, move2=MOVE_FLARE_BLITZ, move3=MOVE_ROOST, move4=MOVE_SWORDS_DANCE
	createmon 0, 3, SPECIES_GLISCOR, 100, item=ITEM_TOXIC_ORB, nature=NATURE_JOLLY, abilityNum=2, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_EARTHQUAKE, move2=MOVE_DUAL_WINGBEAT, move3=MOVE_PROTECT, move4=MOVE_SWORDS_DANCE
	createmon 0, 4, SPECIES_CHANDELURE, 100, item=ITEM_LIFE_ORB, nature=NATURE_MODEST, abilityNum=1, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_FLAMETHROWER, move2=MOVE_SHADOW_BALL, move3=MOVE_ENERGY_BALL, move4=MOVE_CALM_MIND
	createmon 0, 5, SPECIES_MAROWAK, 100, item=ITEM_THICK_CLUB, nature=NATURE_ADAMANT, abilityNum=1, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_EARTHQUAKE, move2=MOVE_STONE_EDGE, move3=MOVE_FIRE_PUNCH, move4=MOVE_KNOCK_OFF
	return

ThePit_EventScript_Lend3::
	createmon 0, 0, SPECIES_HERACROSS, 100, item=ITEM_FLAME_ORB, nature=NATURE_JOLLY, abilityNum=1, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_FACADE, move2=MOVE_CLOSE_COMBAT, move3=MOVE_MEGAHORN, move4=MOVE_KNOCK_OFF
	createmon 0, 1, SPECIES_SYLVEON, 100, item=ITEM_LEFTOVERS, nature=NATURE_MODEST, abilityNum=2, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_HYPER_VOICE, move2=MOVE_MYSTICAL_FIRE, move3=MOVE_CALM_MIND, move4=MOVE_WISH
	createmon 0, 2, SPECIES_KINGAMBIT, 100, item=ITEM_ASSAULT_VEST, nature=NATURE_ADAMANT, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_KOWTOW_CLEAVE, move2=MOVE_IRON_HEAD, move3=MOVE_SUCKER_PUNCH, move4=MOVE_LOW_KICK
	createmon 0, 3, SPECIES_GOLISOPOD, 100, item=ITEM_SITRUS_BERRY, nature=NATURE_ADAMANT, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_FIRST_IMPRESSION, move2=MOVE_LEECH_LIFE, move3=MOVE_LIQUIDATION, move4=MOVE_AQUA_JET
	createmon 0, 4, SPECIES_BLISSEY, 100, item=ITEM_LEFTOVERS, nature=NATURE_BOLD, abilityNum=1, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_SOFT_BOILED, move2=MOVE_SEISMIC_TOSS, move3=MOVE_THUNDER_WAVE, move4=MOVE_DAZZLING_GLEAM
	createmon 0, 5, SPECIES_LUCARIO, 100, item=ITEM_LIFE_ORB, nature=NATURE_TIMID, abilityNum=1, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_AURA_SPHERE, move2=MOVE_FLASH_CANNON, move3=MOVE_DRAGON_PULSE, move4=MOVE_NASTY_PLOT
	return

ThePit_EventScript_Lend4::
	createmon 0, 0, SPECIES_SLOWBRO, 100, item=ITEM_LEFTOVERS, nature=NATURE_BOLD, abilityNum=2, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_SCALD, move2=MOVE_PSYCHIC, move3=MOVE_SLACK_OFF, move4=MOVE_THUNDER_WAVE
	createmon 0, 1, SPECIES_GYARADOS, 100, item=ITEM_LUM_BERRY, nature=NATURE_JOLLY, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_WATERFALL, move2=MOVE_DUAL_WINGBEAT, move3=MOVE_EARTHQUAKE, move4=MOVE_DRAGON_DANCE
	createmon 0, 2, SPECIES_TOGEKISS, 100, item=ITEM_SITRUS_BERRY, nature=NATURE_TIMID, abilityNum=1, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_AIR_SLASH, move2=MOVE_DAZZLING_GLEAM, move3=MOVE_ROOST, move4=MOVE_NASTY_PLOT
	createmon 0, 3, SPECIES_DUSKNOIR, 100, item=ITEM_LEFTOVERS, nature=NATURE_IMPISH, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_POLTERGEIST, move2=MOVE_EARTHQUAKE, move3=MOVE_WILL_O_WISP, move4=MOVE_PAIN_SPLIT
	createmon 0, 4, SPECIES_CROBAT, 100, item=ITEM_BLACK_SLUDGE, nature=NATURE_JOLLY, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_BRAVE_BIRD, move2=MOVE_CROSS_POISON, move3=MOVE_ROOST, move4=MOVE_TAUNT
	createmon 0, 5, SPECIES_STARMIE, 100, item=ITEM_LIFE_ORB, nature=NATURE_TIMID, abilityNum=2, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_SURF, move2=MOVE_PSYCHIC, move3=MOVE_THUNDERBOLT, move4=MOVE_RECOVER
	return

ThePit_EventScript_Lend5::
	createmon 0, 0, SPECIES_WHIMSICOTT, 100, item=ITEM_FOCUS_SASH, nature=NATURE_TIMID, abilityNum=0, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_MOONBLAST, move2=MOVE_ENERGY_BALL, move3=MOVE_TAILWIND, move4=MOVE_ENCORE
	createmon 0, 1, SPECIES_SLOWBRO, 100, item=ITEM_LEFTOVERS, nature=NATURE_BOLD, abilityNum=2, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_PSYCHIC, move2=MOVE_SCALD, move3=MOVE_SLACK_OFF, move4=MOVE_PROTECT
	createmon 0, 2, SPECIES_SYLVEON, 100, item=ITEM_SITRUS_BERRY, nature=NATURE_MODEST, abilityNum=2, hpEv=252, spAtkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_HYPER_VOICE, move2=MOVE_MOONBLAST, move3=MOVE_PROTECT, move4=MOVE_HELPING_HAND
	createmon 0, 3, SPECIES_DRAGONITE, 100, item=ITEM_ASSAULT_VEST, nature=NATURE_ADAMANT, abilityNum=2, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_DRAGON_CLAW, move2=MOVE_EXTREME_SPEED, move3=MOVE_DUAL_WINGBEAT, move4=MOVE_ICE_PUNCH
	createmon 0, 4, SPECIES_EXCADRILL, 100, item=ITEM_LIFE_ORB, nature=NATURE_JOLLY, abilityNum=2, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_IRON_HEAD, move2=MOVE_HIGH_HORSEPOWER, move3=MOVE_ROCK_SLIDE, move4=MOVE_PROTECT
	createmon 0, 5, SPECIES_CROBAT, 100, item=ITEM_BLACK_SLUDGE, nature=NATURE_JOLLY, abilityNum=0, hpEv=252, atkEv=252, speedEv=4, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_BRAVE_BIRD, move2=MOVE_POISON_FANG, move3=MOVE_TAILWIND, move4=MOVE_SUPER_FANG
	return

ThePit_EventScript_Ring1::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	delay 60
	msgbox ThePit_Text_A1, MSGBOX_DEFAULT
	msgbox ThePit_Text_A1b, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 20
	playse SE_M_STRENGTH
	clearflag FLAG_TEMP_11
	addobject LOCALID_PIT_UP_JONNY
	applymovement LOCALID_PIT_UP_JONNY, ThePit_EventScript_M_StepIn
	waitmovement LOCALID_PIT_UP_JONNY
	msgbox ThePit_Text_P1, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox ThePit_Text_P1b, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_Ring2::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	delay 60
	msgbox ThePit_Text_A2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 20
	playse SE_M_STRENGTH
	clearflag FLAG_TEMP_12
	addobject LOCALID_PIT_UP_PETER
	applymovement LOCALID_PIT_UP_PETER, ThePit_EventScript_M_StepIn
	waitmovement LOCALID_PIT_UP_PETER
	msgbox ThePit_Text_P2, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox ThePit_Text_P2b, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_Ring3::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	delay 60
	msgbox ThePit_Text_A3, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 20
	playse SE_M_STRENGTH
	clearflag FLAG_TEMP_13
	addobject LOCALID_PIT_UP_LOKI
	applymovement LOCALID_PIT_UP_LOKI, ThePit_EventScript_M_StepIn
	waitmovement LOCALID_PIT_UP_LOKI
	msgbox ThePit_Text_P3, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox ThePit_Text_P3b, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_Ring4::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	delay 60
	msgbox ThePit_Text_A4, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 20
	playse SE_M_STRENGTH
	clearflag FLAG_TEMP_14
	addobject LOCALID_PIT_UP_CENTURION
	applymovement LOCALID_PIT_UP_CENTURION, ThePit_EventScript_M_StepIn
	waitmovement LOCALID_PIT_UP_CENTURION
	msgbox ThePit_Text_P4, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox ThePit_Text_P4b, MSGBOX_DEFAULT
	closemessage
	return

ThePit_EventScript_Ring5::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	delay 60
	msgbox ThePit_Text_A5, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 20
	call Victor_EventScript_Heavy
	msgbox ThePit_Text_P5, MSGBOX_DEFAULT
	closemessage
	call Victor_EventScript_Heavy
	clearflag FLAG_TEMP_19
	clearflag FLAG_TEMP_1A
	addobject LOCALID_PIT_MACHOLK
	addobject LOCALID_PIT_DINNER
	playmoncry SPECIES_TYRANTRUM, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 30
	msgbox ThePit_Text_P5b, MSGBOX_DEFAULT
	closemessage
	delay 40
	playse SE_PC_ON
	msgbox ThePit_Text_P5c, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_MACHOLK, CRY_MODE_ROAR_1
	applymovement LOCALID_PIT_MACHOLK, ThePit_EventScript_M_Hop
	waitmovement LOCALID_PIT_MACHOLK
	waitmoncry
	return

ThePit_EventScript_Fight1::
	trainerbattle_no_intro TRAINER_PIT_JONNY, ThePit_Text_D1
	return

ThePit_EventScript_Fight2::
	trainerbattle_no_intro TRAINER_PIT_PETER, ThePit_Text_D2
	return

ThePit_EventScript_Fight3::
	trainerbattle_no_intro TRAINER_PIT_LOKI, ThePit_Text_D3
	return

ThePit_EventScript_Fight4::
	trainerbattle_no_intro TRAINER_PIT_CENTURION, ThePit_Text_D4
	return

ThePit_EventScript_Fight5::
	setwildbattle SPECIES_MACHOLK, 100, ITEM_LEFTOVERS, SPECIES_TYRANTRUM, 100, ITEM_LIFE_ORB
	createmon 1, 0, SPECIES_MACHOLK, 100, item=ITEM_LEFTOVERS, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, hpEv=252, atkEv=128, spDefEv=128, move1=MOVE_BRICK_BREAK, move2=MOVE_ROCK_SLIDE, move3=MOVE_STOMPING_TANTRUM, move4=MOVE_THUNDERCLAP
	createmon 1, 1, SPECIES_TYRANTRUM, 100, item=ITEM_LIFE_ORB, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, hpEv=4, atkEv=252, speedEv=252, move1=MOVE_DRAGON_CLAW, move2=MOVE_ROCK_SLIDE, move3=MOVE_CRUNCH, move4=MOVE_FIRE_FANG, shinyMode=SHINY_MODE_ALWAYS
	setflag WE_FLAG_NO_CATCHING
	setflag WE_FLAG_NO_RUNNING
	setvar VAR_0x8004, 3
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartSentinelBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	clearflag WE_FLAG_NO_CATCHING
	clearflag WE_FLAG_NO_RUNNING
	return

ThePit_EventScript_Won1::
	msgbox ThePit_Text_W1, MSGBOX_DEFAULT
	closemessage
	delay 20
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	msgbox ThePit_Text_C1, MSGBOX_DEFAULT
	closemessage
	delay 20
	special RemoveCameraObject
	return

ThePit_EventScript_Won2::
	msgbox ThePit_Text_W2, MSGBOX_DEFAULT
	closemessage
	delay 20
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	msgbox ThePit_Text_C2, MSGBOX_DEFAULT
	closemessage
	delay 20
	special RemoveCameraObject
	return

ThePit_EventScript_Won3::
	msgbox ThePit_Text_W3, MSGBOX_DEFAULT
	closemessage
	delay 20
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	msgbox ThePit_Text_C3, MSGBOX_DEFAULT
	closemessage
	delay 20
	special RemoveCameraObject
	return

ThePit_EventScript_Won4::
	msgbox ThePit_Text_W4, MSGBOX_DEFAULT
	closemessage
	delay 20
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	msgbox ThePit_Text_C4, MSGBOX_DEFAULT
	closemessage
	delay 20
	special RemoveCameraObject
	return

ThePit_EventScript_Won5::
	return

@ ------------------------------------------------------------------ five
ThePit_EventScript_Free::
	fadeoutbgm 1
	setvar VAR_THE_PIT, 6
	setflag FLAG_SYS_POKEMON_GET
	special HealPlayerParty
	goto_if_ge VAR_POST_GAME_STATE, 40, Kaiser_EventScript_PitAgain
	delay 40
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	delay 60
	msgbox ThePit_Text_C5, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 20
	fadescreenspeed FADE_TO_WHITE, 1
	removeobject LOCALID_PIT_MACHOLK
	setflag FLAG_TEMP_19
	clearflag FLAG_TEMP_1B
	addobject LOCALID_PIT_BRUSE
	fadescreenspeed FADE_FROM_WHITE, 1
	delay 20
	msgbox ThePit_Text_W5, MSGBOX_DEFAULT
	closemessage
	delay 50
	msgbox ThePit_Text_B1, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox ThePit_Text_B2, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox ThePit_Text_B3, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_PLAYER
	msgbox ThePit_Text_S1, MSGBOX_DEFAULT
	closemessage
	delay 20
	playse SE_UNLOCK
	delay 30
	msgbox ThePit_Text_S2, MSGBOX_DEFAULT
	closemessage
	playfanfare MUS_OBTAIN_ITEM
	msgbox ThePit_Text_S3, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 20
	msgbox ThePit_Text_S4, MSGBOX_DEFAULT
	closemessage
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamUp
	waitmovement 0
	playbgm MUS_RS_HEROES, FALSE
	delay 80
	msgbox ThePit_Text_S5, MSGBOX_DEFAULT
	closemessage
	delay 40
	applymovement LOCALID_CAMERA, ThePit_EventScript_M_CamDown
	waitmovement 0
	special RemoveCameraObject
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_PLAYER
	applymovement LOCALID_PIT_DINNER, ThePit_EventScript_M_Dinner
	waitmovement LOCALID_PIT_DINNER
	playmoncry SPECIES_TYRANTRUM, CRY_MODE_NORMAL
	waitmoncry
	msgbox ThePit_Text_G1, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TYRANTRUM
	givemon SPECIES_TYRANTRUM, 95, ITEM_LIFE_ORB, ball=BALL_LUXURY, nature=NATURE_ADAMANT, abilityNum=0, hpIv=31, atkIv=31, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_DRAGON_CLAW, move2=MOVE_STONE_EDGE, move3=MOVE_CRUNCH, move4=MOVE_DRAGON_DANCE, shinyMode=SHINY_MODE_ALWAYS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, ThePit_EventScript_NoRoom
	removeobject LOCALID_PIT_DINNER
	setflag FLAG_TEMP_1A
	call DinnerAtLast_EventScript_GotAPokemon
	goto ThePit_EventScript_Stairs

ThePit_EventScript_NoRoom::
	msgbox ThePit_Text_Full, MSGBOX_DEFAULT
	closemessage
ThePit_EventScript_Stairs::
	closemessage
	delay 20
	fadescreenspeed FADE_TO_BLACK, 1
	delay 40
	msgbox ThePit_Text_E1, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox ThePit_Text_E2, MSGBOX_DEFAULT
	closemessage
	delay 40
	msgbox ThePit_Text_E3, MSGBOX_DEFAULT
	closemessage
	delay 60
	setvar VAR_POST_GAME_STATE, 35
	goto VictorsCastle_EventScript_WhatNext

@ ------------------------------------------------------------------ the way in: from the castle, or from a chair at home if the game was saved before there was a Pit
ThePit_EventScript_GoIn::
	closemessage
	setvar VAR_THE_PIT, 0
	clearflag FLAG_PIT_NEWS
	fadescreen FADE_TO_BLACK
	warpsilent MAP_THE_PIT, 3, 27
	waitstate
	releaseall
	end

ThePit_EventScript_Sleepy::
	lockall
	msgbox ThePit_Text_Sleepy, MSGBOX_DEFAULT
	closemessage
	playse SE_CLICK
	goto ThePit_EventScript_GoIn


ThePit_EventScript_M_CamUp:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

ThePit_EventScript_M_CamDown:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

ThePit_EventScript_M_Walk:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

ThePit_EventScript_M_Down:
	walk_down
	step_end

ThePit_EventScript_M_Right1:
	walk_right
	step_end

ThePit_EventScript_M_Left1:
	walk_left
	step_end

ThePit_EventScript_M_StepIn:
	jump_in_place_down
	step_end

ThePit_EventScript_M_Hop:
	jump_in_place_down
	jump_in_place_down
	step_end

ThePit_EventScript_M_Dinner:
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

ThePit_Text_Black:
	.string "VOICE: “{PLAYER} woke up on a very hard\n"
	.string "bed.”$"

ThePit_Text_Wake:
	.string "WADE: “…Which was a bit on the nose, if\n"
	.string "you ask me.”\p"
	.string "WADE: Morning! Don't get up. No, DO get\n"
	.string "up. The next bit doesn't work lying\l"
	.string "down.$"

ThePit_Text_Where:
	.string "WADE: You're in the PIT. It's where he\n"
	.string "keeps everybody who won't fit.$"

ThePit_Text_Hand:
	.string "WADE: VICTOR closed his hand, and the\n"
	.string "whole of TITAN blinked. When it opened\l"
	.string "its eyes again, it had always been his.\p"
	.string "WADE: Nobody remembers. Not your mum.\n"
	.string "Not DR. RICHARDS. As far as they know,\l"
	.string "it's ALWAYS been like this.$"

ThePit_Text_Why:
	.string "WADE: I remember, because I'd read\n"
	.string "ahead.\p"
	.string "WADE: You remember, because somebody\n"
	.string "was standing in front of you.$"

ThePit_Text_James:
	.string "You ask him where JAMES is.\p"
	.string "WADE turns some pages. Then he turns\n"
	.string "them back.\p"
	.string "WADE: …I'll keep looking.$"

ThePit_Text_Tubes:
	.string "WADE: Your POKéMON are in the glass.\n"
	.string "They're all right! They're only asleep.\l"
	.string "But they're locked in.$"

ThePit_Text_Rules:
	.string "WADE: So. You win five fights upstairs,\n"
	.string "and everybody goes home. That's the\l"
	.string "rule.\p"
	.string "WADE: You use what's on the table.\n"
	.string "Other people left them behind. You pick\l"
	.string "three.$"

ThePit_Text_Lose:
	.string "WADE: And if you lose, they carry you\n"
	.string "back down here, and you have a lie down.\l"
	.string "I've done it forty times. It's quite\l"
	.string "relaxing.$"

ThePit_Text_Go:
	.string "WADE: Gate's up there. I'd come with\n"
	.string "you, but I'm holding the book.$"

ThePit_Text_Tube:
	.string "Your POKéMON are asleep in the green\n"
	.string "light. One of them's snoring.\p"
	.string "There's a lock on the glass. It says\n"
	.string "“PROPERTY OF THE KAISER. DO NOT TAP.”$"

ThePit_Text_Bunk:
	.string "A very hard bed. Somebody's written “I\n"
	.string "WANT MY AUNT” on the wall next to it, in\l"
	.string "very small letters.$"

ThePit_Text_Days:
	.string "Somebody's been counting the days.\n"
	.string "Then, at the end: “GAVE UP COUNTING.\l"
	.string "GOT GOOD AT IT.”$"

ThePit_Text_Ask:
	.string "The gate's open. You can hear them\n"
	.string "stamping.\p"
	.string "Go up and fight?$"

ThePit_Text_Pick:
	.string "Pick three from the table.$"

ThePit_Text_Two:
	.string "WADE: Bring TWO at least! There's two of\n"
	.string "THEM! I've seen the next page!$"

ThePit_Text_Carry:
	.string "It goes dark.\p"
	.string "Somebody big carries you downstairs,\n"
	.string "quite carefully, and puts you to bed.$"

ThePit_Text_CarryW:
	.string "WADE: “And then {PLAYER} had a lie\n"
	.string "down.”\p"
	.string "WADE: That didn't count. I've torn the\n"
	.string "page out. Go again.$"

ThePit_Text_A1:
	.string "VICTRON: GOOD EVENING, EVERYBODY.\n"
	.string "PLEASE CLAP.\p"
	.string "{NARRATOR}Everybody claps. All at the same time.\p"
	.string "VICTRON: THANK YOU. PLEASE STOP.\p"
	.string "{NARRATOR}Everybody stops.$"

ThePit_Text_A1b:
	.string "VICTRON: HERE IS A NEW ONE. IT HAS NO\n"
	.string "TOWN. IT HAS NO TEAM. IT IS NOT IN THE\l"
	.string "FILE.\p"
	.string "VICTRON: WE WILL CALL IT… NOMAD.\p"
	.string "CROWD: WHO?$"

ThePit_Text_P1:
	.string "JONNY!\p"
	.string "He looks straight at you, and there's\n"
	.string "nothing there.\p"
	.string "JONNY: What are YOU looking at? You've\n"
	.string "got a face like somebody with a house.$"

ThePit_Text_P1b:
	.string "JONNY: Nothing personal. I've got one\n"
	.string "win left in me, and I'm saving it for the\l"
	.string "way out. Three. Two. One…$"

ThePit_Text_D1:
	.string "JONNY: …Go.$"

ThePit_Text_W1:
	.string "JONNY: You were counting with me. I saw\n"
	.string "your mouth move.\p"
	.string "JONNY: Do I KNOW you?$"

ThePit_Text_C1:
	.string "CROWD: WHO? WHO WAS THAT?$"

ThePit_Text_N1:
	.string "WADE: ONE! That's one! Four to go!$"

ThePit_Text_J1:
	.string "JONNY: They said that I could wait down\n"
	.string "here. You beat me, so now I'm with you.\l"
	.string "That's how it works.\p"
	.string "JONNY: I've got a… It's stupid. I've got\n"
	.string "a gap that's shaped like a SISTER. You\l"
	.string "ever get that?$"

ThePit_Text_T1:
	.string "JONNY: Three of them down there are\n"
	.string "always cold. I warm the pipes up a bit\l"
	.string "at night. Don't tell anyone.$"

ThePit_Text_A2:
	.string "VICTRON: NOMAD HAS COME BACK. THIS\n"
	.string "WAS NOT EXPECTED. PLEASE CLAP.\p"
	.string "{NARRATOR}They clap. One person, right at the\n"
	.string "back, claps a bit late.$"

ThePit_Text_P2:
	.string "You say hello to PETER.\p"
	.string "PETER: Hi! Sorry about this! I'm really…\p"
	.string "PETER: You said my NAME.$"

ThePit_Text_P2b:
	.string "PETER: I never told you my name. I never\n"
	.string "told ANYBODY my name. Who ARE you?\p"
	.string "PETER: …Can we talk after? If I stop,\n"
	.string "they turn the lights off in the little\l"
	.string "kids' room.$"

ThePit_Text_D2:
	.string "PETER: Okay! Okay. Ow. Good one.$"

ThePit_Text_W2:
	.string "PETER: You move like somebody that I've\n"
	.string "stood next to.\p"
	.string "PETER: That's not a thing. Is that a\n"
	.string "thing?$"

ThePit_Text_C2:
	.string "CROWD: IS THAT THE ONE WITH THE MUDDY\n"
	.string "SHOES?$"

ThePit_Text_N2:
	.string "WADE: TWO! I've drawn it already. I made\n"
	.string "your arms bigger.$"

ThePit_Text_J2:
	.string "PETER: I'm looking for somebody. I don't\n"
	.string "know who. I think that she makes soup.\p"
	.string "PETER: I wrote it on the wall, so that I\n"
	.string "wouldn't forget it twice.$"

ThePit_Text_T2:
	.string "PETER: You said it like we were friends.\n"
	.string "My name. Will you say it again?$"

ThePit_Text_A3:
	.string "VICTRON: NOMAD. VICTRON HAS LOOKED\n"
	.string "IN EVERY FILE. NOMAD IS NOT IN ANY OF\l"
	.string "THEM.\p"
	.string "VICTRON: VICTRON HAS STARTED A\n"
	.string "FILE.\p"
	.string "One small voice: Go on, NOMAD!$"

ThePit_Text_P3:
	.string "LOKI: Never seen you before in my life.\p"
	.string "LOKI: You're taller than I expected, for\n"
	.string "somebody that I've never seen before\l"
	.string "in my life.$"

ThePit_Text_P3b:
	.string "LOKI: Lose, stranger, and I'll walk out\n"
	.string "of here a free man. I've promised to\l"
	.string "betray somebody at four, and I HATE\l"
	.string "being late.$"

ThePit_Text_D3:
	.string "LOKI: …You were supposed to look at\n"
	.string "the OTHER one.$"

ThePit_Text_W3:
	.string "LOKI, very quietly: He's got ears in the\n"
	.string "walls, {PLAYER}. So I don't know you. I\l"
	.string "didn't know you at the POKéMON LEAGUE,\l"
	.string "either.\p"
	.string "LOKI, loudly: WHAT A HORRIBLE\n"
	.string "STRANGER!$"

ThePit_Text_C3:
	.string "CROWD: NO. MAD. NO. MAD.\p"
	.string "VICTRON: PLEASE DO NOT DO THAT. IT IS\n"
	.string "NOT ON THE SHEET.$"

ThePit_Text_N3:
	.string "WADE: THREE! And there's a man leaning\n"
	.string "on our wall.$"

ThePit_Text_J3:
	.string "LOKI: I was standing behind somebody\n"
	.string "else when it happened. I usually am.\p"
	.string "LOKI: He's fixed EVERYTHING, you know.\n"
	.string "No wars. No thieves. No jokes, either. I\l"
	.string "told one on the first day, and that's\l"
	.string "why I'm down here.$"

ThePit_Text_T3:
	.string "LOKI: There's a boy missing. The one\n"
	.string "with the bad jumper. Everybody walks\l"
	.string "round the place where he'd be standing.\l"
	.string "Watch them. They all do it.$"

ThePit_Text_A4:
	.string "VICTRON: THREE THOUSAND AND ELEVEN\n"
	.string "WINS. NO LOSSES. HE HAS BEEN TOLD THAT\l"
	.string "HE MAY GO HOME. HE WILL NOT.\p"
	.string "VICTRON: PLEASE CL…\p"
	.string "{NARRATOR}They're already clapping. It's a\n"
	.string "complete mess.$"

ThePit_Text_P4:
	.string "CENTURION: Challenger! They tell me\n"
	.string "I've won every fight that I ever had.\p"
	.string "CENTURION: So why is there a picture\n"
	.string "frame under my bed that says SECOND?$"

ThePit_Text_P4b:
	.string "CENTURION: I don't know who gave it to\n"
	.string "me. I only know that I've never been so\l"
	.string "happy about anything.\p"
	.string "CENTURION: Come on, then. Remind me.$"

ThePit_Text_D4:
	.string "CENTURION: THERE it is!$"

ThePit_Text_W4:
	.string "CENTURION: YOU! It was YOU! With the\n"
	.string "sack! And the picnic!\p"
	.string "CENTURION: Oh, I've MISSED losing to\n"
	.string "you!$"

ThePit_Text_C4:
	.string "CROWD: NOMAD! NOMAD! NOMAD!$"

ThePit_Text_N4:
	.string "WADE: FOUR! Four! One more, and the\n"
	.string "page after that's got a door on it!$"

ThePit_Text_J4:
	.string "CENTURION: If I can remember, then it\n"
	.string "isn't gone, {PLAYER}. He hasn't fixed\l"
	.string "anybody. He's only put a cloth over\l"
	.string "them.\p"
	.string "JONNY: …Wait. SUSAN. Her name's SUSAN!\p"
	.string "PETER: MAY! She's called MAY! She DOES\n"
	.string "make soup!$"

ThePit_Text_J4b:
	.string "WADE: Nobody clap. If you clap now, I'll\n"
	.string "cry on the book, and it's only crayon.$"

ThePit_Text_T4:
	.string "CENTURION: I've fought the last one.\n"
	.string "Four times. We call it a draw, because\l"
	.string "neither of us could stand up.\p"
	.string "CENTURION: He isn't angry with YOU.\n"
	.string "Remember that, when he throws the\l"
	.string "floor.$"

ThePit_Text_A5:
	.string "VICTRON: NOBODY HAS EVER DONE FIVE.\p"
	.string "VICTRON: THE LAST FIGHT IS THE\n"
	.string "KAISER'S OWN CHAMPION. HE HAS A LARGE\l"
	.string "RED DINOSAUR. HE DOES NOT TALK. HE IS\l"
	.string "VERY, VERY CROSS.$"

ThePit_Text_P5:
	.string "The wall shakes. It isn't the crowd.$"

ThePit_Text_P5b:
	.string "It's MACHOLK.\p"
	.string "He's got an iron collar on, with a green\n"
	.string "light in it. He looks at you for a long\l"
	.string "time.\p"
	.string "MACHOLK: …SMALL… CALM… FRIEND?$"

ThePit_Text_P5c:
	.string "The light on the collar goes from green\n"
	.string "to red.$"

ThePit_Text_C5:
	.string "Nobody claps. Nobody says anything at\n"
	.string "all.$"

ThePit_Text_W5:
	.string "The collar falls off.\p"
	.string "MACHOLK sits down, and he keeps on\n"
	.string "sitting down, until he's about the size\l"
	.string "of DR. BRUSE.$"

ThePit_Text_B1:
	.string "DR. BRUSE: …Did I hurt anybody?\p"
	.string "{NARRATOR}You tell him no.\p"
	.string "DR. BRUSE: That's good. That's really\n"
	.string "good.$"

ThePit_Text_B2:
	.string "DR. BRUSE: I've been down here for two\n"
	.string "years, {PLAYER}. How long was it for\l"
	.string "you?\p"
	.string "{NARRATOR}You tell him that it was yesterday.\p"
	.string "DR. BRUSE: Oh. …Don't tell the others\n"
	.string "that.$"

ThePit_Text_B3:
	.string "DR. BRUSE: I didn't know my own name.\n"
	.string "But the big guy never forgets a friend.\l"
	.string "He just can't spell them.$"

ThePit_Text_S1:
	.string "VICTRON: FIVE.\p"
	.string "VICTRON: THE RULE SAYS THAT\n"
	.string "EVERYBODY GOES HOME. NOBODY HAS EVER\l"
	.string "ASKED FOR IT. THERE IS NO FORM.\p"
	.string "…\p"
	.string "VICTRON: I HAVE MADE A FORM.$"

ThePit_Text_S2:
	.string "Under your feet, six pieces of glass\n"
	.string "slide open.$"

ThePit_Text_S3:
	.string "You got your POKéMON back!$"

ThePit_Text_S4:
	.string "VICTRON: GOOD EVENING, EVERYBODY.\n"
	.string "PLEASE CLAP. IF YOU WANT TO.$"

ThePit_Text_S5:
	.string "It's the loudest thing that you've ever\n"
	.string "heard, and nobody's clapping at the\l"
	.string "same time as anybody else.$"

ThePit_Text_G1:
	.string "The big red TYRANTRUM pushes its nose\n"
	.string "into your chest.\p"
	.string "DR. BRUSE: He's called DINNER. Because\n"
	.string "he keeps bringing it.\p"
	.string "DR. BRUSE: He's never liked anyone but\n"
	.string "me. I think that you should take him.$"

ThePit_Text_Full:
	.string "DR. BRUSE: …Ah. You've got no room. I'll\n"
	.string "hang on to him, then. He'll sulk.$"

ThePit_Text_E1:
	.string "WADE: “And they all went up the stairs.\n"
	.string "The hot one, and the sticky one, and\l"
	.string "the liar, and the one who'd come\l"
	.string "second.”$"

ThePit_Text_E2:
	.string "WADE: “And at the top there was a door.\n"
	.string "And {PLAYER} opened it, and it was…”\p"
	.string "WADE: …BROOKLET TOWN? We've been under\n"
	.string "BROOKLET TOWN?!$"

ThePit_Text_E3:
	.string "The sky's purple.\p"
	.string "There's a statue where the sign used to\n"
	.string "be. It isn't smiling, but it looks as if it\l"
	.string "means well.$"

ThePit_Text_Sleepy:
	.string "MOM: You look tired, love. Sit down for a\n"
	.string "second.\p"
	.string "{NARRATOR}You sit down for a second.\p"
	.string "{NARRATOR}Click.$"

ThePit_Text_Table1:
	.string "Somebody else's POKé BALLS, in two neat\n"
	.string "rows. Six of them.\p"
	.string "There's a slow blue QUAGSIRE, a\n"
	.string "RHYPERIOR, a MILOTIC, a RAICHU, an\l"
	.string "AERODACTYL and an ALTARIA.$"

ThePit_Text_Table2:
	.string "Somebody else's POKé BALLS, in two neat\n"
	.string "rows. Six of them.\p"
	.string "There's a CORVIKNIGHT, a STEELIX, a\n"
	.string "TALONFLAME, a GLISCOR, a CHANDELURE\l"
	.string "and a MAROWAK with no family.$"

ThePit_Text_Table3:
	.string "Somebody else's POKé BALLS, in two neat\n"
	.string "rows. Six of them.\p"
	.string "There's a HERACROSS, a SYLVEON, a\n"
	.string "KINGAMBIT, a GOLISOPOD, a BLISSEY and\l"
	.string "a LUCARIO.$"

ThePit_Text_Table4:
	.string "Somebody else's POKé BALLS, in two neat\n"
	.string "rows. Six of them.\p"
	.string "There's a SLOWBRO, a GYARADOS, a\n"
	.string "TOGEKISS, a DUSKNOIR, a CROBAT and a\l"
	.string "STARMIE.$"

ThePit_Text_Table5:
	.string "Somebody else's POKé BALLS, in two neat\n"
	.string "rows. Six of them.\p"
	.string "There's a WHIMSICOTT, a SLOWBRO, a\n"
	.string "SYLVEON, a DRAGONITE, an EXCADRILL\l"
	.string "and a CROBAT.$"
