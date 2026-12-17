# 1 "data/maps/TelokTown/scripts.pory"

# 2 "data/maps/TelokTown/scripts.pory"
TelokTown_MapScripts::
# 3 "data/maps/TelokTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TelokTown_OnTransition
# 4 "data/maps/TelokTown/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TelokTown_OnFrame
# 5 "data/maps/TelokTown/scripts.pory"
	.byte 0
# 6 "data/maps/TelokTown/scripts.pory"

# 7 "data/maps/TelokTown/scripts.pory"
TelokTown_OnTransition:
# 8 "data/maps/TelokTown/scripts.pory"
	setflag FLAG_VISITED_TELOK_TOWN
# 9 "data/maps/TelokTown/scripts.pory"
	call_if_ne VAR_TELOK_TOWN_STATE, 0, TelokTown_EventScript_HideAide
# 10 "data/maps/TelokTown/scripts.pory"
	call_if_set FLAG_SYS_GAME_CLEAR, TelokTown_EventScript_ReadySternCall
# 11 "data/maps/TelokTown/scripts.pory"
	call ChoiStory_EventScript_PlaceTelok
# 12 "data/maps/TelokTown/scripts.pory"
	end
# 13 "data/maps/TelokTown/scripts.pory"

# 14 "data/maps/TelokTown/scripts.pory"
@ A new Champion continues in Telok Town, so Captain Stern's call about Tiksi comes here (VAR_TIKSI_STORY).
# 15 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_ReadySternCall:
# 16 "data/maps/TelokTown/scripts.pory"
	goto_if_ne VAR_TIKSI_STORY, 0, Common_EventScript_NopReturn
# 17 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 1
# 18 "data/maps/TelokTown/scripts.pory"
	return
# 19 "data/maps/TelokTown/scripts.pory"

# 20 "data/maps/TelokTown/scripts.pory"
TelokTown_OnFrame:
# 21 "data/maps/TelokTown/scripts.pory"
	map_script_2 VAR_TIKSI_STORY, 1, TelokTown_EventScript_SternCall
# 22 "data/maps/TelokTown/scripts.pory"
	.2byte 0
# 23 "data/maps/TelokTown/scripts.pory"

# 24 "data/maps/TelokTown/scripts.pory"
@ The aide has gone into Palm Labs; FLAG_TEMP_1 is the aide's hide flag (temp flags reset on every map load)
# 25 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_HideAide:
# 26 "data/maps/TelokTown/scripts.pory"
	setflag FLAG_TEMP_1
# 27 "data/maps/TelokTown/scripts.pory"
	return
# 28 "data/maps/TelokTown/scripts.pory"

# 29 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_TownSign::
# 30 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_TownSign, MSGBOX_SIGN
# 31 "data/maps/TelokTown/scripts.pory"
	end
# 32 "data/maps/TelokTown/scripts.pory"

# 33 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_ExistentialMan::
# 34 "data/maps/TelokTown/scripts.pory"
	lock
# 35 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 36 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_SavingMyProgress, MSGBOX_NPC
# 37 "data/maps/TelokTown/scripts.pory"
	delay 60
# 38 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_WaitWhat, MSGBOX_NPC
# 39 "data/maps/TelokTown/scripts.pory"
	release
# 40 "data/maps/TelokTown/scripts.pory"
	end
# 41 "data/maps/TelokTown/scripts.pory"

# 42 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_SavingMyProgress:
# 43 "data/maps/TelokTown/scripts.pory"
	.string "I want to take a rest, so I'm saving my\n"
# 44 "data/maps/TelokTown/scripts.pory"
	.string "progress.$"
# 45 "data/maps/TelokTown/scripts.pory"

# 46 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_WaitWhat:
# 47 "data/maps/TelokTown/scripts.pory"
	.string "Wait, what am I talking about?$"
# 48 "data/maps/TelokTown/scripts.pory"

# 49 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_TownSign:
# 50 "data/maps/TelokTown/scripts.pory"
	.string "Telok Town\n"
# 51 "data/maps/TelokTown/scripts.pory"
	.string "“Where new journeys take root.”$"

