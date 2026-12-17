# 1 "data/maps/FurongVillage/scripts.pory"

# 2 "data/maps/FurongVillage/scripts.pory"
FurongVillage_MapScripts::
# 3 "data/maps/FurongVillage/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FurongVillage_OnLoad
# 4 "data/maps/FurongVillage/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FurongVillage_OnTransition
# 5 "data/maps/FurongVillage/scripts.pory"
	.byte 0
# 6 "data/maps/FurongVillage/scripts.pory"

# 7 "data/maps/FurongVillage/scripts.pory"
FurongVillage_OnLoad:
# 8 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_PlaceThorns
# 9 "data/maps/FurongVillage/scripts.pory"
	end
# 10 "data/maps/FurongVillage/scripts.pory"

# 11 "data/maps/FurongVillage/scripts.pory"
FurongVillage_OnTransition:
# 12 "data/maps/FurongVillage/scripts.pory"
	setflag FLAG_VISITED_FURONG_VILLAGE
# 13 "data/maps/FurongVillage/scripts.pory"
	call FurongVillage_EventScript_SetTideSeller
# 14 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_PlaceVillage
# 15 "data/maps/FurongVillage/scripts.pory"
	end
# 16 "data/maps/FurongVillage/scripts.pory"

# 17 "data/maps/FurongVillage/scripts.pory"
FurongVillage_EventScript_Sign0::
# 18 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_Text_Sign0, MSGBOX_SIGN
# 19 "data/maps/FurongVillage/scripts.pory"
	end
# 20 "data/maps/FurongVillage/scripts.pory"

# 21 "data/maps/FurongVillage/scripts.pory"
FurongVillage_Text_Sign0:
# 22 "data/maps/FurongVillage/scripts.pory"
	.string "FURONG VILLAGE\n"
# 23 "data/maps/FurongVillage/scripts.pory"
	.string "A fishing village on TIKSI's shore.$"

FurongVillage_EventScript_TiksiNpc1::
# 30 "data/maps/FurongVillage/scripts.pory"
	lock
# 31 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 32 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 33 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq FurongVillage_EventScript_TiksiNpc1_2
FurongVillage_EventScript_TiksiNpc1_1:
# 36 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq FurongVillage_EventScript_TiksiNpc1_5
FurongVillage_EventScript_TiksiNpc1_4:
# 39 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_TiksiNpc1_Text_0
# 40 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_TiksiNpc1_2:
# 34 "data/maps/FurongVillage/scripts.pory"
	goto ChoiTiksi_EventScript_Npc1Awake
	goto FurongVillage_EventScript_TiksiNpc1_1

FurongVillage_EventScript_TiksiNpc1_5:
# 37 "data/maps/FurongVillage/scripts.pory"
	goto ChoiTiksi_EventScript_Npc1Slept
	goto FurongVillage_EventScript_TiksiNpc1_4


FurongVillage_EventScript_TiksiNpc2::
# 44 "data/maps/FurongVillage/scripts.pory"
	lock
# 45 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 46 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 47 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq FurongVillage_EventScript_TiksiNpc2_2
FurongVillage_EventScript_TiksiNpc2_1:
# 50 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq FurongVillage_EventScript_TiksiNpc2_5
FurongVillage_EventScript_TiksiNpc2_4:
# 53 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_TiksiNpc2_Text_0
# 54 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_TiksiNpc2_2:
# 48 "data/maps/FurongVillage/scripts.pory"
	goto ChoiTiksi_EventScript_Npc2Awake
	goto FurongVillage_EventScript_TiksiNpc2_1

FurongVillage_EventScript_TiksiNpc2_5:
# 51 "data/maps/FurongVillage/scripts.pory"
	goto ChoiTiksi_EventScript_Npc2Slept
	goto FurongVillage_EventScript_TiksiNpc2_4


FurongVillage_EventScript_TiksiNpc3::
# 58 "data/maps/FurongVillage/scripts.pory"
	lock
