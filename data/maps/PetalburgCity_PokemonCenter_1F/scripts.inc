PetalburgCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

PetalburgCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_PETALBURG_CITY
	call Common_EventScript_UpdateBrineyLocation
	end

PetalburgCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_PETALBURG_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_FatMan::
	msgbox PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Woman::
	lock
	faceplayer
	msgbox PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, IsStarterInParty
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo::
	call_if_eq VAR_STARTER_MON, 0, PetalburgCity_PokemonCenter_1F_EventScript_SayTreeckoType
	call_if_eq VAR_STARTER_MON, 1, PetalburgCity_PokemonCenter_1F_EventScript_SayTorchicType
	call_if_eq VAR_STARTER_MON, 2, PetalburgCity_PokemonCenter_1F_EventScript_SayMudkipType
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayTreeckoType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_TreeckoIsGrassType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayTorchicType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_TorchicIsFireType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayMudkipType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_MudkipIsWaterType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem:
	.string "DR. OTTO built half the machines in\n"
	.string "this town. Then he built himself four\l"
	.string "extra arms.\p"
	.string "He says they're just for holding\n"
	.string "tools. But one of them waved at me.$"

PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP:
	.string "I saw him! In QUEEN CITY! The kid in\n"
	.string "red and blue, stuck to the side of a\l"
	.string "building!\p"
	.string "He said, “Good evening, citizen!”\n"
	.string "Then he fell into a trash can.$"

PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon:
	.string "I have a gift, you know. I look at a\n"
	.string "POKéMON, and I see what it's going to\l"
	.string "be.$"

PetalburgCity_PokemonCenter_1F_Text_TreeckoIsGrassType:
	.string "Your little green one…\p"
	.string "It stands in front of its friends\n"
	.string "like it's holding a shield.\p"
	.string "One day, it will be.$"

PetalburgCity_PokemonCenter_1F_Text_TorchicIsFireType:
	.string "Your little fiery one…\p"
	.string "It already walks like it's wearing\n"
	.string "armor. And it thinks it's very, very\l"
	.string "funny.\p"
	.string "One day, it will fly.$"

PetalburgCity_PokemonCenter_1F_Text_MudkipIsWaterType:
	.string "Your little blue one…\p"
	.string "Have you noticed? Whenever there's\n"
	.string "thunder, it looks up. Like somebody's\l"
	.string "calling it home.\p"
	.string "One day, it will answer.$"

