EightIsland_MapScripts::
# 2 "data/maps/EightIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, EightIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/EightIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EightIsland_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

EightIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/EightIsland/scripts.pory"
	setflag FLAG_VISITED_EIGHT_ISLAND
# 4 "data/maps/EightIsland/scripts.pory"
	compare VAR_SEVII_AIR, RUINS_OUT_OF_AIR
	goto_if_ne EightIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 4 "data/maps/EightIsland/scripts.pory"
	goto_if_set FLAG_RUINS_OUT_OF_AIR_ONCE, EightIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

EightIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/EightIsland/scripts.pory"
	setflag FLAG_TEMP_1
	return

EightIsland_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 9 "data/maps/EightIsland/scripts.pory"
	map_script_2 VAR_SEVII_AIR, RUINS_OUT_OF_AIR, EightIsland_EventScript_CameTo
	.2byte 0


EightIsland_EventScript_CameTo::
# 15 "data/maps/EightIsland/scripts.pory"
	lockall
# 16 "data/maps/EightIsland/scripts.pory"
	setvar VAR_SEVII_AIR, 0
# 17 "data/maps/EightIsland/scripts.pory"
	goto_if_set FLAG_RUINS_OUT_OF_AIR_ONCE, EightIsland_EventScript_CameTo_2
# 22 "data/maps/EightIsland/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 23 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_CameTo_Text_1
# 24 "data/maps/EightIsland/scripts.pory"
	setflag FLAG_RUINS_OUT_OF_AIR_ONCE
# 25 "data/maps/EightIsland/scripts.pory"
	releaseall
	return

EightIsland_EventScript_CameTo_2:
# 18 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_CameTo_Text_0
# 19 "data/maps/EightIsland/scripts.pory"
	releaseall
	end


EightIsland_EventScript_BeachBilly::
# 29 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_BeachBilly_Text_0, MSGBOX_NPC
	return


EightIsland_EventScript_IslandSign::
# 38 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


EightIsland_EventScript_Woman::
# 42 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Woman_Text_0, MSGBOX_NPC
	return


EightIsland_EventScript_Girl::
# 46 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Girl_Text_0, MSGBOX_NPC
	return


EightIsland_EventScript_Scientist::
# 50 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


EightIsland_EventScript_Diver::
# 55 "data/maps/EightIsland/scripts.pory"
	goto_if_set FLAG_RUINS_ALTAR, EightIsland_EventScript_Diver_2
# 59 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Diver_Text_1, MSGBOX_NPC
	return

EightIsland_EventScript_Diver_2:
# 56 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Diver_Text_0, MSGBOX_NPC
	end


EightIsland_EventScript_Duncan::
# 63 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_SWIMMER_M, EightIsland_Text_DuncanIntro, EightIsland_Text_DuncanDefeat
# 64 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Duncan_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_Coral::
# 76 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_SWIMMER_F, EightIsland_Text_CoralIntro, EightIsland_Text_CoralDefeat
# 77 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Coral_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_Hollis::
# 89 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_RUIN_MANIAC, EightIsland_Text_HollisIntro, EightIsland_Text_HollisDefeat
# 90 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Hollis_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_Ned::
# 102 "data/maps/EightIsland/scripts.pory"
	trainerbattle_single TRAINER_EIGHT_FISHERMAN, EightIsland_Text_NedIntro, EightIsland_Text_NedDefeat
# 103 "data/maps/EightIsland/scripts.pory"
	msgbox EightIsland_EventScript_Ned_Text_0, MSGBOX_AUTOCLOSE
	return


EightIsland_EventScript_CameTo_Text_0:
# 18 "data/maps/EightIsland/scripts.pory"
	.string "You came to on the beach. Your Pokémon\n"
	.string "looks relieved.$"

EightIsland_EventScript_CameTo_Text_1:
# 23 "data/maps/EightIsland/scripts.pory"
	.string "Goodness! Your Pokémon brought you all\n"
	.string "the way up. Are you all right?\p"
	.string "That happens to everyone who goes\n"
	.string "down there. You'll get further next\l"
	.string "time.$"

