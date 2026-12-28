MtBatok_Tunnel_MapScripts::
# 4 "data/maps/MtBatok_Tunnel/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_Tunnel_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_Tunnel_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/MtBatok_Tunnel/scripts.pory"
	setflag FLAG_TEMP_1
# 6 "data/maps/MtBatok_Tunnel/scripts.pory"
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
# 7 "data/maps/MtBatok_Tunnel/scripts.pory"
	goto_if_unset FLAG_BADGE05_GET, MtBatok_Tunnel_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	return

MtBatok_Tunnel_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/MtBatok_Tunnel/scripts.pory"
	clearflag FLAG_TEMP_1
	return

MtBatok_Tunnel_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/MtBatok_Tunnel/scripts.pory"
	compare VAR_TEMP_3, 15
	goto_if_gt MtBatok_Tunnel_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return


MtBatok_Tunnel_EventScript_Hiker::
# 14 "data/maps/MtBatok_Tunnel/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, MtBatok_Tunnel_EventScript_Hiker_2
# 17 "data/maps/MtBatok_Tunnel/scripts.pory"
	msgbox MtBatok_Tunnel_EventScript_Hiker_Text_1, MSGBOX_NPC
MtBatok_Tunnel_EventScript_Hiker_1:
	end

MtBatok_Tunnel_EventScript_Hiker_2:
# 15 "data/maps/MtBatok_Tunnel/scripts.pory"
	msgbox MtBatok_Tunnel_EventScript_Hiker_Text_0, MSGBOX_NPC
	goto MtBatok_Tunnel_EventScript_Hiker_1


MtBatok_Tunnel_EventScript_Benedict::
# 23 "data/maps/MtBatok_Tunnel/scripts.pory"
	trainerbattle_single TRAINER_BENEDICT_BATOK_TUNNEL, MtBatok_Tunnel_Text_BenedictIntro, MtBatok_Tunnel_Text_BenedictDefeat
# 24 "data/maps/MtBatok_Tunnel/scripts.pory"
	msgbox MtBatok_Tunnel_EventScript_Benedict_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_Tunnel_EventScript_Laila::
# 37 "data/maps/MtBatok_Tunnel/scripts.pory"
	trainerbattle_single TRAINER_LAILA_BATOK_TUNNEL, MtBatok_Tunnel_Text_LailaIntro, MtBatok_Tunnel_Text_LailaDefeat
# 38 "data/maps/MtBatok_Tunnel/scripts.pory"
	msgbox MtBatok_Tunnel_EventScript_Laila_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_Tunnel_EventScript_Hiker_Text_0:
# 15 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "Those Gigalith got up and moved over!\n"
	.string "I've never seen them do that for\l"
	.string "anybody.$"

MtBatok_Tunnel_EventScript_Hiker_Text_1:
# 17 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "Keep to the low road and you'll come out\n"
	.string "on Route 307. Up the steps it's all rock\l"
	.string "Pokémon, fast asleep.$"

MtBatok_Tunnel_EventScript_Benedict_Text_0:
# 24 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "The road drops down to the farms on the\n"
	.string "far side. My knees prefer going that\l"
	.string "way.$"

MtBatok_Tunnel_EventScript_Laila_Text_0:
# 38 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "It's all grass and flowers outside.\n"
	.string "After that, it's Pinestamp Town.$"

MtBatok_Tunnel_Text_BenedictIntro::
# 28 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "They say it took ten years to cut this\n"
	.string "tunnel. Give me ten minutes!$"

MtBatok_Tunnel_Text_BenedictDefeat::
# 32 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "It took you about two.$"

MtBatok_Tunnel_Text_LailaIntro::
# 42 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "You're squinting! You've come from\n"
	.string "Faber Town, haven't you?$"

MtBatok_Tunnel_Text_LailaDefeat::
# 46 "data/maps/MtBatok_Tunnel/scripts.pory"
	.string "I'm the one squinting now.$"
