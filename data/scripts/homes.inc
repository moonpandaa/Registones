@ Registones: the people at home in the redrawn cities. Written by scripts/cities/homes.py

Frisco_Home1_MapScripts::
	.byte 0

Frisco_Home1_EventScript_1::
	msgbox Frisco_Home1_Text_1, MSGBOX_NPC
	end

Frisco_Home1_Text_1:
	.string "Come in, come in! Mind the stairs.\n"
	.string "Mind the other stairs, too.\p"
	.string "Everything in this town goes up.\n"
	.string "Except the rent. No, wait. That does,\l"
	.string "too.$"


Frisco_Home2_MapScripts::
	.byte 0

Frisco_Home2_EventScript_1::
	msgbox Frisco_Home2_Text_1, MSGBOX_NPC
	end

Frisco_Home2_Text_1:
	.string "I've driven the cable car for forty\n"
	.string "years. Up the hill, then down the\l"
	.string "hill.\p"
	.string "People ask if I ever get bored. I\n"
	.string "tell them to wait until it's going\l"
	.string "down.$"

Frisco_Home2_EventScript_2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox Frisco_Home2_Text_2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Frisco_Home2_Text_2:
	.string "SLOWPOKE: …\p"
	.string "It has been waiting for the cable car\n"
	.string "since Monday.$"


Frisco_Home3_MapScripts::
	.byte 0

Frisco_Home3_EventScript_1::
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, Frisco_Home3_EventScript_1After
	msgbox Frisco_Home3_Text_1, MSGBOX_NPC
	end

Frisco_Home3_EventScript_1After::
	msgbox Frisco_Home3_Text_1After, MSGBOX_NPC
	end

Frisco_Home3_Text_1After:
	.string "The black stuff dried up overnight. I\n"
	.string "kept a little in a jar.\p"
	.string "…The jar was empty this morning.\n"
	.string "Don't tell my wife.$"

Frisco_Home3_Text_1:
	.string "Something black was dripping down my\n"
	.string "chimney. It had TEETH, I tell you!\p"
	.string "Nobody believes me.$"


Frisco_Home4_MapScripts::
	.byte 0

Frisco_Home4_EventScript_1::
	msgbox Frisco_Home4_Text_1, MSGBOX_NPC
	end

Frisco_Home4_Text_1:
	.string "Shh! I'm starting a company. Right\n"
	.string "here, in this room!\p"
	.string "It's an app that tells you if your\n"
	.string "POKéMON is a POKéMON.\p"
	.string "I already have two million in\n"
	.string "funding.$"


Frisco_Home5_MapScripts::
	.byte 0

Frisco_Home5_EventScript_1::
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, Frisco_Home5_EventScript_1After
	msgbox Frisco_Home5_Text_1, MSGBOX_NPC
	end

Frisco_Home5_EventScript_1After::
	msgbox Frisco_Home5_Text_1After, MSGBOX_NPC
	end

Frisco_Home5_Text_1After:
	.string "You talked to EDDY? How did he look?\p"
	.string "Hungry? …Yes. That sounds like him.$"

Frisco_Home5_Text_1:
	.string "I used to write with a man called\n"
	.string "EDDY. Great reporter. Terrible lunch\l"
	.string "guest.\p"
	.string "He'd argue with somebody who wasn't\n"
	.string "there. And then he'd LOSE.$"


Frisco_Home6_MapScripts::
	.byte 0

Frisco_Home6_EventScript_1::
	msgbox Frisco_Home6_Text_1, MSGBOX_NPC
	end

Frisco_Home6_Text_1:
	.string "Three houses in a row, all painted by\n"
	.string "my grandmother. This one's yellow\l"
	.string "because she ran out of pink.\p"
	.string "They put us on every postcard, and\n"
	.string "nobody ever sends me one.$"


Frisco_Home7_MapScripts::
	.byte 0

Frisco_Home7_EventScript_1::
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, Frisco_Home7_EventScript_1After
	msgbox Frisco_Home7_Text_1, MSGBOX_NPC
	end

Frisco_Home7_EventScript_1After::
	msgbox Frisco_Home7_Text_1After, MSGBOX_NPC
	end

