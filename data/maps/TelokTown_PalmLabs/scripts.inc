# 1 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 2 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_MapScripts::
# 3 "data/maps/TelokTown_PalmLabs/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TelokTown_PalmLabs_OnTransition
# 4 "data/maps/TelokTown_PalmLabs/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TelokTown_PalmLabs_OnFrame
# 5 "data/maps/TelokTown_PalmLabs/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TelokTown_PalmLabs_OnWarp
# 6 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.byte 0
# 7 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 8 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_OnTransition:
# 9 "data/maps/TelokTown_PalmLabs/scripts.pory"
	call Common_EventScript_SetupRivalGfxId
# 10 "data/maps/TelokTown_PalmLabs/scripts.pory"
	special FieldGrayscaleOff
# 11 "data/maps/TelokTown_PalmLabs/scripts.pory"
	call_if_eq VAR_TELOK_TOWN_STATE, 0, TelokTown_PalmLabs_EventScript_HideAide
# 12 "data/maps/TelokTown_PalmLabs/scripts.pory"
	call_if_eq VAR_TELOK_TOWN_STATE, 1, TelokTown_PalmLabs_EventScript_AideAtDoor
# 13 "data/maps/TelokTown_PalmLabs/scripts.pory"
	call_if_eq VAR_TELOK_TOWN_STATE, 3, TelokTown_PalmLabs_EventScript_ProfFacesPlayer
# 14 "data/maps/TelokTown_PalmLabs/scripts.pory"
	call PalmTrain_EventScript_HideFromTelok
# 15 "data/maps/TelokTown_PalmLabs/scripts.pory"
	call PalmQuests_EventScript_ReadyEvening
# 16 "data/maps/TelokTown_PalmLabs/scripts.pory"
	end
# 17 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 18 "data/maps/TelokTown_PalmLabs/scripts.pory"
@ Aide is still waiting outside in Telok Town
# 19 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_HideAide:
# 20 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setflag FLAG_TEMP_1
# 21 "data/maps/TelokTown_PalmLabs/scripts.pory"
	return
# 22 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 23 "data/maps/TelokTown_PalmLabs/scripts.pory"
@ Walking in with the player: aide starts just inside the door, one tile ahead
# 24 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_AideAtDoor:
# 25 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setobjectxyperm LOCALID_PALM_LABS_AIDE, 6, 11
# 26 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setobjectmovementtype LOCALID_PALM_LABS_AIDE, MOVEMENT_TYPE_FACE_UP
# 27 "data/maps/TelokTown_PalmLabs/scripts.pory"
	return
# 28 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 29 "data/maps/TelokTown_PalmLabs/scripts.pory"
@ Back from the flashback: the professor is still turned towards the player
# 30 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_ProfFacesPlayer:
# 31 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setobjectmovementtype LOCALID_PALM_LABS_PROF, MOVEMENT_TYPE_FACE_DOWN
# 32 "data/maps/TelokTown_PalmLabs/scripts.pory"
	return
# 33 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 34 "data/maps/TelokTown_PalmLabs/scripts.pory"
@ Back from the flashback: scripted warps land the player facing down, so turn them up to the professor
# 35 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_OnWarp:
# 36 "data/maps/TelokTown_PalmLabs/scripts.pory"
	map_script_2 VAR_TELOK_TOWN_STATE, 3, TelokTown_PalmLabs_EventScript_PlayerFacesProf
# 37 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.2byte 0
# 38 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 39 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_PlayerFacesProf:
# 40 "data/maps/TelokTown_PalmLabs/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 41 "data/maps/TelokTown_PalmLabs/scripts.pory"
	end
# 42 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 43 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_OnFrame:
# 44 "data/maps/TelokTown_PalmLabs/scripts.pory"
	map_script_2 VAR_TELOK_TOWN_STATE, 1, TelokTown_PalmLabs_EventScript_AideIntro
# 45 "data/maps/TelokTown_PalmLabs/scripts.pory"
	map_script_2 VAR_TELOK_TOWN_STATE, 3, TelokTown_PalmLabs_EventScript_ProfBriefing
# 46 "data/maps/TelokTown_PalmLabs/scripts.pory"
	map_script_2 VAR_TEMP_3, 1, PalmQuests_EventScript_Evening
# 47 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.2byte 0
# 48 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 49 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_Machine::
# 50 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_Text_SeriousLookingMachine, MSGBOX_SIGN
# 51 "data/maps/TelokTown_PalmLabs/scripts.pory"
	end
