SootopolisCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

SootopolisCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_SOOTOPOLIS_CITY
	end

SootopolisCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_SOOTOPOLIS_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SootopolisCity_PokemonCenter_1F_EventScript_Gentleman::
	lock
	faceplayer
	goto_if_between VAR_EISEN_CITY_STATE, 4, 5, SootopolisCity_PokemonCenter_1F_EventScript_GentlemanSkyOpen
	goto_if_ge VAR_SKY_PILLAR_STATE, 2, SootopolisCity_PokemonCenter_1F_EventScript_GentlemanNoLegendaries
	goto_if_unset FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, SootopolisCity_PokemonCenter_1F_EventScript_GentlemanNoLegendaries
	msgbox SootopolisCity_PokemonCenter_1F_Text_EveryoneTakenRefuge, MSGBOX_DEFAULT
	release
	end

SootopolisCity_PokemonCenter_1F_EventScript_GentlemanNoLegendaries::
	msgbox SootopolisCity_PokemonCenter_1F_Text_WallaceToughestInHoenn, MSGBOX_DEFAULT
	release
	end

SootopolisCity_PokemonCenter_1F_EventScript_Woman::
	lock
	faceplayer
	goto_if_between VAR_EISEN_CITY_STATE, 4, 5, SootopolisCity_PokemonCenter_1F_EventScript_WomanSkyOpen
	goto_if_ge VAR_SKY_PILLAR_STATE, 2, SootopolisCity_PokemonCenter_1F_EventScript_WomanNoLegendaries
	goto_if_unset FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, SootopolisCity_PokemonCenter_1F_EventScript_WomanNoLegendaries
	msgbox SootopolisCity_PokemonCenter_1F_Text_ArentPokemonOurFriends, MSGBOX_DEFAULT
	release
	end

SootopolisCity_PokemonCenter_1F_EventScript_WomanNoLegendaries::
	msgbox SootopolisCity_PokemonCenter_1F_Text_AlwaysBeFriendsWithPokemon, MSGBOX_DEFAULT
	release
	end

SootopolisCity_PokemonCenter_1F_EventScript_GentlemanSkyOpen::
	msgbox SootopolisCity_PokemonCenter_1F_Text_GentlemanSkyOpen, MSGBOX_DEFAULT
	release
	end

SootopolisCity_PokemonCenter_1F_EventScript_WomanSkyOpen::
	msgbox SootopolisCity_PokemonCenter_1F_Text_WomanSkyOpen, MSGBOX_DEFAULT
	release
	end

SootopolisCity_PokemonCenter_1F_Text_GentlemanSkyOpen:
	.string "MAGNUS told everybody to stay inside.\p"
	.string "He didn't say it loudly. Every spoon in\n"
	.string "the building said it for him.$"

SootopolisCity_PokemonCenter_1F_Text_WomanSkyOpen:
	.string "There's a doctor hiding in the back\n"
	.string "room.\p"
	.string "He says it's safer for US if he doesn't\n"
	.string "look out of the window.$"

SootopolisCity_PokemonCenter_1F_Text_WallaceToughestInHoenn:
	.string "MAGNUS runs the last GYM in TITAN.\n"
	.string "Nothing metal ever goes missing here.\p"
	.string "They say the CHAMPION is even\n"
	.string "stronger. They also say nobody\l"
	.string "remembers what the CHAMPION looks\l"
	.string "like.\p"
	.string "Isn't that strange?$"

SootopolisCity_PokemonCenter_1F_Text_EveryoneTakenRefuge:
	.string "Everyone in town has taken refuge\n"
	.string "and won't come out of their homes.\p"
	.string "Even I would rather not venture\n"
	.string "outside.$"

SootopolisCity_PokemonCenter_1F_Text_AlwaysBeFriendsWithPokemon:
	.string "Whenever, wherever, and whatever\n"
	.string "happens, I will always be friends with\l"
	.string "POKéMON.\p"
	.string "Because it's fun to be with POKéMON!$"

SootopolisCity_PokemonCenter_1F_Text_ArentPokemonOurFriends:
	.string "Aren't POKéMON our friends?\p"
	.string "Why are they going wild this way?$"

