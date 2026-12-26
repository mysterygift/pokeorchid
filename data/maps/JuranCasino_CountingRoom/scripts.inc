JuranCasino_CountingRoom_MapScripts::
# 5 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	call JuranCasino_EventScript_SetPeople
# 7 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_ge JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_LOAD:
# 12 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_GetState
# 13 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_ge JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

JuranCasino_CountingRoom_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 14 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	call JuranCasino_CountingRoom_EventScript_OpenVault
	return


JuranCasino_CountingRoom_EventScript_OpenVault:
# 20 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 7, 0, METATILE_JuranCasinoBack_VaultDoor_TopLeft, TRUE
# 21 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 8, 0, METATILE_JuranCasinoBack_VaultDoor_TopMid, TRUE
# 22 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 9, 0, METATILE_JuranCasinoBack_VaultDoor_TopRight, TRUE
# 23 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 7, 1, METATILE_JuranCasinoBack_VaultDoor_MidLeft, TRUE
# 24 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 8, 1, METATILE_JuranCasinoBack_VaultDoor_MidMid, TRUE
# 25 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 9, 1, METATILE_JuranCasinoBack_VaultDoor_MidRight, TRUE
# 26 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 7, 2, METATILE_JuranCasinoBack_VaultDoor_BottomLeft, TRUE
# 27 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 8, 2, METATILE_JuranCasinoBack_VaultDoor, FALSE
# 28 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 9, 2, METATILE_JuranCasinoBack_VaultDoor_BottomRight, TRUE
	return


JuranCasino_CountingRoom_EventScript_Pak::
# 33 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	trainerbattle_single TRAINER_TYCOON_PAK, JuranCasino_CountingRoom_Text_PakIntro, JuranCasino_CountingRoom_Text_PakDefeat
# 34 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Pak_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_CountingRoom_EventScript_ShellyTalk::
# 41 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_ShellyTalk_Text_0, MSGBOX_NPC
	return


JuranCasino_CountingRoom_EventScript_Shelly::
# 46 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	lockall
# 47 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	playse SE_PIN
# 48 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, Common_Movement_ExclamationMark
# 49 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 50 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
JuranCasino_CountingRoom_EventScript_Shelly_2:
# 51 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_lt JuranCasino_CountingRoom_EventScript_Shelly_3
JuranCasino_CountingRoom_EventScript_Shelly_6:
# 56 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_gt JuranCasino_CountingRoom_EventScript_Shelly_7
# 61 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_PLAYER, JuranCasino_CountingRoom_EventScript_Shelly_Movement_2
# 62 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_EventScript_Shelly_Movement_3
# 63 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 64 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_0
# 65 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_CountingRoom_EventScript_Shelly_10
# 69 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_2
JuranCasino_CountingRoom_EventScript_Shelly_9:
# 71 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	trainerbattle_no_intro TRAINER_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_Text_ShellyDefeat
# 72 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_3
# 73 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_EventScript_Shelly_Movement_4
# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 76 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay 60
# 77 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_4
# 78 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_5
# 79 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 80 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, Common_Movement_WalkInPlaceFasterDown
# 81 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 82 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_CountingRoom_EventScript_Shelly_14
# 85 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_7
JuranCasino_CountingRoom_EventScript_Shelly_13:
# 87 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_8
# 88 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_EventScript_Shelly_Movement_5
# 90 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 91 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay 20
# 92 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	playse SE_UNLOCK
# 93 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	call JuranCasino_CountingRoom_EventScript_OpenVault
# 94 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	special DrawWholeMapView
# 95 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay 40
# 96 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, Common_Movement_WalkInPlaceFasterDown
# 97 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 98 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_9
# 99 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_10
# 100 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 101 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setvar VAR_0x8004, JURAN_CASINO_SHELLY
# 102 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_SetState
# 103 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setvar VAR_TEMP_1, 1
# 104 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 105 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_SHELLY
# 106 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_PAK
# 107 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	playfanfare MUS_HEAL
# 108 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitfanfare
# 109 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	special HealPlayerParty
# 110 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative UpdateFollowingPokemon
# 111 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 112 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_11
# 113 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	releaseall
	end