# 52 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 53 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_PC::
# 54 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_Text_PCUsedForResearch, MSGBOX_SIGN
# 55 "data/maps/TelokTown_PalmLabs/scripts.pory"
	end
# 56 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 57 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_Bookshelf::
# 58 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
# 59 "data/maps/TelokTown_PalmLabs/scripts.pory"
	end
# 60 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 61 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_Book::
# 62 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_Text_InterestingBook, MSGBOX_SIGN
# 63 "data/maps/TelokTown_PalmLabs/scripts.pory"
	end
# 64 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 65 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_Text_SeriousLookingMachine:
# 66 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "It's a serious-looking machine.\n"
# 67 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "The Professor must use this for research.$"
# 68 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 69 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_Text_PCUsedForResearch:
# 70 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "It's a PC used for research.\n"
# 71 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Best leave it be.$"
# 72 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 73 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_Text_CrammedWithBooksOnPokemon:
# 74 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "It's crammed with books on Pokémon habitats.$"
# 75 "data/maps/TelokTown_PalmLabs/scripts.pory"

# 76 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_Text_InterestingBook:
# 77 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "This book on Pokémon migration\n"
# 78 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "seems fascinating...$"

TelokTown_PalmLabs_EventScript_AideIntro::
# 89 "data/maps/TelokTown_PalmLabs/scripts.pory"
	lockall
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PALM_LABS_AIDE, TelokTown_PalmLabs_EventScript_AideIntro_Movement_0
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_PalmLabs_EventScript_AideIntro_Movement_1
# 92 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement LOCALID_PALM_LABS_AIDE
# 93 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement LOCALID_PLAYER
# 95 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_AideIntro_Text_0, MSGBOX_DEFAULT
# 96 "data/maps/TelokTown_PalmLabs/scripts.pory"
	closemessage
# 97 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playse SE_PIN
# 98 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PALM_LABS_PROF, TelokTown_PalmLabs_EventScript_AideIntro_Movement_2
# 99 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement 0
# 100 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PALM_LABS_AIDE, TelokTown_PalmLabs_EventScript_AideIntro_Movement_3
# 101 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement 0
# 102 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_AideIntro_Text_1, MSGBOX_DEFAULT
# 103 "data/maps/TelokTown_PalmLabs/scripts.pory"
	closemessage
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PALM_LABS_AIDE, TelokTown_PalmLabs_EventScript_AideIntro_Movement_4
# 105 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement 0
# 106 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setobjectxyperm LOCALID_PALM_LABS_AIDE, 4, 9
# 107 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setobjectmovementtype LOCALID_PALM_LABS_AIDE, MOVEMENT_TYPE_FACE_DOWN
# 109 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_AideIntro_Text_2, MSGBOX_DEFAULT
# 110 "data/maps/TelokTown_PalmLabs/scripts.pory"
	closemessage
# 111 "data/maps/TelokTown_PalmLabs/scripts.pory"
	delay 20
# 112 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 2
# 113 "data/maps/TelokTown_PalmLabs/scripts.pory"
	warp MAP_TELOK_TOWN_PALM_LABS_FLASHBACK, 12, 14
	return


TelokTown_PalmLabs_EventScript_ProfBriefing::
# 118 "data/maps/TelokTown_PalmLabs/scripts.pory"
	lockall
# 119 "data/maps/TelokTown_PalmLabs/scripts.pory"
	delay 20
# 120 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_ProfBriefing_Text_0, MSGBOX_DEFAULT
# 122 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 123 "data/maps/TelokTown_PalmLabs/scripts.pory"
	message TelokTown_PalmLabs_EventScript_ProfBriefing_Text_1
# 124 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmessage
# 125 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitfanfare
# 126 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setflag FLAG_SYS_POKEDEX_GET
# 127 "data/maps/TelokTown_PalmLabs/scripts.pory"
	special SetUnlockedPokedexFlags
# 128 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
# 129 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
# 131 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_ProfBriefing_Text_2, MSGBOX_DEFAULT
# 132 "data/maps/TelokTown_PalmLabs/scripts.pory"
	closemessage
# 135 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PALM_LABS_PROF, TelokTown_PalmLabs_EventScript_ProfBriefing_Movement_0
# 136 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playse SE_CLICK
# 137 "data/maps/TelokTown_PalmLabs/scripts.pory"
	delay 10
