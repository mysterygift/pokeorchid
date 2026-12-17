OneIsland_MapScripts::
# 2 "data/maps/OneIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

OneIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/OneIsland/scripts.pory"
	setflag FLAG_VISITED_ONE_ISLAND
# 4 "data/maps/OneIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	return

OneIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/OneIsland/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_GYM_OPEN
# 6 "data/maps/OneIsland/scripts.pory"
	setflag FLAG_SEVII_HIDE_CELIO_CENTER
	return

OneIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 4 "data/maps/OneIsland/scripts.pory"
	compare VAR_SEVII_ONE, 0
	goto_if_eq OneIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return


OneIsland_EventScript_BILL::
# 12 "data/maps/OneIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_EventScript_BILL_1
# 15 "data/maps/OneIsland/scripts.pory"
	msgbox OneIsland_EventScript_BILL_Text_1, MSGBOX_NPC
	return

OneIsland_EventScript_BILL_1:
# 13 "data/maps/OneIsland/scripts.pory"
	msgbox OneIsland_EventScript_BILL_Text_0, MSGBOX_NPC
	return


OneIsland_EventScript_OldMan::
# 20 "data/maps/OneIsland/scripts.pory"
	msgbox OneIsland_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


OneIsland_EventScript_BaldingMan::
# 24 "data/maps/OneIsland/scripts.pory"
	msgbox OneIsland_EventScript_BaldingMan_Text_0, MSGBOX_NPC
	return


OneIsland_EventScript_IslandSign::
# 28 "data/maps/OneIsland/scripts.pory"
	msgbox OneIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


OneIsland_EventScript_PokemonNetCenterSign::
# 33 "data/maps/OneIsland/scripts.pory"
	msgbox OneIsland_EventScript_PokemonNetCenterSign_Text_0, MSGBOX_SIGN
	return


OneIsland_EventScript_GymNotice::
# 39 "data/maps/OneIsland/scripts.pory"
	lockall
# 40 "data/maps/OneIsland/scripts.pory"
	msgbox OneIsland_EventScript_GymNotice_Text_0
# 41 "data/maps/OneIsland/scripts.pory"
	releaseall
	end


OneIsland_EventScript_BILL_Text_0:
# 13 "data/maps/OneIsland/scripts.pory"
	.string "Celio ran past me with a coil of cable\n"
	.string "over one shoulder. I haven't seen my old\l"
	.string "friend so happy in years!$"

OneIsland_EventScript_BILL_Text_1:
# 15 "data/maps/OneIsland/scripts.pory"
	.string "I'm visiting an old friend, Celio, who\n"
	.string "runs the Net Center. Celio's always\l"
	.string "tinkering with that network machine.$"

OneIsland_EventScript_OldMan_Text_0:
# 20 "data/maps/OneIsland/scripts.pory"
	.string "One Island is the gateway to the Sevii\n"
	.string "Islands. Ferries for all seven islands\l"
	.string "leave from the harbour.$"

OneIsland_EventScript_BaldingMan_Text_0:
# 24 "data/maps/OneIsland/scripts.pory"
	.string "Kindle Road runs north from here to Mt.\n"
	.string "Ember. The hot springs on the way are\l"
	.string "wonderful.$"

OneIsland_EventScript_IslandSign_Text_0:
# 28 "data/maps/OneIsland/scripts.pory"
	.string "ONE ISLAND\n"
	.string "Where the warm sea meets the Kindle\l"
	.string "Road.$"

OneIsland_EventScript_PokemonNetCenterSign_Text_0:
# 33 "data/maps/OneIsland/scripts.pory"
	.string "POKéMON NET CENTER\n"
	.string "Healing and long-distance links for\l"
	.string "travellers.$"

OneIsland_EventScript_GymNotice_Text_0:
# 40 "data/maps/OneIsland/scripts.pory"
	.string "There's a notice on the door.\p"
	.string "“One Island Gym. Opening soon! I'm at\n"
	.string "the Net Center if you need me. Sorry!\l"
	.string "Celio”$"
