BattleResort_MapScripts::
# 3 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 16 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, BattleResort_MapScripts_MAP_SCRIPT_ON_LOAD
# 13 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleResort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort/scripts.pory"
	setflag FLAG_VISITED_BATTLE_RESORT
# 5 "data/maps/BattleResort/scripts.pory"
	callnative Villa_EnterTown
# 6 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_KEYS, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_PARTY, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/BattleResort/scripts.pory"
	setvar VAR_TEMP_0, 1
	goto BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 10 "data/maps/BattleResort/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_LOAD:
# 17 "data/maps/BattleResort/scripts.pory"
	callnative Villa_OpenDoors
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 14 "data/maps/BattleResort/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, BattleResort_EventScript_PartyMusic
	.2byte 0


BattleResort_EventScript_Sign::
# 22 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_InnSign::
# 26 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_InnSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ExchangeSign::
# 30 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ExchangeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_CafeSign::
# 34 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_CafeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_FurnitureDoor::
# 38 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_FurnitureDoor_1
# 41 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_FurnitureDoor_Text_1, MSGBOX_SIGN
	return

BattleResort_EventScript_FurnitureDoor_1:
# 39 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_FurnitureDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_PalaceDoor::
# 46 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_SYNDICATE, BattleResort_EventScript_PalaceDoor_1
# 49 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PalaceDoor_Text_1, MSGBOX_SIGN
	return

BattleResort_EventScript_PalaceDoor_1:
# 47 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PalaceDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ContestDoor::
# 54 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_Sailor::
# 58 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sailor_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Gentleman::
# 62 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_Gentleman_1
# 65 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_Gentleman_1:
# 63 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Lass::
# 70 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_KEYS, BattleResort_EventScript_Lass_1
# 73 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Lass_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_Lass_1:
# 71 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Lass_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_OldMan::
# 78 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_OldMan_1
# 81 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_OldMan_1:
# 79 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_OldWoman::
# 86 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_SYNDICATE, BattleResort_EventScript_OldWoman_1
# 89 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldWoman_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_OldWoman_1:
# 87 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Cook::
# 94 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Cook_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor1::
# 100 "data/maps/BattleResort/scripts.pory"
	lock
# 101 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 102 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_PARTY, BattleResort_EventScript_Visitor1_2
# 107 "data/maps/BattleResort/scripts.pory"
	callnative Villa_CanHaveParty
# 108 "data/maps/BattleResort/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_EventScript_Visitor1_5
BattleResort_EventScript_Visitor1_4:
# 111 "data/maps/BattleResort/scripts.pory"
	callnative Villa_GetBestRoom
# 112 "data/maps/BattleResort/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_EventScript_Visitor1_8
# 115 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_2
BattleResort_EventScript_Visitor1_7:
# 117 "data/maps/BattleResort/scripts.pory"
	release
	end

BattleResort_EventScript_Visitor1_2:
# 103 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_0
# 104 "data/maps/BattleResort/scripts.pory"
	release
	end

BattleResort_EventScript_Visitor1_5:
# 109 "data/maps/BattleResort/scripts.pory"
	goto BattleResort_EventScript_OfferParty
	goto BattleResort_EventScript_Visitor1_4

BattleResort_EventScript_Visitor1_8:
# 113 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_1
	goto BattleResort_EventScript_Visitor1_7


BattleResort_EventScript_OfferParty::
# 124 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OfferParty_Text_0, MSGBOX_YESNO
# 125 "data/maps/BattleResort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_EventScript_OfferParty_2
# 130 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OfferParty_Text_2
# 131 "data/maps/BattleResort/scripts.pory"
	closemessage
# 132 "data/maps/BattleResort/scripts.pory"
	fadescreen FADE_TO_BLACK
# 133 "data/maps/BattleResort/scripts.pory"
	setflag FLAG_VILLA_PARTY
# 134 "data/maps/BattleResort/scripts.pory"
	playse SE_DING_DONG
# 135 "data/maps/BattleResort/scripts.pory"
	waitse
# 136 "data/maps/BattleResort/scripts.pory"
	delay 40