# 138 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playse SE_RG_BAG_POCKET
# 139 "data/maps/TelokTown_PalmLabs/scripts.pory"
	delay 14
# 140 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playse SE_SWITCH
# 141 "data/maps/TelokTown_PalmLabs/scripts.pory"
	delay 10
# 142 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playse SE_CLICK
# 143 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement 0
# 144 "data/maps/TelokTown_PalmLabs/scripts.pory"
	delay 24
# 145 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playse SE_POKENAV_ON
# 146 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitse
# 147 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setflag FLAG_SYS_POKENAV_GET
# 148 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setflag FLAG_SYS_PHONE_ACTIVE
# 150 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_ProfBriefing_Text_3, MSGBOX_DEFAULT
# 151 "data/maps/TelokTown_PalmLabs/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 152 "data/maps/TelokTown_PalmLabs/scripts.pory"
	message TelokTown_PalmLabs_EventScript_ProfBriefing_Text_4
# 153 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmessage
# 154 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitfanfare
# 155 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setflag FLAG_ENABLE_PROF_PALM_MATCH_CALL
# 156 "data/maps/TelokTown_PalmLabs/scripts.pory"
	closemessage
# 159 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_PalmLabs_EventScript_ProfBriefing_Movement_1
# 160 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement 0
# 161 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PALM_LABS_PROF, TelokTown_PalmLabs_EventScript_AideIntro_Movement_3
# 162 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement 0
# 163 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_ProfBriefing_Text_5, MSGBOX_DEFAULT
# 164 "data/maps/TelokTown_PalmLabs/scripts.pory"
	closemessage
# 165 "data/maps/TelokTown_PalmLabs/scripts.pory"
	applymovement LOCALID_PALM_LABS_PROF, TelokTown_PalmLabs_EventScript_ProfBriefing_Movement_2
# 166 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmovement 0
# 167 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setobjectmovementtype LOCALID_PALM_LABS_PROF, MOVEMENT_TYPE_FACE_RIGHT
# 168 "data/maps/TelokTown_PalmLabs/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 4
# 169 "data/maps/TelokTown_PalmLabs/scripts.pory"
	releaseall
	return


TelokTown_PalmLabs_EventScript_Prof::
# 174 "data/maps/TelokTown_PalmLabs/scripts.pory"
	goto PalmQuests_EventScript_Prof
	return


TelokTown_PalmLabs_EventScript_Aide::
# 179 "data/maps/TelokTown_PalmLabs/scripts.pory"
	lock
# 180 "data/maps/TelokTown_PalmLabs/scripts.pory"
	faceplayer
# 181 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_Aide_Text_0, MSGBOX_DEFAULT
TelokTown_PalmLabs_EventScript_Aide_2:
# 183 "data/maps/TelokTown_PalmLabs/scripts.pory"
	message TelokTown_PalmLabs_EventScript_Aide_Text_1
# 184 "data/maps/TelokTown_PalmLabs/scripts.pory"
	waitmessage
# 185 "data/maps/TelokTown_PalmLabs/scripts.pory"
	dynmultichoice 19, 1, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, TelokTown_PalmLabs_EventScript_Aide_Text_2, TelokTown_PalmLabs_EventScript_Aide_Text_3, TelokTown_PalmLabs_EventScript_Aide_Text_4, TelokTown_PalmLabs_EventScript_Aide_Text_5, TelokTown_PalmLabs_EventScript_Aide_Text_6
# 186 "data/maps/TelokTown_PalmLabs/scripts.pory"
	compare VAR_RESULT, 4
	goto_if_eq TelokTown_PalmLabs_EventScript_Aide_5
# 186 "data/maps/TelokTown_PalmLabs/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq TelokTown_PalmLabs_EventScript_Aide_5
# 189 "data/maps/TelokTown_PalmLabs/scripts.pory"
	switch VAR_RESULT
# 190 "data/maps/TelokTown_PalmLabs/scripts.pory"
	case 0, TelokTown_PalmLabs_EventScript_Aide_10
# 192 "data/maps/TelokTown_PalmLabs/scripts.pory"
	case 1, TelokTown_PalmLabs_EventScript_Aide_11
# 194 "data/maps/TelokTown_PalmLabs/scripts.pory"
	case 2, TelokTown_PalmLabs_EventScript_Aide_12
