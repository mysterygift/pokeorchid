NightSafari_RidgeTrail_MapScripts::
# 2 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_RidgeTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NightSafari_RidgeTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	call NightSafari_EventScript_DayNightObjects
	return


NightSafari_RidgeTrail_EventScript_Person1::
# 8 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Person1_Text_0, MSGBOX_NPC
	return


NightSafari_RidgeTrail_EventScript_Person2::
# 12 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Person2_Text_0, MSGBOX_NPC
	return


NightSafari_RidgeTrail_EventScript_Person3::
# 16 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Person3_Text_0, MSGBOX_NPC
	return


NightSafari_RidgeTrail_EventScript_Trader::
# 20 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	lock
# 21 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	faceplayer
# 22 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	goto_if_set FLAG_NIGHT_SAFARI_TRADE_DONE, NightSafari_RidgeTrail_EventScript_Trader_2
# 27 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	ingame_trade INGAME_TRADE_NIGHT_SAFARI_GOTHITA, NightSafari_RidgeTrail_Text_WantTrade, NightSafari_RidgeTrail_EventScript_Decline, NightSafari_RidgeTrail_EventScript_WrongMon, NightSafari_RidgeTrail_Text_TradeDone
# 28 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	setflag FLAG_NIGHT_SAFARI_TRADE_DONE
# 29 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	return

NightSafari_RidgeTrail_EventScript_Trader_2:
# 23 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Trader_Text_0
# 24 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	end


NightSafari_RidgeTrail_EventScript_Decline::
# 33 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Decline_Text_0
# 34 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	return


NightSafari_RidgeTrail_EventScript_WrongMon::
# 38 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8009
# 39 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_WrongMon_Text_0
# 40 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	release
	return


NightSafari_RidgeTrail_EventScript_Sign::
# 52 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	msgbox NightSafari_RidgeTrail_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


NightSafari_RidgeTrail_EventScript_Person1_Text_0:
# 8 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "This ridge is the best lookout on\n"
	.string "Pokétopia. On a clear day you can see\l"
	.string "the marina.$"

NightSafari_RidgeTrail_EventScript_Person2_Text_0:
# 12 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "I train on these rocks at sunrise. The\n"
	.string "Maschiff keep stealing my snacks.$"

NightSafari_RidgeTrail_EventScript_Person3_Text_0:
# 16 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "The Chingling chime when the wind turns.\n"
	.string "It's going to be an interesting night.$"

NightSafari_RidgeTrail_EventScript_Trader_Text_0:
# 23 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "Gothita used to watch the stars with me\n"
	.string "all night. I hope it still gets to see\l"
	.string "them.$"

NightSafari_RidgeTrail_EventScript_Decline_Text_0:
# 33 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "No matter. Gothita and I have all the\n"
	.string "time in the world.$"

NightSafari_RidgeTrail_EventScript_WrongMon_Text_0:
# 39 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "That isn't a {STR_VAR_1}. My eyes\n"
	.string "are old, but they aren't that old!$"

NightSafari_RidgeTrail_EventScript_Sign_Text_0:
# 52 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "Ridge Trail\n"
	.string "Lunatone drift over the high rocks\l"
	.string "when the moon is full.$"

NightSafari_RidgeTrail_Text_WantTrade::
# 43 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "My {STR_VAR_2} stares at the stars\n"
	.string "all night and needs a younger trainer.\l"
	.string "Will you trade me a {STR_VAR_1}?$"

NightSafari_RidgeTrail_Text_TradeDone::
# 47 "data/maps/NightSafari_RidgeTrail/scripts.pory"
	.string "My new {STR_VAR_1} already loves\n"
	.string "the dark. Look after that Gothita for\l"
	.string "me.$"