Frisco_Home7_Text_1After:
	.string "My starter calmed down! The bread\n"
	.string "smells like bread again.\p"
	.string "Whatever you did at that church,\n"
	.string "thank you.$"

Frisco_Home7_Text_1:
	.string "Sourdough! The starter is older than\n"
	.string "I am. It lives in that pot, and I\l"
	.string "feed it twice a day.\p"
	.string "Last week it grew. A lot. I'm a\n"
	.string "little afraid of it.$"


Frisco_Home8_MapScripts::
	.byte 0

Frisco_Home8_EventScript_1::
	msgbox Frisco_Home8_Text_1, MSGBOX_NPC
	end

Frisco_Home8_Text_1:
	.string "An ant took my cookie! It carried it\n"
	.string "right under the wall!\p"
	.string "It WAVED at me, too.$"

Frisco_Home8_EventScript_2::
	msgbox Frisco_Home8_Text_2, MSGBOX_NPC
	end

Frisco_Home8_Text_2:
	.string "He says the ants in this town work\n"
	.string "for somebody. Children have such\l"
	.string "imagination.\p"
	.string "…Did you hear tiny footsteps?$"


Frisco_Home9_MapScripts::
	.byte 0

Frisco_Home9_EventScript_1::
	msgbox Frisco_Home9_Text_1, MSGBOX_NPC
	end

Frisco_Home9_Text_1:
	.string "I only listen to bands that haven't\n"
	.string "started yet.\p"
	.string "You wouldn't know them. THEY don't\n"
	.string "know them.$"


Frisco_Home10_MapScripts::
	.byte 0

Frisco_Home10_EventScript_1::
	msgbox Frisco_Home10_Text_1, MSGBOX_NPC
	end

Frisco_Home10_Text_1:
	.string "The fog came in through my window,\n"
	.string "sat down, and stayed for dinner.\p"
	.string "That's not a joke. That's just FRISCO\n"
	.string "SPRINGS.$"


Frisco_Home11_MapScripts::
	.byte 0

Frisco_Home11_EventScript_1::
	msgbox Frisco_Home11_Text_1, MSGBOX_NPC
	end

Frisco_Home11_Text_1:
	.string "I can see the red bridge from my bed!\n"
	.string "Every morning I count the cars.\p"
	.string "Today I got to four hundred. Then it\n"
	.string "was lunch.$"


Frisco_Home12_MapScripts::
	.byte 0

Frisco_Home12_EventScript_1::
	goto_if_set FLAG_DEFEATED_LAVARIDGE_GYM, Frisco_Home12_EventScript_1After
	msgbox Frisco_Home12_Text_1, MSGBOX_NPC
	end

Frisco_Home12_EventScript_1After::
	msgbox Frisco_Home12_Text_1After, MSGBOX_NPC
	end

Frisco_Home12_Text_1After:
	.string "That EDDY fellow came by and paid for\n"
	.string "the chocolate!\p"
	.string "In coins. Sticky ones.$"

Frisco_Home12_Text_1:
	.string "A guy with a huge grin ate at my\n"
	.string "table last night. He had chocolate.\l"
	.string "ALL the chocolate.\p"
	.string "He was very polite about it. Both of\n"
	.string "him.$"


Frisco_Home13_MapScripts::
	.byte 0

Frisco_Home13_EventScript_1::
	msgbox Frisco_Home13_Text_1, MSGBOX_NPC
	end

Frisco_Home13_Text_1:
	.string "I collect doorknobs. Go on, laugh.\n"
	.string "Everybody does.\p"
	.string "But who do they call when their door\n"
	.string "won't open?$"


Oaktown_Home1_MapScripts::
	.byte 0

Oaktown_Home1_EventScript_1::
	msgbox Oaktown_Home1_Text_1, MSGBOX_NPC
	end

Oaktown_Home1_Text_1:
	.string "This building has six floors and one\n"
	.string "good hoop. You can guess where\l"
	.string "everybody is.\p"
	.string "I raised four kids up here. All of\n"
	.string "them can dunk on me now.$"