# 59 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 60 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 61 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq FurongVillage_EventScript_TiksiNpc3_2
FurongVillage_EventScript_TiksiNpc3_1:
# 64 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_TiksiNpc3_Text_0
# 65 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_TiksiNpc3_2:
# 62 "data/maps/FurongVillage/scripts.pory"
	goto ChoiTiksi_EventScript_Npc3Slept
	goto FurongVillage_EventScript_TiksiNpc3_1


FurongVillage_EventScript_Stern::
# 72 "data/maps/FurongVillage/scripts.pory"
	lock
# 73 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 74 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 75 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq FurongVillage_EventScript_Stern_2
FurongVillage_EventScript_Stern_1:
# 78 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_NightmareAgain
# 79 "data/maps/FurongVillage/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, FurongVillage_EventScript_Stern_5
# 82 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_1, MSGBOX_YESNO
FurongVillage_EventScript_Stern_4:
# 84 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FurongVillage_EventScript_Stern_9
# 93 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_4
# 94 "data/maps/FurongVillage/scripts.pory"
	closemessage
# 95 "data/maps/FurongVillage/scripts.pory"
	playse SE_SHIP
# 96 "data/maps/FurongVillage/scripts.pory"
	fadescreen FADE_TO_BLACK
# 97 "data/maps/FurongVillage/scripts.pory"
	delay 60
# 98 "data/maps/FurongVillage/scripts.pory"
	warpsilent MAP_WAVEBREAK_TOWN, 5, 29
# 99 "data/maps/FurongVillage/scripts.pory"
	waitstate
# 100 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_Stern_2:
# 76 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_SternHint
	goto FurongVillage_EventScript_Stern_1

FurongVillage_EventScript_Stern_5:
# 80 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_0, MSGBOX_YESNO
	goto FurongVillage_EventScript_Stern_4

FurongVillage_EventScript_Stern_9:
# 85 "data/maps/FurongVillage/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, FurongVillage_EventScript_Stern_12
# 88 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_3
FurongVillage_EventScript_Stern_11:
# 90 "data/maps/FurongVillage/scripts.pory"
	release
	end

FurongVillage_EventScript_Stern_12:
# 86 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Stern_Text_2
	goto FurongVillage_EventScript_Stern_11


FurongVillage_EventScript_Nets::
# 104 "data/maps/FurongVillage/scripts.pory"
	lock
# 105 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 106 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 107 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq FurongVillage_EventScript_Nets_2
FurongVillage_EventScript_Nets_1:
# 110 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Nets_Text_0
# 111 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_Nets_2:
# 108 "data/maps/FurongVillage/scripts.pory"
	goto ChoiTiksi_EventScript_NetsAwake
	goto FurongVillage_EventScript_Nets_1


FurongVillage_EventScript_Lookout::
# 115 "data/maps/FurongVillage/scripts.pory"
	lock
# 116 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 117 "data/maps/FurongVillage/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 118 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq FurongVillage_EventScript_Lookout_2
FurongVillage_EventScript_Lookout_1:
# 121 "data/maps/FurongVillage/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, FurongVillage_EventScript_Lookout_5
# 124 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Lookout_Text_1
FurongVillage_EventScript_Lookout_4:
# 126 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_Lookout_2:
# 119 "data/maps/FurongVillage/scripts.pory"
	goto ChoiTiksi_EventScript_LookoutAwake
	goto FurongVillage_EventScript_Lookout_1

FurongVillage_EventScript_Lookout_5:
# 122 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_Lookout_Text_0
	goto FurongVillage_EventScript_Lookout_4


FurongVillage_EventScript_SetTideSeller::
# 131 "data/maps/FurongVillage/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, FurongVillage_EventScript_SetTideSeller_2
FurongVillage_EventScript_SetTideSeller_1:
	return

FurongVillage_EventScript_SetTideSeller_2:
# 132 "data/maps/FurongVillage/scripts.pory"
	setflag FLAG_TEMP_11
	goto FurongVillage_EventScript_SetTideSeller_1


FurongVillage_EventScript_TideSeller::
# 138 "data/maps/FurongVillage/scripts.pory"
	lock
