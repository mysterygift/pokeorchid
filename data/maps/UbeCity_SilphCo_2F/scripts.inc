UbeCity_SilphCo_2F_MapScripts::
	.byte 0


UbeCity_SilphCo_2F_EventScript_Manager::
# 5 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	lock
# 6 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Manager_Text_0
# 7 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_unset FLAG_RECEIVED_SILPH_CO_UP_GRADE, UbeCity_SilphCo_2F_EventScript_Manager_2
UbeCity_SilphCo_2F_EventScript_Manager_1:
# 17 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	release
	return

UbeCity_SilphCo_2F_EventScript_Manager_2:
# 8 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Manager_Text_1
# 9 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	giveitem ITEM_UP_GRADE
# 10 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq UbeCity_SilphCo_2F_EventScript_Manager_5
# 15 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	setflag FLAG_RECEIVED_SILPH_CO_UP_GRADE
	goto UbeCity_SilphCo_2F_EventScript_Manager_1

UbeCity_SilphCo_2F_EventScript_Manager_5:
# 11 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Manager_Text_2
# 12 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	release
	end


UbeCity_SilphCo_2F_EventScript_Ledger::
# 21 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Ledger_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_2F_EventScript_Employee::
# 25 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Employee_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_2F_EventScript_Customer::
# 29 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Customer_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_2F_EventScript_Shelf::
# 33 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Shelf_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_2F_EventScript_Ingrid::
# 37 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	trainerbattle_single TRAINER_INGRID, UbeCity_SilphCo_2F_Text_IngridIntro, UbeCity_SilphCo_2F_Text_IngridDefeat
# 38 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_Text_IngridPost, MSGBOX_AUTOCLOSE
	return


UbeCity_SilphCo_2F_EventScript_Manager_Text_0:
# 6 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Four years I've run this office,\n"
	.string "Outsider, and I know every crate that\l"
	.string "lands in Tiksi. I have to. Most of them\l"
	.string "should be ours.\p"
	.string "So believe me when I say the Pokémon\n"
	.string "never came through an airport. They\l"
	.string "came by boat, at night, and up the beach\l"
	.string "on Route 401.\p"
	.string "Somebody here buys them. It's always\n"
	.string "cash, and never a name. The carts go\l"
	.string "north, to Mt. Drake.$"

UbeCity_SilphCo_2F_EventScript_Manager_Text_1:
# 8 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "You're the first person to ask. Take\n"
	.string "this. It's better in your bag than on my\l"
	.string "shelf.$"

UbeCity_SilphCo_2F_EventScript_Manager_Text_2:
# 11 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Your bag's full. I'll keep it for you,\n"
	.string "Outsider. Nobody else wants it.$"

UbeCity_SilphCo_2F_EventScript_Ledger_Text_0:
# 21 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "The delivery log is open on the screen.\p"
	.string "“Two crates, marked LIVE. Not ours.\n"
	.string "Landed at night, Route 401. Paid for\l"
	.string "already. Taken to the foot of Mt.\l"
	.string "Drake.”\p"
	.string "There are nine more just like it.$"

UbeCity_SilphCo_2F_EventScript_Employee_Text_0:
# 25 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Head office in Saffron City rings every\n"
	.string "Monday, Outsider. We let it ring.$"

UbeCity_SilphCo_2F_EventScript_Customer_Text_0:
# 29 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "I only came in for the shade. Don't tell\n"
	.string "them.$"

UbeCity_SilphCo_2F_EventScript_Shelf_Text_0:
# 33 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "“How to Sell Anything to Anyone”,\n"
	.string "volumes one to nine. Volume two is worn\l"
	.string "out.$"

UbeCity_SilphCo_2F_Text_IngridIntro::
# 41 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Visitors sign in downstairs, Outsider.\n"
	.string "Nobody told you? Then this counts as\l"
	.string "an inspection.$"

UbeCity_SilphCo_2F_Text_IngridDefeat::
# 45 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "The inspection is over. You passed.$"

UbeCity_SilphCo_2F_Text_IngridPost::
# 49 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "We test everything we sell. Out here\n"
	.string "that means dropping it off a cliff.$"