Oaktown_Home1_EventScript_2::
	goto_if_set FLAG_DEFEATED_DEWFORD_GYM, Oaktown_Home1_EventScript_2After
	msgbox Oaktown_Home1_Text_2, MSGBOX_NPC
	end

Oaktown_Home1_EventScript_2After::
	msgbox Oaktown_Home1_Text_2After, MSGBOX_NPC
	end

Oaktown_Home1_Text_2After:
	.string "The purple rocks are gone from our\n"
	.string "court! I kept a little one.\p"
	.string "It hums when I'm sad. Isn't that\n"
	.string "nice?$"

Oaktown_Home1_Text_2:
	.string "When I grow up I'm going to be a\n"
	.string "queen and a scientist! On the same\l"
	.string "day!$"


Octavia_Home1_MapScripts::
	.byte 0

Octavia_Home1_EventScript_1::
	msgbox Octavia_Home1_Text_1, MSGBOX_NPC
	end

Octavia_Home1_Text_1:
	.string "Welcome to the best noodles by the\n"
	.string "lake! We're closed.\p"
	.string "We're always closed when I'm eating\n"
	.string "them.$"

Octavia_Home1_EventScript_2::
	msgbox Octavia_Home1_Text_2, MSGBOX_NPC
	end

Octavia_Home1_Text_2:
	.string "DR. OTTO taught my science class\n"
	.string "once. He graded our papers, wiped the\l"
	.string "board, watered the plant and ate a\l"
	.string "sandwich.\p"
	.string "All at the same time!$"


Octavia_Home2_MapScripts::
	.byte 0

Octavia_Home2_EventScript_1::
	msgbox Octavia_Home2_Text_1, MSGBOX_NPC
	end

Octavia_Home2_Text_1:
	.string "I moved here for the quiet water. The\n"
	.string "statue on the pier looks right into\l"
	.string "my bedroom.\p"
	.string "It has very kind eyes, for an\n"
	.string "octopus.$"

Octavia_Home2_EventScript_2::
	goto_if_set FLAG_DEFEATED_PETALBURG_GYM, Octavia_Home2_EventScript_2After
	msgbox Octavia_Home2_Text_2, MSGBOX_NPC
	end

Octavia_Home2_EventScript_2After::
	msgbox Octavia_Home2_Text_2After, MSGBOX_NPC
	end

Octavia_Home2_Text_2After:
	.string "The lights stay on now! I almost miss\n"
	.string "the metal footsteps.\p"
	.string "Almost.$"

Octavia_Home2_Text_2:
	.string "My lights go out every evening at\n"
	.string "eight. Then something metal walks\l"
	.string "past my window.\p"
	.string "I just say good night to it.$"


Octavia_Home3_MapScripts::
	.byte 0

Octavia_Home3_EventScript_1::
	msgbox Octavia_Home3_Text_1, MSGBOX_NPC
	end

Octavia_Home3_Text_1:
	.string "I walked here from OCTAVIA WOODS.\n"
	.string "Took me ten minutes. I told my wife\l"
	.string "it took a week.\p"
	.string "Be a friend and don't say anything.$"

Octavia_Home3_EventScript_2::
	msgbox Octavia_Home3_Text_2, MSGBOX_NPC
	end

Octavia_Home3_Text_2:
	.string "I sold flowers downstairs for thirty\n"
	.string "years. OTTO bought one for his wife\l"
	.string "every single Friday.\p"
	.string "He was such a gentle boy. Two hands\n"
	.string "were enough for him, then.$"


Octavia_Home4_MapScripts::
	.byte 0

Octavia_Home4_EventScript_1::
	msgbox Octavia_Home4_Text_1, MSGBOX_NPC
	end

Octavia_Home4_Text_1:
	.string "This is a shop! I sell shells. Or I\n"
	.string "will, when I've found some.\p"
	.string "Right now I sell one shell. It isn't\n"
	.string "for sale.$"

Octavia_Home4_EventScript_2::
	msgbox Octavia_Home4_Text_2, MSGBOX_NPC
	end

Octavia_Home4_Text_2:
	.string "There is a laboratory with a hole in\n"
	.string "its roof up the street. I sleep with\l"
	.string "my shoes on.\p"
	.string "If you hear a hum, that's normal. If\n"
	.string "the hum STOPS, run.$"