# 137 "data/maps/BattleResort/scripts.pory"
	warpsilent MAP_BATTLE_RESORT, 18, 14
# 138 "data/maps/BattleResort/scripts.pory"
	waitstate
	end

BattleResort_EventScript_OfferParty_2:
# 126 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OfferParty_Text_1
# 127 "data/maps/BattleResort/scripts.pory"
	release
	end


BattleResort_EventScript_PartyMusic::
# 143 "data/maps/BattleResort/scripts.pory"
	setvar VAR_TEMP_1, 2
# 144 "data/maps/BattleResort/scripts.pory"
	playbgm MUS_SAFARI_ZONE, FALSE
	end


BattleResort_EventScript_PartyChair::
# 149 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyChair_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyChef::
# 153 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyChef_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyReporter::
# 157 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyReporter_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyLudicolo::
# 161 "data/maps/BattleResort/scripts.pory"
	lock
# 162 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 163 "data/maps/BattleResort/scripts.pory"
	waitse
# 164 "data/maps/BattleResort/scripts.pory"
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
# 165 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyLudicolo_Text_0
# 166 "data/maps/BattleResort/scripts.pory"
	waitmoncry
# 167 "data/maps/BattleResort/scripts.pory"
	release
	end


BattleResort_EventScript_PartySeng::
# 172 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartySeng_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyDeng::
# 176 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyDeng_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyHaru::
# 180 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyHaru_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_PartyShelly::
# 184 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PartyShelly_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Member1::
# 190 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Member1_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Member2::
# 194 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Member2_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Member3::
# 198 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Member3_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor2::
# 202 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor2_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor3::
# 206 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor3_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor4::
# 210 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor4_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BridgeGuard::
# 216 "data/maps/BattleResort/scripts.pory"
	lock
# 217 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 218 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NoVisitors
# 219 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 220 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 221 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_BridgeTrigger::
# 225 "data/maps/BattleResort/scripts.pory"
	lockall
# 226 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceDown
# 227 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceUp
# 228 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 229 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NoVisitors
# 230 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_WalkRight
# 231 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 232 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 233 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


BattleResort_EventScript_StepsGuard::
# 237 "data/maps/BattleResort/scripts.pory"
	lock
# 238 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 239 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NotUpHere
# 240 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 241 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 242 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_StepsTrigger::
# 246 "data/maps/BattleResort/scripts.pory"
	lockall
# 247 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceRight
# 248 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceLeft
# 249 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 250 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NotUpHere
# 251 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_WalkDown
# 252 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 253 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 254 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


# 265 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceRight:
# 265 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_right
	step_end

# 266 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceLeft:
# 266 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_left
	step_end

# 267 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceUp:
# 267 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_up
	step_end

# 268 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceDown:
# 268 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_down
	step_end

# 269 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_WalkRight:
# 269 "data/maps/BattleResort/scripts.pory"
	walk_right
	step_end

# 270 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_WalkDown:
# 270 "data/maps/BattleResort/scripts.pory"
	walk_down
	step_end

BattleResort_EventScript_Sign_Text_0:
# 22 "data/maps/BattleResort/scripts.pory"
	.string "Battle Resort\n"
	.string "“Peace, quiet and a sea view.”$"

BattleResort_EventScript_InnSign_Text_0:
# 26 "data/maps/BattleResort/scripts.pory"
	.string "The Cove Inn\n"
	.string "Rooms, baths and breakfast$"

BattleResort_EventScript_ExchangeSign_Text_0:
# 30 "data/maps/BattleResort/scripts.pory"
	.string "Exchange Corner\n"
	.string "Spend your Battle Points here!$"

BattleResort_EventScript_CafeSign_Text_0:
# 34 "data/maps/BattleResort/scripts.pory"
	.string "Café Kopi Kosong\n"
	.string "One battle a day with our guest$"

BattleResort_EventScript_FurnitureDoor_Text_0:
# 39 "data/maps/BattleResort/scripts.pory"
	.string "Pula Interiors\n"
	.string "Furniture for the house with\l"
	.string "everything$"

