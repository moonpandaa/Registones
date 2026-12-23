PetalburgCity_House2_MapScripts::
	.byte 0

PetalburgCity_House2_EventScript_Woman::
	msgbox PetalburgCity_House2_Text_NormanBecameGymLeader, MSGBOX_NPC
	end

PetalburgCity_House2_EventScript_SchoolKid::
	msgbox PetalburgCity_House2_Text_BattledNormanOnce, MSGBOX_NPC
	end

PetalburgCity_House2_Text_NormanBecameGymLeader:
	.string "DR. OTTO runs the LAIR here. And the lab\n"
	.string "under it.\p"
	.string "He's always building something down\n"
	.string "there. Lately the lights flicker.$"

PetalburgCity_House2_Text_BattledNormanOnce:
	.string "I battled DR. OTTO once. Lost in\n"
	.string "about thirty seconds.\p"
	.string "He was checking his watch the whole\n"
	.string "time. Didn't even look up.$"

