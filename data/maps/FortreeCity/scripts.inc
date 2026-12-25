FortreeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_OnResume
	map_script MAP_SCRIPT_ON_LOAD, FortreeCity_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FortreeCity_OnFrame
	.byte 0

FortreeCity_OnTransition:
	call SusGuy_EventScript_SetUp
	call Friends_EventScript_SetUpClint
	call Leader_EventScript_SetUpTown
	setflag FLAG_VISITED_FORTREE_CITY
	call QuillQuest_EventScript_PhoneWillRing
	call DinnerAtLast_EventScript_PlaceSusan
	end

FortreeCity_OnFrame:
	map_script_2 VAR_TEMP_9, 1, QuillQuest_EventScript_QuillCalls
	map_script_2 VAR_TEMP_8, 1, Leader_EventScript_EnterTown
	map_script_2 VAR_TEMP_8, 2, Leader_EventScript_RedScene
	.2byte 0

FortreeCity_OnLoad:
	call DinnerAtLast_EventScript_SusansTrail
	end

FortreeCity_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

FortreeCity_EventScript_Man::
	msgbox FortreeCity_Text_SawGiganticPokemonInSky, MSGBOX_NPC
	end

FortreeCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_KECLEON_FLED_FORTREE, FortreeCity_EventScript_WomanGymAccessible
	msgbox FortreeCity_Text_SomethingBlockingGym, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanGymAccessible::
	msgbox FortreeCity_Text_ThisTimeIllBeatWinona, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Girl::
	goto_if_set FLAG_DINNER_SUSAN_SAID_YES, FortreeCity_EventScript_Girl_Usual
	goto_if_unset FLAG_DINNER_SUSAN_FOUND_3, FortreeCity_EventScript_Girl_Usual
	goto DinnerAtLast_EventScript_AlpenwaldGirl

FortreeCity_EventScript_Girl_Usual::
	msgbox FortreeCity_Text_TreesGrowByDrinkingRainwater, MSGBOX_NPC
	end

FortreeCity_EventScript_OldMan::
	goto_if_set FLAG_DINNER_SUSAN_FOUND_1, FortreeCity_EventScript_OldMan_Usual
	goto DinnerAtLast_EventScript_AlpenwaldOldMan

FortreeCity_EventScript_OldMan_Usual::
	msgbox FortreeCity_Text_EveryoneHealthyAndLively, MSGBOX_NPC
	end

FortreeCity_EventScript_Boy::
	goto_if_set FLAG_DINNER_SUSAN_FOUND_3, FortreeCity_EventScript_Boy_Usual
	goto_if_unset FLAG_DINNER_SUSAN_FOUND_2, FortreeCity_EventScript_Boy_Usual
	goto DinnerAtLast_EventScript_AlpenwaldBoy

FortreeCity_EventScript_Boy_Usual::
	msgbox FortreeCity_Text_BugPokemonComeThroughWindow, MSGBOX_NPC
	end

FortreeCity_EventScript_GameboyKid::
	goto_if_set FLAG_DINNER_SUSAN_FOUND_2, FortreeCity_EventScript_GameboyKid_Usual
	goto_if_unset FLAG_DINNER_SUSAN_FOUND_1, FortreeCity_EventScript_GameboyKid_Usual
	goto DinnerAtLast_EventScript_AlpenwaldGameboyKid

FortreeCity_EventScript_GameboyKid_Usual::
	msgbox FortreeCity_Text_PokemonThatEvolveWhenTraded, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
	end

FortreeCity_EventScript_Kecleon::
	lock
	faceplayer
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_EventScript_AskUseDevonScope
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_AskUseDevonScope::
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FortreeCity_EventScript_UseDevonScope
	release
	end

FortreeCity_EventScript_UseDevonScope::
	msgbox FortreeCity_Text_UsedDevonScopePokemonFled, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement VAR_LAST_TALKED, FortreeCity_Movement_KecleonFlee
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_KECLEON_FLED_FORTREE
	release
	end

FortreeCity_Movement_KecleonFlee:
	walk_right
	step_end

FortreeCity_Text_SawGiganticPokemonInSky:
	.string "No one believes me, but I saw a giant\n"
	.string "green POKéMON in the sky!\l"
	.string "It flew off toward ROUTE 131.\p"
	.string "SCHMIDT's men wrote my name down when\n"
	.string "I told them. Why would they do that?$"

FortreeCity_Text_SomethingBlockingGym:
	.string "I want to go to the STRONGHOLD, but\n"
	.string "something's blocking the way.\p"
	.string "After all the bother I went through\n"
	.string "training on ROUTE 120…$"

FortreeCity_Text_ThisTimeIllBeatWinona:
	.string "I've got my pride-and-joy POKéMON\n"
	.string "with me. This time, I'll beat SCHMIDT.$"

