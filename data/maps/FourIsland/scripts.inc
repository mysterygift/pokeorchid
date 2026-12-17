FourIsland_MapScripts::
# 2 "data/maps/FourIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FourIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/FourIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FourIsland_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FourIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FourIsland/scripts.pory"
	setflag FLAG_VISITED_FOUR_ISLAND
# 4 "data/maps/FourIsland/scripts.pory"
	compare VAR_SEVII_FOUR, SEVII_FOUR_LAPRAS_OUT
	goto_if_ne FourIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FourIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/FourIsland/scripts.pory"
	setflag FLAG_TEMP_11
	return

FourIsland_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 9 "data/maps/FourIsland/scripts.pory"
	map_script_2 VAR_SEVII_FOUR, SEVII_FOUR_LAPRAS_OUT, FourIsland_EventScript_LoreleiByPond
	.2byte 0


FourIsland_EventScript_LoreleiByPond::
# 15 "data/maps/FourIsland/scripts.pory"
	lockall
# 16 "data/maps/FourIsland/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 17 "data/maps/FourIsland/scripts.pory"
	waitmovement 0
# 18 "data/maps/FourIsland/scripts.pory"
	delay 20
# 19 "data/maps/FourIsland/scripts.pory"
	playse SE_M_DIVE
# 20 "data/maps/FourIsland/scripts.pory"
	playmoncry SPECIES_LAPRAS, CRY_MODE_NORMAL
# 21 "data/maps/FourIsland/scripts.pory"
	waitmoncry
# 22 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_LoreleiByPond_Text_0
# 23 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_LoreleiByPond_Text_1
# 24 "data/maps/FourIsland/scripts.pory"
	closemessage
# 25 "data/maps/FourIsland/scripts.pory"
	applymovement LOCALID_FOUR_ISLAND_LORELEI, Common_Movement_FacePlayer
# 26 "data/maps/FourIsland/scripts.pory"
	waitmovement 0
# 27 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_LoreleiByPond_Text_2
# 28 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_LoreleiByPond_Text_3
# 29 "data/maps/FourIsland/scripts.pory"
	closemessage
# 30 "data/maps/FourIsland/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 31 "data/maps/FourIsland/scripts.pory"
	removeobject LOCALID_FOUR_ISLAND_LORELEI
# 32 "data/maps/FourIsland/scripts.pory"
	removeobject LOCALID_FOUR_ISLAND_LAPRAS
# 33 "data/maps/FourIsland/scripts.pory"
	setflag FLAG_TEMP_11
# 34 "data/maps/FourIsland/scripts.pory"
	setvar VAR_SEVII_FOUR, SEVII_FOUR_GYM_OPEN
# 35 "data/maps/FourIsland/scripts.pory"
	delay 30
# 36 "data/maps/FourIsland/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 37 "data/maps/FourIsland/scripts.pory"
	releaseall
	end


FourIsland_EventScript_GymNotice::
# 43 "data/maps/FourIsland/scripts.pory"
	lockall
# 44 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_GymNotice_Text_0
# 45 "data/maps/FourIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, FourIsland_EventScript_GymNotice_3
FourIsland_EventScript_GymNotice_1:
# 48 "data/maps/FourIsland/scripts.pory"
	releaseall
	end

FourIsland_EventScript_GymNotice_2:
# 46 "data/maps/FourIsland/scripts.pory"
	setvar VAR_SEVII_FOUR, SEVII_FOUR_ASKED
	goto FourIsland_EventScript_GymNotice_1

FourIsland_EventScript_GymNotice_3:
# 45 "data/maps/FourIsland/scripts.pory"
	compare VAR_SEVII_FOUR, 0
	goto_if_eq FourIsland_EventScript_GymNotice_2
	goto FourIsland_EventScript_GymNotice_1


FourIsland_EventScript_DaycareMan::
# 53 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_DaycareMan_Text_0, MSGBOX_NPC
	return


FourIsland_EventScript_Doduo::
# 57 "data/maps/FourIsland/scripts.pory"
	lock
# 58 "data/maps/FourIsland/scripts.pory"
	faceplayer
# 59 "data/maps/FourIsland/scripts.pory"
	waitse
# 60 "data/maps/FourIsland/scripts.pory"
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
# 61 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_Doduo_Text_0
# 62 "data/maps/FourIsland/scripts.pory"
	waitmoncry
# 63 "data/maps/FourIsland/scripts.pory"
	release
	return


