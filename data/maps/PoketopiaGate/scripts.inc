PoketopiaGate_MapScripts::
# 2 "data/maps/PoketopiaGate/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PoketopiaGate_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

PoketopiaGate_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/PoketopiaGate/scripts.pory"
	setflag FLAG_VISITED_POKETOPIA_GATE
	return


PoketopiaGate_EventScript_TownSign::
# 8 "data/maps/PoketopiaGate/scripts.pory"
	msgbox PoketopiaGate_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


PoketopiaGate_EventScript_Npc1::
# 12 "data/maps/PoketopiaGate/scripts.pory"
	msgbox PoketopiaGate_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


PoketopiaGate_EventScript_Npc2::
# 16 "data/maps/PoketopiaGate/scripts.pory"
	msgbox PoketopiaGate_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


PoketopiaGate_EventScript_Npc3::
# 20 "data/maps/PoketopiaGate/scripts.pory"
	msgbox PoketopiaGate_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


PoketopiaGate_EventScript_NightSafariSign::
# 24 "data/maps/PoketopiaGate/scripts.pory"
	msgbox PoketopiaGate_EventScript_NightSafariSign_Text_0, MSGBOX_SIGN
	return


PoketopiaGate_EventScript_TownSign_Text_0:
# 8 "data/maps/PoketopiaGate/scripts.pory"
	.string "Pokétopia Gate\n"
	.string "“All aboard for paradise!”$"

PoketopiaGate_EventScript_Npc1_Text_0:
# 12 "data/maps/PoketopiaGate/scripts.pory"
	.string "The train runs straight across to\n"
	.string "Pokétopia. Resort island, marina, night\l"
	.string "safari, you name it.$"

PoketopiaGate_EventScript_Npc2_Text_0:
# 16 "data/maps/PoketopiaGate/scripts.pory"
	.string "I've got my swimming trunks on under my\n"
	.string "suit. Don't tell my boss.$"

PoketopiaGate_EventScript_Npc3_Text_0:
# 20 "data/maps/PoketopiaGate/scripts.pory"
	.string "Tentacool wash up on this beach after\n"
	.string "storms. Tread carefully.$"

PoketopiaGate_EventScript_NightSafariSign_Text_0:
# 24 "data/maps/PoketopiaGate/scripts.pory"
	.string "Pokétopia Night Safari\n"
	.string "Trails open all day. The safari starts\l"
	.string "after dark.$"
