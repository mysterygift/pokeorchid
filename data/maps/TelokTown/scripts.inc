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
	call PalmTrain_EventScript_HideFromTelok
# 13 "data/maps/TelokTown/scripts.pory"
	end
# 14 "data/maps/TelokTown/scripts.pory"

# 15 "data/maps/TelokTown/scripts.pory"
@ A new Champion continues in Telok Town, so Captain Stern's call about Tiksi comes here (VAR_TIKSI_STORY).
# 16 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_ReadySternCall:
# 17 "data/maps/TelokTown/scripts.pory"
	goto_if_ne VAR_TIKSI_STORY, 0, Common_EventScript_NopReturn
# 18 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 1
# 19 "data/maps/TelokTown/scripts.pory"
	return
# 20 "data/maps/TelokTown/scripts.pory"

# 21 "data/maps/TelokTown/scripts.pory"
TelokTown_OnFrame:
# 22 "data/maps/TelokTown/scripts.pory"
	map_script_2 VAR_TELOK_TOWN_STATE, 4, TelokTown_EventScript_PalmStationCall
# 23 "data/maps/TelokTown/scripts.pory"
	map_script_2 VAR_TIKSI_STORY, 1, TelokTown_EventScript_SternCall
# 24 "data/maps/TelokTown/scripts.pory"
	.2byte 0
# 25 "data/maps/TelokTown/scripts.pory"

# 26 "data/maps/TelokTown/scripts.pory"
@ The aide has gone into Palm Labs; FLAG_TEMP_1 is the aide's hide flag (temp flags reset on every map load)
# 27 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_HideAide:
# 28 "data/maps/TelokTown/scripts.pory"
	setflag FLAG_TEMP_1
# 29 "data/maps/TelokTown/scripts.pory"
	return
# 30 "data/maps/TelokTown/scripts.pory"

# 31 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_TownSign::
# 32 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_TownSign, MSGBOX_SIGN
# 33 "data/maps/TelokTown/scripts.pory"
	end
# 34 "data/maps/TelokTown/scripts.pory"

# 35 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_ExistentialMan::
# 36 "data/maps/TelokTown/scripts.pory"
	lock
# 37 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 38 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_SavingMyProgress, MSGBOX_NPC
# 39 "data/maps/TelokTown/scripts.pory"
	delay 60
# 40 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_WaitWhat, MSGBOX_NPC
# 41 "data/maps/TelokTown/scripts.pory"
	release
# 42 "data/maps/TelokTown/scripts.pory"
	end
# 43 "data/maps/TelokTown/scripts.pory"

# 44 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_SavingMyProgress:
# 45 "data/maps/TelokTown/scripts.pory"
	.string "I want to take a rest, so I'm saving my\n"
# 46 "data/maps/TelokTown/scripts.pory"
	.string "progress.$"
# 47 "data/maps/TelokTown/scripts.pory"

# 48 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_WaitWhat:
# 49 "data/maps/TelokTown/scripts.pory"
	.string "Wait, what am I talking about?$"
# 50 "data/maps/TelokTown/scripts.pory"

# 51 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_TownSign:
# 52 "data/maps/TelokTown/scripts.pory"
	.string "Telok Town\n"
# 53 "data/maps/TelokTown/scripts.pory"
	.string "“Where new journeys take root.”$"

TelokTown_EventScript_HideSeekBoy::
# 57 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TelokTown_EventScript_HideSeekBoy_2
# 59 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq TelokTown_EventScript_HideSeekBoy_3
# 61 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge TelokTown_EventScript_HideSeekBoy_4
# 64 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_3, MSGBOX_NPC
TelokTown_EventScript_HideSeekBoy_1:
# 66 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_HideSeekBoy_2:
# 58 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_0, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1

TelokTown_EventScript_HideSeekBoy_3:
# 60 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_1, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1

TelokTown_EventScript_HideSeekBoy_4:
# 62 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_2, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1


TelokTown_EventScript_HideSeekLady::
# 71 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 71 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 73 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge TelokTown_EventScript_HideSeekLady_3
# 76 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_2, MSGBOX_NPC
TelokTown_EventScript_HideSeekLady_1:
# 78 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_HideSeekLady_2:
# 72 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_0, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1

TelokTown_EventScript_HideSeekLady_3:
# 74 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_1, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1