# 139 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 140 "data/maps/FurongVillage/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 141 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, WEEKDAY_SUN
	goto_if_eq FurongVillage_EventScript_TideSeller_2
# 141 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, WEEKDAY_THU
	goto_if_eq FurongVillage_EventScript_TideSeller_2
# 145 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, WEEKDAY_MON
	goto_if_eq FurongVillage_EventScript_TideSeller_3
# 145 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, WEEKDAY_FRI
	goto_if_eq FurongVillage_EventScript_TideSeller_3
# 149 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, WEEKDAY_TUE
	goto_if_eq FurongVillage_EventScript_TideSeller_4
# 149 "data/maps/FurongVillage/scripts.pory"
	compare VAR_RESULT, WEEKDAY_SAT
	goto_if_eq FurongVillage_EventScript_TideSeller_4
# 154 "data/maps/FurongVillage/scripts.pory"
	message FurongVillage_EventScript_TideSeller_Text_3
# 155 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 156 "data/maps/FurongVillage/scripts.pory"
	pokemart FurongVillage_Mart_TideStones
FurongVillage_EventScript_TideSeller_1:
# 158 "data/maps/FurongVillage/scripts.pory"
	msgbox FurongVillage_EventScript_TideSeller_Text_4
# 159 "data/maps/FurongVillage/scripts.pory"
	release
	return

FurongVillage_EventScript_TideSeller_2:
# 142 "data/maps/FurongVillage/scripts.pory"
	message FurongVillage_EventScript_TideSeller_Text_0
# 143 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 144 "data/maps/FurongVillage/scripts.pory"
	pokemart FurongVillage_Mart_TideNets
	goto FurongVillage_EventScript_TideSeller_1

FurongVillage_EventScript_TideSeller_3:
# 146 "data/maps/FurongVillage/scripts.pory"
	message FurongVillage_EventScript_TideSeller_Text_1
# 147 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 148 "data/maps/FurongVillage/scripts.pory"
	pokemart FurongVillage_Mart_TideScales
	goto FurongVillage_EventScript_TideSeller_1

FurongVillage_EventScript_TideSeller_4:
# 150 "data/maps/FurongVillage/scripts.pory"
	message FurongVillage_EventScript_TideSeller_Text_2
# 151 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 152 "data/maps/FurongVillage/scripts.pory"
	pokemart FurongVillage_Mart_TideShells
	goto FurongVillage_EventScript_TideSeller_1


	.align 2
# 162 "data/maps/FurongVillage/scripts.pory"
FurongVillage_Mart_TideNets:
# 163 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_NET_BALL
# 164 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_DIVE_BALL
# 165 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_DUSK_BALL
# 166 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_FRESH_WATER
# 167 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_NONE

	.align 2
# 170 "data/maps/FurongVillage/scripts.pory"
FurongVillage_Mart_TideScales:
# 171 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_DEEP_SEA_TOOTH
# 172 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_DEEP_SEA_SCALE
# 173 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_DRAGON_SCALE
# 174 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_PRISM_SCALE
# 175 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_KINGS_ROCK
	.2byte ITEM_NONE

	.align 2
# 178 "data/maps/FurongVillage/scripts.pory"
FurongVillage_Mart_TideShells:
# 179 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_SHELL_BELL
# 180 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_SEA_INCENSE
# 181 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_WAVE_INCENSE
# 182 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_MYSTIC_WATER
# 183 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_DAMP_ROCK
	.2byte ITEM_NONE

	.align 2
# 186 "data/maps/FurongVillage/scripts.pory"
FurongVillage_Mart_TideStones:
# 187 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_WATER_STONE
# 188 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_MOON_STONE
# 189 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_BLACK_AUGURITE
# 190 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_PEAT_BLOCK
# 191 "data/maps/FurongVillage/scripts.pory"
	.2byte ITEM_LINKING_CORD
	.2byte ITEM_NONE

# 197 "data/maps/FurongVillage/scripts.pory"

