# 1 "data/maps/FurongVillage/scripts.pory"

# 2 "data/maps/FurongVillage/scripts.pory"
FurongVillage_MapScripts::
# 3 "data/maps/FurongVillage/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FurongVillage_OnTransition
# 4 "data/maps/FurongVillage/scripts.pory"
	.byte 0
# 5 "data/maps/FurongVillage/scripts.pory"

# 6 "data/maps/FurongVillage/scripts.pory"
FurongVillage_OnTransition:
# 7 "data/maps/FurongVillage/scripts.pory"
	setflag FLAG_VISITED_FURONG_VILLAGE
# 8 "data/maps/FurongVillage/scripts.pory"
	end
# 9 "data/maps/FurongVillage/scripts.pory"

# 10 "data/maps/FurongVillage/scripts.pory"
FurongVillage_EventScript_Sign0::
# 11 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_Text_Sign0, MSGBOX_SIGN
# 12 "data/maps/FurongVillage/scripts.pory"
	end
# 13 "data/maps/FurongVillage/scripts.pory"

# 14 "data/maps/FurongVillage/scripts.pory"
FurongVillage_Text_Sign0:
# 15 "data/maps/FurongVillage/scripts.pory"
	.string "FURONG VILLAGE\n"
# 16 "data/maps/FurongVillage/scripts.pory"
	.string "A fishing village on TIKSI's shore.$"

FurongVillage_EventScript_TiksiNpc1::
# 23 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_TiksiNpc1_Text_0, MSGBOX_NPC
	return


FurongVillage_EventScript_TiksiNpc2::
# 27 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_TiksiNpc2_Text_0, MSGBOX_NPC
	return


FurongVillage_EventScript_TiksiNpc3::
# 31 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_TiksiNpc3_Text_0, MSGBOX_NPC
	return


FurongVillage_EventScript_Stern::
# 38 "data/maps/FurongVillage/scripts.pory"
	lock
# 39 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 40 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_0, MSGBOX_YESNO
# 41 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FurongVillage_EventScript_Stern_2
# 46 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_2
# 47 "data/maps/FurongVillage/scripts.pory"
	closemessage
# 48 "data/maps/FurongVillage/scripts.pory"
	playse SE_SHIP
# 49 "data/maps/FurongVillage/scripts.pory"
	fadescreen FADE_TO_BLACK
# 50 "data/maps/FurongVillage/scripts.pory"
	delay 60
# 51 "data/maps/FurongVillage/scripts.pory"
	warpsilent MAP_WAVEBREAK_TOWN, 5, 29
# 52 "data/maps/FurongVillage/scripts.pory"
	waitstate
# 53 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_Stern_2:
# 42 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_1
# 43 "data/maps/FurongVillage/scripts.pory"
	release
	end


FurongVillage_EventScript_Nets::
# 57 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Nets_Text_0, MSGBOX_NPC
	return


FurongVillage_EventScript_Lookout::
# 61 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Lookout_Text_0, MSGBOX_NPC
	return


# 67 "data/maps/FurongVillage/scripts.pory"

# 68 "data/maps/FurongVillage/scripts.pory"
@ Called like Common_EventScript_PkmnCenterNurse (VAR_0x800B holds the nurse); only the greeting is Tiksi's own.
# 69 "data/maps/FurongVillage/scripts.pory"
Tiksi_EventScript_PkmnCenterNurse::
# 70 "data/maps/FurongVillage/scripts.pory"
	lock
# 71 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 72 "data/maps/FurongVillage/scripts.pory"
	setvar VAR_0x8004, 0
# 73 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_Text_NurseWelcome, MSGBOX_YESNO
# 74 "data/maps/FurongVillage/scripts.pory"
	goto_if_eq VAR_RESULT, YES, EventScript_PkmnCenterNurse_HealPkmn
# 75 "data/maps/FurongVillage/scripts.pory"
	message Tiksi_Text_NurseGoodbye
# 76 "data/maps/FurongVillage/scripts.pory"
	return
# 77 "data/maps/FurongVillage/scripts.pory"

# 78 "data/maps/FurongVillage/scripts.pory"
Tiksi_EventScript_MartClerk::
# 79 "data/maps/FurongVillage/scripts.pory"
	lock
# 80 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 81 "data/maps/FurongVillage/scripts.pory"
	message Tiksi_Text_ClerkWelcome
# 82 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 83 "data/maps/FurongVillage/scripts.pory"
	pokemart Pokemart_DefaultItemList