Alpenwald_Home1_MapScripts::
	.byte 0

Alpenwald_Home1_EventScript_1::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_Home1_EventScript_1After
	msgbox Alpenwald_Home1_Text_1, MSGBOX_NPC
	end

Alpenwald_Home1_EventScript_1After::
	msgbox Alpenwald_Home1_Text_1After, MSGBOX_NPC
	end

Alpenwald_Home1_Text_1After:
	.string "I found all my birds again! They were\n"
	.string "in the drawer the whole time.\p"
	.string "Funny, isn't it?$"

Alpenwald_Home1_Text_1:
	.string "I carve clocks. A little bird comes\n"
	.string "out and tells you that you're late.\p"
	.string "The men in gray wanted one that says\n"
	.string "when everybody has to be home. I told\l"
	.string "them I'd run out of birds.$"


Alpenwald_Home2_MapScripts::
	.byte 0

Alpenwald_Home2_EventScript_1::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_Home2_EventScript_1After
	msgbox Alpenwald_Home2_Text_1, MSGBOX_NPC
	end

Alpenwald_Home2_EventScript_1After::
	msgbox Alpenwald_Home2_Text_1After, MSGBOX_NPC
	end

Alpenwald_Home2_Text_1After:
	.string "Leave the door open, dear! Let them\n"
	.string "all hear us!\p"
	.string "And there's soup. There was always\n"
	.string "soup.$"

Alpenwald_Home2_Text_1:
	.string "Quick, shut the door! It's cold, and\n"
	.string "they listen.\p"
	.string "If anybody asks, you're my grandchild\n"
	.string "and you came for soup.$"


Alpenwald_Home3_MapScripts::
	.byte 0

Alpenwald_Home3_EventScript_1::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_Home3_EventScript_1After
	msgbox Alpenwald_Home3_Text_1, MSGBOX_NPC
	end

Alpenwald_Home3_EventScript_1After::
	msgbox Alpenwald_Home3_Text_1After, MSGBOX_NPC
	end

Alpenwald_Home3_Text_1After:
	.string "The bell is back where it belongs. It\n"
	.string "has a dent in it now.\p"
	.string "I like it better that way. It sounds\n"
	.string "like somebody who got through\l"
	.string "something.$"

Alpenwald_Home3_Text_1:
	.string "They took the bell down and hung\n"
	.string "their banner in its place.\p"
	.string "So we sing louder. That's all. We\n"
	.string "just sing louder.$"

Alpenwald_Home3_EventScript_2::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_Home3_EventScript_2After
	msgbox Alpenwald_Home3_Text_2, MSGBOX_NPC
	end

Alpenwald_Home3_EventScript_2After::
	msgbox Alpenwald_Home3_Text_2After, MSGBOX_NPC
	end

Alpenwald_Home3_Text_2After:
	.string "They're all home. All of them.\p"
	.string "So tonight I'm lighting one for you.$"

Alpenwald_Home3_Text_2:
	.string "I light one candle for every neighbor\n"
	.string "who had to hide.\p"
	.string "I'm on my third box.$"


Alpenwald_Home4_MapScripts::
	.byte 0

Alpenwald_Home4_EventScript_1::
	msgbox Alpenwald_Home4_Text_1, MSGBOX_NPC
	end

Alpenwald_Home4_Text_1:
	.string "I make cheese. The holes are where\n"
	.string "the good ideas got out.$"

Alpenwald_Home4_EventScript_2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox Alpenwald_Home4_Text_2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Alpenwald_Home4_Text_2:
	.string "MILTANK: Moooo!$"


Alpenwald_Home5_MapScripts::
	.byte 0

Alpenwald_Home5_EventScript_1::
	goto_if_set FLAG_DEFEATED_FORTREE_GYM, Alpenwald_Home5_EventScript_1After
	msgbox Alpenwald_Home5_Text_1, MSGBOX_NPC
	end

Alpenwald_Home5_EventScript_1After::
	msgbox Alpenwald_Home5_Text_1After, MSGBOX_NPC
	end