JuranCasino_CountingRoom_EventScript_Shelly_3:
# 52 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_PLAYER, JuranCasino_CountingRoom_EventScript_Shelly_Movement_0
# 53 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 54 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	addvar VAR_0x8004, 1
	goto JuranCasino_CountingRoom_EventScript_Shelly_2

JuranCasino_CountingRoom_EventScript_Shelly_7:
# 57 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_PLAYER, JuranCasino_CountingRoom_EventScript_Shelly_Movement_1
# 58 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 59 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	subvar VAR_0x8004, 1
	goto JuranCasino_CountingRoom_EventScript_Shelly_6

JuranCasino_CountingRoom_EventScript_Shelly_10:
# 67 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_1
	goto JuranCasino_CountingRoom_EventScript_Shelly_9

JuranCasino_CountingRoom_EventScript_Shelly_14:
# 83 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_6
	goto JuranCasino_CountingRoom_EventScript_Shelly_13


JuranCasino_CountingRoom_EventScript_Plans::
# 122 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_GetState
# 123 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_CountingRoom_EventScript_Plans_2
# 127 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Plans_Text_1, MSGBOX_SIGN
	end

JuranCasino_CountingRoom_EventScript_Plans_2:
# 124 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Plans_Text_0, MSGBOX_SIGN
	end


JuranCasino_CountingRoom_EventScript_Vault::
# 132 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_GetState
# 133 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_lt JuranCasino_CountingRoom_EventScript_Vault_2
JuranCasino_CountingRoom_EventScript_Vault_1:
	end

JuranCasino_CountingRoom_EventScript_Vault_2:
# 134 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Vault_Text_0, MSGBOX_SIGN
	goto JuranCasino_CountingRoom_EventScript_Vault_1


JuranCasino_CountingRoom_EventScript_Money::
# 140 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_GetState
# 141 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_CountingRoom_EventScript_Money_2
# 145 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Money_Text_1, MSGBOX_SIGN
	end

JuranCasino_CountingRoom_EventScript_Money_2:
# 142 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Money_Text_0, MSGBOX_SIGN
	end


JuranCasino_CountingRoom_EventScript_Teller1::
# 152 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	lock
# 153 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	faceplayer
# 154 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	call PakStory_EventScript_Teller
# 155 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq JuranCasino_CountingRoom_EventScript_Teller1_2
JuranCasino_CountingRoom_EventScript_Teller1_1:
# 158 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	release
	return

JuranCasino_CountingRoom_EventScript_Teller1_2:
# 156 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Teller1_Text_0
	goto JuranCasino_CountingRoom_EventScript_Teller1_1


JuranCasino_CountingRoom_EventScript_Teller2::
# 162 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Teller2_Text_0, MSGBOX_NPC
	return


JuranCasino_CountingRoom_EventScript_Monitors::
# 166 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Monitors_Text_0, MSGBOX_SIGN
	return


# 52 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_0:
# 52 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
	step_end

# 57 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_1:
# 57 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
	step_end

# 61 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_2:
# 61 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	face_up
	step_end

# 62 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_3:
# 62 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_down
	step_end

# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_4:
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	face_up
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay_16
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_up
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_up
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_up
	step_end

# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_5:
# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_down
# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	face_up
	step_end

JuranCasino_CountingRoom_EventScript_Pak_Text_0:
# 34 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "I only lend the money. What it's spent\n"
	.string "on is between the borrower and the\l"
	.string "small print.\p"
	.string "And I wouldn't bother Torrent's friend\n"
	.string "over there. She hasn't been paid yet.$"

JuranCasino_CountingRoom_EventScript_ShellyTalk_Text_0:
# 41 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: Not another step.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_0:
# 64 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: You. Of course it's you.\p"
	.string "I came for our money, and you walk in\n"
	.string "with half my grunts behind you, sitting\l"
	.string "on the floor.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_1:
# 67 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: There's no Team Torrent any\n"
	.string "more. But the Pokémon we let out of\l"
	.string "Rimba Wood still have to eat, and Pak\l"
	.string "pays well. So come on!$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_2:
# 69 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: Team Torrent doesn't come\n"
	.string "cheap, and we don't get paid if you get\l"
	.string "through that vault. So come on!$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_3:
# 72 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: Fine. Go on through. What's he\n"
	.string "got in there that's worth all this,\l"
	.string "anyway? More plans?$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_4:
# 77 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "“Grand Juran Resort.\n"
	.string "Phase one: Pinestamp, car park. Phase\l"
	.string "two: Tosa Reserve, golf course. Drain\l"
	.string "the pools. Clear the trees.”$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_5:
# 78 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "“Wild Pokémon: to be relocated.\n"
	.string "See Sales.”$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_6:
# 83 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: We walked out on Matt because\n"
	.string "he wanted a world with no people in it.\l"
	.string "This one wants it with no Pokémon.\p"
	.string "We opened those cages in Rimba Wood.\n"
	.string "I'm not helping anybody build new ones.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_7:
# 85 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: He told us it was hotels.\n"
	.string "Hotels!\p"
	.string "Team Torrent wants Tosa given back to\n"
	.string "the Pokémon. All of it. And we've been\l"
	.string "carrying the bags for a man who's\l"
	.string "selling it by the square metre.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_8:
# 87 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: I'm not proud of everything we\n"
	.string "do. But I won't do this.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_9:
# 98 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: There. He's through the vault,\n"
	.string "and he's on his own now.\p"
	.string "Everyone out! Drop the crates, drop the\n"
	.string "aprons. We don't work here any more.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_10:
# 99 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: And take this, kid. Your\n"
	.string "Pokémon look worse than mine. Don't\l"
	.string "thank me. I'd hate it.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_11:
# 112 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Shelly's medicine did its work. Your\n"
	.string "Pokémon are fully healed!\p"
	.string "The room's very quiet. Tycoon Pak has\n"
	.string "slipped away too, and some of the money\l"
	.string "with them.$"

JuranCasino_CountingRoom_EventScript_Plans_Text_0:
# 124 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "The plans for the Grand Juran Resort.\n"
	.string "Somebody's written “NO” across them,\l"
	.string "quite large.$"

JuranCasino_CountingRoom_EventScript_Plans_Text_1:
# 127 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "“Grand Juran Resort.”\n"
	.string "Pinestamp is the car park.$"

JuranCasino_CountingRoom_EventScript_Vault_Text_0:
# 134 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "The vault door's shut, and as thick as a\n"
	.string "mattress.$"

JuranCasino_CountingRoom_EventScript_Money_Text_0:
# 142 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Last night's takings, counted twice.$"

JuranCasino_CountingRoom_EventScript_Money_Text_1:
# 145 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Stacks of notes, still warm from the\n"
	.string "machine that counts them. Each one's\l"
	.string "marked with three green waves.$"

JuranCasino_CountingRoom_EventScript_Teller1_Text_0:
# 156 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "We pay the stalls back today. Every one\n"
	.string "in the ledger, with interest. The flower\l"
	.string "stall says no. She wants an apology\l"
	.string "first.$"

JuranCasino_CountingRoom_EventScript_Teller2_Text_0:
# 162 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "It doesn't take long to count, now that\n"
	.string "people win sometimes.$"

JuranCasino_CountingRoom_EventScript_Monitors_Text_0:
# 166 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "All six screens show this room.\n"
	.string "Somebody doesn't trust the people who\l"
	.string "do the counting.$"

JuranCasino_CountingRoom_Text_PakIntro::
# 37 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Four hundred and six, four hundred and\n"
	.string "seven… You've made me lose count. Do\l"
	.string "you know what that costs?$"

JuranCasino_CountingRoom_Text_PakDefeat::
# 38 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "A loss. How very unusual.$"

JuranCasino_CountingRoom_Text_ShellyDefeat::
# 117 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Tch! Every single time!$"
