HolonDragonsHollow_MapScripts::
	.byte 0


HolonDragonsHollow_EventScript_Lodestone::
# 5 "data/maps/HolonDragonsHollow/scripts.pory"
	lock
# 6 "data/maps/HolonDragonsHollow/scripts.pory"
	goto_if_unset FLAG_TEMP_1, HolonDragonsHollow_EventScript_Lodestone_2
HolonDragonsHollow_EventScript_Lodestone_1:
# 10 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Lodestone_Text_1, MSGBOX_YESNO
# 11 "data/maps/HolonDragonsHollow/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq HolonDragonsHollow_EventScript_Lodestone_5
# 15 "data/maps/HolonDragonsHollow/scripts.pory"
	closemessage
# 16 "data/maps/HolonDragonsHollow/scripts.pory"
	playse SE_M_STRENGTH
# 17 "data/maps/HolonDragonsHollow/scripts.pory"
	callnative HolonHollow_Flip
# 18 "data/maps/HolonDragonsHollow/scripts.pory"
	waitse
# 19 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Lodestone_Text_2, MSGBOX_DEFAULT
# 20 "data/maps/HolonDragonsHollow/scripts.pory"
	release
	return

HolonDragonsHollow_EventScript_Lodestone_2:
# 7 "data/maps/HolonDragonsHollow/scripts.pory"
	setflag FLAG_TEMP_1
# 8 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Lodestone_Text_0, MSGBOX_DEFAULT
	goto HolonDragonsHollow_EventScript_Lodestone_1

HolonDragonsHollow_EventScript_Lodestone_5:
# 12 "data/maps/HolonDragonsHollow/scripts.pory"
	release
	end


HolonDragonsHollow_EventScript_Carving::
# 24 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Carving_Text_0, MSGBOX_SIGN
	return


HolonDragonsHollow_EventScript_Cable::
# 28 "data/maps/HolonDragonsHollow/scripts.pory"
	lock
# 29 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Cable_Text_0, MSGBOX_DEFAULT
# 30 "data/maps/HolonDragonsHollow/scripts.pory"
	setflag FLAG_HOLON_HOLLOW_CABLE_FOUND
# 31 "data/maps/HolonDragonsHollow/scripts.pory"
	release
	return


HolonDragonsHollow_EventScript_Lodestone_Text_0:
# 8 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "A lodestone, set into the rock. One side\n"
	.string "is red, the other blue.\p"
	.string "The stones decide which way the iron\n"
	.string "pulls.$"

HolonDragonsHollow_EventScript_Lodestone_Text_1:
# 10 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "Turn the lodestone over?$"

HolonDragonsHollow_EventScript_Lodestone_Text_2:
# 19 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "Clunk! The iron in the floor shifted all\n"
	.string "at once.$"

HolonDragonsHollow_EventScript_Carving_Text_0:
# 24 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "Dragons are carved into the rock, and\n"
	.string "above them a tower, with a bolt of light\l"
	.string "coming down from its top.$"

HolonDragonsHollow_EventScript_Cable_Text_0:
# 29 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "A thick cable runs up out of the rock,\n"
	.string "towards the tower. It's warm, and it\l"
	.string "buzzes faintly.$"
