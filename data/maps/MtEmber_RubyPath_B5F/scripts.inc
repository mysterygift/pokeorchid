MtEmber_RubyPath_B5F_MapScripts::
# 3 "data/maps/MtEmber_RubyPath_B5F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MtEmber_RubyPath_B5F_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MtEmber_RubyPath_B5F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/MtEmber_RubyPath_B5F/scripts.pory"
	goto_if_set FLAG_SEVII_TRENCH_OPEN, MtEmber_RubyPath_B5F_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

MtEmber_RubyPath_B5F_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/MtEmber_RubyPath_B5F/scripts.pory"
	setmetatile 7, 1, 0x256, TRUE
# 6 "data/maps/MtEmber_RubyPath_B5F/scripts.pory"
	setmetatile 7, 2, 0x25E, FALSE
	return


MtEmber_RubyPath_B5F_EventScript_BrailleMessage::
# 12 "data/maps/MtEmber_RubyPath_B5F/scripts.pory"
	msgbox MtEmber_RubyPath_B5F_EventScript_BrailleMessage_Text_0, MSGBOX_SIGN
	return


MtEmber_RubyPath_B5F_EventScript_BrailleMessage_Text_0:
# 12 "data/maps/MtEmber_RubyPath_B5F/scripts.pory"
	.string "Rows of raised dots are carved into the\n"
	.string "rock.\n"
	.string "You can't make sense of them.$"
