NightSafari_RidgeTrail_MapScripts::
# 2 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_RidgeTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 5 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, NightSafari_RidgeTrail_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

NightSafari_RidgeTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	call NightSafari_EventScript_DayNightObjects
	return

NightSafari_RidgeTrail_MapScripts_MAP_SCRIPT_ON_LOAD:
# 6 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	special NightSafari_DrawFeeders
	return


NightSafari_RidgeTrail_EventScript_Person1::
# 11 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Person1_Text_0, MSGBOX_NPC
	return


NightSafari_RidgeTrail_EventScript_Person2::
# 15 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Person2_Text_0, MSGBOX_NPC
	return


NightSafari_RidgeTrail_EventScript_Person3::
# 19 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Person3_Text_0, MSGBOX_NPC
	return


NightSafari_RidgeTrail_EventScript_Trader::
# 23 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	lock
# 24 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	faceplayer
# 25 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	goto_if_set FLAG_NIGHT_SAFARI_TRADE_DONE, NightSafari_RidgeTrail_EventScript_Trader_2
# 30 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	ingame_trade INGAME_TRADE_NIGHT_SAFARI_GOTHITA, NightSafari_RidgeTrail_Text_WantTrade, NightSafari_RidgeTrail_EventScript_Decline, NightSafari_RidgeTrail_EventScript_WrongMon, NightSafari_RidgeTrail_Text_TradeDone
# 31 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	setflag FLAG_NIGHT_SAFARI_TRADE_DONE
# 32 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	return

NightSafari_RidgeTrail_EventScript_Trader_2:
# 26 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Trader_Text_0
# 27 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	end


NightSafari_RidgeTrail_EventScript_Decline::
# 36 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Decline_Text_0
# 37 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	return


NightSafari_RidgeTrail_EventScript_WrongMon::
# 41 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8009
# 42 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_WrongMon_Text_0
# 43 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	return


NightSafari_RidgeTrail_EventScript_Sign::
# 55 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


NightSafari_RidgeTrail_EventScript_Person1_Text_0:
# 11 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "This ridge is the best lookout on\n"
	.string "Pokétopia. On a clear day you can see\l"
	.string "the marina.$"

NightSafari_RidgeTrail_EventScript_Person2_Text_0:
# 15 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "I train on these rocks at sunrise. The\n"
	.string "Maschiff keep stealing my snacks.$"

NightSafari_RidgeTrail_EventScript_Person3_Text_0:
# 19 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "The Chingling chime when the wind turns.\n"
	.string "It's going to be an interesting night.$"

NightSafari_RidgeTrail_EventScript_Trader_Text_0:
# 26 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "Gothita used to watch the stars with me\n"
	.string "all night. I hope it still gets to see\l"
	.string "them.$"

NightSafari_RidgeTrail_EventScript_Decline_Text_0:
# 36 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "No matter. Gothita and I have all the\n"
	.string "time in the world.$"

NightSafari_RidgeTrail_EventScript_WrongMon_Text_0:
# 42 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "That isn't a {STR_VAR_1}. My eyes\n"
	.string "are old, but they aren't that old!$"

NightSafari_RidgeTrail_EventScript_Sign_Text_0:
# 55 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "Ridge Trail\n"
	.string "Lunatone drift over the high rocks\l"
	.string "when the moon is full.$"

NightSafari_RidgeTrail_Text_WantTrade::
# 46 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "My {STR_VAR_2} stares at the stars\n"
	.string "all night and needs a younger trainer.\l"
	.string "Will you trade me a {STR_VAR_1}?$"

NightSafari_RidgeTrail_Text_TradeDone::
# 50 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "My new {STR_VAR_1} already loves\n"
	.string "the dark. Look after that Gothita for\l"
	.string "me.$"
