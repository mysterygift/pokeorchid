# 1 "data/maps/UbeCity/scripts.pory"

# 2 "data/maps/UbeCity/scripts.pory"
UbeCity_MapScripts::
# 3 "data/maps/UbeCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, UbeCity_OnTransition
# 4 "data/maps/UbeCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, UbeCity_OnFrame
# 5 "data/maps/UbeCity/scripts.pory"
	.byte 0
# 6 "data/maps/UbeCity/scripts.pory"

# 7 "data/maps/UbeCity/scripts.pory"
UbeCity_OnTransition:
# 8 "data/maps/UbeCity/scripts.pory"
	setflag FLAG_VISITED_UBE_CITY
# 9 "data/maps/UbeCity/scripts.pory"
	call UbeCity_EventScript_ArmHaruCall
# 10 "data/maps/UbeCity/scripts.pory"
	end
# 11 "data/maps/UbeCity/scripts.pory"

# 12 "data/maps/UbeCity/scripts.pory"
@ G10: Haru rings the first time the player is out in the street after the impostor has gone out of the window (story_plan.md, Haru).
# 13 "data/maps/UbeCity/scripts.pory"
UbeCity_OnFrame:
# 14 "data/maps/UbeCity/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, UbeCity_EventScript_HaruCall
# 15 "data/maps/UbeCity/scripts.pory"
	.2byte 0
# 16 "data/maps/UbeCity/scripts.pory"

# 17 "data/maps/UbeCity/scripts.pory"
UbeCity_EventScript_Sign0::
# 18 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_Text_Sign0, MSGBOX_SIGN
# 19 "data/maps/UbeCity/scripts.pory"
	end
# 20 "data/maps/UbeCity/scripts.pory"

# 21 "data/maps/UbeCity/scripts.pory"
UbeCity_EventScript_Sign1::
# 22 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_Text_Sign1, MSGBOX_SIGN
# 23 "data/maps/UbeCity/scripts.pory"
	end
# 24 "data/maps/UbeCity/scripts.pory"

# 25 "data/maps/UbeCity/scripts.pory"
UbeCity_Text_Sign0:
# 26 "data/maps/UbeCity/scripts.pory"
	.string "UBE CITY\n"
# 27 "data/maps/UbeCity/scripts.pory"
	.string "TIKSI's only city.$"
# 28 "data/maps/UbeCity/scripts.pory"

# 29 "data/maps/UbeCity/scripts.pory"
UbeCity_Text_Sign1:
# 30 "data/maps/UbeCity/scripts.pory"
	.string "SILPH CO. TIKSI SALES OFFICE\n"
# 31 "data/maps/UbeCity/scripts.pory"
	.string "Please come in.$"

UbeCity_EventScript_TiksiNpc1::
# 38 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc1_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_TiksiNpc2::
# 42 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc2_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_TiksiNpc3::
# 46 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc3_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_TiksiNpc4::
# 50 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_TiksiNpc4_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_SilphRep::
# 55 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_SilphRep_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_Tenant::
# 59 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Tenant_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_Neighbour::
# 63 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Neighbour_Text_0, MSGBOX_NPC
	return


UbeCity_EventScript_Flats::
# 67 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Flats_Text_0, MSGBOX_SIGN
	return


UbeCity_EventScript_Shop::
# 71 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Shop_Text_0, MSGBOX_SIGN
	return


UbeCity_EventScript_Tea::
# 76 "data/maps/UbeCity/scripts.pory"
	lock
# 77 "data/maps/UbeCity/scripts.pory"
	faceplayer
# 78 "data/maps/UbeCity/scripts.pory"
	message UbeCity_EventScript_Tea_Text_0
# 79 "data/maps/UbeCity/scripts.pory"
	waitmessage
# 80 "data/maps/UbeCity/scripts.pory"
	pokemart Common_Pokemart_OrchidCafe
# 81 "data/maps/UbeCity/scripts.pory"
	msgbox UbeCity_EventScript_Tea_Text_1
# 82 "data/maps/UbeCity/scripts.pory"
	release
	return


UbeCity_EventScript_ToLakeRasa::
# 87 "data/maps/UbeCity/scripts.pory"
	lockall
# 88 "data/maps/UbeCity/scripts.pory"
	warp MAP_LAKE_RASA, 38, 19
# 89 "data/maps/UbeCity/scripts.pory"
	waitstate
# 90 "data/maps/UbeCity/scripts.pory"
	releaseall
	return


UbeCity_EventScript_ArmHaruCall::
# 94 "data/maps/UbeCity/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_IMPOSTOR_FLED, UbeCity_EventScript_ArmHaruCall_2
	return