EightIsland_EventScript_BeachBilly_Text_0:
# 29 "data/maps/EightIsland/scripts.pory"
	.string "Have a rest before you go down again.\n"
	.string "The ruins will still be there.$"

EightIsland_EventScript_IslandSign_Text_0:
# 38 "data/maps/EightIsland/scripts.pory"
	.string "EIGHT ISLAND\n"
	.string "The island under the number.$"

EightIsland_EventScript_Woman_Text_0:
# 42 "data/maps/EightIsland/scripts.pory"
	.string "Welcome to Eight Island! We're small,\n"
	.string "but we're friendly. Are you here for the\l"
	.string "ruins or the Lab?$"

EightIsland_EventScript_Girl_Text_0:
# 46 "data/maps/EightIsland/scripts.pory"
	.string "My big brother dives off Billy's beach\n"
	.string "every day. He says the ruins are spooky,\l"
	.string "but he goes anyway.$"

EightIsland_EventScript_Scientist_Text_0:
# 50 "data/maps/EightIsland/scripts.pory"
	.string "Some days the sea washes fossils up on\n"
	.string "the beach. Most days it's just seaweed.$"

EightIsland_EventScript_Diver_Text_0:
# 56 "data/maps/EightIsland/scripts.pory"
	.string "You found the bottom? Wow. I've only\n"
	.string "ever seen the Gate Hall.$"

EightIsland_EventScript_Diver_Text_1:
# 59 "data/maps/EightIsland/scripts.pory"
	.string "Down there, read the walls before you\n"
	.string "swim on.$"

EightIsland_EventScript_Duncan_Text_0:
# 64 "data/maps/EightIsland/scripts.pory"
	.string "I swim out to the dark water and back\n"
	.string "every morning. I never go down, though.$"

EightIsland_EventScript_Coral_Text_0:
# 77 "data/maps/EightIsland/scripts.pory"
	.string "The ferry man says I'm mad. He's\n"
	.string "probably right.$"

EightIsland_EventScript_Hollis_Text_0:
# 90 "data/maps/EightIsland/scripts.pory"
	.string "If you find anything down there, show\n"
	.string "Billy. Then tell me all about it.$"

EightIsland_EventScript_Ned_Text_0:
# 103 "data/maps/EightIsland/scripts.pory"
	.string "Billy says there's a king's crown down\n"
	.string "there. I'd settle for a decent fish.$"

SeviiFerry_Text_EightOffer::
# 33 "data/maps/EightIsland/scripts.pory"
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
# 67 "data/maps/EightIsland/scripts.pory"
	.string "The water's lovely! Fancy a battle while\n"
	.string "we're both wet?$"

EightIsland_Text_DuncanDefeat::
# 71 "data/maps/EightIsland/scripts.pory"
	.string "Glub!$"

EightIsland_Text_CoralIntro::
# 80 "data/maps/EightIsland/scripts.pory"
	.string "I'm training for a race to Seven Island!\n"
	.string "You can be my warm-up.$"

EightIsland_Text_CoralDefeat::
# 84 "data/maps/EightIsland/scripts.pory"
	.string "I'll never make it at this rate!$"

EightIsland_Text_HollisIntro::
# 93 "data/maps/EightIsland/scripts.pory"
	.string "Ruins! Under the sea! And I can't swim!\n"
	.string "Battle me so I feel better!$"

EightIsland_Text_HollisDefeat::
# 97 "data/maps/EightIsland/scripts.pory"
	.string "I don't feel better!$"

EightIsland_Text_NedIntro::
# 106 "data/maps/EightIsland/scripts.pory"
	.string "Something big's been nibbling my line all\n"
	.string "morning. Was it you?$"

EightIsland_Text_NedDefeat::
# 110 "data/maps/EightIsland/scripts.pory"
	.string "Not you, then.$"
