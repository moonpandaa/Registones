VictoryRoad_B2F_MapScripts::
	.byte 0

VictoryRoad_B2F_EventScript_Vito::
	trainerbattle_single TRAINER_VITO, VictoryRoad_B2F_Text_VitoIntro, VictoryRoad_B2F_Text_VitoDefeat
	msgbox VictoryRoad_B2F_Text_VitoPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Owen::
	trainerbattle_single TRAINER_OWEN, VictoryRoad_B2F_Text_OwenIntro, VictoryRoad_B2F_Text_OwenDefeat
	msgbox VictoryRoad_B2F_Text_OwenPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Caroline::
	trainerbattle_single TRAINER_CAROLINE, VictoryRoad_B2F_Text_CarolineIntro, VictoryRoad_B2F_Text_CarolineDefeat
	msgbox VictoryRoad_B2F_Text_CarolinePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Julie::
	trainerbattle_single TRAINER_JULIE, VictoryRoad_B2F_Text_JulieIntro, VictoryRoad_B2F_Text_JulieDefeat
	msgbox VictoryRoad_B2F_Text_JuliePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Felix::
	trainerbattle_single TRAINER_FELIX, VictoryRoad_B2F_Text_FelixIntro, VictoryRoad_B2F_Text_FelixDefeat
	msgbox VictoryRoad_B2F_Text_FelixPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_EventScript_Dianne::
	trainerbattle_single TRAINER_DIANNE, VictoryRoad_B2F_Text_DianneIntro, VictoryRoad_B2F_Text_DianneDefeat
	msgbox VictoryRoad_B2F_Text_DiannePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B2F_Text_VitoIntro:
	.string "Pick a card, any card. … Not that one.\n"
	.string "That one explodes.$"

VictoryRoad_B2F_Text_VitoDefeat:
	.string "You picked the one that explodes.$"

VictoryRoad_B2F_Text_VitoPostBattle:
	.string "I only cheat when I'm losing. So that\n"
	.string "was a bad sign for both of us.$"

VictoryRoad_B2F_Text_OwenIntro:
	.string "Your heart's beating faster than it was\n"
	.string "upstairs. Don't be nervous.$"

VictoryRoad_B2F_Text_OwenDefeat:
	.string "Somebody turned the lights on? I didn't\n"
	.string "notice.$"

VictoryRoad_B2F_Text_OwenPostBattle:
	.string "I'm a really good lawyer. If a mountain\n"
	.string "ever falls on you, call me.$"

VictoryRoad_B2F_Text_CarolineIntro:
	.string "I don't do teams. I don't do capes. I do\n"
	.string "find people who owe me coffee.$"

VictoryRoad_B2F_Text_CarolineDefeat:
	.string "Great. Now I owe YOU coffee.$"

VictoryRoad_B2F_Text_CarolinePostBattle:
	.string "I came down here to find somebody. It\n"
	.string "wasn't you. Move.$"

VictoryRoad_B2F_Text_JulieIntro:
	.string "I've already got your wallet.$"

VictoryRoad_B2F_Text_JulieDefeat:
	.string "Kidding! … Check anyway.$"

VictoryRoad_B2F_Text_JuliePostBattle:
	.string "I only steal from people who deserve it.\n"
	.string "You're fine.\p"
	.string "That's a nice bag, though.$"

VictoryRoad_B2F_Text_FelixIntro:
	.string "I punched a dragon in the heart once.\n"
	.string "It's how I got this job.$"

VictoryRoad_B2F_Text_FelixDefeat:
	.string "The dragon was nicer about it.$"

VictoryRoad_B2F_Text_FelixPostBattle:
	.string "Did I tell you about the dragon?\p"
	.string "LUKE says I have to stop telling people\n"
	.string "about the dragon.$"

VictoryRoad_B2F_Text_DianneIntro:
	.string "Go ahead. Hit me with everything.\n"
	.string "Everybody wants to try.$"

VictoryRoad_B2F_Text_DianneDefeat:
	.string "SWEET CHRISTMAS.$"

VictoryRoad_B2F_Text_DiannePostBattle:
	.string "DANNY and me, we're for hire. Reasonable\n"
	.string "rates. He works for food.$"