TelokTown_EventScript_ProfessorGuy::
# 83 "data/maps/TelokTown/scripts.pory"
	lock
# 84 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 85 "data/maps/TelokTown/scripts.pory"
	call ChoiStory_EventScript_TelokHint
# 86 "data/maps/TelokTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TelokTown_EventScript_ProfessorGuy_2
# 90 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_ProfessorGuy_Text_0, MSGBOX_NPC
# 91 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_ProfessorGuy_2:
# 87 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_AideTrigger_NoStep::
# 104 "data/maps/TelokTown/scripts.pory"
	lockall
# 105 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 106 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideTrigger_StepUp::
# 110 "data/maps/TelokTown/scripts.pory"
	lockall
# 111 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 112 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideTrigger_StepUp_Movement_0
# 113 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 114 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_Aide::
# 118 "data/maps/TelokTown/scripts.pory"
	lockall
# 119 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 120 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 121 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_Aide_Movement_0
# 122 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 123 "data/maps/TelokTown/scripts.pory"
	delay 24
# 124 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideNotices::
# 128 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 129 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideNotices_Movement_0
# 130 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideNotices_Movement_1
# 131 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 132 "data/maps/TelokTown/scripts.pory"
	delay 24
	return


TelokTown_EventScript_AideLeadsToLab::
# 137 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_AideLeadsToLab_Text_0, MSGBOX_DEFAULT
# 138 "data/maps/TelokTown/scripts.pory"
	closemessage
# 141 "data/maps/TelokTown/scripts.pory"
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
# 142 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_2, 8
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_2
# 144 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_1, 24
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_3
# 147 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_2
TelokTown_EventScript_AideLeadsToLab_1:
# 149 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 150 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_1
# 151 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 154 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_3
# 155 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_4
# 156 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_TELOK_AIDE
# 157 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_PLAYER
# 160 "data/maps/TelokTown/scripts.pory"
	opendoor 31, 6
# 161 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 162 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_5
# 163 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 164 "data/maps/TelokTown/scripts.pory"
	removeobject LOCALID_TELOK_AIDE
# 165 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_6
# 166 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 167 "data/maps/TelokTown/scripts.pory"
	closedoor 31, 6
# 168 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 169 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 1
# 170 "data/maps/TelokTown/scripts.pory"
	warp MAP_TELOK_TOWN_PALM_LABS, 6, 12
	return

TelokTown_EventScript_AideLeadsToLab_2:
# 143 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_0
	goto TelokTown_EventScript_AideLeadsToLab_1

TelokTown_EventScript_AideLeadsToLab_3:
# 145 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_1
	goto TelokTown_EventScript_AideLeadsToLab_1


TelokTown_EventScript_SternCall::
# 174 "data/maps/TelokTown/scripts.pory"
	lockall
# 175 "data/maps/TelokTown/scripts.pory"
	delay 40
# 176 "data/maps/TelokTown/scripts.pory"
	playse SE_POKENAV_CALL
# 177 "data/maps/TelokTown/scripts.pory"
	waitse
# 178 "data/maps/TelokTown/scripts.pory"
	pokenavcall TelokTown_Text_SternCall
# 179 "data/maps/TelokTown/scripts.pory"
	waitmessage
# 180 "data/maps/TelokTown/scripts.pory"
	closemessage
# 181 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 2
# 182 "data/maps/TelokTown/scripts.pory"
	releaseall
	return


TelokTown_EventScript_PalmStationCall::
# 193 "data/maps/TelokTown/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 0
	goto_if_ne TelokTown_EventScript_PalmStationCall_2
# 197 "data/maps/TelokTown/scripts.pory"
	lockall
# 198 "data/maps/TelokTown/scripts.pory"
	delay 40
# 199 "data/maps/TelokTown/scripts.pory"
	playse SE_POKENAV_CALL
# 200 "data/maps/TelokTown/scripts.pory"
	waitse
# 201 "data/maps/TelokTown/scripts.pory"
	pokenavcall TelokTown_Text_PalmStationCall
# 202 "data/maps/TelokTown/scripts.pory"
	waitmessage
# 203 "data/maps/TelokTown/scripts.pory"
	closemessage
# 204 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 5
# 205 "data/maps/TelokTown/scripts.pory"
	releaseall
	return

TelokTown_EventScript_PalmStationCall_2:
# 194 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 5
	end