FourIsland_EventScript_NidoranF::
# 67 "data/maps/FourIsland/scripts.pory"
	lock
# 68 "data/maps/FourIsland/scripts.pory"
	faceplayer
# 69 "data/maps/FourIsland/scripts.pory"
	waitse
# 70 "data/maps/FourIsland/scripts.pory"
	playmoncry SPECIES_NIDORAN_F, CRY_MODE_NORMAL
# 71 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_NidoranF_Text_0
# 72 "data/maps/FourIsland/scripts.pory"
	waitmoncry
# 73 "data/maps/FourIsland/scripts.pory"
	release
	return


FourIsland_EventScript_NidoranM::
# 77 "data/maps/FourIsland/scripts.pory"
	lock
# 78 "data/maps/FourIsland/scripts.pory"
	faceplayer
# 79 "data/maps/FourIsland/scripts.pory"
	waitse
# 80 "data/maps/FourIsland/scripts.pory"
	playmoncry SPECIES_NIDORAN_M, CRY_MODE_NORMAL
# 81 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_NidoranM_Text_0
# 82 "data/maps/FourIsland/scripts.pory"
	waitmoncry
# 83 "data/maps/FourIsland/scripts.pory"
	release
	return


FourIsland_EventScript_Psyduck::
# 87 "data/maps/FourIsland/scripts.pory"
	lock
# 88 "data/maps/FourIsland/scripts.pory"
	faceplayer
# 89 "data/maps/FourIsland/scripts.pory"
	waitse
# 90 "data/maps/FourIsland/scripts.pory"
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
# 91 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_Psyduck_Text_0
# 92 "data/maps/FourIsland/scripts.pory"
	waitmoncry
# 93 "data/maps/FourIsland/scripts.pory"
	release
	return


FourIsland_EventScript_OldWoman::
# 97 "data/maps/FourIsland/scripts.pory"
	compare VAR_SEVII_FOUR, SEVII_FOUR_GYM_OPEN
	goto_if_ge FourIsland_EventScript_OldWoman_1
# 100 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_OldWoman_Text_1, MSGBOX_NPC
	return

FourIsland_EventScript_OldWoman_1:
# 98 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


FourIsland_EventScript_FatMan::
# 105 "data/maps/FourIsland/scripts.pory"
	compare VAR_SEVII_FOUR, SEVII_FOUR_GYM_OPEN
	goto_if_ge FourIsland_EventScript_FatMan_1
# 107 "data/maps/FourIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, FourIsland_EventScript_FatMan_2
# 110 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_FatMan_Text_2, MSGBOX_NPC
	return

FourIsland_EventScript_FatMan_1:
# 106 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_FatMan_Text_0, MSGBOX_NPC
	return

FourIsland_EventScript_FatMan_2:
# 108 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_FatMan_Text_1, MSGBOX_NPC
	return


FourIsland_EventScript_LittleGirl::
# 115 "data/maps/FourIsland/scripts.pory"
	compare VAR_SEVII_FOUR, SEVII_FOUR_GYM_OPEN
	goto_if_ge FourIsland_EventScript_LittleGirl_1
# 118 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_LittleGirl_Text_1, MSGBOX_NPC
	return

FourIsland_EventScript_LittleGirl_1:
# 116 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_LittleGirl_Text_0, MSGBOX_NPC
	return


FourIsland_EventScript_IslandSign::
# 123 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


FourIsland_EventScript_LoreleisHouseSign::
# 128 "data/maps/FourIsland/scripts.pory"
	msgbox FourIsland_EventScript_LoreleisHouseSign_Text_0, MSGBOX_SIGN
	return


FourIsland_EventScript_LoreleiByPond_Text_0:
# 22 "data/maps/FourIsland/scripts.pory"
	.string "Lapras: Kyuuu!$"

FourIsland_EventScript_LoreleiByPond_Text_1:
# 23 "data/maps/FourIsland/scripts.pory"
	.string "There. She's swimming. Let her be for a\n"
	.string "moment.\p"
	.string "That chamber has stood for longer than\n"
	.string "there have been people on this island,\l"
	.string "and it went in a minute and a half.$"

FourIsland_EventScript_LoreleiByPond_Text_2:
# 27 "data/maps/FourIsland/scripts.pory"
	.string "I put my hand in the water as it came up.\n"
	.string "It was warm. Not cool. Warm, like a bath.\p"
	.string "Ice cutters don't do that. They only\n"
	.string "made the holes for it to come in by. The\l"
	.string "heat is in the sea, and the current that\l"
	.string "carries it comes from the direction of\l"
	.string "Mt. Ember.\p"
	.string "I've written to people about it for a\n"
	.string "year. They tell me it's a lovely summer.$"