UbeCity_EventScript_ArmHaruCall_1:
# 95 "data/maps/UbeCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

UbeCity_EventScript_ArmHaruCall_2:
# 94 "data/maps/UbeCity/scripts.pory"
	goto_if_unset FLAG_TIKSI_HARU_CALLED, UbeCity_EventScript_ArmHaruCall_1
	return


UbeCity_EventScript_HaruCall::
# 100 "data/maps/UbeCity/scripts.pory"
	lockall
# 101 "data/maps/UbeCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 102 "data/maps/UbeCity/scripts.pory"
	setflag FLAG_TIKSI_HARU_CALLED
# 103 "data/maps/UbeCity/scripts.pory"
	playse SE_POKENAV_CALL
# 104 "data/maps/UbeCity/scripts.pory"
	waitse
# 105 "data/maps/UbeCity/scripts.pory"
	pokenavcall UbeCity_EventScript_HaruCall_Text_0
# 106 "data/maps/UbeCity/scripts.pory"
	waitmessage
# 107 "data/maps/UbeCity/scripts.pory"
	closemessage
# 108 "data/maps/UbeCity/scripts.pory"
	releaseall
	return


UbeCity_EventScript_TiksiNpc1_Text_0:
# 38 "data/maps/UbeCity/scripts.pory"
	.string "Silph Co.'s Tiksi office! Two whole\n"
	.string "floors, and I've never seen a customer\l"
	.string "come out, Outsider.$"

UbeCity_EventScript_TiksiNpc2_Text_0:
# 42 "data/maps/UbeCity/scripts.pory"
	.string "Ube's the only city in Tiksi. Which is why\n"
	.string "it's the only place with a decent cup of\l"
	.string "tea. Have one before you go, Outsider.$"

UbeCity_EventScript_TiksiNpc3_Text_0:
# 46 "data/maps/UbeCity/scripts.pory"
	.string "The guardians keep watch at the old\n"
	.string "shrines. If they're standing at the\l"
	.string "doors, Outsider, something's very wrong.$"

UbeCity_EventScript_TiksiNpc4_Text_0:
# 50 "data/maps/UbeCity/scripts.pory"
	.string "Hi, Outsider! My dad says Tosa people\n"
	.string "think we're backward. We've got a\l"
	.string "fountain! Have they got a fountain?$"

UbeCity_EventScript_SilphRep_Text_0:
# 55 "data/maps/UbeCity/scripts.pory"
	.string "Have you thought about a better Poké\n"
	.string "Ball, Outsider? I'm supposed to ask\l"
	.string "everybody. You're everybody so far\l"
	.string "today.$"

UbeCity_EventScript_Tenant_Text_0:
# 59 "data/maps/UbeCity/scripts.pory"
	.string "Nine families in the flats, and one tap.\n"
	.string "You learn to be polite, Outsider.$"

UbeCity_EventScript_Neighbour_Text_0:
# 63 "data/maps/UbeCity/scripts.pory"
	.string "Route 407 is all cliffs, Outsider. My\n"
	.string "knees know every step of it.$"

UbeCity_EventScript_Flats_Text_0:
# 67 "data/maps/UbeCity/scripts.pory"
	.string "UBE FLATS\n"
	.string "No hawkers. No Outsiders after dark.\p"
	.string "Somebody has crossed out the second\n"
	.string "line.$"

UbeCity_EventScript_Shop_Text_0:
# 71 "data/maps/UbeCity/scripts.pory"
	.string "The awning shop. The shelves are bare\n"
	.string "until the next cart, but there's tea at\l"
	.string "the stall outside.$"

UbeCity_EventScript_Tea_Text_0:
# 78 "data/maps/UbeCity/scripts.pory"
	.string "Tea, Outsider? Hot tea for a hot day. It\n"
	.string "works, don't ask me how.$"

UbeCity_EventScript_Tea_Text_1:
# 81 "data/maps/UbeCity/scripts.pory"
	.string "Sit in the shade and drink it slowly.$"

UbeCity_EventScript_HaruCall_Text_0:
# 105 "data/maps/UbeCity/scripts.pory"
	.string "Haru: {PLAYER}? It's Haru! Are you\n"
	.string "still in Tiksi? Good. Listen.\p"
	.string "Haru: Silph's name keeps coming up in\n"
	.string "Tosa. Orders for cable, and for some\l"
	.string "machine of theirs, signed by their\l"
	.string "President and shipped north on\l"
	.string "Torrent's boats.\p"
	.string "Haru: And now Silph's own people say\n"
	.string "their President went out of a window?\l"
	.string "Right. That's it. I'm coming over on the\l"
	.string "next boat.\p"
	.string "Haru: Meet me at Drake Base Camp!$"