# 112 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideTrigger_StepUp_Movement_0:
# 112 "data/maps/TelokTown/scripts.pory"
	walk_up
	step_end

# 121 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_Aide_Movement_0:
# 121 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
	step_end

# 129 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_0:
# 129 "data/maps/TelokTown/scripts.pory"
	face_up
	step_end

# 130 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_1:
# 130 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
# 130 "data/maps/TelokTown/scripts.pory"
	face_down
	step_end

# 143 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_0:
# 143 "data/maps/TelokTown/scripts.pory"
	walk_left
# 143 "data/maps/TelokTown/scripts.pory"
	walk_down
# 143 "data/maps/TelokTown/scripts.pory"
	walk_down
# 143 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 145 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_1:
# 145 "data/maps/TelokTown/scripts.pory"
	walk_down
# 145 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 147 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_2:
# 147 "data/maps/TelokTown/scripts.pory"
	walk_left
# 147 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 154 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_3:
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_up
# 154 "data/maps/TelokTown/scripts.pory"
	walk_up
# 154 "data/maps/TelokTown/scripts.pory"
	walk_up
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
# 154 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 155 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_4:
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_up
# 155 "data/maps/TelokTown/scripts.pory"
	walk_up
# 155 "data/maps/TelokTown/scripts.pory"
	walk_up
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
# 155 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 162 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_5:
# 162 "data/maps/TelokTown/scripts.pory"
	walk_up
# 162 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

# 165 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_6:
# 165 "data/maps/TelokTown/scripts.pory"
	walk_right
# 165 "data/maps/TelokTown/scripts.pory"
	walk_up
# 165 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

TelokTown_EventScript_HideSeekBoy_Text_0:
# 58 "data/maps/TelokTown/scripts.pory"
	.string "We're having a water fight, and A-ma\n"
	.string "started it!$"

TelokTown_EventScript_HideSeekBoy_Text_1:
# 60 "data/maps/TelokTown/scripts.pory"
	.string "The whole town walked to the rally! I\n"
	.string "hid behind the banner.$"

TelokTown_EventScript_HideSeekBoy_Text_2:
# 62 "data/maps/TelokTown/scripts.pory"
	.string "A-ma says hide and seek is fine, but\n"
	.string "water fights are not.$"

TelokTown_EventScript_HideSeekBoy_Text_3:
# 64 "data/maps/TelokTown/scripts.pory"
	.string "I'm playing hide and seek with a-ma!\n"
	.string "She's really good at hiding...$"

TelokTown_EventScript_HideSeekLady_Text_0:
# 72 "data/maps/TelokTown/scripts.pory"
	.string "I'm sure I left my glasses around here\n"
	.string "somewhere... I can't see a thing without\l"
	.string "them!$"

TelokTown_EventScript_HideSeekLady_Text_1:
# 74 "data/maps/TelokTown/scripts.pory"
	.string "I found my glasses! They were in the\n"
	.string "bucket. I'd drunk half of it.$"

TelokTown_EventScript_HideSeekLady_Text_2:
# 76 "data/maps/TelokTown/scripts.pory"
	.string "I put a bucket out for the rain, and now\n"
	.string "I can't find that, either.$"

TelokTown_EventScript_ProfessorGuy_Text_0:
# 90 "data/maps/TelokTown/scripts.pory"
	.string "Other than researchers visiting the\n"
	.string "professor's lab, Telok Town is a\l"
	.string "peaceful place.$"

TelokTown_EventScript_AideLeadsToLab_Text_0:
# 137 "data/maps/TelokTown/scripts.pory"
	.string "Ah, you must be {PLAYER}. Professor\n"
	.string "Palm told me you were coming. If you\l"
	.string "just follow me...$"

TelokTown_Text_SternCall::
# 185 "data/maps/TelokTown/scripts.pory"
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

TelokTown_Text_PalmStationCall::
# 208 "data/maps/TelokTown/scripts.pory"
	.string "PALM: {PLAYER}? It's Palm.\n"
	.string "Sorry, you've barely left the\l"
	.string "lab!\p"
	.string "I've a job for you on your way to\n"
	.string "Timah. The station guard at\l"
	.string "Tosa Port Station has a problem\l"
	.string "with some errant Koffing.\p"
	.string "Could you call in and give him a\n"
	.string "hand? I've told him you're\l"
	.string "coming.$"
