TwoIsland_MapScripts::
# 2 "data/maps/TwoIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TwoIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

TwoIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/TwoIsland/scripts.pory"
	setflag FLAG_VISITED_TWO_ISLAND
	return


TwoIsland_EventScript_Woman::
# 8 "data/maps/TwoIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, TwoIsland_EventScript_Woman_3
TwoIsland_EventScript_Woman_2:
# 11 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_Woman_Text_1, MSGBOX_NPC
	return

TwoIsland_EventScript_Woman_1:
# 9 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_Woman_Text_0, MSGBOX_NPC
	return

TwoIsland_EventScript_Woman_3:
# 8 "data/maps/TwoIsland/scripts.pory"
	compare VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN
	goto_if_lt TwoIsland_EventScript_Woman_1
	goto TwoIsland_EventScript_Woman_2


TwoIsland_EventScript_Beauty::
# 16 "data/maps/TwoIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, TwoIsland_EventScript_Beauty_3
TwoIsland_EventScript_Beauty_2:
# 19 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_Beauty_Text_1, MSGBOX_NPC
	return

TwoIsland_EventScript_Beauty_1:
# 17 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_Beauty_Text_0, MSGBOX_NPC
	return

TwoIsland_EventScript_Beauty_3:
# 16 "data/maps/TwoIsland/scripts.pory"
	compare VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN
	goto_if_lt TwoIsland_EventScript_Beauty_1
	goto TwoIsland_EventScript_Beauty_2


TwoIsland_EventScript_Sailor::
# 24 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_Sailor_Text_0, MSGBOX_NPC
	return


TwoIsland_EventScript_SuperNerd::
# 28 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_SuperNerd_Text_0, MSGBOX_NPC
	return


TwoIsland_EventScript_LittleBoy::
# 32 "data/maps/TwoIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, TwoIsland_EventScript_LittleBoy_3
TwoIsland_EventScript_LittleBoy_2:
# 35 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_LittleBoy_Text_1, MSGBOX_NPC
	return

TwoIsland_EventScript_LittleBoy_1:
# 33 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_LittleBoy_Text_0, MSGBOX_NPC
	return

TwoIsland_EventScript_LittleBoy_3:
# 32 "data/maps/TwoIsland/scripts.pory"
	compare VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN
	goto_if_lt TwoIsland_EventScript_LittleBoy_1
	goto TwoIsland_EventScript_LittleBoy_2


TwoIsland_EventScript_Boy::
# 40 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_Boy_Text_0, MSGBOX_NPC
	return


TwoIsland_EventScript_IslandSign::
# 44 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


TwoIsland_EventScript_JoyfulGameCornerSign::
# 49 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_JoyfulGameCornerSign_Text_0, MSGBOX_SIGN
	return


TwoIsland_EventScript_FastCurrentSign::
# 54 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_FastCurrentSign_Text_0, MSGBOX_SIGN
	return


TwoIsland_EventScript_GymNotice::
# 60 "data/maps/TwoIsland/scripts.pory"
	lockall
# 61 "data/maps/TwoIsland/scripts.pory"
	msgbox TwoIsland_EventScript_GymNotice_Text_0
# 62 "data/maps/TwoIsland/scripts.pory"
	releaseall
	end


TwoIsland_EventScript_Woman_Text_0:
# 9 "data/maps/TwoIsland/scripts.pory"
	.string "Sorry, I'm yawning. I had the dream\n"
	.string "again. A boat, dark water, and somebody\l"
	.string "calling from a long way down.\p"
	.string "My neighbour had it too. So did my\n"
	.string "neighbour's neighbour!$"

TwoIsland_EventScript_Woman_Text_1:
# 11 "data/maps/TwoIsland/scripts.pory"
	.string "The stall sells goods you can't find\n"
	.string "anywhere else. The prices, though…\l"
	.string "Ouch!$"

TwoIsland_EventScript_Beauty_Text_0:
# 17 "data/maps/TwoIsland/scripts.pory"
	.string "Are you here for the Gym? It's shut.\n"
	.string "Lostelle went out this morning in a\l"
	.string "terrible hurry.\p"
	.string "Ask in the Game Corner. Lostelle's\n"
	.string "father runs it, and he'll know.$"

TwoIsland_EventScript_Beauty_Text_1:
# 19 "data/maps/TwoIsland/scripts.pory"
	.string "The Game Corner here is run by a sweet\n"
	.string "old man. Everyone on the island plays\l"
	.string "there.$"

TwoIsland_EventScript_Sailor_Text_0:
# 24 "data/maps/TwoIsland/scripts.pory"
	.string "Cape Brink is north of here. They say a\n"
	.string "great teacher of moves lives at the\l"
	.string "very tip.$"

TwoIsland_EventScript_SuperNerd_Text_0:
# 28 "data/maps/TwoIsland/scripts.pory"
	.string "I came all the way from Tosa for the\n"
	.string "market. Worth every coin!$"

TwoIsland_EventScript_LittleBoy_Text_0:
# 33 "data/maps/TwoIsland/scripts.pory"
	.string "Toby walks about when he's asleep. He\n"
	.string "walked all the way to the harbour! I\l"
	.string "only ever walk to the bathroom.$"

TwoIsland_EventScript_LittleBoy_Text_1:
# 35 "data/maps/TwoIsland/scripts.pory"
	.string "My big brother lets me ride on his\n"
	.string "Lapras sometimes!$"

TwoIsland_EventScript_Boy_Text_0:
# 40 "data/maps/TwoIsland/scripts.pory"
	.string "I found a pretty shell on the beach\n"
	.string "today!$"

TwoIsland_EventScript_IslandSign_Text_0:
# 44 "data/maps/TwoIsland/scripts.pory"
	.string "TWO ISLAND\n"
	.string "Boon Island for the market-minded.$"

TwoIsland_EventScript_JoyfulGameCornerSign_Text_0:
# 49 "data/maps/TwoIsland/scripts.pory"
	.string "JOYFUL GAME CORNER\n"
	.string "Play games, win prizes, make friends!$"

TwoIsland_EventScript_FastCurrentSign_Text_0:
# 54 "data/maps/TwoIsland/scripts.pory"
	.string "The currents around here used to be\n"
	.string "fierce.\n"
	.string "These days the sea is calm enough to\l"
	.string "Surf.$"

TwoIsland_EventScript_GymNotice_Text_0:
# 61 "data/maps/TwoIsland/scripts.pory"
	.string "There's a notice on the door, in purple\n"
	.string "ink.\p"
	.string "“Gone to fetch somebody. Sorry! Ask my\n"
	.string "dad at the Game Corner, and be nice to\l"
	.string "him, he's tired. Love, Lostelle”$"