# 198 "data/maps/FurongVillage/scripts.pory"
@ Called like Common_EventScript_PkmnCenterNurse (VAR_0x800B holds the nurse); only the greeting is Tiksi's own.
# 199 "data/maps/FurongVillage/scripts.pory"
Tiksi_EventScript_PkmnCenterNurse::
# 200 "data/maps/FurongVillage/scripts.pory"
	lock
# 201 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 202 "data/maps/FurongVillage/scripts.pory"
	setvar VAR_0x8004, 0
# 203 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_Text_NurseWelcome, MSGBOX_YESNO
# 204 "data/maps/FurongVillage/scripts.pory"
	goto_if_eq VAR_RESULT, YES, EventScript_PkmnCenterNurse_HealPkmn
# 205 "data/maps/FurongVillage/scripts.pory"
	message Tiksi_Text_NurseGoodbye
# 206 "data/maps/FurongVillage/scripts.pory"
	return
# 207 "data/maps/FurongVillage/scripts.pory"

# 208 "data/maps/FurongVillage/scripts.pory"
Tiksi_EventScript_MartClerk::
# 209 "data/maps/FurongVillage/scripts.pory"
	lock
# 210 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 211 "data/maps/FurongVillage/scripts.pory"
	message Tiksi_Text_ClerkWelcome
# 212 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 213 "data/maps/FurongVillage/scripts.pory"
	pokemart Pokemart_DefaultItemList
# 214 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_Text_ClerkGoodbye, MSGBOX_DEFAULT
# 215 "data/maps/FurongVillage/scripts.pory"
	release
# 216 "data/maps/FurongVillage/scripts.pory"
	end
# 217 "data/maps/FurongVillage/scripts.pory"

# 218 "data/maps/FurongVillage/scripts.pory"
Tiksi_EventScript_Cafe::
# 219 "data/maps/FurongVillage/scripts.pory"
	lock
# 220 "data/maps/FurongVillage/scripts.pory"
	faceplayer
# 221 "data/maps/FurongVillage/scripts.pory"
	message Tiksi_Text_CafeWelcome
# 222 "data/maps/FurongVillage/scripts.pory"
	waitmessage
# 223 "data/maps/FurongVillage/scripts.pory"
	pokemart Common_Pokemart_OrchidCafe
# 224 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_Text_CafeGoodbye, MSGBOX_DEFAULT
# 225 "data/maps/FurongVillage/scripts.pory"
	release
# 226 "data/maps/FurongVillage/scripts.pory"
	end

Tiksi_EventScript_GatewayAttendant::
# 230 "data/maps/FurongVillage/scripts.pory"
	msgbox Tiksi_EventScript_GatewayAttendant_Text_0, MSGBOX_NPC
	return


FurongVillage_EventScript_TiksiNpc1_Text_0:
# 39 "data/maps/FurongVillage/scripts.pory"
	.string "A boat from Tosa? We don't get many of\n"
	.string "those, Outsider. Not legal ones, anyhow.$"

FurongVillage_EventScript_TiksiNpc2_Text_0:
# 53 "data/maps/FurongVillage/scripts.pory"
	.string "Tiksi is a hard land. The sea feeds us\n"
	.string "and the mountain watches over us.\l"
	.string "You'll learn that, Outsider.$"

FurongVillage_EventScript_TiksiNpc3_Text_0:
# 64 "data/maps/FurongVillage/scripts.pory"
	.string "Are you the Outsider? Grandpa says\n"
	.string "Tosa people are soft. You look all right\l"
	.string "to me.$"

FurongVillage_EventScript_Stern_Text_0:
# 80 "data/maps/FurongVillage/scripts.pory"
	.string "They brought Matt down in the rain. The\n"
	.string "officers borrowed my second-best\l"
	.string "tarpaulin.\p"
	.string "You did that, {PLAYER}. Sail back to\n"
	.string "Wavebreak Town?$"

FurongVillage_EventScript_Stern_Text_1:
# 82 "data/maps/FurongVillage/scripts.pory"
	.string "I'll keep the ship ready, {PLAYER}. Do\n"
	.string "you want to sail back to Wavebreak\l"
	.string "Town?$"

