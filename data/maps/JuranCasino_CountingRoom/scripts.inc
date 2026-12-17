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
	setmetatile 8, 2, METATILE_JuranCasinoBack_VaultDoor, FALSE
	return


JuranCasino_CountingRoom_EventScript_Pak::
# 20 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	trainerbattle_single TRAINER_TYCOON_PAK, JuranCasino_CountingRoom_Text_PakIntro, JuranCasino_CountingRoom_Text_PakDefeat
# 21 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Pak_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_CountingRoom_EventScript_ShellyTalk::
# 28 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_ShellyTalk_Text_0, MSGBOX_NPC
	return


JuranCasino_CountingRoom_EventScript_Shelly::
# 33 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	lockall
# 34 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	playse SE_PIN
# 35 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, Common_Movement_ExclamationMark
# 36 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 37 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
JuranCasino_CountingRoom_EventScript_Shelly_2:
# 38 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_lt JuranCasino_CountingRoom_EventScript_Shelly_3
JuranCasino_CountingRoom_EventScript_Shelly_6:
# 43 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_gt JuranCasino_CountingRoom_EventScript_Shelly_7
# 48 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_PLAYER, JuranCasino_CountingRoom_EventScript_Shelly_Movement_2
# 49 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_EventScript_Shelly_Movement_3
# 50 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 51 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_0
# 52 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_CountingRoom_EventScript_Shelly_10
# 55 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_2
JuranCasino_CountingRoom_EventScript_Shelly_9:
# 57 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	trainerbattle_no_intro TRAINER_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_Text_ShellyDefeat
# 58 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_3
# 59 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_EventScript_Shelly_Movement_4
# 61 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 62 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay 60
# 63 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_4
# 64 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_5
# 65 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 66 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, Common_Movement_WalkInPlaceFasterDown
# 67 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 68 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_CountingRoom_EventScript_Shelly_14
# 71 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_7
JuranCasino_CountingRoom_EventScript_Shelly_13:
# 73 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_8
# 74 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, JuranCasino_CountingRoom_EventScript_Shelly_Movement_5
# 76 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 77 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay 20
# 78 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	playse SE_UNLOCK
# 79 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setmetatile 8, 2, METATILE_JuranCasinoBack_VaultDoor, FALSE
# 80 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	special DrawWholeMapView
# 81 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay 40
# 82 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_SHELLY, Common_Movement_WalkInPlaceFasterDown
# 83 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 84 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_9
# 85 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_10
# 86 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	closemessage
# 87 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setvar VAR_0x8004, JURAN_CASINO_SHELLY
# 88 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_SetState
# 89 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	setvar VAR_TEMP_1, 1
# 90 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 91 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_SHELLY
# 92 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_PAK
# 93 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	playfanfare MUS_HEAL
# 94 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitfanfare
# 95 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	special HealPlayerParty
# 96 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative UpdateFollowingPokemon
# 97 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 98 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_11
# 99 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	releaseall
	end

JuranCasino_CountingRoom_EventScript_Shelly_3:
# 39 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_PLAYER, JuranCasino_CountingRoom_EventScript_Shelly_Movement_0
# 40 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 41 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	addvar VAR_0x8004, 1
	goto JuranCasino_CountingRoom_EventScript_Shelly_2

JuranCasino_CountingRoom_EventScript_Shelly_7:
# 44 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	applymovement LOCALID_PLAYER, JuranCasino_CountingRoom_EventScript_Shelly_Movement_1
# 45 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	waitmovement 0
# 46 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	subvar VAR_0x8004, 1
	goto JuranCasino_CountingRoom_EventScript_Shelly_6

JuranCasino_CountingRoom_EventScript_Shelly_10:
# 53 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_1
	goto JuranCasino_CountingRoom_EventScript_Shelly_9

JuranCasino_CountingRoom_EventScript_Shelly_14:
# 69 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Shelly_Text_6
	goto JuranCasino_CountingRoom_EventScript_Shelly_13


JuranCasino_CountingRoom_EventScript_Plans::
# 108 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_GetState
# 109 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_CountingRoom_EventScript_Plans_2
# 113 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Plans_Text_1, MSGBOX_SIGN
	end

JuranCasino_CountingRoom_EventScript_Plans_2:
# 110 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Plans_Text_0, MSGBOX_SIGN
	end


JuranCasino_CountingRoom_EventScript_Vault::
# 118 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_GetState
# 119 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_lt JuranCasino_CountingRoom_EventScript_Vault_2
JuranCasino_CountingRoom_EventScript_Vault_1:
	end

JuranCasino_CountingRoom_EventScript_Vault_2:
# 120 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Vault_Text_0, MSGBOX_SIGN
	goto JuranCasino_CountingRoom_EventScript_Vault_1


JuranCasino_CountingRoom_EventScript_Money::
# 126 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	callnative JuranCasino_GetState
# 127 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_CountingRoom_EventScript_Money_2
# 131 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Money_Text_1, MSGBOX_SIGN
	end

JuranCasino_CountingRoom_EventScript_Money_2:
# 128 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Money_Text_0, MSGBOX_SIGN
	end


JuranCasino_CountingRoom_EventScript_Teller1::
# 138 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	lock
# 139 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	faceplayer
# 140 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	call PakStory_EventScript_Teller
# 141 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq JuranCasino_CountingRoom_EventScript_Teller1_2
JuranCasino_CountingRoom_EventScript_Teller1_1:
# 144 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	release
	return

JuranCasino_CountingRoom_EventScript_Teller1_2:
# 142 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Teller1_Text_0
	goto JuranCasino_CountingRoom_EventScript_Teller1_1


