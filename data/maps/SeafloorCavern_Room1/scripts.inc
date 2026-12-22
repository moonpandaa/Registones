SeafloorCavern_Room1_MapScripts::
	.byte 0

SeafloorCavern_Room1_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_1, SeafloorCavern_Room1_Text_Grunt1Intro, SeafloorCavern_Room1_Text_Grunt1Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_2, SeafloorCavern_Room1_Text_Grunt2Intro, SeafloorCavern_Room1_Text_Grunt2Defeat
	msgbox SeafloorCavern_Room1_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room1_Text_Grunt1Intro:
	.string "The cave gave me a house. With a door.\p"
	.string "I've never had a door.$"

SeafloorCavern_Room1_Text_Grunt1Defeat:
	.string "The door's gone…$"

SeafloorCavern_Room1_Text_Grunt1PostBattle:
	.string "If you see a little house, don't go in.\p"
	.string "It isn't yours. It's mine.$"

SeafloorCavern_Room1_Text_Grunt2Intro:
	.string "There were ten of us. Or there was one\n"
	.string "of me.\p"
	.string "The cave keeps changing its mind.$"

SeafloorCavern_Room1_Text_Grunt2Defeat:
	.string "Now there's one.$"

SeafloorCavern_Room1_Text_Grunt2PostBattle:
	.string "HE'll ask how many of us came back.\p"
	.string "I don't know how to count us anymore.$"