FurongVillage_EventScript_Stern_Text_2:
# 86 "data/maps/FurongVillage/scripts.pory"
	.string "No hurry. It's the first time I've tied\n"
	.string "up in daylight here. I'm enjoying it.$"

FurongVillage_EventScript_Stern_Text_3:
# 88 "data/maps/FurongVillage/scripts.pory"
	.string "Ask in the villages, then follow the\n"
	.string "roads. Somebody will have seen Team\l"
	.string "Torrent.$"

FurongVillage_EventScript_Stern_Text_4:
# 93 "data/maps/FurongVillage/scripts.pory"
	.string "Back to Tosa it is.$"

FurongVillage_EventScript_Nets_Text_0:
# 110 "data/maps/FurongVillage/scripts.pory"
	.string "I mend the nets, the rocks tear them,\n"
	.string "and I mend them again. That's Tiksi,\l"
	.string "Outsider.$"

FurongVillage_EventScript_Lookout_Text_0:
# 122 "data/maps/FurongVillage/scripts.pory"
	.string "And a door's come open in the hill,\n"
	.string "Outsider, just west of here. The old\l"
	.string "tunnels. They go to Ube, and the Base\l"
	.string "Camp, and all the way to Tanglyn. My\l"
	.string "father used to say so. We used to laugh\l"
	.string "at him.$"

FurongVillage_EventScript_Lookout_Text_1:
# 124 "data/maps/FurongVillage/scripts.pory"
	.string "I count the boats, Outsider. Nine went\n"
	.string "out this morning. Last night I counted\l"
	.string "ten come in.$"

FurongVillage_EventScript_TideSeller_Text_0:
# 142 "data/maps/FurongVillage/scripts.pory"
	.string "Nets, floats, a crate of balls that came\n"
	.string "off somebody's deck. None of it's wet\l"
	.string "now.$"

FurongVillage_EventScript_TideSeller_Text_1:
# 146 "data/maps/FurongVillage/scripts.pory"
	.string "The nets came up full of teeth,\n"
	.string "Outsider. And scales. Not all off the\l"
	.string "same thing.$"

FurongVillage_EventScript_TideSeller_Text_2:
# 150 "data/maps/FurongVillage/scripts.pory"
	.string "Shells today. Hold one to your ear. No,\n"
	.string "the other one's broken.$"

FurongVillage_EventScript_TideSeller_Text_3:
# 154 "data/maps/FurongVillage/scripts.pory"
	.string "The tide moved some rocks in the night.\n"
	.string "Look what was under them.$"

FurongVillage_EventScript_TideSeller_Text_4:
# 158 "data/maps/FurongVillage/scripts.pory"
	.string "It'll be something else tomorrow. It\n"
	.string "always is.$"

Tiksi_EventScript_GatewayAttendant_Text_0:
# 230 "data/maps/FurongVillage/scripts.pory"
	.string "The gate's open to everyone, Outsider.\n"
	.string "Watch your footing out there.$"

Tiksi_Text_NurseWelcome::
# 233 "data/maps/FurongVillage/scripts.pory"
	.string "Welcome to the Pokémon Center,\n"
	.string "Outsider. It's a hard road to get here.\p"
	.string "Shall we rest your Pokémon?$"

Tiksi_Text_NurseGoodbye::
# 234 "data/maps/FurongVillage/scripts.pory"
	.string "Go safely, Outsider.$"

Tiksi_Text_ClerkWelcome::
# 235 "data/maps/FurongVillage/scripts.pory"
	.string "Come in out of the sand, Outsider. What\n"
	.string "do you need?$"

Tiksi_Text_ClerkGoodbye::
# 236 "data/maps/FurongVillage/scripts.pory"
	.string "Safe roads, Outsider.$"

Tiksi_Text_CafeWelcome::
# 237 "data/maps/FurongVillage/scripts.pory"
	.string "Kopi, bao, kaya toast! It'll get the dust\n"
	.string "out of your throat, Outsider.$"

Tiksi_Text_CafeGoodbye::
# 238 "data/maps/FurongVillage/scripts.pory"
	.string "Come back while it's hot!$"
