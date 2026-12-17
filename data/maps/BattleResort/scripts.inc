BattleResort_MapScripts::
# 3 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 14 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, BattleResort_MapScripts_MAP_SCRIPT_ON_LOAD
# 11 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleResort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort/scripts.pory"
	setflag FLAG_VISITED_BATTLE_RESORT
# 5 "data/maps/BattleResort/scripts.pory"
	callnative Villa_EnterTown
# 6 "data/maps/BattleResort/scripts.pory"
	call PakLast_EventScript_PlaceGuards
# 7 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_PARTY, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/BattleResort/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_LOAD:
# 15 "data/maps/BattleResort/scripts.pory"
	callnative Villa_OpenDoors
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 12 "data/maps/BattleResort/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, BattleResort_EventScript_PartyMusic
	.2byte 0


BattleResort_EventScript_Sign::
# 20 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_InnSign::
# 24 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_InnSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ExchangeSign::
# 28 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ExchangeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_CafeSign::
# 32 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_CafeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_FurnitureDoor::
# 36 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_FurnitureDoor_1
# 39 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_FurnitureDoor_Text_1, MSGBOX_SIGN
	return

BattleResort_EventScript_FurnitureDoor_1:
# 37 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_FurnitureDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_PalaceDoor::
# 44 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_SYNDICATE, BattleResort_EventScript_PalaceDoor_1
# 47 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PalaceDoor_Text_1, MSGBOX_SIGN
	return

BattleResort_EventScript_PalaceDoor_1:
# 45 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PalaceDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ContestDoor::
# 52 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_CONTESTS, BattleResort_EventScript_ContestDoor_1
# 55 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestDoor_Text_1, MSGBOX_SIGN
	return

BattleResort_EventScript_ContestDoor_1:
# 53 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_Sailor::
# 60 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sailor_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Gentleman::
# 64 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_CONTESTS, BattleResort_EventScript_Gentleman_1
# 66 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_Gentleman_2
# 69 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_2, MSGBOX_NPC
	return

BattleResort_EventScript_Gentleman_1:
# 65 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_0, MSGBOX_NPC
	return

BattleResort_EventScript_Gentleman_2:
# 67 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_1, MSGBOX_NPC
	return


BattleResort_EventScript_Lass::
# 74 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_KEYS, BattleResort_EventScript_Lass_1
# 77 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Lass_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_Lass_1:
# 75 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Lass_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_OldMan::
# 82 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_CONTESTS, BattleResort_EventScript_OldMan_1
# 84 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_OldMan_2
# 87 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_2, MSGBOX_NPC
	return

BattleResort_EventScript_OldMan_1:
# 83 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_0, MSGBOX_NPC
	return

BattleResort_EventScript_OldMan_2:
# 85 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_1, MSGBOX_NPC
	return


BattleResort_EventScript_OldWoman::
# 92 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_SYNDICATE, BattleResort_EventScript_OldWoman_1
# 95 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldWoman_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_OldWoman_1:
# 93 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Cook::
# 100 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_CONTESTS, BattleResort_EventScript_Cook_1
# 103 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Cook_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_Cook_1:
# 101 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Cook_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor1::
# 110 "data/maps/BattleResort/scripts.pory"
	lock
# 111 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 112 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_PARTY, BattleResort_EventScript_Visitor1_2
# 117 "data/maps/BattleResort/scripts.pory"
	callnative Villa_CanHaveParty
# 118 "data/maps/BattleResort/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_EventScript_Visitor1_5
BattleResort_EventScript_Visitor1_4:
# 121 "data/maps/BattleResort/scripts.pory"
	callnative Villa_GetBestRoom
# 122 "data/maps/BattleResort/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_EventScript_Visitor1_8
# 125 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_2
BattleResort_EventScript_Visitor1_7:
# 127 "data/maps/BattleResort/scripts.pory"
	release
	end

BattleResort_EventScript_Visitor1_2:
# 113 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_0
# 114 "data/maps/BattleResort/scripts.pory"
	release
	end

