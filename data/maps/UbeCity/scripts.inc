# 1 "data/maps/UbeCity/scripts.pory"

# 2 "data/maps/UbeCity/scripts.pory"
UbeCity_MapScripts::
# 3 "data/maps/UbeCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, UbeCity_OnTransition
# 4 "data/maps/UbeCity/scripts.pory"
	.byte 0
# 5 "data/maps/UbeCity/scripts.pory"

# 6 "data/maps/UbeCity/scripts.pory"
UbeCity_OnTransition:
# 7 "data/maps/UbeCity/scripts.pory"
	setflag FLAG_VISITED_UBE_CITY
# 8 "data/maps/UbeCity/scripts.pory"
	end
# 9 "data/maps/UbeCity/scripts.pory"

# 10 "data/maps/UbeCity/scripts.pory"
UbeCity_EventScript_Sign0::
# 11 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_Text_Sign0, MSGBOX_SIGN
# 12 "data/maps/UbeCity/scripts.pory"
	end
# 13 "data/maps/UbeCity/scripts.pory"

# 14 "data/maps/UbeCity/scripts.pory"
UbeCity_EventScript_Sign1::
# 15 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_Text_Sign1, MSGBOX_SIGN
# 16 "data/maps/UbeCity/scripts.pory"
	end
# 17 "data/maps/UbeCity/scripts.pory"

# 18 "data/maps/UbeCity/scripts.pory"
UbeCity_Text_Sign0:
# 19 "data/maps/UbeCity/scripts.pory"
	.string "UBE CITY\n"
# 20 "data/maps/UbeCity/scripts.pory"
	.string "TIKSI's only city.$"
# 21 "data/maps/UbeCity/scripts.pory"

# 22 "data/maps/UbeCity/scripts.pory"
UbeCity_Text_Sign1:
# 23 "data/maps/UbeCity/scripts.pory"
	.string "SILPH CO. TIKSI SALES OFFICE\n"
# 24 "data/maps/UbeCity/scripts.pory"
	.string "Please come in.$"

UbeCity_EventScript_TiksiNpc1::
# 31 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc1_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_TiksiNpc2::
# 35 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc2_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_TiksiNpc3::
# 39 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc3_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_TiksiNpc4::
# 43 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc4_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_SilphRep::
# 48 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_SilphRep_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_Tenant::
# 52 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Tenant_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_Neighbour::
# 56 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Neighbour_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_Flats::
# 60 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Flats_Text_0, MSGBOX_SIGN
	return


UbeCity_EventScript_Shop::
# 64 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Shop_Text_0, MSGBOX_SIGN
	return


UbeCity_EventScript_Tea::
# 69 "data/maps/UbeCity/scripts.pory"
	lock
# 70 "data/maps/UbeCity/scripts.pory"
	faceplayer
# 71 "data/maps/UbeCity/scripts.pory"
	message UbeCity_EventScript_Tea_Text_0
# 72 "data/maps/UbeCity/scripts.pory"
	waitmessage
# 73 "data/maps/UbeCity/scripts.pory"
	pokemart Common_Pokemart_OrchidCafe
# 74 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Tea_Text_1
# 75 "data/maps/UbeCity/scripts.pory"
	release
	return


UbeCity_EventScript_ToLakeRasa::
# 80 "data/maps/UbeCity/scripts.pory"
	lockall
# 81 "data/maps/UbeCity/scripts.pory"
	warp MAP_LAKE_RASA, 38, 19
# 82 "data/maps/UbeCity/scripts.pory"
	waitstate
# 83 "data/maps/UbeCity/scripts.pory"
	releaseall
	return


UbeCity_EventScript_TiksiNpc1_Text_0:
# 31 "data/maps/UbeCity/scripts.pory"
	.string "Silph Co.'s Tiksi office! Two whole\n"
	.string "floors, and I've never seen a customer\l"
	.string "come out, Outsider.$"

UbeCity_EventScript_TiksiNpc2_Text_0:
# 35 "data/maps/UbeCity/scripts.pory"
	.string "Ube's the only city in Tiksi. Which is why\n"
	.string "it's the only place with a decent cup of\l"
	.string "tea. Have one before you go, Outsider.$"

UbeCity_EventScript_TiksiNpc3_Text_0:
# 39 "data/maps/UbeCity/scripts.pory"
	.string "The guardians keep watch at the old\n"
	.string "shrines. If they're standing at the\l"
	.string "doors, Outsider, something's very wrong.$"

UbeCity_EventScript_TiksiNpc4_Text_0:
# 43 "data/maps/UbeCity/scripts.pory"
	.string "Hi, Outsider! My dad says Tosa people\n"
	.string "think we're backward. We've got a\l"
	.string "fountain! Have they got a fountain?$"

UbeCity_EventScript_SilphRep_Text_0:
# 48 "data/maps/UbeCity/scripts.pory"
	.string "Have you thought about a better Poké\n"
	.string "Ball, Outsider? I'm supposed to ask\l"
	.string "everybody. You're everybody so far\l"
	.string "today.$"

UbeCity_EventScript_Tenant_Text_0:
# 52 "data/maps/UbeCity/scripts.pory"
	.string "Nine families in the flats, and one tap.\n"
	.string "You learn to be polite, Outsider.$"

UbeCity_EventScript_Neighbour_Text_0:
# 56 "data/maps/UbeCity/scripts.pory"
	.string "Route 407 is all cliffs, Outsider. My\n"
	.string "knees know every step of it.$"

UbeCity_EventScript_Flats_Text_0:
# 60 "data/maps/UbeCity/scripts.pory"
	.string "UBE FLATS\n"
	.string "No hawkers. No Outsiders after dark.\p"
	.string "Somebody has crossed out the second\n"
	.string "line.$"

UbeCity_EventScript_Shop_Text_0:
# 64 "data/maps/UbeCity/scripts.pory"
	.string "The awning shop. The shelves are bare\n"
	.string "until the next cart, but there's tea at\l"
	.string "the stall outside.$"

UbeCity_EventScript_Tea_Text_0:
# 71 "data/maps/UbeCity/scripts.pory"
	.string "Tea, Outsider? Hot tea for a hot day. It\n"
	.string "works, don't ask me how.$"

UbeCity_EventScript_Tea_Text_1:
# 74 "data/maps/UbeCity/scripts.pory"
	.string "Sit in the shade and drink it slowly.$"
