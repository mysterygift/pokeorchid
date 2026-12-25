UbeCity_SilphCo_2F_MapScripts::
# 2 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, UbeCity_SilphCo_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

UbeCity_SilphCo_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_3F_OPEN, UbeCity_SilphCo_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

UbeCity_SilphCo_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	setobjectxyperm LOCALID_UBE_SILPH_STAIR_CLERK, 3, 3
# 5 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	setobjectmovementtype LOCALID_UBE_SILPH_STAIR_CLERK, MOVEMENT_TYPE_FACE_LEFT
	return


UbeCity_SilphCo_2F_EventScript_Manager::
# 12 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	lock
# 13 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Manager_Text_0
# 14 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_unset FLAG_RECEIVED_SILPH_CO_UP_GRADE, UbeCity_SilphCo_2F_EventScript_Manager_2
UbeCity_SilphCo_2F_EventScript_Manager_1:
# 24 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_unset FLAG_UBE_SILPH_IMPOSTOR_FLED, UbeCity_SilphCo_2F_EventScript_Manager_5
UbeCity_SilphCo_2F_EventScript_Manager_4:
# 28 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	release
	return

UbeCity_SilphCo_2F_EventScript_Manager_2:
# 15 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Manager_Text_1
# 16 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	giveitem ITEM_UP_GRADE
# 17 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq UbeCity_SilphCo_2F_EventScript_Manager_8
# 22 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	setflag FLAG_RECEIVED_SILPH_CO_UP_GRADE
	goto UbeCity_SilphCo_2F_EventScript_Manager_1

UbeCity_SilphCo_2F_EventScript_Manager_5:
# 25 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Manager_Text_3
# 26 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	setflag FLAG_UBE_SILPH_HEARD_PRESIDENT
	goto UbeCity_SilphCo_2F_EventScript_Manager_4

UbeCity_SilphCo_2F_EventScript_Manager_8:
# 18 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Manager_Text_2
# 19 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	release
	end


UbeCity_SilphCo_2F_EventScript_Ledger::
# 32 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Ledger_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_2F_EventScript_Employee::
# 36 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	lock
# 37 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	faceplayer
# 38 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_set FLAG_LODGE_PRESIDENT_FREED, UbeCity_SilphCo_2F_EventScript_Employee_2
# 40 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_IMPOSTOR_FLED, UbeCity_SilphCo_2F_EventScript_Employee_3
# 43 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Employee_Text_2
# 44 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	setflag FLAG_UBE_SILPH_HEARD_PRESIDENT
UbeCity_SilphCo_2F_EventScript_Employee_1:
# 46 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	release
	return

UbeCity_SilphCo_2F_EventScript_Employee_2:
# 39 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Employee_Text_0
	goto UbeCity_SilphCo_2F_EventScript_Employee_1

UbeCity_SilphCo_2F_EventScript_Employee_3:
# 41 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Employee_Text_1
	goto UbeCity_SilphCo_2F_EventScript_Employee_1


UbeCity_SilphCo_2F_EventScript_StairClerk::
# 51 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	lock
# 52 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	faceplayer
# 53 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_set FLAG_LODGE_PRESIDENT_FREED, UbeCity_SilphCo_2F_EventScript_StairClerk_2
# 55 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_IMPOSTOR_FLED, UbeCity_SilphCo_2F_EventScript_StairClerk_3
# 57 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_3F_OPEN, UbeCity_SilphCo_2F_EventScript_StairClerk_4
# 59 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_HEARD_PRESIDENT, UbeCity_SilphCo_2F_EventScript_StairClerk_5
# 71 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_StairClerk_Text_4
UbeCity_SilphCo_2F_EventScript_StairClerk_1:
# 73 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	release
	return

UbeCity_SilphCo_2F_EventScript_StairClerk_2:
# 54 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_StairClerk_Text_0
	goto UbeCity_SilphCo_2F_EventScript_StairClerk_1

UbeCity_SilphCo_2F_EventScript_StairClerk_3:
# 56 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_StairClerk_Text_1
	goto UbeCity_SilphCo_2F_EventScript_StairClerk_1

UbeCity_SilphCo_2F_EventScript_StairClerk_4:
# 58 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_StairClerk_Text_2
	goto UbeCity_SilphCo_2F_EventScript_StairClerk_1

UbeCity_SilphCo_2F_EventScript_StairClerk_5:
# 60 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_StairClerk_Text_3
# 61 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	closemessage
# 62 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 63 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	compare VAR_0x8004, 3
	goto_if_eq UbeCity_SilphCo_2F_EventScript_StairClerk_12
# 66 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	applymovement LOCALID_UBE_SILPH_STAIR_CLERK, UbeCity_SilphCo_2F_Movement_StepRight
UbeCity_SilphCo_2F_EventScript_StairClerk_11:
# 68 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	waitmovement 0
# 69 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	setflag FLAG_UBE_SILPH_3F_OPEN
	goto UbeCity_SilphCo_2F_EventScript_StairClerk_1