Alpenwald_Home5_Text_1After:
	.string "The people behind the cupboard went\n"
	.string "home. They left me a wooden horse!\p"
	.string "I miss them. They were good at cards.$"

Alpenwald_Home5_Text_1:
	.string "There's a room behind the cupboard!\n"
	.string "I'm not allowed to say who's in it!\p"
	.string "…Oh no.$"


Harbourton_Home1_MapScripts::
	.byte 0

Harbourton_Home1_EventScript_1::
	msgbox Harbourton_Home1_Text_1, MSGBOX_NPC
	end

Harbourton_Home1_Text_1:
	.string "Every house on this street is a\n"
	.string "different color. That's so sailors\l"
	.string "know which one is theirs.\p"
	.string "Mine's the blue one. I've gone into\n"
	.string "the red one eleven times.$"


Harbourton_Home2_MapScripts::
	.byte 0

Harbourton_Home2_EventScript_1::
	msgbox Harbourton_Home2_Text_1, MSGBOX_NPC
	end

Harbourton_Home2_Text_1:
	.string "I heard the circus tent all night.\n"
	.string "First the music, then the POKéMON,\l"
	.string "then the clapping.\p"
	.string "I bought a ticket so that I'd at\n"
	.string "least get to see it.$"


Harbourton_Home3_MapScripts::
	.byte 0

Harbourton_Home3_EventScript_1::
	msgbox Harbourton_Home3_Text_1, MSGBOX_NPC
	end

Harbourton_Home3_Text_1:
	.string "This is the red house! A sailor walks\n"
	.string "in here all the time and takes off\l"
	.string "his boots.\p"
	.string "We just let him. He tells good\n"
	.string "stories.$"


Harbourton_Home4_MapScripts::
	.byte 0

Harbourton_Home4_EventScript_1::
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, Harbourton_Home4_EventScript_1After
	msgbox Harbourton_Home4_Text_1, MSGBOX_NPC
	end

Harbourton_Home4_EventScript_1After::
	msgbox Harbourton_Home4_Text_1After, MSGBOX_NPC
	end

Harbourton_Home4_Text_1After:
	.string "The black coats are out of the\n"
	.string "harbor! My broom and I are resting\l"
	.string "now.$"

Harbourton_Home4_Text_1:
	.string "Those people in black came to my door\n"
	.string "and wanted to count my POKéMON.\p"
	.string "I counted to three, and then I got my\n"
	.string "broom.$"


Harbourton_Home5_MapScripts::
	.byte 0

Harbourton_Home5_EventScript_1::
	msgbox Harbourton_Home5_Text_1, MSGBOX_NPC
	end

Harbourton_Home5_Text_1:
	.string "I paint the sea. Every day a new\n"
	.string "painting, every day the same sea.\p"
	.string "Look closely. In that one I got the\n"
	.string "blue right.$"


Harbourton_Home6_MapScripts::
	.byte 0

Harbourton_Home6_EventScript_1::
	msgbox Harbourton_Home6_Text_1, MSGBOX_NPC
	end

Harbourton_Home6_Text_1:
	.string "My window is next to the POKéMON\n"
	.string "CENTER. I hear the ding, ding, ding,\l"
	.string "ding, ding in my sleep!\p"
	.string "I sleep really well.$"


Harbourton_Home7_MapScripts::
	.byte 0

Harbourton_Home7_EventScript_1::
	msgbox Harbourton_Home7_Text_1, MSGBOX_NPC
	end

Harbourton_Home7_Text_1:
	.string "I built half the ships in that yard.\n"
	.string "The other half floats better.\p"
	.string "Go on, laugh. The sea did.$"


Harbourton_Home8_MapScripts::
	.byte 0

Harbourton_Home8_EventScript_1::
	msgbox Harbourton_Home8_Text_1, MSGBOX_NPC
	end

Harbourton_Home8_Text_1:
	.string "I run the third tent in the market.\n"
	.string "The secret is to put the ugly fruit\l"
	.string "on top.\p"
	.string "Then people feel sorry for it.$"


Harbourton_Home9_MapScripts::
	.byte 0

Harbourton_Home9_EventScript_1::
	msgbox Harbourton_Home9_Text_1, MSGBOX_NPC
	end