BattleResort_EventScript_Visitor1_5:
# 119 "data/maps/BattleResort/scripts.pory"
	goto BattleResort_EventScript_OfferParty
	goto BattleResort_EventScript_Visitor1_4

BattleResort_EventScript_Visitor1_8:
# 123 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_1
	goto BattleResort_EventScript_Visitor1_7


BattleResort_EventScript_OfferParty::
# 134 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OfferParty_Text_0, MSGBOX_YESNO
# 135 "data/maps/BattleResort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_EventScript_OfferParty_2
# 140 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OfferParty_Text_2
# 141 "data/maps/BattleResort/scripts.pory"
	closemessage
# 142 "data/maps/BattleResort/scripts.pory"
	fadescreen FADE_TO_BLACK
# 143 "data/maps/BattleResort/scripts.pory"
	setflag FLAG_VILLA_PARTY
# 144 "data/maps/BattleResort/scripts.pory"
	playse SE_DING_DONG
# 145 "data/maps/BattleResort/scripts.pory"
	waitse
# 146 "data/maps/BattleResort/scripts.pory"
	delay 40
# 147 "data/maps/BattleResort/scripts.pory"
	warpsilent MAP_BATTLE_RESORT, 18, 14
# 148 "data/maps/BattleResort/scripts.pory"
	waitstate
	end

BattleResort_EventScript_OfferParty_2:
# 136 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OfferParty_Text_1
# 137 "data/maps/BattleResort/scripts.pory"
	release
	end


BattleResort_EventScript_PartyMusic::
# 153 "data/maps/BattleResort/scripts.pory"
	setvar VAR_TEMP_1, 2
# 154 "data/maps/BattleResort/scripts.pory"
	playbgm MUS_SAFARI_ZONE, FALSE
	end


BattleResort_EventScript_PartyChair::
# 159 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyChair_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyChef::
# 163 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyChef_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyReporter::
# 167 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyReporter_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyLudicolo::
# 171 "data/maps/BattleResort/scripts.pory"
	lock
# 172 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 173 "data/maps/BattleResort/scripts.pory"
	waitse
# 174 "data/maps/BattleResort/scripts.pory"
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
# 175 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyLudicolo_Text_0
# 176 "data/maps/BattleResort/scripts.pory"
	waitmoncry
# 177 "data/maps/BattleResort/scripts.pory"
	release
	end


BattleResort_EventScript_PartySeng::
# 182 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartySeng_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyDeng::
# 186 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyDeng_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyHaru::
# 190 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyHaru_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyShelly::
# 194 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyShelly_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Member1::
# 200 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Member1_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Member2::
# 204 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Member2_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Member3::
# 208 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Member3_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor2::
# 212 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor2_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor3::
# 216 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor3_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor4::
# 220 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor4_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BridgeGuard::
# 226 "data/maps/BattleResort/scripts.pory"
	lock
# 227 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 228 "data/maps/BattleResort/scripts.pory"
	setvar VAR_0x8004, FALSE
# 229 "data/maps/BattleResort/scripts.pory"
	call PakLast_EventScript_Bridge
# 230 "data/maps/BattleResort/scripts.pory"
	closemessage
# 231 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 232 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 233 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_BridgeTrigger::
# 237 "data/maps/BattleResort/scripts.pory"
	lockall
# 238 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceDown
# 239 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceUp
# 240 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 241 "data/maps/BattleResort/scripts.pory"
	setvar VAR_0x8004, TRUE
# 242 "data/maps/BattleResort/scripts.pory"
	call PakLast_EventScript_Bridge
# 243 "data/maps/BattleResort/scripts.pory"
	closemessage
# 244 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 245 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 246 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


BattleResort_EventScript_StepsGuard::
# 250 "data/maps/BattleResort/scripts.pory"
	lock
# 251 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 252 "data/maps/BattleResort/scripts.pory"
	setvar VAR_0x8004, FALSE
