VictoryRoad_B1F_MapScripts::
	.byte 0

VictoryRoad_B1F_EventScript_Samuel::
	trainerbattle_single TRAINER_SAMUEL, VictoryRoad_B1F_Text_SamuelIntro, VictoryRoad_B1F_Text_SamuelDefeat
	msgbox VictoryRoad_B1F_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Shannon::
	trainerbattle_single TRAINER_SHANNON, VictoryRoad_B1F_Text_ShannonIntro, VictoryRoad_B1F_Text_ShannonDefeat
	msgbox VictoryRoad_B1F_Text_ShannonPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Michelle::
	trainerbattle_single TRAINER_MICHELLE, VictoryRoad_B1F_Text_MichelleIntro, VictoryRoad_B1F_Text_MichelleDefeat
	msgbox VictoryRoad_B1F_Text_MichellePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Mitchell::
	trainerbattle_single TRAINER_MITCHELL, VictoryRoad_B1F_Text_MitchellIntro, VictoryRoad_B1F_Text_MitchellDefeat
	msgbox VictoryRoad_B1F_Text_MitchellPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Halle::
	trainerbattle_single TRAINER_HALLE, VictoryRoad_B1F_Text_HalleIntro, VictoryRoad_B1F_Text_HalleDefeat
	msgbox VictoryRoad_B1F_Text_HallePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_Text_SamuelIntro:
	.string "On your left!$"

VictoryRoad_B1F_Text_SamuelDefeat:
	.string "Okay. On MY left.$"

VictoryRoad_B1F_Text_SamuelPostBattle:
	.string "I do three laps of this mountain before\n"
	.string "breakfast. You could join me.\p"
	.string "You won't, but you could.$"

VictoryRoad_B1F_Text_ShannonIntro:
	.string "You go higher, or you go home. And\n"
	.string "whatever you do, don't pet the cat.$"

VictoryRoad_B1F_Text_ShannonDefeat:
	.string "I told you not to pet the cat.$"

VictoryRoad_B1F_Text_ShannonPostBattle:
	.string "We saw the lights over EISEN CITY from\n"
	.string "up here.\p"
	.string "By the time I got there, you were\n"
	.string "already done. I'm not mad.\p"
	.string "I'm a little mad.$"

VictoryRoad_B1F_Text_MichelleIntro:
	.string "I'm not following you. I'm just very\n"
	.string "observant.\p"
	.string "You always step with your left foot\n"
	.string "first.$"

VictoryRoad_B1F_Text_MichelleDefeat:
	.string "I knew you'd do that. I still lost.$"

VictoryRoad_B1F_Text_MichellePostBattle:
	.string "My friends call me MJ. You can call me\n"
	.string "MICHELLE.$"

VictoryRoad_B1F_Text_MitchellIntro:
	.string "So I pick up the tank, I fly it to the\n"
	.string "general's house, and I say: BOOM!\p"
	.string "You looking for this?$"

VictoryRoad_B1F_Text_MitchellDefeat:
	.string "…BOOM. That's the whole story.$"

VictoryRoad_B1F_Text_MitchellPostBattle:
	.string "That one kills at parties. You're\n"
	.string "supposed to laugh at the BOOM.$"

VictoryRoad_B1F_Text_HalleIntro:
	.string "Do you know what happens to a\n"
	.string "TOXICROAK when it's struck by\l"
	.string "lightning?$"

VictoryRoad_B1F_Text_HalleDefeat:
	.string "The same thing that happens to\n"
	.string "everything else.$"

VictoryRoad_B1F_Text_HallePostBattle:
	.string "I've been working on that line for\n"
	.string "years. People tell me to stop.$"