# 196 "data/maps/TelokTown_PalmLabs/scripts.pory"
	case 3, TelokTown_PalmLabs_EventScript_Aide_13
	goto TelokTown_PalmLabs_EventScript_Aide_2

TelokTown_PalmLabs_EventScript_Aide_1:
# 200 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_Aide_Text_11, MSGBOX_DEFAULT
# 201 "data/maps/TelokTown_PalmLabs/scripts.pory"
	release
	return

TelokTown_PalmLabs_EventScript_Aide_5:
	goto TelokTown_PalmLabs_EventScript_Aide_1

TelokTown_PalmLabs_EventScript_Aide_10:
# 191 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_Aide_Text_7, MSGBOX_DEFAULT
	goto TelokTown_PalmLabs_EventScript_Aide_2

TelokTown_PalmLabs_EventScript_Aide_11:
# 193 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_Aide_Text_8, MSGBOX_DEFAULT
	goto TelokTown_PalmLabs_EventScript_Aide_2

TelokTown_PalmLabs_EventScript_Aide_12:
# 195 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_Aide_Text_9, MSGBOX_DEFAULT
	goto TelokTown_PalmLabs_EventScript_Aide_2

TelokTown_PalmLabs_EventScript_Aide_13:
# 197 "data/maps/TelokTown_PalmLabs/scripts.pory"
	msgbox TelokTown_PalmLabs_EventScript_Aide_Text_10, MSGBOX_DEFAULT
	goto TelokTown_PalmLabs_EventScript_Aide_2


# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_AideIntro_Movement_0:
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_right
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_right
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_right
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_right
# 90 "data/maps/TelokTown_PalmLabs/scripts.pory"
	face_up
	step_end

# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_AideIntro_Movement_1:
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_right
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_right
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_right
# 91 "data/maps/TelokTown_PalmLabs/scripts.pory"
	face_up
	step_end

# 98 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_AideIntro_Movement_2:
# 98 "data/maps/TelokTown_PalmLabs/scripts.pory"
	emote_exclamation_mark
# 98 "data/maps/TelokTown_PalmLabs/scripts.pory"
	face_down
	step_end

# 100 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_AideIntro_Movement_3:
# 100 "data/maps/TelokTown_PalmLabs/scripts.pory"
	face_left
	step_end

# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_AideIntro_Movement_4:
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_down
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 104 "data/maps/TelokTown_PalmLabs/scripts.pory"
	face_down
	step_end

# 135 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_ProfBriefing_Movement_0:
# 135 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_in_place_faster_down
	step_end

# 159 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_ProfBriefing_Movement_1:
# 159 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 159 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 159 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_left
# 159 "data/maps/TelokTown_PalmLabs/scripts.pory"
	walk_up
# 159 "data/maps/TelokTown_PalmLabs/scripts.pory"
	face_right
	step_end

# 165 "data/maps/TelokTown_PalmLabs/scripts.pory"
TelokTown_PalmLabs_EventScript_ProfBriefing_Movement_2:
# 165 "data/maps/TelokTown_PalmLabs/scripts.pory"
	face_right
	step_end

TelokTown_PalmLabs_EventScript_AideIntro_Text_0:
# 95 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Palm? {PLAYER} is here to see you.$"

TelokTown_PalmLabs_EventScript_AideIntro_Text_1:
# 102 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "{PLAYER}, this is the esteemed\n"
	.string "Professor Palm. I'll leave you both to\l"
	.string "it.$"

TelokTown_PalmLabs_EventScript_AideIntro_Text_2:
# 109 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Welcome to Tosa, {PLAYER}! It's great\n"
	.string "to see you again, it's been months since\l"
	.string "my conference back in Galar, hasn't it!\p"
	.string "I deeply appreciate you offering to\n"
	.string "come all the way out here to assist our\l"
	.string "work. People who share my enthusiasm\l"
	.string "for Pokémon habitats are few and far\l"
	.string "between these days...$"

TelokTown_PalmLabs_EventScript_ProfBriefing_Text_0:
# 120 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "I need you to travel the Tosa region\n"
	.string "and collect as much data as you can\l"
	.string "about species diversity across the\l"
	.string "region.\p"
	.string "My team here will analyse the data you\n"
	.string "send back, and hopefully we'll be able\l"
	.string "to help the Tosa League plan better for\l"
	.string "the future.\p"
	.string "I fear for what will happen if we don't\n"
	.string "strike while the iron's hot.\p"
	.string "Anyway, you know all of this so I'll cut\n"
	.string "right to it: we've prepared a\l"
	.string "customised Pokédex that'll interface\l"
	.string "with our servers here.$"