FortreeCity_Text_TreesGrowByDrinkingRainwater:
	.string "These trees were here before all of us,\n"
	.string "and they'll be here after us.\p"
	.string "After SCHMIDT, too.\n"
	.string "I like to tell them that when nobody's\l"
	.string "listening.$"

FortreeCity_Text_EveryoneHealthyAndLively:
	.string "We build our homes in the trees. It\n"
	.string "keeps us young!\p"
	.string "It also means you can always hear who's\n"
	.string "coming up the ladder.\l"
	.string "That's useful these days.$"

FortreeCity_Text_BugPokemonComeThroughWindow:
	.string "Something with black wings sat\n"
	.string "outside my window all night. It had a\l"
	.string "spear, and very nice manners.\p"
	.string "It said, “Tell the child HE is\n"
	.string "counting.” Are you the child?$"

FortreeCity_Text_PokemonThatEvolveWhenTraded:
	.string "A thin man was asking around about\n"
	.string "your friend. JAMES, was it?\p"
	.string "He had such a soft voice. It took me\n"
	.string "a minute to notice his mouth wasn't\l"
	.string "moving.$"

FortreeCity_Text_SomethingUnseeable:
	.string "Something unseeable is in the way.$"

FortreeCity_Text_UnseeableUseDevonScope:
	.string "Something unseeable is in the way.\p"
	.string "Want to use the TECH SCOPE?$"

FortreeCity_Text_UsedDevonScopePokemonFled:
	.string "{PLAYER} used the TECH SCOPE.\p"
	.string "An invisible POKéMON became completely\n"
	.string "visible!\p"
	.string "The startled POKéMON fled!$"

FortreeCity_Text_CitySign:
	.string "ALPENWALD\n"
	.string "“The town in the treetops.”\p"
	.string "There's a poster over the rest: “ORDER\n"
	.string "IS BEAUTIFUL.”$"

FortreeCity_Text_GymSign:
	.string "DO NOT ENTER!\p"
	.string "SCHMIDT's STRONGHOLD\n"
	.string "LEADER: SCHMIDT\p"
	.string "“A collector of fire and relics.”$"


@ Registones: people in the redrawn town
Alpenwald_EventScript_Woodcutter::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_EventScript_WoodcutterAfter
	msgbox Alpenwald_Text_Woodcutter, MSGBOX_NPC
	end

Alpenwald_EventScript_WoodcutterAfter::
	msgbox Alpenwald_Text_WoodcutterAfter, MSGBOX_NPC
	end

Alpenwald_Text_Woodcutter:
	.string "They cut down half my forest for\n"
	.string "their fences. Nobody asked me.\p"
	.string "Nobody asked the forest, either.$"

Alpenwald_Text_WoodcutterAfter:
	.string "The fences are gone! We planted a\n"
	.string "new tree beside every stump.\p"
	.string "Come back in a hundred years. It'll\n"
	.string "be lovely.$"

Alpenwald_EventScript_Baker::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_EventScript_BakerAfter
	msgbox Alpenwald_Text_Baker, MSGBOX_NPC
	end

Alpenwald_EventScript_BakerAfter::
	msgbox Alpenwald_Text_BakerAfter, MSGBOX_NPC
	end

Alpenwald_Text_Baker:
	.string "Those lights shine in my window all\n"
	.string "night. I haven't slept since spring.\p"
	.string "I put salt in the cake today. The\n"
	.string "whole bag.$"

Alpenwald_Text_BakerAfter:
	.string "I slept for eleven hours! I made cake\n"
	.string "for the whole town.\p"
	.string "With sugar this time.$"

Alpenwald_EventScript_Ringer::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_EventScript_RingerAfter
	msgbox Alpenwald_Text_Ringer, MSGBOX_NPC
	end

Alpenwald_EventScript_RingerAfter::
	msgbox Alpenwald_Text_RingerAfter, MSGBOX_NPC
	end

Alpenwald_Text_Ringer:
	.string "SCHMIDT set our church clock himself.\n"
	.string "It's always one minute early.\p"
	.string "He says that late people are weak.$"

Alpenwald_Text_RingerAfter:
	.string "I set the clock back. We're always a\n"
	.string "little late now.\p"
	.string "Isn't it wonderful?$"

Alpenwald_EventScript_Lad::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_EventScript_LadAfter
	msgbox Alpenwald_Text_Lad, MSGBOX_NPC
	end

Alpenwald_EventScript_LadAfter::
	msgbox Alpenwald_Text_LadAfter, MSGBOX_NPC
	end

Alpenwald_Text_Lad:
	.string "The men in the bunker march around all\n"
	.string "day. I march behind them, but funnier.\p"
	.string "They haven't noticed yet.$"

Alpenwald_Text_LadAfter:
	.string "All the men in the bunker ran away!\n"
	.string "They forgot their boots.\p"
	.string "I'm going to be so tall one day.$"