JuranCasino_CountingRoom_EventScript_Teller2::
# 148 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Teller2_Text_0, MSGBOX_NPC
	return


JuranCasino_CountingRoom_EventScript_Monitors::
# 152 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	msgbox JuranCasino_CountingRoom_EventScript_Monitors_Text_0, MSGBOX_SIGN
	return


# 39 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_0:
# 39 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
	step_end

# 44 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_1:
# 44 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
	step_end

# 48 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_2:
# 48 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	face_up
	step_end

# 49 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_3:
# 49 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_down
	step_end

# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_4:
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	face_up
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	delay_16
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_right
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_up
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_up
# 60 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_up
	step_end

# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
JuranCasino_CountingRoom_EventScript_Shelly_Movement_5:
# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_down
# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	walk_left
# 75 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	face_up
	step_end

JuranCasino_CountingRoom_EventScript_Pak_Text_0:
# 21 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "I only lend the money. What it's spent\n"
	.string "on is between the borrower and the\l"
	.string "small print.\p"
	.string "And I wouldn't bother Torrent's friend\n"
	.string "over there. She hasn't been paid yet.$"

JuranCasino_CountingRoom_EventScript_ShellyTalk_Text_0:
# 28 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: Not another step.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_0:
# 51 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: You. Of course it's you.\p"
	.string "I came for our money, and you walk in\n"
	.string "with half my grunts behind you, sitting\l"
	.string "on the floor.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_1:
# 53 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: There's no team to fight for\n"
	.string "any more. But these are still my people,\l"
	.string "and this is how they eat. So come on!$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_2:
# 55 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: Team Torrent doesn't come\n"
	.string "cheap, and we don't get paid if you get\l"
	.string "through that vault. So come on!$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_3:
# 58 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: Fine. Go on through. What's he\n"
	.string "got in there that's worth all this,\l"
	.string "anyway? More plans?$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_4:
# 63 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "“Grand Juran Resort.\n"
	.string "Phase one: Pinestamp, car park. Phase\l"
	.string "two: Tosa Reserve, golf course. Drain\l"
	.string "the pools. Clear the trees.”$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_5:
# 64 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "“Wild Pokémon: to be relocated.\n"
	.string "See Sales.”$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_6:
# 69 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: I told them it was only crates.\n"
	.string "Load the crates, take the money, don't\l"
	.string "ask.\p"
	.string "I should have asked. We had one good\n"
	.string "idea in the whole of Team Torrent, and\l"
	.string "it was leaving that forest alone.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_7:
# 71 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: He told us it was hotels.\n"
	.string "Hotels!\p"
	.string "Team Torrent wants Tosa given back to\n"
	.string "the Pokémon. All of it. And we've been\l"
	.string "carrying the bags for a man who's\l"
	.string "selling it by the square metre.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_8:
# 73 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: I'm not proud of everything we\n"
	.string "do. But I won't do this.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_9:
# 84 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: There. He's through the vault,\n"
	.string "and he's on his own now.\p"
	.string "Everyone out! Drop the crates, drop the\n"
	.string "aprons. We don't work here any more.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_10:
# 85 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "SHELLY: And take this, kid. Your\n"
	.string "Pokémon look worse than mine. Don't\l"
	.string "thank me. I'd hate it.$"

JuranCasino_CountingRoom_EventScript_Shelly_Text_11:
# 98 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Shelly's medicine did its work. Your\n"
	.string "Pokémon are fully healed!\p"
	.string "The room's very quiet. Tycoon Pak has\n"
	.string "slipped away too, and some of the money\l"
	.string "with them.$"

JuranCasino_CountingRoom_EventScript_Plans_Text_0:
# 110 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "The plans for the Grand Juran Resort.\n"
	.string "Somebody's written “NO” across them,\l"
	.string "quite large.$"

JuranCasino_CountingRoom_EventScript_Plans_Text_1:
# 113 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "“Grand Juran Resort.”\n"
	.string "Pinestamp is the car park.$"

JuranCasino_CountingRoom_EventScript_Vault_Text_0:
# 120 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "The vault door's shut, and as thick as a\n"
	.string "mattress.$"

JuranCasino_CountingRoom_EventScript_Money_Text_0:
# 128 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Last night's takings, counted twice.$"

JuranCasino_CountingRoom_EventScript_Money_Text_1:
# 131 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Stacks of notes, still warm from the\n"
	.string "machine that counts them. Each one's\l"
	.string "marked with three green waves.$"

JuranCasino_CountingRoom_EventScript_Teller1_Text_0:
# 142 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "We pay the stalls back today. Every one\n"
	.string "in the ledger, with interest. The flower\l"
	.string "stall says no. She wants an apology\l"
	.string "first.$"

JuranCasino_CountingRoom_EventScript_Teller2_Text_0:
# 148 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "It doesn't take long to count, now that\n"
	.string "people win sometimes.$"

JuranCasino_CountingRoom_EventScript_Monitors_Text_0:
# 152 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "All six screens show this room.\n"
	.string "Somebody doesn't trust the people who\l"
	.string "do the counting.$"

JuranCasino_CountingRoom_Text_PakIntro::
# 24 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Four hundred and six, four hundred and\n"
	.string "seven… You've made me lose count. Do\l"
	.string "you know what that costs?$"

JuranCasino_CountingRoom_Text_PakDefeat::
# 25 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "A loss. How very unusual.$"

JuranCasino_CountingRoom_Text_ShellyDefeat::
# 103 "data/maps/JuranCasino_CountingRoom/scripts.pory"
	.string "Tch! Every single time!$"