# 84 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_Text_ClerkGoodbye, MSGBOX_DEFAULT
# 85 "data/maps/FurongVillage/scripts.pory"
	release
# 86 "data/maps/FurongVillage/scripts.pory"
	end
# 87 "data/maps/FurongVillage/scripts.pory"

# 88 "data/maps/FurongVillage/scripts.pory"
Tiksi_EventScript_Cafe::
# 89 "data/maps/FurongVillage/scripts.pory"
	lock
# 90 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 91 "data/maps/FurongVillage/scripts.pory"
	message Tiksi_Text_CafeWelcome
# 92 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 93 "data/maps/FurongVillage/scripts.pory"
	pokemart Common_Pokemart_OrchidCafe
# 94 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_Text_CafeGoodbye, MSGBOX_DEFAULT
# 95 "data/maps/FurongVillage/scripts.pory"
	release
# 96 "data/maps/FurongVillage/scripts.pory"
	end

Tiksi_EventScript_GatewayAttendant::
# 100 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_EventScript_GatewayAttendant_Text_0, MSGBOX_NPC
	return


FurongVillage_EventScript_TiksiNpc1_Text_0:
# 23 "data/maps/FurongVillage/scripts.pory"
	.string "A boat from Tosa? We don't get many of\n"
	.string "those, Outsider. Not legal ones, anyhow.$"

FurongVillage_EventScript_TiksiNpc2_Text_0:
# 27 "data/maps/FurongVillage/scripts.pory"
	.string "Tiksi is a hard land. The sea feeds us\n"
	.string "and the mountain watches over us.\l"
	.string "You'll learn that, Outsider.$"

FurongVillage_EventScript_TiksiNpc3_Text_0:
# 31 "data/maps/FurongVillage/scripts.pory"
	.string "Are you the Outsider? Grandpa says\n"
	.string "Tosa people are soft. You look all right\l"
	.string "to me.$"

FurongVillage_EventScript_Stern_Text_0:
# 40 "data/maps/FurongVillage/scripts.pory"
	.string "I'll keep the ship ready, {PLAYER}. Do\n"
	.string "you want to sail back to Wavebreak\l"
	.string "Town?$"

FurongVillage_EventScript_Stern_Text_1:
# 42 "data/maps/FurongVillage/scripts.pory"
	.string "Ask in the villages, then follow the\n"
	.string "roads. Somebody will have seen Team\l"
	.string "Torrent.$"

FurongVillage_EventScript_Stern_Text_2:
# 46 "data/maps/FurongVillage/scripts.pory"
	.string "Back to Tosa it is.$"

FurongVillage_EventScript_Nets_Text_0:
# 57 "data/maps/FurongVillage/scripts.pory"
	.string "I mend the nets, the rocks tear them,\n"
	.string "and I mend them again. That's Tiksi,\l"
	.string "Outsider.$"

FurongVillage_EventScript_Lookout_Text_0:
# 61 "data/maps/FurongVillage/scripts.pory"
	.string "I count the boats, Outsider. Nine went\n"
	.string "out this morning. Last night I counted\l"
	.string "ten come in.$"

Tiksi_EventScript_GatewayAttendant_Text_0:
# 100 "data/maps/FurongVillage/scripts.pory"
	.string "The gate's open to everyone, Outsider.\n"
	.string "Watch your footing out there.$"

Tiksi_Text_NurseWelcome::
# 103 "data/maps/FurongVillage/scripts.pory"
	.string "Welcome to the Pokémon Center,\n"
	.string "Outsider. It's a hard road to get here.\p"
	.string "Shall we rest your Pokémon?$"

Tiksi_Text_NurseGoodbye::
# 104 "data/maps/FurongVillage/scripts.pory"
	.string "Go safely, Outsider.$"

Tiksi_Text_ClerkWelcome::
# 105 "data/maps/FurongVillage/scripts.pory"
	.string "Come in out of the sand, Outsider. What\n"
	.string "do you need?$"

Tiksi_Text_ClerkGoodbye::
# 106 "data/maps/FurongVillage/scripts.pory"
	.string "Safe roads, Outsider.$"

Tiksi_Text_CafeWelcome::
# 107 "data/maps/FurongVillage/scripts.pory"
	.string "Kopi, bao, kaya toast! It'll get the dust\n"
	.string "out of your throat, Outsider.$"

Tiksi_Text_CafeGoodbye::
# 108 "data/maps/FurongVillage/scripts.pory"
	.string "Come back while it's hot!$"
