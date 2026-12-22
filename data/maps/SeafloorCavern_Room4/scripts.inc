SeafloorCavern_Room4_MapScripts::
	.byte 0

SeafloorCavern_Room4_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_3, SeafloorCavern_Room4_Text_Grunt3Intro, SeafloorCavern_Room4_Text_Grunt3Defeat
	msgbox SeafloorCavern_Room4_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room4_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_4, SeafloorCavern_Room4_Text_Grunt4Intro, SeafloorCavern_Room4_Text_Grunt4Defeat
	msgbox SeafloorCavern_Room4_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room4_Text_Grunt3Intro:
	.string "This tunnel ends where it starts. I've\n"
	.string "been walking it for a week.$"

SeafloorCavern_Room4_Text_Grunt3Defeat:
	.string "Can I stop walking now?$"

SeafloorCavern_Room4_Text_Grunt3PostBattle:
	.string "You came from up there. Is it still\n"
	.string "there? Up there?$"

SeafloorCavern_Room4_Text_Grunt4Intro:
	.string "My partner is standing right behind\n"
	.string "you.\p"
	.string "He's been behind you this whole time.$"

SeafloorCavern_Room4_Text_Grunt4Defeat:
	.string "There's no partner… is there?$"

SeafloorCavern_Room4_Text_Grunt4PostBattle:
	.string "I gave him half of my lunch.$"