# 253 "data/maps/BattleResort/scripts.pory"
	call PakLast_EventScript_Steps
# 254 "data/maps/BattleResort/scripts.pory"
	closemessage
# 255 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 256 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 257 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_StepsTrigger::
# 261 "data/maps/BattleResort/scripts.pory"
	lockall
# 262 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceRight
# 263 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceLeft
# 264 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 265 "data/maps/BattleResort/scripts.pory"
	setvar VAR_0x8004, TRUE
# 266 "data/maps/BattleResort/scripts.pory"
	call PakLast_EventScript_Steps
# 267 "data/maps/BattleResort/scripts.pory"
	closemessage
# 268 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 269 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 270 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


# 273 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceRight:
# 273 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_right
	step_end

# 274 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceLeft:
# 274 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_left
	step_end

# 275 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceUp:
# 275 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_up
	step_end

# 276 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceDown:
# 276 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_down
	step_end

BattleResort_EventScript_ContestReporter::
# 281 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestReporter_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_ContestUsher::
# 285 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestUsher_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_ContestEntrant::
# 289 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestEntrant_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_ContestGardevoir::
# 293 "data/maps/BattleResort/scripts.pory"
	lock
# 294 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 295 "data/maps/BattleResort/scripts.pory"
	playmoncry SPECIES_GARDEVOIR, CRY_MODE_NORMAL
# 296 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestGardevoir_Text_0
# 297 "data/maps/BattleResort/scripts.pory"
	waitmoncry
# 298 "data/maps/BattleResort/scripts.pory"
	release
	end


BattleResort_EventScript_YachtOwner::
# 303 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_YachtOwner_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BeachTuberF::
# 307 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_BeachTuberF_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BeachTuberM::
# 311 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_BeachTuberM_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BeachCorsola::
# 315 "data/maps/BattleResort/scripts.pory"
	lock
# 316 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 317 "data/maps/BattleResort/scripts.pory"
	playmoncry SPECIES_CORSOLA, CRY_MODE_NORMAL
# 318 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_BeachCorsola_Text_0
# 319 "data/maps/BattleResort/scripts.pory"
	waitmoncry
# 320 "data/maps/BattleResort/scripts.pory"
	release
	end


BattleResort_EventScript_BeachTourist::
# 325 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_BeachTourist_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BeachSailor::
# 329 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_BeachSailor_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BeachPokefan::
# 333 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_BeachPokefan_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BeachWingull::
# 337 "data/maps/BattleResort/scripts.pory"
	lock
# 338 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 339 "data/maps/BattleResort/scripts.pory"
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
# 340 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_BeachWingull_Text_0
# 341 "data/maps/BattleResort/scripts.pory"
	waitmoncry
# 342 "data/maps/BattleResort/scripts.pory"
	release
	end


BattleResort_EventScript_Sign_Text_0:
# 20 "data/maps/BattleResort/scripts.pory"
	.string "Battle Resort\n"
	.string "“Peace, quiet and a sea view.”$"

BattleResort_EventScript_InnSign_Text_0:
# 24 "data/maps/BattleResort/scripts.pory"
	.string "The Cove Inn\n"
	.string "Rooms, baths and breakfast$"

BattleResort_EventScript_ExchangeSign_Text_0:
# 28 "data/maps/BattleResort/scripts.pory"
	.string "Exchange Corner\n"
	.string "Spend your Battle Points here!$"

BattleResort_EventScript_CafeSign_Text_0:
# 32 "data/maps/BattleResort/scripts.pory"
	.string "Café Kopi Kosong\n"
	.string "One battle a day with our guest$"

BattleResort_EventScript_FurnitureDoor_Text_0:
# 37 "data/maps/BattleResort/scripts.pory"
	.string "Pula Interiors\n"
	.string "Furniture for the house with\l"
	.string "everything$"

BattleResort_EventScript_FurnitureDoor_Text_1:
# 39 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Through the window, there's\n"
	.string "furniture under dust sheets.$"