TelokTown_EventScript_HideSeekBoy::
# 55 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TelokTown_EventScript_HideSeekBoy_2
# 57 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge TelokTown_EventScript_HideSeekBoy_3
# 60 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_2, MSGBOX_NPC
TelokTown_EventScript_HideSeekBoy_1:
# 62 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_HideSeekBoy_2:
# 56 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_0, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1

TelokTown_EventScript_HideSeekBoy_3:
# 58 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_1, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1


TelokTown_EventScript_HideSeekLady::
# 67 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 67 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 69 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge TelokTown_EventScript_HideSeekLady_3
# 72 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_2, MSGBOX_NPC
TelokTown_EventScript_HideSeekLady_1:
# 74 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_HideSeekLady_2:
# 68 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_0, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1

TelokTown_EventScript_HideSeekLady_3:
# 70 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_1, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1


TelokTown_EventScript_ProfessorGuy::
# 79 "data/maps/TelokTown/scripts.pory"
	lock
# 80 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 81 "data/maps/TelokTown/scripts.pory"
	call ChoiStory_EventScript_TelokHint
# 82 "data/maps/TelokTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TelokTown_EventScript_ProfessorGuy_2
# 86 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_ProfessorGuy_Text_0, MSGBOX_NPC
# 87 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_ProfessorGuy_2:
# 83 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_AideTrigger_NoStep::
# 100 "data/maps/TelokTown/scripts.pory"
	lockall
# 101 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 102 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideTrigger_StepUp::
# 106 "data/maps/TelokTown/scripts.pory"
	lockall
# 107 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 108 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideTrigger_StepUp_Movement_0
# 109 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 110 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_Aide::
# 114 "data/maps/TelokTown/scripts.pory"
	lockall
# 115 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 116 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 117 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_Aide_Movement_0
# 118 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 119 "data/maps/TelokTown/scripts.pory"
	delay 24
# 120 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideNotices::
# 124 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 125 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideNotices_Movement_0
# 126 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideNotices_Movement_1
# 127 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 128 "data/maps/TelokTown/scripts.pory"
	delay 24
	return


TelokTown_EventScript_AideLeadsToLab::
# 133 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_AideLeadsToLab_Text_0, MSGBOX_DEFAULT
# 134 "data/maps/TelokTown/scripts.pory"
	closemessage
# 137 "data/maps/TelokTown/scripts.pory"
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
# 138 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_2, 8
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_2
# 140 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_1, 18
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_3
# 143 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_2
TelokTown_EventScript_AideLeadsToLab_1:
# 145 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 146 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_1
# 147 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 150 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_3
# 151 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_4
# 152 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_TELOK_AIDE
# 153 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_PLAYER
# 156 "data/maps/TelokTown/scripts.pory"
	opendoor 31, 6
# 157 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 158 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_5
# 159 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 160 "data/maps/TelokTown/scripts.pory"
	removeobject LOCALID_TELOK_AIDE
# 161 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_6
# 162 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 163 "data/maps/TelokTown/scripts.pory"
	closedoor 31, 6
# 164 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 165 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 1
# 166 "data/maps/TelokTown/scripts.pory"
	warp MAP_TELOK_TOWN_PALM_LABS, 6, 12
	return

TelokTown_EventScript_AideLeadsToLab_2:
# 139 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_0
	goto TelokTown_EventScript_AideLeadsToLab_1

TelokTown_EventScript_AideLeadsToLab_3:
# 141 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_1
	goto TelokTown_EventScript_AideLeadsToLab_1


TelokTown_EventScript_SternCall::
# 170 "data/maps/TelokTown/scripts.pory"
	lockall
# 171 "data/maps/TelokTown/scripts.pory"
	delay 40
# 172 "data/maps/TelokTown/scripts.pory"
	playse SE_POKENAV_CALL
# 173 "data/maps/TelokTown/scripts.pory"
	waitse
# 174 "data/maps/TelokTown/scripts.pory"
	pokenavcall TelokTown_Text_SternCall
# 175 "data/maps/TelokTown/scripts.pory"
	waitmessage
# 176 "data/maps/TelokTown/scripts.pory"
	closemessage
