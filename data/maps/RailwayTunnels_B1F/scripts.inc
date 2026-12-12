RailwayTunnels_B1F_MapScripts::
	.byte 0


RailwayTunnels_B1F_EventScript_Worker::
# 10 "data/maps/RailwayTunnels_B1F/scripts.pory"
	lock
# 11 "data/maps/RailwayTunnels_B1F/scripts.pory"
	faceplayer
# 12 "data/maps/RailwayTunnels_B1F/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 3
	goto_if_ge RailwayTunnels_B1F_EventScript_Worker_2
# 15 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_EventScript_Worker_Text_1, MSGBOX_NPC
RailwayTunnels_B1F_EventScript_Worker_1:
# 17 "data/maps/RailwayTunnels_B1F/scripts.pory"
	release
	end

RailwayTunnels_B1F_EventScript_Worker_2:
# 13 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_EventScript_Worker_Text_0, MSGBOX_NPC
	goto RailwayTunnels_B1F_EventScript_Worker_1


RailwayTunnels_B1F_EventScript_Kumar::
# 22 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_KUMAR, RailwayTunnels_B1F_Text_KumarIntro, RailwayTunnels_B1F_Text_KumarDefeat
# 23 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_KumarPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Desmond::
# 28 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_DESMOND, RailwayTunnels_B1F_Text_DesmondIntro, RailwayTunnels_B1F_Text_DesmondDefeat
# 29 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_DesmondPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Hafiz::
# 34 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_HAFIZ, RailwayTunnels_B1F_Text_HafizIntro, RailwayTunnels_B1F_Text_HafizDefeat
# 35 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_HafizPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Marcus::
# 40 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_MARCUS, RailwayTunnels_B1F_Text_MarcusIntro, RailwayTunnels_B1F_Text_MarcusDefeat
# 41 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_MarcusPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_WeiJie::
# 46 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_WEI_JIE, RailwayTunnels_B1F_Text_WeiJieIntro, RailwayTunnels_B1F_Text_WeiJieDefeat
# 47 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_WeiJiePostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Zul::
# 52 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_ZUL, RailwayTunnels_B1F_Text_ZulIntro, RailwayTunnels_B1F_Text_ZulDefeat
# 53 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_ZulPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_BoonKiat::
# 58 "data/maps/RailwayTunnels_B1F/scripts.pory"
	trainerbattle_single TRAINER_BOON_KIAT, RailwayTunnels_B1F_Text_BoonKiatIntro, RailwayTunnels_B1F_Text_BoonKiatDefeat
# 59 "data/maps/RailwayTunnels_B1F/scripts.pory"
	msgbox RailwayTunnels_B1F_Text_BoonKiatPostBattle, MSGBOX_AUTOCLOSE
	end


RailwayTunnels_B1F_EventScript_Worker_Text_0:
# 13 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "The smog's thinning out already!\n"
	.string "Whatever you did down there, the whole\l"
	.string "crew owes you one.$"

RailwayTunnels_B1F_EventScript_Worker_Text_1:
# 15 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I'm meant to be inspecting the drains,\n"
	.string "but I can barely see my own hands in\l"
	.string "this smog.\p"
	.string "It's pouring up the stairs from the\n"
	.string "lowest level, right at the far end of\l"
	.string "the tunnels.$"

RailwayTunnels_B1F_Text_KumarIntro::
# 64 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Oi, these tunnels are our turf now! The\n"
	.string "trains stopped, so nobody's going to\l"
	.string "tell us to leave.$"

RailwayTunnels_B1F_Text_KumarDefeat::
# 68 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Aiyo, my engine's stalled!$"

RailwayTunnels_B1F_Text_KumarPostBattle::
# 72 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "We only came down here because it was\n"
	.string "quiet. Then the Koffing started turning\l"
	.string "up by the dozen.$"

RailwayTunnels_B1F_Text_DesmondIntro::
# 77 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Nobody comes down here except us. You\n"
	.string "must be lost, or looking for trouble!$"

RailwayTunnels_B1F_Text_DesmondDefeat::
# 81 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Fine, fine, you win this one.$"

RailwayTunnels_B1F_Text_DesmondPostBattle::
# 85 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Grimer loves it down here. All the sludge\n"
	.string "in these drains is like a buffet for it.$"

RailwayTunnels_B1F_Text_HafizIntro::
# 90 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I've been racing through these tunnels\n"
	.string "every night since the trains stopped.\l"
	.string "Let's see if you can keep up!$"

RailwayTunnels_B1F_Text_HafizDefeat::
# 94 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Beaten by a wheel's length...$"

RailwayTunnels_B1F_Text_HafizPostBattle::
# 98 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Every night there's a van parked by the\n"
	.string "old service hatch. Somebody's bringing\l"
	.string "those Koffing in on purpose.$"

RailwayTunnels_B1F_Text_MarcusIntro::
# 103 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "This smog is ruining my paint job, and\n"
	.string "I'm in a terrible mood. Let's battle!$"

RailwayTunnels_B1F_Text_MarcusDefeat::
# 107 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Great, now my pride's ruined as well.$"

RailwayTunnels_B1F_Text_MarcusPostBattle::
# 111 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I saw a guy in a stripy bandana carrying\n"
	.string "crates down to the lower level. He\l"
	.string "didn't look like rail staff to me.$"

RailwayTunnels_B1F_Text_WeiJieIntro::
# 116 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Did you know these tunnels are older\n"
	.string "than the metro itself? I come down here\l"
	.string "to study the original signalling\l"
	.string "equipment!$"

RailwayTunnels_B1F_Text_WeiJieDefeat::
# 120 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "My calculations didn't account for you.$"

RailwayTunnels_B1F_Text_WeiJiePostBattle::
# 124 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "I came to photograph the old switch\n"
	.string "boxes. So far, all I've managed to\l"
	.string "photograph is smog.$"

RailwayTunnels_B1F_Text_ZulIntro::
# 129 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "The stairs to the lower level are right\n"
	.string "behind me. You'll have to get past me\l"
	.string "first!$"

RailwayTunnels_B1F_Text_ZulDefeat::
# 133 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Alright, alright, the stairs are all\n"
	.string "yours.$"

RailwayTunnels_B1F_Text_ZulPostBattle::
# 137 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Don't say I didn't warn you. There are\n"
	.string "some serious-looking people down\l"
	.string "there, and they don't like visitors.$"

RailwayTunnels_B1F_Text_BoonKiatIntro::
# 142 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "Nobody ever finds my secret study\n"
	.string "spot! I suppose I'll have to defend it.$"

RailwayTunnels_B1F_Text_BoonKiatDefeat::
# 146 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "My secret spot has been compromised!$"

RailwayTunnels_B1F_Text_BoonKiatPostBattle::
# 150 "data/maps/RailwayTunnels_B1F/scripts.pory"
	.string "These tunnels used to flood every\n"
	.string "monsoon season. The engineers dug\l"
	.string "these channels to carry all the\l"
	.string "rainwater away.$"