BattleResort_EventScript_PalaceDoor_Text_0:
# 45 "data/maps/BattleResort/scripts.pory"
	.string "The Ribbon Syndicate\n"
	.string "Members only. Ribbons must be worn.$"

BattleResort_EventScript_PalaceDoor_Text_1:
# 47 "data/maps/BattleResort/scripts.pory"
	.string "The old palace is shut. The bolts\n"
	.string "haven't been drawn in years.$"

BattleResort_EventScript_ContestDoor_Text_0:
# 53 "data/maps/BattleResort/scripts.pory"
	.string "Battle Resort Contest Hall\n"
	.string "Cool, Beauty, Cute, Smart and Tough!$"

BattleResort_EventScript_ContestDoor_Text_1:
# 55 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Inside there's one big,\n"
	.string "empty room.$"

BattleResort_EventScript_Sailor_Text_0:
# 60 "data/maps/BattleResort/scripts.pory"
	.string "I used to row the guests over from\n"
	.string "Corral City. Then they built the\l"
	.string "boardwalk. Now I just sit here and look\l"
	.string "nautical.$"

BattleResort_EventScript_Gentleman_Text_0:
# 65 "data/maps/BattleResort/scripts.pory"
	.string "I came here to be alone. Yesterday I\n"
	.string "judged a sandcastle competition. I've\l"
	.string "never been so happy.$"

BattleResort_EventScript_Gentleman_Text_1:
# 67 "data/maps/BattleResort/scripts.pory"
	.string "Three people said good morning to me\n"
	.string "today. Three! I'm paying for peace and\l"
	.string "quiet.$"

BattleResort_EventScript_Gentleman_Text_2:
# 69 "data/maps/BattleResort/scripts.pory"
	.string "Hardly anybody lives here yet. That's\n"
	.string "exactly what I'm paying for.$"

BattleResort_EventScript_Lass_Text_0:
# 75 "data/maps/BattleResort/scripts.pory"
	.string "You're the one with the keys! What's it\n"
	.string "like in there? Is it all gold?$"

BattleResort_EventScript_Lass_Text_1:
# 77 "data/maps/BattleResort/scripts.pory"
	.string "That big house lights up every night.\n"
	.string "I've never seen anyone go in.$"

BattleResort_EventScript_OldMan_Text_0:
# 83 "data/maps/BattleResort/scripts.pory"
	.string "I said it needed people. I didn't say how\n"
	.string "many. Can't hear myself think!\l"
	.string "Marvellous.$"

BattleResort_EventScript_OldMan_Text_1:
# 85 "data/maps/BattleResort/scripts.pory"
	.string "Hear that? Voices. Keep going with that\n"
	.string "villa of yours. This is how a town\l"
	.string "starts.$"

BattleResort_EventScript_OldMan_Text_2:
# 87 "data/maps/BattleResort/scripts.pory"
	.string "They painted it, they polished it, and\n"
	.string "nobody moved in. A town needs people,\l"
	.string "not just houses.$"

BattleResort_EventScript_OldWoman_Text_0:
# 93 "data/maps/BattleResort/scripts.pory"
	.string "There's music in the old palace again!\n"
	.string "They won't let me in without a ribbon, so\l"
	.string "I listen from here.$"

BattleResort_EventScript_OldWoman_Text_1:
# 95 "data/maps/BattleResort/scripts.pory"
	.string "The old palace was here long before the\n"
	.string "houses. There was music in it once.$"

BattleResort_EventScript_Cook_Text_0:
# 101 "data/maps/BattleResort/scripts.pory"
	.string "Forty breakfasts this morning! Forty!\n"
	.string "Yours is on the house, if there's any\l"
	.string "left.$"

BattleResort_EventScript_Cook_Text_1:
# 103 "data/maps/BattleResort/scripts.pory"
	.string "The inn's breakfast is famous! Well, it\n"
	.string "will be. Once somebody stays there.$"

BattleResort_EventScript_Visitor1_Text_0:
# 113 "data/maps/BattleResort/scripts.pory"
	.string "What a party! I told one person. Just\n"
	.string "the one.$"

