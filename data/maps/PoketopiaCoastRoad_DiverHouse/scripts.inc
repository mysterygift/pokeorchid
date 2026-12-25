PoketopiaCoastRoad_DiverHouse_MapScripts::
	.byte 0


PoketopiaCoastRoad_DiverHouse_EventScript_Diver::
# 5 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	lock
# 6 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	faceplayer
# 7 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_DIVE, PoketopiaCoastRoad_DiverHouse_EventScript_Diver_2
PoketopiaCoastRoad_DiverHouse_EventScript_Diver_1:
# 22 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	msgbox PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_4
# 23 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	release
	return

PoketopiaCoastRoad_DiverHouse_EventScript_Diver_2:
# 8 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	msgbox PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_0, MSGBOX_YESNO
# 9 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PoketopiaCoastRoad_DiverHouse_EventScript_Diver_5
# 12 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	msgbox PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_2
PoketopiaCoastRoad_DiverHouse_EventScript_Diver_4:
# 14 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	giveitem ITEM_HM_DIVE
# 15 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PoketopiaCoastRoad_DiverHouse_EventScript_Diver_9
# 20 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	setflag FLAG_RECEIVED_HM_DIVE
	goto PoketopiaCoastRoad_DiverHouse_EventScript_Diver_1

PoketopiaCoastRoad_DiverHouse_EventScript_Diver_5:
# 10 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	msgbox PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_1
	goto PoketopiaCoastRoad_DiverHouse_EventScript_Diver_4

PoketopiaCoastRoad_DiverHouse_EventScript_Diver_9:
# 16 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	msgbox PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_3
# 17 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	release
	end


PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_0:
# 8 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	.string "Do you love the sea?$"

PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_1:
# 10 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	.string "Then you'll love this.$"

PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_2:
# 12 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	.string "You'll come to love it.$"

PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_3:
# 16 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	.string "Your Bag's full. Make some room and come\n"
	.string "back, lah. The sea's not going anywhere.$"

PoketopiaCoastRoad_DiverHouse_EventScript_Diver_Text_4:
# 22 "data/maps/PoketopiaCoastRoad_DiverHouse/scripts.pory"
	.string "I go down every morning before the\n"
	.string "boats are out. Down there it's just you\l"
	.string "and the Clamperl.$"
