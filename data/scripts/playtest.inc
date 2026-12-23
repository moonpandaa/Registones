@ A new game under the name BOOST: five strong POKéMON on top of the starter, and enough candy to keep up
Playtest_EventScript_BoostTeam::
	specialvar VAR_RESULT, IsPlayerNamedBoost
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	msgbox Playtest_Text_Boost, MSGBOX_DEFAULT
	givemon SPECIES_GIBLE, 10, ITEM_LEFTOVERS, ITEM_LUXURY_BALL, NATURE_JOLLY, 2, MON_MALE, 6, 252, 0, 252, 0, 0, 31, 31, 31, 31, 31, 31, MOVE_DRAGON_BREATH, MOVE_BULLDOZE, MOVE_BITE, MOVE_METAL_CLAW
	givemon SPECIES_RIOLU, 10, ITEM_SOOTHE_BELL, ITEM_LUXURY_BALL, NATURE_JOLLY, 1, MON_MALE, 6, 252, 0, 252, 0, 0, 31, 31, 31, 31, 31, 31, MOVE_FORCE_PALM, MOVE_BULLET_PUNCH, MOVE_BITE, MOVE_QUICK_ATTACK
	givemon SPECIES_MAREEP, 10, ITEM_MAGNET, ITEM_LUXURY_BALL, NATURE_MODEST, 0, MON_MALE, 252, 0, 6, 0, 252, 0, 31, 31, 31, 31, 31, 31, MOVE_SHOCK_WAVE, MOVE_THUNDER_WAVE, MOVE_CONFUSE_RAY, MOVE_SWIFT
	givemon SPECIES_RALTS, 10, ITEM_TWISTED_SPOON, ITEM_LUXURY_BALL, NATURE_TIMID, 1, MON_FEMALE, 6, 0, 0, 252, 252, 0, 31, 31, 31, 31, 31, 31, MOVE_CONFUSION, MOVE_DRAINING_KISS, MOVE_MAGICAL_LEAF, MOVE_HYPNOSIS
	givemon SPECIES_SWINUB, 10, ITEM_SITRUS_BERRY, ITEM_LUXURY_BALL, NATURE_ADAMANT, 2, MON_MALE, 252, 252, 0, 6, 0, 0, 31, 31, 31, 31, 31, 31, MOVE_ICE_SHARD, MOVE_BULLDOZE, MOVE_ANCIENT_POWER, MOVE_BITE
	setflag FLAG_SYS_POKEMON_GET
	additem ITEM_RARE_CANDY, 99
	additem ITEM_RARE_CANDY, 99
	additem ITEM_SUPER_POTION, 30
	additem ITEM_REVIVE, 15
	additem ITEM_LIFE_ORB, 1
	addmoney 50000
	playfanfare MUS_OBTAIN_ITEM
	message Playtest_Text_BoostGot
	waitmessage
	waitfanfare
	msgbox Playtest_Text_BoostCandy, MSGBOX_DEFAULT
	return

Playtest_Text_Boost:
	.string "DR. RICHARDS: Wait. Did you say BOOST?\p"
	.string "I've been saving something for somebody\n"
	.string "with exactly that name. Don't ask.$"

Playtest_Text_BoostGot:
	.string "{PLAYER} got five strong POKéMON and a\n"
	.string "huge bag of RARE CANDY!$"

Playtest_Text_BoostCandy:
	.string "DR. RICHARDS: Feed them candy before each LEADER.\n"
	.string "They stop at the level limit.$"