BattleResort_EventScript_Visitor1_Text_1:
# 123 "data/maps/BattleResort/scripts.pory"
	.string "Is this your house? Somebody said the\n"
	.string "{STR_VAR_1}'s lovely. We came all the\l"
	.string "way from Corral City to look at it from\l"
	.string "out here.$"

BattleResort_EventScript_Visitor1_Text_2:
# 125 "data/maps/BattleResort/scripts.pory"
	.string "Is this your house? Somebody said it\n"
	.string "was lovely inside. We came all the way\l"
	.string "from Corral City to look at it from out\l"
	.string "here.$"

BattleResort_EventScript_OfferParty_Text_0:
# 134 "data/maps/BattleResort/scripts.pory"
	.string "Two whole rooms done! You know what\n"
	.string "that means? A housewarming party!\p"
	.string "Just say the word and I'll tell\n"
	.string "everyone. Shall I?$"

BattleResort_EventScript_OfferParty_Text_1:
# 136 "data/maps/BattleResort/scripts.pory"
	.string "Shy? It'll keep. I'll be right here.$"

BattleResort_EventScript_OfferParty_Text_2:
# 140 "data/maps/BattleResort/scripts.pory"
	.string "Leave it to me! Go and put something\n"
	.string "nice on.$"

BattleResort_EventScript_PartyChair_Text_0:
# 159 "data/maps/BattleResort/scripts.pory"
	.string "So you're our host! I'm Madam Goh. I run\n"
	.string "the Ribbon Syndicate, for Pokémon of\l"
	.string "distinction.\p"
	.string "We've been looking for somewhere with a\n"
	.string "view. And there's a palace over there\l"
	.string "with nobody in it.\p"
	.string "Enjoy your party. By the time you're\n"
	.string "back from your next trip, you'll have\l"
	.string "new neighbours.$"

BattleResort_EventScript_PartyChef_Text_0:
# 163 "data/maps/BattleResort/scripts.pory"
	.string "I said the inn's food would be famous\n"
	.string "one day. I've made four hundred prawn\l"
	.string "toasts. I have about six left.$"

BattleResort_EventScript_PartyReporter_Text_0:
# 167 "data/maps/BattleResort/scripts.pory"
	.string "“Sleepy Resort Wakes Up!” No, wait.\n"
	.string "“Party of the Year!” Can I put you down\l"
	.string "as “mysterious owner”?$"

BattleResort_EventScript_PartyLudicolo_Text_0:
# 175 "data/maps/BattleResort/scripts.pory"
	.string "Ludicolo hasn't stopped dancing since\n"
	.string "it got here. Nobody's sure who invited\l"
	.string "it.$"

BattleResort_EventScript_PartySeng_Text_0:
# 182 "data/maps/BattleResort/scripts.pory"
	.string "Is this your place? And to think you\n"
	.string "started out with one muddy bed and a\l"
	.string "borrowed hoe!\p"
	.string "I brought you a pumpkin. I ate some of\n"
	.string "it on the train.$"

BattleResort_EventScript_PartyDeng_Text_0:
# 186 "data/maps/BattleResort/scripts.pory"
	.string "You could fit my whole herd on this lawn.\n"
	.string "I'm not asking. I'm only saying it'd fit.$"

BattleResort_EventScript_PartyHaru_Text_0:
# 190 "data/maps/BattleResort/scripts.pory"
	.string "{PLAYER}! I can't believe this is all\n"
	.string "yours. I've got a whole League to look\l"
	.string "after, and I still don't have a pool.$"

BattleResort_EventScript_PartyShelly_Text_0:
# 194 "data/maps/BattleResort/scripts.pory"
	.string "Don't look at me like that. I was\n"
	.string "invited. I'm only here for the prawn\l"
	.string "toast.$"

BattleResort_EventScript_Member1_Text_0:
# 200 "data/maps/BattleResort/scripts.pory"
	.string "Delcatty has four ribbons. I have none.\n"
	.string "Guess which of us gets the good chair.$"