Harbourton_Home9_Text_1:
	.string "From the kitchen you can see the big\n"
	.string "white ship. One day I'll be on it,\l"
	.string "waving at this window.\p"
	.string "And then I'll miss this window.\n"
	.string "That's how it goes.$"


Harbourton_Home10_MapScripts::
	.byte 0

Harbourton_Home10_EventScript_1::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox Harbourton_Home10_Text_1, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Harbourton_Home10_Text_1:
	.string "WINGULL: Kwaaa!$"

Harbourton_Home10_EventScript_2::
	msgbox Harbourton_Home10_Text_2, MSGBOX_NPC
	end

Harbourton_Home10_Text_2:
	.string "He flew in on a stormy night and\n"
	.string "never left. He pays his rent in fish.$"


Harbourton_Home11_MapScripts::
	.byte 0

Harbourton_Home11_EventScript_1::
	msgbox Harbourton_Home11_Text_1, MSGBOX_NPC
	end

Harbourton_Home11_Text_1:
	.string "The beach is right there! I can smell\n"
	.string "it! And I have to do MATH!\p"
	.string "What's seven times eight? …Please?$"


Harbourton_Home12_MapScripts::
	.byte 0

Harbourton_Home12_EventScript_1::
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, Harbourton_Home12_EventScript_1After
	msgbox Harbourton_Home12_Text_1, MSGBOX_NPC
	end

Harbourton_Home12_EventScript_1After::
	msgbox Harbourton_Home12_Text_1After, MSGBOX_NPC
	end

Harbourton_Home12_Text_1After:
	.string "That ship without lights hasn't come\n"
	.string "back since you were at the docks.\p"
	.string "So now I wave at all of them.$"

Harbourton_Home12_Text_1:
	.string "Careful, it's three hundred steps to\n"
	.string "the top. I only count the ones going\l"
	.string "up.\p"
	.string "Some nights a ship without lights\n"
	.string "goes by. I don't wave at that one.$"


Salem_Home1_MapScripts::
	.byte 0

Salem_Home1_EventScript_1::
	goto_if_set FLAG_HIDE_LILYCOVE_CITY_AQUA_GRUNTS, Salem_Home1_EventScript_1After
	msgbox Salem_Home1_Text_1, MSGBOX_NPC
	end

Salem_Home1_EventScript_1After::
	msgbox Salem_Home1_Text_1After, MSGBOX_NPC
	end

Salem_Home1_Text_1After:
	.string "The men in helmets wanted to know how\n"
	.string "the light works. I said nobody knows.\p"
	.string "They wrote down “nobody.” They're\n"
	.string "still looking for them.$"

Salem_Home1_Text_1:
	.string "The light went out in the year of the\n"
	.string "big storm. It still turns on by\l"
	.string "itself at midnight.\p"
	.string "I bring it tea. It would be rude not\n"
	.string "to.$"


Eisen_Home1_MapScripts::
	.byte 0

Eisen_Home1_EventScript_1::
	msgbox Eisen_Home1_Text_1, MSGBOX_NPC
	end

Eisen_Home1_Text_1:
	.string "Welcome to the EISEN WORKS! Every\n"
	.string "nail in this city was born in here.\p"
	.string "Mind your buttons. The floor magnet\n"
	.string "is on.$"

Eisen_Home1_EventScript_2::
	goto_if_set FLAG_BADGE08_GET, Eisen_Home1_EventScript_2After
	msgbox Eisen_Home1_Text_2, MSGBOX_NPC
	end

Eisen_Home1_EventScript_2After::
	msgbox Eisen_Home1_Text_2After, MSGBOX_NPC
	end

Eisen_Home1_Text_2After:
	.string "Forty lamps, nine roofs and one tram.\n"
	.string "We straightened all of it in a week!\p"
	.string "MAGNUS sent flowers. Iron ones.\n"
	.string "They're beautiful.$"

Eisen_Home1_Text_2:
	.string "We pour steel at dawn, MAGNUS bends\n"
	.string "it at noon, and we pour it again at\l"
	.string "dawn.\p"
	.string "It's steady work. I'll give him that.$"

