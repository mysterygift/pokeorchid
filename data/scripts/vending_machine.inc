@ Drinks vending machine (Pokemon Orchid). Put a sign bg event on the machine's lower cell and point
@ it at Common_EventScript_DrinksVendingMachine. Based on the Lilycove rooftop machine.
@ The menu is MULTI_VENDING_MACHINE (src/data/script_menu.h): keep its order and prices in step.
@ Uses VAR_0x8004 (the drink) and VAR_0x8005 (its menu row).

	.set VENDING_PRICE_LEMONADE, 400
	.set VENDING_PRICE_FRESH_WATER, 200
	.set VENDING_PRICE_GREEN_TEA, 200

Common_EventScript_DrinksVendingMachine::
	lockall
	message Common_Text_DrinksVendingMachine_WhichDrink
	waitmessage
	showmoneybox 0, 0
	goto DrinksVendingMachine_EventScript_Choose
	end

DrinksVendingMachine_EventScript_Choose::
	multichoice 16, 0, MULTI_VENDING_MACHINE, FALSE
	copyvar VAR_0x8005, VAR_RESULT
	switch VAR_0x8005
	case 0, DrinksVendingMachine_EventScript_Lemonade
	case 1, DrinksVendingMachine_EventScript_FreshWater
	case 2, DrinksVendingMachine_EventScript_GreenTea
	msgbox Common_Text_DrinksVendingMachine_NoThanks, MSGBOX_DEFAULT
	goto DrinksVendingMachine_EventScript_Exit
	end

DrinksVendingMachine_EventScript_Lemonade::
	setvar VAR_0x8004, ITEM_LEMONADE
	checkmoney VENDING_PRICE_LEMONADE
	goto DrinksVendingMachine_EventScript_TryBuy
	end

DrinksVendingMachine_EventScript_FreshWater::
	setvar VAR_0x8004, ITEM_FRESH_WATER
	checkmoney VENDING_PRICE_FRESH_WATER
	goto DrinksVendingMachine_EventScript_TryBuy
	end

DrinksVendingMachine_EventScript_GreenTea::
	setvar VAR_0x8004, ITEM_GREEN_TEA
	checkmoney VENDING_PRICE_GREEN_TEA
	goto DrinksVendingMachine_EventScript_TryBuy
	end

@ VAR_RESULT = checkmoney's answer
DrinksVendingMachine_EventScript_TryBuy::
	goto_if_eq VAR_RESULT, FALSE, DrinksVendingMachine_EventScript_NotEnoughMoney
	checkitemspace VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, DrinksVendingMachine_EventScript_NoRoom
	call_if_eq VAR_0x8005, 0, DrinksVendingMachine_EventScript_PayLemonade
	call_if_eq VAR_0x8005, 1, DrinksVendingMachine_EventScript_PayFreshWater
	call_if_eq VAR_0x8005, 2, DrinksVendingMachine_EventScript_PayGreenTea
	updatemoneybox
	bufferitemname STR_VAR_1, VAR_0x8004
	playse SE_VEND
	msgbox Common_Text_DrinksVendingMachine_DrinkDropped, MSGBOX_DEFAULT
	call DrinksVendingMachine_EventScript_GiveDrink
	random 64  @ 1/64 chance of a free extra drink, as in Lilycove
	goto_if_ne VAR_RESULT, 0, DrinksVendingMachine_EventScript_ChooseAgain
	checkitemspace VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, DrinksVendingMachine_EventScript_ChooseAgain
	bufferitemname STR_VAR_1, VAR_0x8004
	playse SE_VEND
	msgbox Common_Text_DrinksVendingMachine_ExtraDrinkDropped, MSGBOX_DEFAULT
	call DrinksVendingMachine_EventScript_GiveDrink
	goto DrinksVendingMachine_EventScript_ChooseAgain
	end

DrinksVendingMachine_EventScript_PayLemonade::
	removemoney VENDING_PRICE_LEMONADE
	return

DrinksVendingMachine_EventScript_PayFreshWater::
	removemoney VENDING_PRICE_FRESH_WATER
	return

DrinksVendingMachine_EventScript_PayGreenTea::
	removemoney VENDING_PRICE_GREEN_TEA
	return

DrinksVendingMachine_EventScript_GiveDrink::
	additem VAR_0x8004
	bufferitemname STR_VAR_2, VAR_0x8004
	bufferstdstring STR_VAR_3, STDSTRING_ITEMS
	msgbox gText_PutItemInPocket, MSGBOX_DEFAULT
	return

DrinksVendingMachine_EventScript_ChooseAgain::
	message Common_Text_DrinksVendingMachine_WhichDrink
	waitmessage
	goto DrinksVendingMachine_EventScript_Choose
	end

DrinksVendingMachine_EventScript_NotEnoughMoney::
	msgbox Common_Text_DrinksVendingMachine_NotEnoughMoney, MSGBOX_DEFAULT
	goto DrinksVendingMachine_EventScript_Exit
	end

DrinksVendingMachine_EventScript_NoRoom::
	msgbox gText_TheBagIsFull, MSGBOX_DEFAULT
	goto DrinksVendingMachine_EventScript_Exit
	end

DrinksVendingMachine_EventScript_Exit::
	hidemoneybox
	releaseall
	end

Common_Text_DrinksVendingMachine_WhichDrink:
	.string "It's a vending machine.\n"
	.string "Which drink would you like?$"

Common_Text_DrinksVendingMachine_DrinkDropped:
	.string "Clunk!\p"
	.string "{STR_VAR_1} dropped down.$"

Common_Text_DrinksVendingMachine_ExtraDrinkDropped:
	.string "Clunk!\p"
	.string "Score! An extra {STR_VAR_1}\n"
	.string "dropped down!$"

Common_Text_DrinksVendingMachine_NotEnoughMoney:
	.string "Not enough money…$"

Common_Text_DrinksVendingMachine_NoThanks:
	.string "Decided against buying a drink.$"
