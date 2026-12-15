Underwater_CorralCity_Gym_MapScripts::
# 5 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Underwater_CorralCity_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Underwater_CorralCity_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	setflashlevel 5
	return


Underwater_CorralCity_Gym_EventScript_Aisyah::
# 11 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_AISYAH, Underwater_CorralCity_Gym_Text_AisyahIntro, Underwater_CorralCity_Gym_Text_AisyahDefeat
# 12 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	msgbox Underwater_CorralCity_Gym_EventScript_Aisyah_Text_0, MSGBOX_AUTOCLOSE
	return


Underwater_CorralCity_Gym_EventScript_JunHao::
# 16 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_JUN_HAO, Underwater_CorralCity_Gym_Text_JunHaoIntro, Underwater_CorralCity_Gym_Text_JunHaoDefeat
# 17 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	msgbox Underwater_CorralCity_Gym_EventScript_JunHao_Text_0, MSGBOX_AUTOCLOSE
	return


Underwater_CorralCity_Gym_EventScript_Kavitha::
# 21 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_KAVITHA, Underwater_CorralCity_Gym_Text_KavithaIntro, Underwater_CorralCity_Gym_Text_KavithaDefeat
# 22 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	msgbox Underwater_CorralCity_Gym_EventScript_Kavitha_Text_0, MSGBOX_AUTOCLOSE
	return


Underwater_CorralCity_Gym_EventScript_ZhiHao::
# 26 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_ZHI_HAO, Underwater_CorralCity_Gym_Text_ZhiHaoIntro, Underwater_CorralCity_Gym_Text_ZhiHaoDefeat
# 27 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	msgbox Underwater_CorralCity_Gym_EventScript_ZhiHao_Text_0, MSGBOX_AUTOCLOSE
	return


Underwater_CorralCity_Gym_EventScript_Nurin::
# 31 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_NURIN, Underwater_CorralCity_Gym_Text_NurinIntro, Underwater_CorralCity_Gym_Text_NurinDefeat
# 32 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	msgbox Underwater_CorralCity_Gym_EventScript_Nurin_Text_0, MSGBOX_AUTOCLOSE
	return


Underwater_CorralCity_Gym_EventScript_Haziq::
# 36 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_HAZIQ, Underwater_CorralCity_Gym_Text_HaziqIntro, Underwater_CorralCity_Gym_Text_HaziqDefeat
# 37 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	msgbox Underwater_CorralCity_Gym_EventScript_Haziq_Text_0, MSGBOX_AUTOCLOSE
	return


Underwater_CorralCity_Gym_EventScript_Aisyah_Text_0:
# 12 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "The shadow you saw through the glass?\n"
	.string "That was me, waving!$"

Underwater_CorralCity_Gym_EventScript_JunHao_Text_0:
# 17 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "There's nothing up this end but me. Turn\n"
	.string "round and try again.$"

Underwater_CorralCity_Gym_EventScript_Kavitha_Text_0:
# 22 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "I count my strokes between turnings.\n"
	.string "Try it. It beats guessing.$"

Underwater_CorralCity_Gym_EventScript_ZhiHao_Text_0:
# 27 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "This tunnel goes right under a room\n"
	.string "you've already been in. Did you look\l"
	.string "down?$"

Underwater_CorralCity_Gym_EventScript_Nurin_Text_0:
# 32 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "You're close. Marina will have heard us\n"
	.string "bumping about down here.$"

Underwater_CorralCity_Gym_EventScript_Haziq_Text_0:
# 37 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "This tunnel won't take you to Marina.\n"
	.string "There's something shiny in the room\l"
	.string "above, though.$"

Underwater_CorralCity_Gym_Text_AisyahIntro::
# 40 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "Took a wrong turn? They all do. I've\n"
	.string "been waiting down here for ages!$"

Underwater_CorralCity_Gym_Text_AisyahDefeat::
# 44 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "Blub! Back to waiting…$"

Underwater_CorralCity_Gym_Text_JunHaoIntro::
# 48 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "It's a long way up here for a dead end,\n"
	.string "isn't it?$"

Underwater_CorralCity_Gym_Text_JunHaoDefeat::
# 52 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "Sunk!$"

Underwater_CorralCity_Gym_Text_KavithaIntro::
# 56 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "Who's there? I can't see a thing. Oh,\n"
	.string "good, a challenger!$"

Underwater_CorralCity_Gym_Text_KavithaDefeat::
# 60 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "I never saw that coming. I never see\n"
	.string "anything coming.$"

Underwater_CorralCity_Gym_Text_ZhiHaoIntro::
# 64 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "Left, right, left… or was it right? Let's\n"
	.string "battle while you think about it.$"

Underwater_CorralCity_Gym_Text_ZhiHaoDefeat::
# 68 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "All right, all right. Off you swim.$"

Underwater_CorralCity_Gym_Text_NurinIntro::
# 72 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "So near, and you went the wrong way!\n"
	.string "Marina sends her regards.$"

Underwater_CorralCity_Gym_Text_NurinDefeat::
# 76 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "She's going to enjoy battling you.$"

Underwater_CorralCity_Gym_Text_HaziqIntro::
# 80 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "You're after the shiny thing upstairs,\n"
	.string "aren't you? So was I, until I got lost.$"

Underwater_CorralCity_Gym_Text_HaziqDefeat::
# 84 "data/maps/Underwater_CorralCity_Gym/scripts.pory"
	.string "Fine, it's yours.$"