BattleResort_EventScript_FurnitureDoor_Text_1:
# 41 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Through the window, there's\n"
	.string "furniture under dust sheets.$"

BattleResort_EventScript_PalaceDoor_Text_0:
# 47 "data/maps/BattleResort/scripts.pory"
	.string "The Ribbon Syndicate\n"
	.string "Members only. Ribbons must be worn.$"

BattleResort_EventScript_PalaceDoor_Text_1:
# 49 "data/maps/BattleResort/scripts.pory"
	.string "The old palace is shut. The bolts\n"
	.string "haven't been drawn in years.$"

BattleResort_EventScript_ContestDoor_Text_0:
# 54 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Inside there's one big,\n"
	.string "empty room.$"

BattleResort_EventScript_Sailor_Text_0:
# 58 "data/maps/BattleResort/scripts.pory"
	.string "I used to row the guests over from\n"
	.string "Corral City. Then they built the\l"
	.string "boardwalk. Now I just sit here and look\l"
	.string "nautical.$"

BattleResort_EventScript_Gentleman_Text_0:
# 63 "data/maps/BattleResort/scripts.pory"
	.string "Three people said good morning to me\n"
	.string "today. Three! I'm paying for peace and\l"
	.string "quiet.$"

BattleResort_EventScript_Gentleman_Text_1:
# 65 "data/maps/BattleResort/scripts.pory"
	.string "Hardly anybody lives here yet. That's\n"
	.string "exactly what I'm paying for.$"

BattleResort_EventScript_Lass_Text_0:
# 71 "data/maps/BattleResort/scripts.pory"
	.string "You're the one with the keys! What's it\n"
	.string "like in there? Is it all gold?$"

BattleResort_EventScript_Lass_Text_1:
# 73 "data/maps/BattleResort/scripts.pory"
	.string "That big house lights up every night.\n"
	.string "I've never seen anyone go in.$"

BattleResort_EventScript_OldMan_Text_0:
# 79 "data/maps/BattleResort/scripts.pory"
	.string "Hear that? Voices. Keep going with that\n"
	.string "villa of yours. This is how a town\l"
	.string "starts.$"

BattleResort_EventScript_OldMan_Text_1:
# 81 "data/maps/BattleResort/scripts.pory"
	.string "They painted it, they polished it, and\n"
	.string "nobody moved in. A town needs people,\l"
	.string "not just houses.$"

BattleResort_EventScript_OldWoman_Text_0:
# 87 "data/maps/BattleResort/scripts.pory"
	.string "There's music in the old palace again!\n"
	.string "They won't let me in without a ribbon, so\l"
	.string "I listen from here.$"

BattleResort_EventScript_OldWoman_Text_1:
# 89 "data/maps/BattleResort/scripts.pory"
	.string "The old palace was here long before the\n"
	.string "houses. There was music in it once.$"

BattleResort_EventScript_Cook_Text_0:
# 94 "data/maps/BattleResort/scripts.pory"
	.string "The inn's breakfast is famous! Well, it\n"
	.string "will be. Once somebody stays there.$"

BattleResort_EventScript_Visitor1_Text_0:
# 103 "data/maps/BattleResort/scripts.pory"
	.string "What a party! I told one person. Just\n"
	.string "the one.$"

BattleResort_EventScript_Visitor1_Text_1:
# 113 "data/maps/BattleResort/scripts.pory"
	.string "Is this your house? Somebody said the\n"
	.string "{STR_VAR_1}'s lovely. We came all the\l"
	.string "way from Corral City to look at it from\l"
	.string "out here.$"

BattleResort_EventScript_Visitor1_Text_2:
# 115 "data/maps/BattleResort/scripts.pory"
	.string "Is this your house? Somebody said it\n"
	.string "was lovely inside. We came all the way\l"
	.string "from Corral City to look at it from out\l"
	.string "here.$"

BattleResort_EventScript_OfferParty_Text_0:
# 124 "data/maps/BattleResort/scripts.pory"
	.string "Two whole rooms done! You know what\n"
	.string "that means? A housewarming party!\p"
	.string "Just say the word and I'll tell\n"
	.string "everyone. Shall I?$"

