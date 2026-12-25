EightIsland_MapScripts::
# 2 "data/maps/EightIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, EightIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

EightIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/EightIsland/scripts.pory"
	setflag FLAG_VISITED_EIGHT_ISLAND
	return


EightIsland_EventScript_IslandSign::
# 13 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


EightIsland_EventScript_Woman::
# 17 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Woman_Text_0, MSGBOX_NPC
	return


EightIsland_EventScript_Girl::
# 21 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Girl_Text_0, MSGBOX_NPC
	return


EightIsland_EventScript_Scientist::
# 25 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


EightIsland_EventScript_Diver::
# 30 "data/maps/EightIsland/scripts.pory"
	goto_if_set FLAG_RUINS_ALTAR, EightIsland_EventScript_Diver_2
# 34 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Diver_Text_1, MSGBOX_NPC
	return

EightIsland_EventScript_Diver_2:
# 31 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Diver_Text_0, MSGBOX_NPC
	end


EightIsland_EventScript_Duncan::
# 38 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_SWIMMER_M, EightIsland_Text_DuncanIntro, EightIsland_Text_DuncanDefeat
# 39 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Duncan_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_Coral::
# 51 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_SWIMMER_F, EightIsland_Text_CoralIntro, EightIsland_Text_CoralDefeat
# 52 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Coral_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_Hollis::
# 64 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_RUIN_MANIAC, EightIsland_Text_HollisIntro, EightIsland_Text_HollisDefeat
# 65 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Hollis_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_Ned::
# 77 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_FISHERMAN, EightIsland_Text_NedIntro, EightIsland_Text_NedDefeat
# 78 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Ned_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_IslandSign_Text_0:
# 13 "data/maps/EightIsland/scripts.pory"
	.string "EIGHT ISLAND\n"
	.string "The island under the number.$"

EightIsland_EventScript_Woman_Text_0:
# 17 "data/maps/EightIsland/scripts.pory"
	.string "Welcome to Eight Island! We're small,\n"
	.string "but we're friendly. Are you here for the\l"
	.string "ruins or the Lab?$"

EightIsland_EventScript_Girl_Text_0:
# 21 "data/maps/EightIsland/scripts.pory"
	.string "My big brother dives off Billy's beach\n"
	.string "every day. He says the ruins are spooky,\l"
	.string "but he goes anyway.$"

EightIsland_EventScript_Scientist_Text_0:
# 25 "data/maps/EightIsland/scripts.pory"
	.string "Some days the sea washes fossils up on\n"
	.string "the beach. Most days it's just seaweed.$"

EightIsland_EventScript_Diver_Text_0:
# 31 "data/maps/EightIsland/scripts.pory"
	.string "You found the bottom? Wow. I've only\n"
	.string "ever seen the Gate Hall.$"

EightIsland_EventScript_Diver_Text_1:
# 34 "data/maps/EightIsland/scripts.pory"
	.string "Down there, read the walls before you\n"
	.string "swim on.$"

EightIsland_EventScript_Duncan_Text_0:
# 39 "data/maps/EightIsland/scripts.pory"
	.string "I swim out to the dark water and back\n"
	.string "every morning. I never go down, though.$"

EightIsland_EventScript_Coral_Text_0:
# 52 "data/maps/EightIsland/scripts.pory"
	.string "The ferry man says I'm mad. He's\n"
	.string "probably right.$"

EightIsland_EventScript_Hollis_Text_0:
# 65 "data/maps/EightIsland/scripts.pory"
	.string "If you find anything down there, show\n"
	.string "Billy. Then tell me all about it.$"

EightIsland_EventScript_Ned_Text_0:
# 78 "data/maps/EightIsland/scripts.pory"
	.string "Billy says there's a king's crown down\n"
	.string "there. I'd settle for a decent fish.$"

SeviiFerry_Text_EightOffer::
# 8 "data/maps/EightIsland/scripts.pory"
	.string "Well, look at you! The Navel Cup, no less.\n"
	.string "They'll be talking about that on every\l"
	.string "pier from here to One Island.\p"
	.string "Listen, I owe you an apology. Remember\n"
	.string "when I told you there's no Eight? Turns\l"
	.string "out I was wrong.\p"
	.string "A fisherman on Seven Island showed me\n"
	.string "an old chart. There's an island out past\l"
	.string "the others so small that the printers\l"
	.string "put the big “8” right on top of it.\p"
	.string "I've been sailing past it for years and\n"
	.string "never once looked under the number! Ha!\p"
	.string "It's on my list now. Eight Island,\n"
	.string "whenever you're ready.$"

EightIsland_Text_DuncanIntro::
# 42 "data/maps/EightIsland/scripts.pory"
	.string "The water's lovely! Fancy a battle while\n"
	.string "we're both wet?$"

EightIsland_Text_DuncanDefeat::
# 46 "data/maps/EightIsland/scripts.pory"
	.string "Glub!$"

EightIsland_Text_CoralIntro::
# 55 "data/maps/EightIsland/scripts.pory"
	.string "I'm training for a race to Seven Island!\n"
	.string "You can be my warm-up.$"

EightIsland_Text_CoralDefeat::
# 59 "data/maps/EightIsland/scripts.pory"
	.string "I'll never make it at this rate!$"

EightIsland_Text_HollisIntro::
# 68 "data/maps/EightIsland/scripts.pory"
	.string "Ruins! Under the sea! And I can't swim!\n"
	.string "Battle me so I feel better!$"

EightIsland_Text_HollisDefeat::
# 72 "data/maps/EightIsland/scripts.pory"
	.string "I don't feel better!$"

EightIsland_Text_NedIntro::
# 81 "data/maps/EightIsland/scripts.pory"
	.string "Something big's been nibbling my line all\n"
	.string "morning. Was it you?$"

EightIsland_Text_NedDefeat::
# 85 "data/maps/EightIsland/scripts.pory"
	.string "Not you, then.$"