TelokTown_PalmLabs_EventScript_ProfBriefing_Text_1:
# 123 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "{PLAYER} received the Pokédex!$"

TelokTown_PalmLabs_EventScript_ProfBriefing_Text_2:
# 131 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Unlike Galar, we don't rely on Pokémon\n"
	.string "for transport, {PLAYER}. There's a\l"
	.string "metro station beneath Tosa Port that'll\l"
	.string "take you to Timah Town.\p"
	.string "You've brought your Rotom Phone with\n"
	.string "you, right? One second...$"

TelokTown_PalmLabs_EventScript_ProfBriefing_Text_3:
# 150 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "There, I've given you access to our\n"
	.string "research network. You should be able to\l"
	.string "make calls across the Tosa region.\p"
	.string "I'll also give you my number so you can\n"
	.string "call me anytime.$"

TelokTown_PalmLabs_EventScript_ProfBriefing_Text_4:
# 152 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Registered Prof. Palm in the Rotom\n"
	.string "Phone.$"

TelokTown_PalmLabs_EventScript_ProfBriefing_Text_5:
# 163 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "My assistant should be able to answer\n"
	.string "any questions you have, I've got to get\l"
	.string "back to work.\p"
	.string "We'll speak soon {PLAYER}, and thank\n"
	.string "you!$"

TelokTown_PalmLabs_EventScript_Aide_Text_0:
# 181 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Palm has asked me to answer any\n"
	.string "questions you may have, so please do!$"

TelokTown_PalmLabs_EventScript_Aide_Text_1:
# 183 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "What would you like to know?$"

TelokTown_PalmLabs_EventScript_Aide_Text_2:
# 185 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Region$"

TelokTown_PalmLabs_EventScript_Aide_Text_3:
# 185 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "License$"

TelokTown_PalmLabs_EventScript_Aide_Text_4:
# 185 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Tosa Reserve$"

TelokTown_PalmLabs_EventScript_Aide_Text_5:
# 185 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Metro$"

TelokTown_PalmLabs_EventScript_Aide_Text_6:
# 185 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Bye!$"

TelokTown_PalmLabs_EventScript_Aide_Text_7:
# 191 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "The Tosa region is mostly tropical, with\n"
	.string "steep mountains to the north.\p"
	.string "Being so close to Hoenn, it used to be\n"
	.string "really popular with tourists from there.\l"
	.string "Over the years, though, their numbers\l"
	.string "have dwindled.$"

TelokTown_PalmLabs_EventScript_Aide_Text_8:
# 193 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Because of the dramatic changes in\n"
	.string "Pokémon populations, the Tosa League\l"
	.string "has put tiered restrictions on\l"
	.string "Trainers.\p"
	.string "Trainers can certify at eight different\n"
	.string "ranks, and each Badge you earn gives\l"
	.string "you a bit more flexibility.\p"
	.string "The hope is that it'll encourage more\n"
	.string "responsible, measured approaches to\l"
	.string "training Pokémon... though I don't have\l"
	.string "much hope, to be honest.$"

TelokTown_PalmLabs_EventScript_Aide_Text_9:
# 195 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "The Reserve has been part of the island\n"
	.string "since it was founded. It's meant to\l"
	.string "preserve the unique ecosystems of the\l"
	.string "region.\p"
	.string "Over the decades, though, development\n"
	.string "has slowly encroached on it and eroded\l"
	.string "it away.\p"
	.string "We're trying to prove that this will lead\n"
	.string "to the collapse of the Tosa region's\l"
	.string "delicate habitats. That's why you're\l"
	.string "here!$"

TelokTown_PalmLabs_EventScript_Aide_Text_10:
# 197 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "Very few people are certified to the\n"
	.string "level where they can ride their Pokémon,\l"
	.string "so everyone relies on public transport\l"
	.string "here.\p"
	.string "The metro will get you around most of\n"
	.string "the region in a flash. Trains run\l"
	.string "non-stop!$"

TelokTown_PalmLabs_EventScript_Aide_Text_11:
# 200 "data/maps/TelokTown_PalmLabs/scripts.pory"
	.string "If you need any clarification, you can\n"
	.string "ask me anytime, {PLAYER}.$"
