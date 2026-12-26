VerdanturfTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_OnTransition
	.byte 0

VerdanturfTown_OnTransition:
	call Leader_EventScript_SetUpGreen
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	end

VerdanturfTown_EventScript_Twin::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_TwinTunnelOpen
	msgbox VerdanturfTown_Text_ManTryingToDigTunnel, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_TwinTunnelOpen::
	msgbox VerdanturfTown_Text_ManDugTunnelForLove, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_Man::
	msgbox VerdanturfTown_Text_AirCleanHere, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Camper::
	msgbox VerdanturfTown_Text_MakeBattleTentDebut, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_BoyTunnelOpen
	msgbox VerdanturfTown_Text_GuyTryingToBustThroughCave, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_BoyTunnelOpen::
	msgbox VerdanturfTown_Text_EasyToGetToRustboroNow, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_TownSign::
	msgbox VerdanturfTown_Text_TownSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_WandasHouseSign::
	msgbox VerdanturfTown_Text_WandasHouse, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_BattleTentSign::
	msgbox VerdanturfTown_Text_BattleTentSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_RusturfTunnelSign::
	msgbox VerdanturfTown_Text_RusturfTunnelSign, MSGBOX_SIGN
	end

VerdanturfTown_Text_ManTryingToDigTunnel:
	.string "My papa told me.\p"
	.string "He says this tunnel is full of\n"
	.string "timid POKéMON.\p"
	.string "They get all scared of loud noise and\n"
	.string "make a big uproar.\p"
	.string "So they had to stop the big tunnel\n"
	.string "project.\p"
	.string "But there's one man. He's trying to dig\n"
	.string "the tunnel by himself!$"

VerdanturfTown_Text_ManDugTunnelForLove:
	.string "There was a man who dug a whole tunnel\n"
	.string "for the lady he loved.\p"
	.string "My boyfriend won't even take out the\n"
	.string "trash.$"

VerdanturfTown_Text_AirCleanHere:
	.string "The wind keeps the ash away from here.\n"
	.string "The air is clean, and the nights are\l"
	.string "quiet.\p"
	.string "People come to CAPE TOWN to get well. I\n"
	.string "came for a weekend. That was nine years\l"
	.string "ago.$"

VerdanturfTown_Text_MakeBattleTentDebut:
	.string "My POKéMON and I are on a hot streak,\n"
	.string "so I'm going to make my BATTLE TENT\l"
	.string "debut!\p"
	.string "I've even got a costume.\n"
	.string "No, you can't see it yet.$"

VerdanturfTown_Text_GuyTryingToBustThroughCave:
	.string "Did you see the cave next to the\n"
	.string "POKéMON MART?\p"
	.string "There's a guy in there who's trying to\n"
	.string "bust up boulders so he can bust out\l"
	.string "through to the other side.\p"
	.string "It'd be great if we could go through…\n"
	.string "It'll make it easy to visit EXPO CITY.$"

VerdanturfTown_Text_EasyToGetToRustboroNow:
	.string "That cave next to the POKéMON MART\n"
	.string "is now a tunnel to the other side.\p"
	.string "It's great--it's easy to go shop for\n"
	.string "new TONY TECH products in EXPO CITY\l"
	.string "now.$"

VerdanturfTown_Text_TownSign:
	.string "CAPE TOWN\p"
	.string "“The windswept highlands with the\n"
	.string "sweet fragrance of grass.”$"

VerdanturfTown_Text_WandasHouse:
	.string "WANDA'S HOUSE$"

VerdanturfTown_Text_BattleTentSign:
	.string "BATTLE TENT CAPE TOWN SITE\n"
	.string "“Feast Your Eyes on Battles!”$"

VerdanturfTown_Text_RusturfTunnelSign:
	.string "RUSTURF TUNNEL\n"
	.string "“Linking EXPO CITY and CAPE TOWN\p"
	.string "“The tunnel project has been\n"
	.string "canceled.”$"


@ Registones: people in the redrawn town
CapeTown_EventScript_Laundry::
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, CapeTown_EventScript_LaundryAfter
	msgbox CapeTown_Text_Laundry, MSGBOX_NPC
	end

CapeTown_EventScript_LaundryAfter::
	msgbox CapeTown_Text_LaundryAfter, MSGBOX_NPC
	end

CapeTown_Text_Laundry:
	.string "Don't touch the red one! It bites.\p"
	.string "…It's still wet. That's what I meant.$"

CapeTown_Text_LaundryAfter:
	.string "Everybody wants a cape now that the\n"
	.string "tunnel's open.\p"
	.string "I had to buy a longer rope.$"

CapeTown_EventScript_Painter::
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, CapeTown_EventScript_PainterAfter
	msgbox CapeTown_Text_Painter, MSGBOX_NPC
	end

CapeTown_EventScript_PainterAfter::
	msgbox CapeTown_Text_PainterAfter, MSGBOX_NPC
	end

CapeTown_Text_Painter:
	.string "Red, yellow, blue, green, purple.\p"
	.string "I've painted this street eleven times,\n"
	.string "and somebody always sneezes.$"

CapeTown_Text_PainterAfter:
	.string "I sold a painting to a lady from EXPO\n"
	.string "CITY! She hung it upside down.\p"
	.string "It's better that way.$"

CapeTown_EventScript_Window::
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, CapeTown_EventScript_WindowAfter
	msgbox CapeTown_Text_Window, MSGBOX_NPC
	end

CapeTown_EventScript_WindowAfter::
	msgbox CapeTown_Text_WindowAfter, MSGBOX_NPC
	end

CapeTown_Text_Window:
	.string "That big round window opens at night.\n"
	.string "I saw a man fly out of it!\p"
	.string "Mom says he was cleaning it.$"

CapeTown_Text_WindowAfter:
	.string "The man in the big house waved at me!\n"
	.string "With six hands.\p"
	.string "Mom says I need glasses.$"

