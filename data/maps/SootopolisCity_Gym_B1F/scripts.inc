SootopolisCity_Gym_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EisenCity_GymB1F_OnFrame
	.byte 0

EisenCity_GymB1F_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EisenCity_GymB1F_EventScript_Landed
	.2byte 0

@ The first time you fall, MAGNUS says something about it
EisenCity_GymB1F_EventScript_Landed::
	lockall
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_FELL_THROUGH_MAGNUS_FLOOR, EisenCity_GymB1F_EventScript_LandedAgain
	setflag FLAG_FELL_THROUGH_MAGNUS_FLOOR
	delay 30
	msgbox EisenCity_GymB1F_Text_OnceEach, MSGBOX_DEFAULT
EisenCity_GymB1F_EventScript_LandedAgain::
	releaseall
	end

EisenCity_GymB1F_EventScript_Otis::
	trainerbattle_single TRAINER_ANDREA, EisenCity_GymB1F_Text_OtisIntro, EisenCity_GymB1F_Text_OtisDefeat
	msgbox EisenCity_GymB1F_Text_OtisPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Kitty::
	trainerbattle_single TRAINER_CONNIE, EisenCity_GymB1F_Text_KittyIntro, EisenCity_GymB1F_Text_KittyDefeat
	msgbox EisenCity_GymB1F_Text_KittyPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Todd::
	trainerbattle_single TRAINER_DAPHNE, EisenCity_GymB1F_Text_ToddIntro, EisenCity_GymB1F_Text_ToddDefeat
	msgbox EisenCity_GymB1F_Text_ToddPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Fred::
	trainerbattle_single TRAINER_ANNIKA, EisenCity_GymB1F_Text_FredIntro, EisenCity_GymB1F_Text_FredDefeat
	msgbox EisenCity_GymB1F_Text_FredPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Lance::
	trainerbattle_single TRAINER_CRISSY, EisenCity_GymB1F_Text_LanceIntro, EisenCity_GymB1F_Text_LanceDefeat
	msgbox EisenCity_GymB1F_Text_LancePost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Angel::
	trainerbattle_single TRAINER_TIFFANY, EisenCity_GymB1F_Text_AngelIntro, EisenCity_GymB1F_Text_AngelDefeat
	msgbox EisenCity_GymB1F_Text_AngelPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_John::
	trainerbattle_single TRAINER_BETHANY, EisenCity_GymB1F_Text_JohnIntro, EisenCity_GymB1F_Text_JohnDefeat
	msgbox EisenCity_GymB1F_Text_JohnPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Emma::
	trainerbattle_single TRAINER_OLIVIA, EisenCity_GymB1F_Text_EmmaIntro, EisenCity_GymB1F_Text_EmmaDefeat
	msgbox EisenCity_GymB1F_Text_EmmaPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Janos::
	trainerbattle_single TRAINER_BRIDGET, EisenCity_GymB1F_Text_JanosIntro, EisenCity_GymB1F_Text_JanosDefeat
	msgbox EisenCity_GymB1F_Text_JanosPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_EventScript_Raven::
	trainerbattle_single TRAINER_BRIANNA, EisenCity_GymB1F_Text_RavenIntro, EisenCity_GymB1F_Text_RavenDefeat
	msgbox EisenCity_GymB1F_Text_RavenPost, MSGBOX_AUTOCLOSE
	end

EisenCity_GymB1F_Text_OnceEach:
	.string "A voice comes down through the ceiling.\p"
	.string "MAGNUS: One time each. That is the only\n"
	.string "rule.\p"
	.string "The ladder is at the bottom, on the\n"
	.string "right.$"

EisenCity_GymB1F_Text_OtisIntro:
	.string "OTIS: I'm only here to fit the elevator!\n"
	.string "I stepped on the wrong plate last\l"
	.string "TUESDAY!$"

EisenCity_GymB1F_Text_OtisDefeat:
	.string "I just want my toolbox back!$"

EisenCity_GymB1F_Text_OtisPost:
	.string "OTIS: Here's how it works. Step on every\n"
	.string "plate ONE time, and he gives you stairs.\p"
	.string "I worked it out days ago. I'm just very\n"
	.string "bad at it.$"

EisenCity_GymB1F_Text_KittyIntro:
	.string "KITTY: I didn't fall. I went through the\n"
	.string "floor on purpose!$"