# 177 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 2
# 178 "data/maps/TelokTown/scripts.pory"
	releaseall
	return


# 108 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideTrigger_StepUp_Movement_0:
# 108 "data/maps/TelokTown/scripts.pory"
	walk_up
	step_end

# 117 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_Aide_Movement_0:
# 117 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
	step_end

# 125 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_0:
# 125 "data/maps/TelokTown/scripts.pory"
	face_up
	step_end

# 126 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_1:
# 126 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
# 126 "data/maps/TelokTown/scripts.pory"
	face_down
	step_end

# 139 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_0:
# 139 "data/maps/TelokTown/scripts.pory"
	walk_left
# 139 "data/maps/TelokTown/scripts.pory"
	walk_down
# 139 "data/maps/TelokTown/scripts.pory"
	walk_down
# 139 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 141 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_1:
# 141 "data/maps/TelokTown/scripts.pory"
	walk_down
# 141 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 143 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_2:
# 143 "data/maps/TelokTown/scripts.pory"
	walk_left
# 143 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 150 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_3:
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_up
# 150 "data/maps/TelokTown/scripts.pory"
	walk_up
# 150 "data/maps/TelokTown/scripts.pory"
	walk_up
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
# 150 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 151 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_4:
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_up
# 151 "data/maps/TelokTown/scripts.pory"
	walk_up
# 151 "data/maps/TelokTown/scripts.pory"
	walk_up
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
# 151 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 158 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_5:
# 158 "data/maps/TelokTown/scripts.pory"
	walk_up
# 158 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

# 161 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_6:
# 161 "data/maps/TelokTown/scripts.pory"
	walk_right
# 161 "data/maps/TelokTown/scripts.pory"
	walk_up
# 161 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

TelokTown_EventScript_HideSeekBoy_Text_0:
# 56 "data/maps/TelokTown/scripts.pory"
	.string "We're having a water fight, and A-ma\n"
	.string "started it!$"

TelokTown_EventScript_HideSeekBoy_Text_1:
# 58 "data/maps/TelokTown/scripts.pory"
	.string "A-ma says hide and seek is fine, but\n"
	.string "water fights are not.$"

TelokTown_EventScript_HideSeekBoy_Text_2:
# 60 "data/maps/TelokTown/scripts.pory"
	.string "I'm playing hide and seek with a-ma!\n"
	.string "She's really good at hiding...$"

TelokTown_EventScript_HideSeekLady_Text_0:
# 68 "data/maps/TelokTown/scripts.pory"
	.string "I'm sure I left my glasses around here\n"
	.string "somewhere... I can't see a thing without\l"
	.string "them!$"

TelokTown_EventScript_HideSeekLady_Text_1:
# 70 "data/maps/TelokTown/scripts.pory"
	.string "I found my glasses! They were in the\n"
	.string "bucket. I'd drunk half of it.$"

TelokTown_EventScript_HideSeekLady_Text_2:
# 72 "data/maps/TelokTown/scripts.pory"
	.string "I put a bucket out for the rain, and now\n"
	.string "I can't find that, either.$"

TelokTown_EventScript_ProfessorGuy_Text_0:
# 86 "data/maps/TelokTown/scripts.pory"
	.string "Other than researchers visiting the\n"
	.string "professor's lab, Telok Town is a\l"
	.string "peaceful place.$"

TelokTown_EventScript_AideLeadsToLab_Text_0:
# 133 "data/maps/TelokTown/scripts.pory"
	.string "Ah, you must be {PLAYER}. Professor\n"
	.string "Palm told me you were coming. If you\l"
	.string "just follow me...$"

TelokTown_Text_SternCall::
# 181 "data/maps/TelokTown/scripts.pory"
	.string "STERN: {PLAYER}? Captain\n"
	.string "Stern here, of the Elite Four. I\l"
	.string "hope the new Champion is\l"
	.string "rested.\p"
	.string "The League has found something\n"
	.string "in Wavebreak Town, and I'd\l"
	.string "rather not say what over the\l"
	.string "phone.\p"
	.string "Meet me on the old dock there.\n"
	.string "Bring your strongest team.$"