BattleResort_EventScript_OfferParty_Text_1:
# 126 "data/maps/BattleResort/scripts.pory"
	.string "Shy? It'll keep. I'll be right here.$"

BattleResort_EventScript_OfferParty_Text_2:
# 130 "data/maps/BattleResort/scripts.pory"
	.string "Leave it to me! Go and put something\n"
	.string "nice on.$"

BattleResort_EventScript_PartyChair_Text_0:
# 149 "data/maps/BattleResort/scripts.pory"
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
# 153 "data/maps/BattleResort/scripts.pory"
	.string "I said the inn's food would be famous\n"
	.string "one day. I've made four hundred prawn\l"
	.string "toasts. I have about six left.$"

BattleResort_EventScript_PartyReporter_Text_0:
# 157 "data/maps/BattleResort/scripts.pory"
	.string "“Sleepy Resort Wakes Up!” No, wait.\n"
	.string "“Party of the Year!” Can I put you down\l"
	.string "as “mysterious owner”?$"

BattleResort_EventScript_PartyLudicolo_Text_0:
# 165 "data/maps/BattleResort/scripts.pory"
	.string "Ludicolo hasn't stopped dancing since\n"
	.string "it got here. Nobody's sure who invited\l"
	.string "it.$"

BattleResort_EventScript_PartySeng_Text_0:
# 172 "data/maps/BattleResort/scripts.pory"
	.string "Is this your place? And to think you\n"
	.string "started out with one muddy bed and a\l"
	.string "borrowed hoe!\p"
	.string "I brought you a pumpkin. I ate some of\n"
	.string "it on the train.$"

BattleResort_EventScript_PartyDeng_Text_0:
# 176 "data/maps/BattleResort/scripts.pory"
	.string "You could fit my whole herd on this lawn.\n"
	.string "I'm not asking. I'm only saying it'd fit.$"

BattleResort_EventScript_PartyHaru_Text_0:
# 180 "data/maps/BattleResort/scripts.pory"
	.string "{PLAYER}! I can't believe this is all\n"
	.string "yours. I've got a whole League to look\l"
	.string "after, and I still don't have a pool.$"

BattleResort_EventScript_PartyShelly_Text_0:
# 184 "data/maps/BattleResort/scripts.pory"
	.string "Don't look at me like that. I was\n"
	.string "invited. I'm only here for the prawn\l"
	.string "toast.$"

BattleResort_EventScript_Member1_Text_0:
# 190 "data/maps/BattleResort/scripts.pory"
	.string "Delcatty has four ribbons. I have none.\n"
	.string "Guess which of us gets the good chair.$"

BattleResort_EventScript_Member2_Text_0:
# 194 "data/maps/BattleResort/scripts.pory"
	.string "I came for a weekend with the\n"
	.string "Syndicate, and I've taken the house for\l"
	.string "a year. It's the air. And the spa.$"

BattleResort_EventScript_Member3_Text_0:
# 198 "data/maps/BattleResort/scripts.pory"
	.string "If you want a seat in the café these\n"
	.string "days, you'd better get there early.$"

BattleResort_EventScript_Visitor2_Text_0:
# 202 "data/maps/BattleResort/scripts.pory"
	.string "We're not being nosy. We're being\n"
	.string "appreciative.$"

BattleResort_EventScript_Visitor3_Text_0:
# 206 "data/maps/BattleResort/scripts.pory"
	.string "A garden made of gravel! No watering, no\n"
	.string "weeding. Whoever thought of that is a\l"
	.string "genius.$"

BattleResort_EventScript_Visitor4_Text_0:
# 210 "data/maps/BattleResort/scripts.pory"
	.string "If I stand here I can get the villa, the\n"
	.string "sea and the sunset all in one picture.$"

BattleResort_Text_NoVisitors::
# 257 "data/maps/BattleResort/scripts.pory"
	.string "The owner isn't receiving visitors.$"

BattleResort_Text_NotUpHere::
# 261 "data/maps/BattleResort/scripts.pory"
	.string "How did you get past the bridge?\p"
	.string "Never mind. The owner isn't receiving\n"
	.string "visitors, wet or dry.$"
