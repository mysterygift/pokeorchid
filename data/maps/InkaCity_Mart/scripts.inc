InkaCity_Mart_MapScripts::
# 2 "data/maps/InkaCity_Mart/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_Mart_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

InkaCity_Mart_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity_Mart/scripts.pory"
	callnative InkaCity_DimIndoors
	return


InkaCity_Mart_EventScript_Clerk::
# 8 "data/maps/InkaCity_Mart/scripts.pory"
	callnative InkaCity_CheckDark
# 9 "data/maps/InkaCity_Mart/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_Mart_EventScript_Clerk_2
InkaCity_Mart_EventScript_Clerk_1:
# 14 "data/maps/InkaCity_Mart/scripts.pory"
	goto TelokTown_Mart_EventScript_Clerk
	return

InkaCity_Mart_EventScript_Clerk_2:
# 10 "data/maps/InkaCity_Mart/scripts.pory"
	lock
# 11 "data/maps/InkaCity_Mart/scripts.pory"
	faceplayer
# 12 "data/maps/InkaCity_Mart/scripts.pory"
	msgbox InkaCity_Mart_EventScript_Clerk_Text_0
	goto InkaCity_Mart_EventScript_Clerk_1


InkaCity_Mart_EventScript_Clerk_Text_0:
# 12 "data/maps/InkaCity_Mart/scripts.pory"
	.string "The fridges are empty. Frea's people\n"
	.string "took the lot. Everything else is on the\l"
	.string "shelf.$"
