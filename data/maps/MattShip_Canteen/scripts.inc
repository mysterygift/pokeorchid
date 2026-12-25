MattShip_Canteen_MapScripts::
# 8 "data/maps/MattShip_Canteen/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 15 "data/maps/MattShip_Canteen/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/MattShip_Canteen/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_LIGHTS, MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 12 "data/maps/MattShip_Canteen/scripts.pory"
	setflashlevel 7
	return

MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 10 "data/maps/MattShip_Canteen/scripts.pory"
	setflashlevel 0
	return

MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_LOAD:
# 16 "data/maps/MattShip_Canteen/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_LIGHTS, MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_LOAD_2
	return

MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 17 "data/maps/MattShip_Canteen/scripts.pory"
	setvar VAR_0x8004, 10
# 18 "data/maps/MattShip_Canteen/scripts.pory"
	setvar VAR_0x8005, 4
# 19 "data/maps/MattShip_Canteen/scripts.pory"
	callnative MarlinCo_OpenSquare
	return

MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 16 "data/maps/MattShip_Canteen/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_KEY_CARD, MattShip_Canteen_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return


MattShip_Canteen_EventScript_Cook::
# 25 "data/maps/MattShip_Canteen/scripts.pory"
	lock
# 26 "data/maps/MattShip_Canteen/scripts.pory"
	goto_if_unset FLAG_MATT_SHIP_POWER_LIGHTS, MattShip_Canteen_EventScript_Cook_2
# 31 "data/maps/MattShip_Canteen/scripts.pory"
	msgbox MattShip_Canteen_EventScript_Cook_Text_1, MSGBOX_DEFAULT
# 32 "data/maps/MattShip_Canteen/scripts.pory"
	call Common_EventScript_OutOfCenterPartyHeal
# 33 "data/maps/MattShip_Canteen/scripts.pory"
	msgbox MattShip_Canteen_EventScript_Cook_Text_2, MSGBOX_DEFAULT
# 34 "data/maps/MattShip_Canteen/scripts.pory"
	release
	return

MattShip_Canteen_EventScript_Cook_2:
# 27 "data/maps/MattShip_Canteen/scripts.pory"
	msgbox MattShip_Canteen_EventScript_Cook_Text_0, MSGBOX_DEFAULT
# 28 "data/maps/MattShip_Canteen/scripts.pory"
	release
	end


MattShip_Canteen_EventScript_BackDoor::
# 38 "data/maps/MattShip_Canteen/scripts.pory"
	goto_if_unset FLAG_MATT_SHIP_POWER_LIGHTS, MattShip_Canteen_EventScript_BackDoor_1
# 40 "data/maps/MattShip_Canteen/scripts.pory"
	goto_if_unset FLAG_MATT_SHIP_KEY_CARD, MattShip_Canteen_EventScript_BackDoor_2
	return

MattShip_Canteen_EventScript_BackDoor_1:
# 39 "data/maps/MattShip_Canteen/scripts.pory"
	msgbox MattShip_Canteen_EventScript_BackDoor_Text_0, MSGBOX_SIGN
	return

MattShip_Canteen_EventScript_BackDoor_2:
# 41 "data/maps/MattShip_Canteen/scripts.pory"
	msgbox MattShip_Canteen_EventScript_BackDoor_Text_1, MSGBOX_SIGN
	return


MattShip_Canteen_EventScript_Grunt1::
# 46 "data/maps/MattShip_Canteen/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_6, MattShip_Canteen_EventScript_Grunt1_Text_0, MattShip_Canteen_EventScript_Grunt1_Text_1
# 47 "data/maps/MattShip_Canteen/scripts.pory"
	msgbox MattShip_Canteen_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_Canteen_EventScript_Grunt2::
# 51 "data/maps/MattShip_Canteen/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_7, MattShip_Canteen_EventScript_Grunt2_Text_0, MattShip_Canteen_EventScript_Grunt2_Text_1
# 52 "data/maps/MattShip_Canteen/scripts.pory"
	msgbox MattShip_Canteen_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_Canteen_EventScript_Cook_Text_0:
# 27 "data/maps/MattShip_Canteen/scripts.pory"
	.string "Cook: The cookers went off with the\n"
	.string "lights. I can't even boil the rice.$"

MattShip_Canteen_EventScript_Cook_Text_1:
# 31 "data/maps/MattShip_Canteen/scripts.pory"
	.string "Cook: Eat something. You look like\n"
	.string "you've been in the bilge.$"

MattShip_Canteen_EventScript_Cook_Text_2:
# 33 "data/maps/MattShip_Canteen/scripts.pory"
	.string "Cook: I only cook for this lot. I'm not\n"
	.string "one of them.$"

MattShip_Canteen_EventScript_BackDoor_Text_0:
# 39 "data/maps/MattShip_Canteen/scripts.pory"
	.string "It's pitch dark back here. You can't\n"
	.string "find a way through.$"

MattShip_Canteen_EventScript_BackDoor_Text_1:
# 41 "data/maps/MattShip_Canteen/scripts.pory"
	.string "It's a locked steel door. Its card\n"
	.string "reader blinks red.$"

MattShip_Canteen_EventScript_Grunt1_Text_0:
# 46 "data/maps/MattShip_Canteen/scripts.pory"
	.string "I'm on my break! Can't you see I'm\n"
	.string "eating?$"

MattShip_Canteen_EventScript_Grunt1_Text_1:
# 46 "data/maps/MattShip_Canteen/scripts.pory"
	.string "Now my noodles have gone cold.$"

MattShip_Canteen_EventScript_Grunt1_Text_2:
# 47 "data/maps/MattShip_Canteen/scripts.pory"
	.string "Only the first mate's card opens the\n"
	.string "door behind the galley.$"

MattShip_Canteen_EventScript_Grunt2_Text_0:
# 51 "data/maps/MattShip_Canteen/scripts.pory"
	.string "You're not crew! Nobody else eats in\n"
	.string "here.$"

MattShip_Canteen_EventScript_Grunt2_Text_1:
# 51 "data/maps/MattShip_Canteen/scripts.pory"
	.string "Fine. You can have my seat.$"

MattShip_Canteen_EventScript_Grunt2_Text_2:
# 52 "data/maps/MattShip_Canteen/scripts.pory"
	.string "When the lights go, the cookers go too.\n"
	.string "Then nobody gets any lunch.$"
