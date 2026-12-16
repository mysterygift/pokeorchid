JuranCity_MapScripts::
# 2 "data/maps/JuranCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/JuranCity/scripts.pory"
	setflag FLAG_VISITED_LILYCOVE_CITY
	return


JuranCity_EventScript_TownSign::
# 8 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


JuranCity_EventScript_Sign2::
# 12 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Sign2_Text_0, MSGBOX_SIGN
	return


JuranCity_EventScript_Npc1::
# 16 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Npc2::
# 20 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Npc3::
# 24 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Npc4::
# 28 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Npc5::
# 32 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_OfficeDoor::
# 38 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_OfficeDoor_Text_0, MSGBOX_SIGN
	return


JuranCity_EventScript_FlatsDoor::
# 42 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_FlatsDoor_Text_0, MSGBOX_SIGN
	return


JuranCity_EventScript_Downtown1::
# 46 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown1_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown2::
# 50 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown2_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown3::
# 54 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown3_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown4::
# 58 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown4_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown5::
# 62 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown5_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown6::
# 66 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown6_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown7::
# 70 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown7_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown8::
# 74 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown8_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown9::
# 78 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown9_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_TownSign_Text_0:
# 8 "data/maps/JuranCity/scripts.pory"
	.string "Juran City\n"
	.string "“Shop, stay, play.”$"

JuranCity_EventScript_Sign2_Text_0:
# 12 "data/maps/JuranCity/scripts.pory"
	.string "GRAND JURAN HOTEL & CASINO\n"
	.string "Opening soon.$"

JuranCity_EventScript_Npc1_Text_0:
# 16 "data/maps/JuranCity/scripts.pory"
	.string "Shops, hotels, casinos… Juran has it all.\n"
	.string "Even its own train line to Pokétopia!$"

JuranCity_EventScript_Npc2_Text_0:
# 20 "data/maps/JuranCity/scripts.pory"
	.string "I won big at the casino last night.\n"
	.string "Strange, though. The same fellows seem\l"
	.string "to win every night.$"

JuranCity_EventScript_Npc3_Text_0:
# 24 "data/maps/JuranCity/scripts.pory"
	.string "Some men in suits came by my stall\n"
	.string "asking for “protection money”. The big\l"
	.string "chains never get visits like that.$"

JuranCity_EventScript_Npc4_Text_0:
# 28 "data/maps/JuranCity/scripts.pory"
	.string "I'm taking the train to Pokétopia\n"
	.string "tomorrow. The night safari is supposed\l"
	.string "to be amazing!$"

JuranCity_EventScript_Npc5_Text_0:
# 32 "data/maps/JuranCity/scripts.pory"
	.string "Keep your wallet close in Juran. Not\n"
	.string "everyone at the tables plays fair.$"

JuranCity_EventScript_OfficeDoor_Text_0:
# 38 "data/maps/JuranCity/scripts.pory"
	.string "It's locked. The brass plate lists forty\n"
	.string "companies, and not one of them says\l"
	.string "what it does.$"

JuranCity_EventScript_FlatsDoor_Text_0:
# 42 "data/maps/JuranCity/scripts.pory"
	.string "JURAN HEIGHTS\n"
	.string "Residents only. Please don't feed the\l"
	.string "Wingull.$"

JuranCity_EventScript_Downtown1_Text_0:
# 46 "data/maps/JuranCity/scripts.pory"
	.string "A gold dome, and lights all the way round\n"
	.string "the front. Nobody builds a hotel like\l"
	.string "that to go unnoticed.$"

JuranCity_EventScript_Downtown2_Text_0:
# 50 "data/maps/JuranCity/scripts.pory"
	.string "I was counting the floors of that\n"
	.string "tower, and lost my place at nine. So I\l"
	.string "started again. It's been a lovely\l"
	.string "morning.$"

JuranCity_EventScript_Downtown3_Text_0:
# 54 "data/maps/JuranCity/scripts.pory"
	.string "My mum works right at the top. She says\n"
	.string "the Wingull land on the big H and\l"
	.string "pretend they're helicopters.$"

JuranCity_EventScript_Downtown4_Text_0:
# 58 "data/maps/JuranCity/scripts.pory"
	.string "These streets were all market gardens\n"
	.string "once. Now the only thing that grows\l"
	.string "here is the rent.$"

JuranCity_EventScript_Downtown5_Text_0:
# 62 "data/maps/JuranCity/scripts.pory"
	.string "Downtown starts here. Mind where you're\n"
	.string "walking. Everybody's always looking up.$"

JuranCity_EventScript_Downtown6_Text_0:
# 66 "data/maps/JuranCity/scripts.pory"
	.string "Our lift only stops at the odd floors. I\n"
	.string "live on the fourth, so I'm really good at\l"
	.string "stairs!$"

JuranCity_EventScript_Downtown7_Text_0:
# 70 "data/maps/JuranCity/scripts.pory"
	.string "I hang my washing out at seven. By\n"
	.string "eight I know the whole block's business.$"

JuranCity_EventScript_Downtown8_Text_0:
# 74 "data/maps/JuranCity/scripts.pory"
	.string "The stall under Block 64 does the best\n"
	.string "kaya toast in Tosa. Don't tell the\l"
	.string "tourists.$"

JuranCity_EventScript_Downtown9_Text_0:
# 78 "data/maps/JuranCity/scripts.pory"
	.string "There's a lane between the towers, just\n"
	.string "beside the casino. Nobody hangs about\l"
	.string "down there for the view.$"