EisenCity_GymB1F_Text_KittyDefeat:
	.string "That one went right through me!$"

EisenCity_GymB1F_Text_KittyPost:
	.string "KITTY: Walls, floors, ceilings… They're\n"
	.string "all doors if you believe in yourself.$"

EisenCity_GymB1F_Text_ToddIntro:
	.string "TODD: I like it down here. It's dark and\n"
	.string "nobody asks why I'm sticky.$"

EisenCity_GymB1F_Text_ToddDefeat:
	.string "Croak…$"

EisenCity_GymB1F_Text_ToddPost:
	.string "TODD: I jumped over the whole first\n"
	.string "room once.\p"
	.string "MAGNUS said it was cheating. And gross.$"

EisenCity_GymB1F_Text_FredIntro:
	.string "FRED: Nothing moves me. NOTHING.$"

EisenCity_GymB1F_Text_FredDefeat:
	.string "You moved me. I feel moved.$"

EisenCity_GymB1F_Text_FredPost:
	.string "FRED: MAGNUS holds the plates up with\n"
	.string "his mind, you know.\p"
	.string "When I step on one, I can hear him say\n"
	.string "“oof.”$"

EisenCity_GymB1F_Text_LanceIntro:
	.string "LANCE: Feel that rumble? That's not an\n"
	.string "earthquake. That's me.$"

EisenCity_GymB1F_Text_LanceDefeat:
	.string "Okay. THAT was an earthquake.$"

EisenCity_GymB1F_Text_LancePost:
	.string "LANCE: I asked if I could shake the\n"
	.string "plates a little. To make it harder.\p"
	.string "MAGNUS said no before I finished\n"
	.string "asking.$"

EisenCity_GymB1F_Text_AngelIntro:
	.string "ANGEL: I could fly right over that\n"
	.string "floor. MAGNUS said no flying.\p"
	.string "So I fell. With style.$"

EisenCity_GymB1F_Text_AngelDefeat:
	.string "That wasn't very graceful of me.$"

EisenCity_GymB1F_Text_AngelPost:
	.string "ANGEL: He says anybody can fly over a\n"
	.string "problem. He wants to see you walk\l"
	.string "through one.$"

EisenCity_GymB1F_Text_JohnIntro:
	.string "JOHN: I can control any fire in the\n"
	.string "world! I just can't start one.\p"
	.string "That's what the HEATMOR is for.$"

EisenCity_GymB1F_Text_JohnDefeat:
	.string "And we're out of fluid.$"

EisenCity_GymB1F_Text_JohnPost:
	.string "JOHN: DURANT is a STEEL type. HEATMOR\n"
	.string "eats DURANT.\p"
	.string "I didn't read the POKéDEX before I made\n"
	.string "this team.$"

EisenCity_GymB1F_Text_EmmaIntro:
	.string "EMMA: Go on, say what you're thinking.\n"
	.string "Oh, don't bother, darling. I heard it.$"

EisenCity_GymB1F_Text_EmmaDefeat:
	.string "I did NOT see that coming.$"

EisenCity_GymB1F_Text_EmmaPost:
	.string "EMMA: I can hear everybody's thoughts\n"
	.string "in this city. All but one.\p"
	.string "Why do you think MAGNUS never takes\n"
	.string "that helmet off?$"

EisenCity_GymB1F_Text_JanosIntro:
	.string "JANOS: …$"

EisenCity_GymB1F_Text_JanosDefeat:
	.string "… … !$"

EisenCity_GymB1F_Text_JanosPost:
	.string "JANOS: …\p"
	.string "{NARRATOR}JANOS holds out his hand. There's a tiny\n"
	.string "tornado in it.\p"
	.string "{NARRATOR}It takes a bow.$"

EisenCity_GymB1F_Text_RavenIntro:
	.string "RAVEN: Have we met? Don't worry if you\n"
	.string "can't tell. This wasn't my face this\l"
	.string "morning.$"

EisenCity_GymB1F_Text_RavenDefeat:
	.string "You saw right through me.$"

EisenCity_GymB1F_Text_RavenPost:
	.string "RAVEN: Everybody always asked me to\n"
	.string "look like somebody else.\p"
	.string "MAGNUS said I looked fine. So I stayed.$"