FourIsland_EventScript_LoreleiByPond_Text_3:
# 28 "data/maps/FourIsland/scripts.pory"
	.string "You were quiet when it mattered. Most\n"
	.string "people aren't.\p"
	.string "I came home to a notice about a League,\n"
	.string "and I put it in a drawer. I'll take it out\l"
	.string "again. Come and see me at the Gym. Bring\l"
	.string "a coat.$"

FourIsland_EventScript_GymNotice_Text_0:
# 44 "data/maps/FourIsland/scripts.pory"
	.string "There's a note on the door, pinned\n"
	.string "exactly straight.\p"
	.string "“I am in Icefall Cave. If it can wait, let\n"
	.string "it wait. If it can't, bring a Pokémon\l"
	.string "that can climb a waterfall. Lorelei”$"

FourIsland_EventScript_DaycareMan_Text_0:
# 53 "data/maps/FourIsland/scripts.pory"
	.string "We look after Pokémon while their\n"
	.string "Trainers explore the islands.$"

FourIsland_EventScript_Doduo_Text_0:
# 61 "data/maps/FourIsland/scripts.pory"
	.string "Doduo: Mrrrr!$"

FourIsland_EventScript_NidoranF_Text_0:
# 71 "data/maps/FourIsland/scripts.pory"
	.string "Nidoran: Gyaoo!$"

FourIsland_EventScript_NidoranM_Text_0:
# 81 "data/maps/FourIsland/scripts.pory"
	.string "Nidoran: Grrr!$"

FourIsland_EventScript_Psyduck_Text_0:
# 91 "data/maps/FourIsland/scripts.pory"
	.string "Psyduck: Pii-pii!$"

FourIsland_EventScript_OldWoman_Text_0:
# 98 "data/maps/FourIsland/scripts.pory"
	.string "They say part of the ice cave fell in,\n"
	.string "and Lorelei brought a Lapras out of it.\l"
	.string "She'll tell you it was nothing. It wasn't\l"
	.string "nothing!$"

FourIsland_EventScript_OldWoman_Text_1:
# 100 "data/maps/FourIsland/scripts.pory"
	.string "The ice cave across the water has\n"
	.string "always stayed frozen, all year round.\l"
	.string "This is the first summer I've heard it\l"
	.string "drip.$"

FourIsland_EventScript_FatMan_Text_0:
# 106 "data/maps/FourIsland/scripts.pory"
	.string "Lorelei's back at the Gym. She walked\n"
	.string "past me soaked to the skin and said\l"
	.string "“good afternoon”, as if nothing had\l"
	.string "happened!$"

FourIsland_EventScript_FatMan_Text_1:
# 108 "data/maps/FourIsland/scripts.pory"
	.string "Lorelei's been in that cave since\n"
	.string "yesterday. Some men went in with saws,\l"
	.string "to cut ice for the hotels, and she\l"
	.string "wasn't pleased.\p"
	.string "I'd go in and help, but you have to Surf,\n"
	.string "and then there's a waterfall. I've only\l"
	.string "just had my lunch.$"

FourIsland_EventScript_FatMan_Text_2:
# 110 "data/maps/FourIsland/scripts.pory"
	.string "Lorelei lives on this island. She picks\n"
	.string "up litter off the beach every morning,\l"
	.string "and she doesn't like it if you notice.$"

FourIsland_EventScript_LittleGirl_Text_0:
# 116 "data/maps/FourIsland/scripts.pory"
	.string "I gave the Lapras a Berry, and she ate\n"
	.string "it out of my hand! Lorelei said not to.\l"
	.string "Then she gave me another Berry.$"

FourIsland_EventScript_LittleGirl_Text_1:
# 118 "data/maps/FourIsland/scripts.pory"
	.string "I'm building a snow Pokémon out of ice\n"
	.string "from the cave! It keeps melting…$"

FourIsland_EventScript_IslandSign_Text_0:
# 123 "data/maps/FourIsland/scripts.pory"
	.string "Four Island\n"
	.string "Floe Island. The ice cave lies across\l"
	.string "the water.$"

FourIsland_EventScript_LoreleisHouseSign_Text_0:
# 128 "data/maps/FourIsland/scripts.pory"
	.string "Lorelei's house$"