BattleResort_EventScript_Member2_Text_0:
# 204 "data/maps/BattleResort/scripts.pory"
	.string "I came for a weekend with the\n"
	.string "Syndicate, and I've taken the house for\l"
	.string "a year. It's the air. And the spa.$"

BattleResort_EventScript_Member3_Text_0:
# 208 "data/maps/BattleResort/scripts.pory"
	.string "If you want a seat in the café these\n"
	.string "days, you'd better get there early.$"

BattleResort_EventScript_Visitor2_Text_0:
# 212 "data/maps/BattleResort/scripts.pory"
	.string "We're not being nosy. We're being\n"
	.string "appreciative.$"

BattleResort_EventScript_Visitor3_Text_0:
# 216 "data/maps/BattleResort/scripts.pory"
	.string "A garden made of gravel! No watering, no\n"
	.string "weeding. Whoever thought of that is a\l"
	.string "genius.$"

BattleResort_EventScript_Visitor4_Text_0:
# 220 "data/maps/BattleResort/scripts.pory"
	.string "If I stand here I can get the villa, the\n"
	.string "sea and the sunset all in one picture.$"

BattleResort_EventScript_ContestReporter_Text_0:
# 281 "data/maps/BattleResort/scripts.pory"
	.string "We're live from Battle Resort, where the\n"
	.string "contests are back! Not live right now.\l"
	.string "Right now I'm waiting for the van.$"

BattleResort_EventScript_ContestUsher_Text_0:
# 285 "data/maps/BattleResort/scripts.pory"
	.string "Contests all day, every day! Any\n"
	.string "Pokémon can enter. Most of them should\l"
	.string "have a bath first.$"

BattleResort_EventScript_ContestEntrant_Text_0:
# 289 "data/maps/BattleResort/scripts.pory"
	.string "Chin up. Other chin up. Perfect.$"

BattleResort_EventScript_ContestGardevoir_Text_0:
# 296 "data/maps/BattleResort/scripts.pory"
	.string "Gardevoir is far too busy being looked\n"
	.string "at to look at you.$"

BattleResort_EventScript_YachtOwner_Text_0:
# 303 "data/maps/BattleResort/scripts.pory"
	.string "Every berth's taken! I had to tie up\n"
	.string "behind somebody's cousin. You've made\l"
	.string "this place very popular.$"

BattleResort_EventScript_BeachTuberF_Text_0:
# 307 "data/maps/BattleResort/scripts.pory"
	.string "I'm going to bury my brother in the\n"
	.string "sand. He doesn't know yet.$"

BattleResort_EventScript_BeachTuberM_Text_0:
# 311 "data/maps/BattleResort/scripts.pory"
	.string "My sister keeps looking at me and then\n"
	.string "looking at her spade.$"

BattleResort_EventScript_BeachCorsola_Text_0:
# 318 "data/maps/BattleResort/scripts.pory"
	.string "Corsola is sunbathing. It's the only\n"
	.string "thing on the beach that matches the\l"
	.string "towels.$"

BattleResort_EventScript_BeachTourist_Text_0:
# 325 "data/maps/BattleResort/scripts.pory"
	.string "We couldn't get a room, so we brought a\n"
	.string "towel. Then we couldn't get a space for\l"
	.string "the towel.$"

BattleResort_EventScript_BeachSailor_Text_0:
# 329 "data/maps/BattleResort/scripts.pory"
	.string "Lovely boats, all of them. Not one owner\n"
	.string "who knows how to tie a knot.$"

BattleResort_EventScript_BeachPokefan_Text_0:
# 333 "data/maps/BattleResort/scripts.pory"
	.string "I bought an ice cream. I turned round\n"
	.string "for one second.$"

BattleResort_EventScript_BeachWingull_Text_0:
# 340 "data/maps/BattleResort/scripts.pory"
	.string "Wingull has ice cream on its beak, and no\n"
	.string "regrets.$"