UbeCity_SilphCo_2F_EventScript_StairClerk_12:
# 64 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	applymovement LOCALID_UBE_SILPH_STAIR_CLERK, UbeCity_SilphCo_2F_Movement_StepLeft
	goto UbeCity_SilphCo_2F_EventScript_StairClerk_11


# 76 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
UbeCity_SilphCo_2F_Movement_StepRight:
# 77 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	walk_right
# 78 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	face_left
	step_end

# 81 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
UbeCity_SilphCo_2F_Movement_StepLeft:
# 82 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	walk_left
# 83 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	face_right
	step_end

UbeCity_SilphCo_2F_EventScript_Customer::
# 87 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Customer_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_2F_EventScript_Shelf::
# 91 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_EventScript_Shelf_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_2F_EventScript_Ingrid::
# 95 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	trainerbattle_single TRAINER_INGRID, UbeCity_SilphCo_2F_Text_IngridIntro, UbeCity_SilphCo_2F_Text_IngridDefeat
# 96 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	msgbox UbeCity_SilphCo_2F_Text_IngridPost, MSGBOX_AUTOCLOSE
	return


UbeCity_SilphCo_2F_EventScript_Manager_Text_0:
# 13 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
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
# 15 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "You're the first person to ask. Take\n"
	.string "this. It's better in your bag than on my\l"
	.string "shelf.$"

UbeCity_SilphCo_2F_EventScript_Manager_Text_2:
# 18 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Your bag's full. I'll keep it for you,\n"
	.string "Outsider. Nobody else wants it.$"

UbeCity_SilphCo_2F_EventScript_Manager_Text_3:
# 25 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "And between you and me, the President\n"
	.string "isn't right. He takes his tea black,\l"
	.string "always has. Yesterday he asked for milk,\l"
	.string "lemon and three sugars, all in the one\l"
	.string "cup.$"

UbeCity_SilphCo_2F_EventScript_Ledger_Text_0:
# 32 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "The delivery log is open on the screen.\p"
	.string "“Two crates, marked LIVE. Not ours.\n"
	.string "Landed at night, Route 401. Paid for\l"
	.string "already. Taken to the foot of Mt.\l"
	.string "Drake.”\p"
	.string "There are nine more just like it.$"

UbeCity_SilphCo_2F_EventScript_Employee_Text_0:
# 39 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "The President's back, and he's himself\n"
	.string "again. He asked after my mother. He's\l"
	.string "never once forgotten my mother.$"

UbeCity_SilphCo_2F_EventScript_Employee_Text_1:
# 41 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Out of the window? From the third\n"
	.string "floor? I knew it wasn't him, Outsider. I\l"
	.string "just didn't like to say.$"

UbeCity_SilphCo_2F_EventScript_Employee_Text_2:
# 43 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Head office in Saffron City rings every\n"
	.string "Monday, Outsider. We let it ring.\p"
	.string "It's the President. He came back from\n"
	.string "his holiday and he hasn't been himself.\l"
	.string "Last week he asked me what a Porygon\l"
	.string "was.\p"
	.string "Silph made Porygon! It's on his own\n"
	.string "business card!\p"
	.string "Now he's closed the top floor and he\n"
	.string "won't see anybody.$"

UbeCity_SilphCo_2F_EventScript_StairClerk_Text_0:
# 54 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "The real one's back. He knew my name!$"

UbeCity_SilphCo_2F_EventScript_StairClerk_Text_1:
# 56 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "He went out of the window? Then who's\n"
	.string "been signing my holidays?$"

UbeCity_SilphCo_2F_EventScript_StairClerk_Text_2:
# 58 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Go on up. Knock first. He's been touchy\n"
	.string "since the holiday.$"

UbeCity_SilphCo_2F_EventScript_StairClerk_Text_3:
# 60 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "You've heard about the President, then.\p"
	.string "Somebody ought to go up and ask him\n"
	.string "what's wrong. Not me. I need this job.\p"
	.string "You're an Outsider. He can't sack you.\n"
	.string "Go on.$"

UbeCity_SilphCo_2F_EventScript_StairClerk_Text_4:
# 71 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Sorry, Outsider. The top floor's closed,\n"
	.string "on the President's orders.\p"
	.string "He's never closed anything in his life.\n"
	.string "He used to keep the shop open all night.$"

UbeCity_SilphCo_2F_EventScript_Customer_Text_0:
# 87 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "I only came in for the shade. Don't tell\n"
	.string "them.$"

UbeCity_SilphCo_2F_EventScript_Shelf_Text_0:
# 91 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "“How to Sell Anything to Anyone”,\n"
	.string "volumes one to nine. Volume two is worn\l"
	.string "out.$"

UbeCity_SilphCo_2F_Text_IngridIntro::
# 99 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "Visitors sign in downstairs, Outsider.\n"
	.string "Nobody told you? Then this counts as\l"
	.string "an inspection.$"

UbeCity_SilphCo_2F_Text_IngridDefeat::
# 103 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "The inspection is over. You passed.$"

UbeCity_SilphCo_2F_Text_IngridPost::
# 107 "data/maps/UbeCity_SilphCo_2F/scripts.pory"
	.string "We test everything we sell. Out here\n"
	.string "that means dropping it off a cliff.$"