Eisen_Home1_EventScript_3::
	msgbox Eisen_Home1_Text_3, MSGBOX_NPC
	end

Eisen_Home1_Text_3:
	.string "I'm the new apprentice! I'm not\n"
	.string "allowed to touch anything yet.\p"
	.string "So I look at things. Very hard.$"


Eisen_Home2_MapScripts::
	.byte 0

Eisen_Home2_EventScript_1::
	msgbox Eisen_Home2_Text_1, MSGBOX_NPC
	end

Eisen_Home2_Text_1:
	.string "My late husband made this stove out\n"
	.string "of a ship. It still smells like the\l"
	.string "sea when it rains.\p"
	.string "And in here it always rains. We live\n"
	.string "in a crater, dear.$"

Eisen_Home2_EventScript_2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MAGNEMITE, CRY_MODE_NORMAL
	msgbox Eisen_Home2_Text_2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Eisen_Home2_Text_2:
	.string "MAGNEMITE: Bzzzt.\p"
	.string "It is holding up all the spoons in\n"
	.string "the kitchen.$"


Cape_Home1_MapScripts::
	.byte 0

Cape_Home1_EventScript_1::
	msgbox Cape_Home1_Text_1, MSGBOX_NPC
	end

Cape_Home1_Text_1:
	.string "Every cape in TITAN is sewn on this\n"
	.string "street, dear. Heroes, waiters,\l"
	.string "magicians. They all wear mine.\p"
	.string "Villains, too. They always want the\n"
	.string "collar higher.$"

Cape_Home1_EventScript_2::
	msgbox Cape_Home1_Text_2, MSGBOX_NPC
	end

Cape_Home1_Text_2:
	.string "I tested a cape by jumping off the\n"
	.string "bed.\p"
	.string "It works great until the floor.$"


Cape_Home2_MapScripts::
	.byte 0

Cape_Home2_EventScript_1::
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, Cape_Home2_EventScript_1After
	msgbox Cape_Home2_Text_1, MSGBOX_NPC
	end

Cape_Home2_EventScript_1After::
	msgbox Cape_Home2_Text_1After, MSGBOX_NPC
	end

Cape_Home2_Text_1After:
	.string "The tunnel's open! I sold thirty\n"
	.string "capes in EXPO CITY.\p"
	.string "MR. TONY said a cape is a terrible\n"
	.string "idea near an engine. Then he bought\l"
	.string "two.$"

Cape_Home2_Text_1:
	.string "My last cape flew out of the window.\n"
	.string "There wasn't any wind.\p"
	.string "I didn't chase it. It looked like it\n"
	.string "knew where it was going.$"


Cape_Home3_MapScripts::
	.byte 0

Cape_Home3_EventScript_1::
	msgbox Cape_Home3_Text_1, MSGBOX_NPC
	end

Cape_Home3_Text_1:
	.string "Sit, sit! Curry with apricots, the\n"
	.string "way my mother made it.\p"
	.string "People smell it from the ship and\n"
	.string "swim over.$"

Cape_Home3_EventScript_2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PELIPPER, CRY_MODE_NORMAL
	msgbox Cape_Home3_Text_2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Cape_Home3_Text_2:
	.string "PELIPPER: Kwaaa!\p"
	.string "It has a whole curry in its beak. It\n"
	.string "isn't sorry.$"


Cape_Home4_MapScripts::
	.byte 0

Cape_Home4_EventScript_1::
	msgbox Cape_Home4_Text_1, MSGBOX_NPC
	end

Cape_Home4_Text_1:
	.string "We painted the houses so the\n"
	.string "fishermen could find the right door\l"
	.string "at night.\p"
	.string "Mine's green. I still walk into the\n"
	.string "blue one.$"

Cape_Home4_EventScript_2::
	msgbox Cape_Home4_Text_2, MSGBOX_NPC
	end

Cape_Home4_Text_2:
	.string "He does. Every Friday.$"


Cape_Home5_MapScripts::
	.byte 0

Cape_Home5_EventScript_1::
	msgbox Cape_Home5_Text_1, MSGBOX_NPC
	end

Cape_Home5_Text_1:
	.string "The house with the round window has\n"
	.string "four doors to other places. I counted\l"
	.string "from up here.\p"
	.string "But it only has one bathroom. That's\n"
	.string "what keeps me awake.$"


