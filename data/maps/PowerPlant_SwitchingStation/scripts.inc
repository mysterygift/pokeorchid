PowerPlant_SwitchingStation_MapScripts::
# 5 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PowerPlant_OnTransition
# 6 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PowerPlant_OnLoad
	.byte 0


PowerPlant_SwitchingStation_EventScript_Worker::
# 10 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	msgbox PowerPlant_SwitchingStation_EventScript_Worker_Text_0, MSGBOX_NPC
	return


PowerPlant_SwitchingStation_EventScript_WorkerAfter::
# 14 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	msgbox PowerPlant_SwitchingStation_EventScript_WorkerAfter_Text_0, MSGBOX_NPC
	return


PowerPlant_SwitchingStation_EventScript_Prakash::
# 18 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	trainerbattle_single TRAINER_PRAKASH, PowerPlant_SwitchingStation_Text_PrakashIntro, PowerPlant_SwitchingStation_Text_PrakashDefeat
# 19 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	msgbox PowerPlant_SwitchingStation_EventScript_Prakash_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_SwitchingStation_EventScript_Johari::
# 26 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	trainerbattle_single TRAINER_JOHARI, PowerPlant_SwitchingStation_Text_JohariIntro, PowerPlant_SwitchingStation_Text_JohariDefeat
# 27 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	msgbox PowerPlant_SwitchingStation_EventScript_Johari_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_SwitchingStation_EventScript_Dex::
# 34 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	trainerbattle_single TRAINER_DEX, PowerPlant_SwitchingStation_Text_DexIntro, PowerPlant_SwitchingStation_Text_DexDefeat
# 35 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	msgbox PowerPlant_SwitchingStation_EventScript_Dex_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_SwitchingStation_EventScript_Worker_Text_0:
# 10 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "The lines are down, so the Station's on\n"
	.string "its battery. 2 MW, and that's your lot.\p"
	.string "A board only feeds what it says on the\n"
	.string "label. That might be in another room.$"

PowerPlant_SwitchingStation_EventScript_WorkerAfter_Text_0:
# 14 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "We leave the doors open now. Mo says\n"
	.string "you've earned it.\p"
	.string "Mind the pit.$"

PowerPlant_SwitchingStation_EventScript_Prakash_Text_0:
# 19 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "The fans use 1 MW all by themselves.\n"
	.string "Nobody's too warm today.\p"
	.string "Switch them off if you need it.$"

PowerPlant_SwitchingStation_EventScript_Johari_Text_0:
# 27 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "The blue barrier needs both megawatts.\n"
	.string "You can cut the green one from here.\p"
	.string "Still short? Then something else in this\n"
	.string "building is running.$"

PowerPlant_SwitchingStation_EventScript_Dex_Text_0:
# 35 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "The Hall's still humming, and it's\n"
	.string "getting higher. Like something winding\l"
	.string "itself up.\p"
	.string "Somebody should look at that.$"

PowerPlant_SwitchingStation_Text_PrakashIntro::
# 22 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "Somebody's been in my tool cupboard.\n"
	.string "Was it you?$"

PowerPlant_SwitchingStation_Text_PrakashDefeat::
# 23 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "Not even a screwdriver on you. My\n"
	.string "mistake.$"

PowerPlant_SwitchingStation_Text_JohariIntro::
# 30 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "Three contractors came over that beam\n"
	.string "this morning. Now the whole yard's dead.\l"
	.string "So who are you?$"

PowerPlant_SwitchingStation_Text_JohariDefeat::
# 31 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "Not a contractor, then.$"

PowerPlant_SwitchingStation_Text_DexIntro::
# 38 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "Shh! Hear that? The big Hall's humming\n"
	.string "in B flat. It's never in B flat!$"

PowerPlant_SwitchingStation_Text_DexDefeat::
# 39 "data/maps/PowerPlant_SwitchingStation/scripts.pory"
	.string "And now I'm flat as well.$"
