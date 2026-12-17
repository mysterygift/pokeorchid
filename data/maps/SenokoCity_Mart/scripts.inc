SenokoCity_Mart_MapScripts::
	.byte 0


SenokoCity_Mart_EventScript_Clerk::
# 5 "data/maps/SenokoCity_Mart/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_Mart_EventScript_Clerk_3
SenokoCity_Mart_EventScript_Clerk_1:
# 10 "data/maps/SenokoCity_Mart/scripts.pory"
	goto TelokTown_Mart_EventScript_Clerk
	return

SenokoCity_Mart_EventScript_Clerk_2:
# 6 "data/maps/SenokoCity_Mart/scripts.pory"
	lock
# 7 "data/maps/SenokoCity_Mart/scripts.pory"
	faceplayer
# 8 "data/maps/SenokoCity_Mart/scripts.pory"
	msgbox SenokoCity_Mart_EventScript_Clerk_Text_0
	goto SenokoCity_Mart_EventScript_Clerk_1

SenokoCity_Mart_EventScript_Clerk_3:
# 5 "data/maps/SenokoCity_Mart/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_Mart_EventScript_Clerk_2
	goto SenokoCity_Mart_EventScript_Clerk_1


SenokoCity_Mart_EventScript_Clerk_Text_0:
# 8 "data/maps/SenokoCity_Mart/scripts.pory"
	.string "The till's died twice. Cash only, please!$"