Cape_Home6_MapScripts::
	.byte 0

Cape_Home6_EventScript_1::
	msgbox Cape_Home6_Text_1, MSGBOX_NPC
	end

Cape_Home6_Text_1:
	.string "Two hundred years this light has\n"
	.string "burned, and not one ship has hit the\l"
	.string "rocks.\p"
	.string "I tell people that's my work. Truth\n"
	.string "is, no ship comes here.$"

Cape_Home6_EventScript_2::
	msgbox Cape_Home6_Text_2, MSGBOX_NPC
	end

Cape_Home6_Text_2:
	.string "Grandpa lets me turn the light on. I\n"
	.string "can see QUEEN CITY from the top!\p"
	.string "It's the one that never sleeps.$"


Bronx_Home1_MapScripts::
	.byte 0

Bronx_Home1_EventScript_1::
	msgbox Bronx_Home1_Text_1, MSGBOX_NPC
	end

Bronx_Home1_Text_1:
	.string "Four generations on one stoop, and we\n"
	.string "still only own three chairs.\p"
	.string "Whoever gets up loses the chair. I\n"
	.string "haven't moved since spring.$"

Bronx_Home1_EventScript_2::
	msgbox Bronx_Home1_Text_2, MSGBOX_NPC
	end

Bronx_Home1_Text_2:
	.string "He moved on Sunday. There was cake.$"


Bronx_Home2_MapScripts::
	.byte 0

Bronx_Home2_EventScript_1::
	goto_if_set FLAG_BADGE01_GET, Bronx_Home2_EventScript_1After
	msgbox Bronx_Home2_Text_1, MSGBOX_NPC
	end

Bronx_Home2_EventScript_1After::
	msgbox Bronx_Home2_Text_1After, MSGBOX_NPC
	end

Bronx_Home2_Text_1After:
	.string "You came back with a TROPHY! The\n"
	.string "whole block heard about it. I told\l"
	.string "them.\p"
	.string "Twice.$"

Bronx_Home2_Text_1:
	.string "Everybody on this block has a key to\n"
	.string "my kitchen. I never gave out a key.\p"
	.string "Sit! You're too thin to be walking\n"
	.string "all over TITAN.$"


Shut_EventScript_Queen_Hospital::
	msgbox Shut_Text_Queen_Hospital, MSGBOX_SIGN
	end

Shut_Text_Queen_Hospital:
	.string "QUEEN CITY HOSPITAL\p"
	.string "Visiting hours are over. The doors\n"
	.string "are locked.\p"
	.string "“Hurt POKéMON? POKéMON CENTER! Hurt\n"
	.string "people? Ring the bell twice.”$"

Shut_EventScript_Queen_Arena::
	msgbox Shut_Text_Queen_Arena, MSGBOX_SIGN
	end

Shut_Text_Queen_Arena:
	.string "QUEEN CITY ARENA\p"
	.string "The doors are locked. A poster says\n"
	.string "the next show is sold out.\p"
	.string "Under it, somebody has written “worth\n"
	.string "it.”$"

Shut_EventScript_Queen_Offices::
	msgbox Shut_Text_Queen_Offices, MSGBOX_SIGN
	end

Shut_Text_Queen_Offices:
	.string "The doors are locked. A guard inside\n"
	.string "shakes their head and points at a\l"
	.string "sign.\p"
	.string "“Staff only. Yes, that means you.”$"

Shut_EventScript_Expo_Dome::
	msgbox Shut_Text_Expo_Dome, MSGBOX_SIGN
	end

Shut_Text_Expo_Dome:
	.string "THE EXPO DOME\p"
	.string "The doors are locked.\p"
	.string "“Closed while we clean up after the\n"
	.string "last inventor. And the one before.”$"

Shut_EventScript_Expo_Hangar::
	msgbox Shut_Text_Expo_Hangar, MSGBOX_SIGN
	end

Shut_Text_Expo_Hangar:
	.string "The hangar is locked.\p"
	.string "“Rocket inside. Please don't knock.\n"
	.string "It's asleep.”$"
