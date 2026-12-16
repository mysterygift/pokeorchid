PinestampTown_Bakery_MapScripts::
# 5 "data/maps/PinestampTown_Bakery/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_Bakery_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

PinestampTown_Bakery_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/PinestampTown_Bakery/scripts.pory"
	call PinestampTown_EventScript_CheckMarket
	return


PinestampTown_Bakery_EventScript_Counter::
# 12 "data/maps/PinestampTown_Bakery/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_Bakery_EventScript_Counter_2
PinestampTown_Bakery_EventScript_Counter_1:
	end

PinestampTown_Bakery_EventScript_Counter_2:
# 13 "data/maps/PinestampTown_Bakery/scripts.pory"
	msgbox PinestampTown_Bakery_EventScript_Counter_Text_0, MSGBOX_SIGN
	goto PinestampTown_Bakery_EventScript_Counter_1


PinestampTown_Bakery_EventScript_Ovens::
# 19 "data/maps/PinestampTown_Bakery/scripts.pory"
	lockall
# 20 "data/maps/PinestampTown_Bakery/scripts.pory"
	callnative Allotment_CanUseKitchen
# 21 "data/maps/PinestampTown_Bakery/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_Bakery_EventScript_Ovens_2
# 26 "data/maps/PinestampTown_Bakery/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_KITCHEN
# 27 "data/maps/PinestampTown_Bakery/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
# 28 "data/maps/PinestampTown_Bakery/scripts.pory"
	releaseall
	end

PinestampTown_Bakery_EventScript_Ovens_2:
# 22 "data/maps/PinestampTown_Bakery/scripts.pory"
	msgbox PinestampTown_Bakery_EventScript_Ovens_Text_0
# 23 "data/maps/PinestampTown_Bakery/scripts.pory"
	releaseall
	end


PinestampTown_Bakery_EventScript_Loaves::
# 33 "data/maps/PinestampTown_Bakery/scripts.pory"
	msgbox PinestampTown_Bakery_EventScript_Loaves_Text_0, MSGBOX_SIGN
	return


PinestampTown_Bakery_EventScript_Dough::
# 37 "data/maps/PinestampTown_Bakery/scripts.pory"
	msgbox PinestampTown_Bakery_EventScript_Dough_Text_0, MSGBOX_SIGN
	return


PinestampTown_Bakery_EventScript_Board::
# 41 "data/maps/PinestampTown_Bakery/scripts.pory"
	msgbox PinestampTown_Bakery_EventScript_Board_Text_0, MSGBOX_SIGN
	return


PinestampTown_Bakery_EventScript_Customer::
# 45 "data/maps/PinestampTown_Bakery/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_Bakery_EventScript_Customer_2
# 48 "data/maps/PinestampTown_Bakery/scripts.pory"
	msgbox PinestampTown_Bakery_EventScript_Customer_Text_1, MSGBOX_NPC
PinestampTown_Bakery_EventScript_Customer_1:
	end

PinestampTown_Bakery_EventScript_Customer_2:
# 46 "data/maps/PinestampTown_Bakery/scripts.pory"
	msgbox PinestampTown_Bakery_EventScript_Customer_Text_0, MSGBOX_NPC
	goto PinestampTown_Bakery_EventScript_Customer_1


PinestampTown_Bakery_EventScript_Counter_Text_0:
# 13 "data/maps/PinestampTown_Bakery/scripts.pory"
	.string "“Gone to the market! Come and find me\n"
	.string "on the green.”$"

PinestampTown_Bakery_EventScript_Ovens_Text_0:
# 22 "data/maps/PinestampTown_Bakery/scripts.pory"
	.string "Two big ovens, and it's baking hot in\n"
	.string "front of them. Best leave them to the\l"
	.string "baker.$"

PinestampTown_Bakery_EventScript_Loaves_Text_0:
# 33 "data/maps/PinestampTown_Bakery/scripts.pory"
	.string "Rows of loaves and buns. The smell alone\n"
	.string "is worth the walk.$"

PinestampTown_Bakery_EventScript_Dough_Text_0:
# 37 "data/maps/PinestampTown_Bakery/scripts.pory"
	.string "Dough, left under a cloth to rise. It's\n"
	.string "twice the size it was a minute ago.$"

PinestampTown_Bakery_EventScript_Board_Text_0:
# 41 "data/maps/PinestampTown_Bakery/scripts.pory"
	.string "“Bread at six, buns at eight, tarts\n"
	.string "whenever there's pumpkin.”$"

PinestampTown_Bakery_EventScript_Customer_Text_0:
# 46 "data/maps/PinestampTown_Bakery/scripts.pory"
	.string "Nobody here but me. I'm early for\n"
	.string "tomorrow's loaf.$"

PinestampTown_Bakery_EventScript_Customer_Text_1:
# 48 "data/maps/PinestampTown_Bakery/scripts.pory"
	.string "I only came in for a small loaf. I say\n"
	.string "that every day.$"
