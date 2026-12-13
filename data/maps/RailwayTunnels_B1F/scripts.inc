RailwayTunnels_B1F_MapScripts::
# 2 "data/maps/RailwayTunnels_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RailwayTunnels_B1F_OnTransition
	.byte 0


RailwayTunnels_B1F_OnTransition::
# 6 "data/maps/RailwayTunnels_B1F/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 3
	goto_if_ge RailwayTunnels_B1F_OnTransition_2
RailwayTunnels_B1F_OnTransition_1:
	end

RailwayTunnels_B1F_OnTransition_2:
# 7 "data/maps/RailwayTunnels_B1F/scripts.pory"
	setflag FLAG_TEMP_1
	goto RailwayTunnels_B1F_OnTransition_1


RailwayTunnels_B1F_EventScript_Worker::
# 13 "data/maps/RailwayTunnels_B1F/scripts.pory"
	lock
# 14 "data/maps/RailwayTunnels_B1F/scripts.pory"
	faceplayer
# 15 "data/maps/RailwayTunnels_B1F/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 3
	goto_if_ge RailwayTunnels_B1F_EventScript_Worker_2
# 18 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_EventScript_Worker_Text_1, MSGBOX_NPC
RailwayTunnels_B1F_EventScript_Worker_1:
# 20 "data/maps/RailwayTunnels_B1F/scripts.pory"
	release
	end

RailwayTunnels_B1F_EventScript_Worker_2:
# 16 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_EventScript_Worker_Text_0, MSGBOX_NPC
	goto RailwayTunnels_B1F_EventScript_Worker_1


RailwayTunnels_B1F_EventScript_Kumar::
# 25 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_KUMAR, RailwayTunnels_B1F_Text_KumarIntro, RailwayTunnels_B1F_Text_KumarDefeat
# 26 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_KumarPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Desmond::
# 31 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_DESMOND, RailwayTunnels_B1F_Text_DesmondIntro, RailwayTunnels_B1F_Text_DesmondDefeat
# 32 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_DesmondPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Hafiz::
# 37 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_HAFIZ, RailwayTunnels_B1F_Text_HafizIntro, RailwayTunnels_B1F_Text_HafizDefeat
# 38 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_HafizPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Marcus::
# 43 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_MARCUS, RailwayTunnels_B1F_Text_MarcusIntro, RailwayTunnels_B1F_Text_MarcusDefeat
# 44 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_MarcusPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_WeiJie::
# 49 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_WEI_JIE, RailwayTunnels_B1F_Text_WeiJieIntro, RailwayTunnels_B1F_Text_WeiJieDefeat
# 50 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_WeiJiePostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Zul::
# 55 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_ZUL, RailwayTunnels_B1F_Text_ZulIntro, RailwayTunnels_B1F_Text_ZulDefeat
# 56 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_ZulPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_BoonKiat::
# 61 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_BOON_KIAT, RailwayTunnels_B1F_Text_BoonKiatIntro, RailwayTunnels_B1F_Text_BoonKiatDefeat
# 62 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_BoonKiatPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Worker_Text_0:
# 16 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "The smog's thinning out already!\n"
	.string "Whatever you did down there, on behalf\l"
	.string "of Tosa Rail thank you!$"

RailwayTunnels_B1F_EventScript_Worker_Text_1:
# 18 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I came down here to inspect the HVAC\n"
	.string "system, but these bikers won't let me\l"
	.string "get through!\p"
	.string "You've got Pokémon right? Maybe you\n"
	.string "can get through this smog.$"

RailwayTunnels_B1F_Text_KumarIntro::
# 67 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Oi, these tunnels are our turf now! That\n"
	.string "makes you a tresspasser!$"

RailwayTunnels_B1F_Text_KumarDefeat::
# 71 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Aiyo, my engine's stalled!$"

RailwayTunnels_B1F_Text_KumarPostBattle::
# 75 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Blast it! I'm out of fuel.$"

RailwayTunnels_B1F_Text_DesmondIntro::
# 80 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Authorised personal only. You must be\n"
	.string "lost, or looking for trouble!$"

RailwayTunnels_B1F_Text_DesmondDefeat::
# 84 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Fine, fine, you win this one.$"

RailwayTunnels_B1F_Text_DesmondPostBattle::
# 88 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Grimer loves it down here. All the sludge\n"
	.string "in these drains is like a buffet for it.$"

RailwayTunnels_B1F_Text_HafizIntro::
# 93 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Aiyo this smog is ruining my paint job,\n"
	.string "so I'm in a terrible mood. Let's battle!$"

RailwayTunnels_B1F_Text_HafizDefeat::
# 97 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Great, now you've ruined my pride too.$"

RailwayTunnels_B1F_Text_HafizPostBattle::
# 101 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I thought the boss said this would be\n"
	.string "easy.$"

RailwayTunnels_B1F_Text_MarcusIntro::
# 106 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I've been spinning doughnuts in this\n"
	.string "tunnel all day! And you aren't gonna\l"
	.string "stop me!$"

RailwayTunnels_B1F_Text_MarcusDefeat::
# 110 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "You've spun me out...$"

RailwayTunnels_B1F_Text_MarcusPostBattle::
# 114 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Hopefully the boss doesn't find out I\n"
	.string "lost to some tourist.$"

RailwayTunnels_B1F_Text_WeiJieIntro::
# 119 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Did you know these tunnels are older\n"
	.string "than the metro itself? I come down here\l"
	.string "to study the original signalling\l"
	.string "equipment!$"

RailwayTunnels_B1F_Text_WeiJieDefeat::
# 123 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "My calculations didn't account for you.$"

RailwayTunnels_B1F_Text_WeiJiePostBattle::
# 127 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I came to photograph the old switch\n"
	.string "boxes, but I keep being interrupted by\l"
	.string "Koffing.$"

RailwayTunnels_B1F_Text_ZulIntro::
# 132 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "How did you get back here? Your\n"
	.string "meddling ends here!$"

RailwayTunnels_B1F_Text_ZulDefeat::
# 136 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "What a joke!$"

RailwayTunnels_B1F_Text_ZulPostBattle::
# 140 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "There are some serious-looking people\n"
	.string "down there, and they don't like\l"
	.string "visitors. It's your funeral.$"

RailwayTunnels_B1F_Text_BoonKiatIntro::
# 145 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Oh no! My secret study spot has been\n"
	.string "compromised! I'll have to win your\l"
	.string "silence with a battle!$"

RailwayTunnels_B1F_Text_BoonKiatDefeat::
# 149 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Abort mission!$"

RailwayTunnels_B1F_Text_BoonKiatPostBattle::
# 153 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "These tunnels were originally built to\n"
	.string "carry away excess storm water from the\l"
	.string "metro.$"
