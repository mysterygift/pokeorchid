SenokoCity_EastTosaReserve3_Gateway_MapScripts::
	.byte 0


SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide::
# 8 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	lock
# 9 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	faceplayer
# 10 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_SURF, SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_2
# 19 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	setvar VAR_0x8004, 1
# 20 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	specialvar VAR_RESULT, ScriptGetPokedexInfo
# 21 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8006
# 22 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	buffernumberstring STR_VAR_2, 30
# 23 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	compare VAR_0x8006, 30
	goto_if_lt SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_5
# 28 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	msgbox SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_3
# 29 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	giveitem ITEM_HM_SURF
# 30 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_12
# 35 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	setflag FLAG_RECEIVED_HM_SURF
# 36 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	msgbox SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_1
# 37 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	release
	return

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_2:
# 11 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_8
# 14 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	msgbox SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_1
SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_7:
# 16 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	release
	end

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_5:
# 24 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	msgbox SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_2
# 25 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	release
	end

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_8:
# 12 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	msgbox SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_0
	goto SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_7

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_12:
# 31 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	msgbox SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_4
# 32 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	release
	end


SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_0:
# 12 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	.string "Mo's certified you, so you can Surf\n"
	.string "anywhere now. Every one you catch out\l"
	.string "there rings the bell in the lab!$"

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_1:
# 14 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	.string "You can't Surf in the wild until a Gym\n"
	.string "Leader certifies you. For Surf, that's\l"
	.string "Mo, here in Senoko.$"

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_2:
# 24 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	.string "I'm one of Professor Palm's aides. I\n"
	.string "check on Trainers' Pokédexes as they\l"
	.string "come through.\p"
	.string "You've registered {STR_VAR_1} kinds\n"
	.string "of Pokémon. Come and see me when you've\l"
	.string "got {STR_VAR_2}, and I'll have\l"
	.string "something for you.$"

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_3:
# 28 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	.string "I'm one of Professor Palm's aides.\n"
	.string "You've registered {STR_VAR_1} kinds\l"
	.string "of Pokémon? That's wonderful work!\p"
	.string "There are plenty more out at sea. Here,\n"
	.string "the Professor wanted you to have this.$"

SenokoCity_EastTosaReserve3_Gateway_EventScript_Aide_Text_4:
# 31 "data/maps/SenokoCity_EastTosaReserve3_Gateway/scripts.pory"
	.string "Your Bag's full! Make some room, and I'll\n"
	.string "be right here.$"
