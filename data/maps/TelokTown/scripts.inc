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
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq TelokTown_EventScript_HideSeekBoy_3
# 59 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge TelokTown_EventScript_HideSeekBoy_4
# 62 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_3, MSGBOX_NPC
TelokTown_EventScript_HideSeekBoy_1:
# 64 "data/maps/TelokTown/scripts.pory"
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

TelokTown_EventScript_HideSeekBoy_4:
# 60 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_2, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1


TelokTown_EventScript_HideSeekLady::
# 69 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 69 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 71 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge TelokTown_EventScript_HideSeekLady_3
# 74 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_2, MSGBOX_NPC
TelokTown_EventScript_HideSeekLady_1:
# 76 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_HideSeekLady_2:
# 70 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_0, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1

TelokTown_EventScript_HideSeekLady_3:
# 72 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_1, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1


TelokTown_EventScript_ProfessorGuy::
# 81 "data/maps/TelokTown/scripts.pory"
	lock
# 82 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 83 "data/maps/TelokTown/scripts.pory"
	call ChoiStory_EventScript_TelokHint
# 84 "data/maps/TelokTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TelokTown_EventScript_ProfessorGuy_2
# 88 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_ProfessorGuy_Text_0, MSGBOX_NPC
# 89 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_ProfessorGuy_2:
# 85 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_AideTrigger_NoStep::
# 102 "data/maps/TelokTown/scripts.pory"
	lockall
# 103 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 104 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideTrigger_StepUp::
# 108 "data/maps/TelokTown/scripts.pory"
	lockall
# 109 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 110 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideTrigger_StepUp_Movement_0
# 111 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 112 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_Aide::
# 116 "data/maps/TelokTown/scripts.pory"
	lockall
# 117 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 118 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 119 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_Aide_Movement_0
# 120 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 121 "data/maps/TelokTown/scripts.pory"
	delay 24
# 122 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideNotices::
# 126 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 127 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideNotices_Movement_0
# 128 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideNotices_Movement_1
# 129 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 130 "data/maps/TelokTown/scripts.pory"
	delay 24
	return


TelokTown_EventScript_AideLeadsToLab::
# 135 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_AideLeadsToLab_Text_0, MSGBOX_DEFAULT
# 136 "data/maps/TelokTown/scripts.pory"
	closemessage
# 139 "data/maps/TelokTown/scripts.pory"
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
# 140 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_2, 8
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_2
# 142 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_1, 18
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_3
# 145 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_2
TelokTown_EventScript_AideLeadsToLab_1:
# 147 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 148 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_1
# 149 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 152 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_3
# 153 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_4
# 154 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_TELOK_AIDE
# 155 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_PLAYER
# 158 "data/maps/TelokTown/scripts.pory"
	opendoor 31, 6
# 159 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 160 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_5
# 161 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 162 "data/maps/TelokTown/scripts.pory"
	removeobject LOCALID_TELOK_AIDE
# 163 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_6
# 164 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 165 "data/maps/TelokTown/scripts.pory"
	closedoor 31, 6
# 166 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 167 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 1
# 168 "data/maps/TelokTown/scripts.pory"
	warp MAP_TELOK_TOWN_PALM_LABS, 6, 12
	return

TelokTown_EventScript_AideLeadsToLab_2:
# 141 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_0
	goto TelokTown_EventScript_AideLeadsToLab_1

TelokTown_EventScript_AideLeadsToLab_3:
# 143 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_1
	goto TelokTown_EventScript_AideLeadsToLab_1


TelokTown_EventScript_SternCall::
# 172 "data/maps/TelokTown/scripts.pory"
	lockall
# 173 "data/maps/TelokTown/scripts.pory"
	delay 40
# 174 "data/maps/TelokTown/scripts.pory"
	playse SE_POKENAV_CALL
# 175 "data/maps/TelokTown/scripts.pory"
	waitse
# 176 "data/maps/TelokTown/scripts.pory"
	pokenavcall TelokTown_Text_SternCall
# 177 "data/maps/TelokTown/scripts.pory"
	waitmessage
# 178 "data/maps/TelokTown/scripts.pory"
	closemessage
# 179 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 2
# 180 "data/maps/TelokTown/scripts.pory"
	releaseall
	return


# 110 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideTrigger_StepUp_Movement_0:
# 110 "data/maps/TelokTown/scripts.pory"
	walk_up
	step_end

# 119 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_Aide_Movement_0:
# 119 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
	step_end

# 127 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_0:
# 127 "data/maps/TelokTown/scripts.pory"
	face_up
	step_end

# 128 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_1:
# 128 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
# 128 "data/maps/TelokTown/scripts.pory"
	face_down
	step_end

# 141 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_0:
# 141 "data/maps/TelokTown/scripts.pory"
	walk_left
# 141 "data/maps/TelokTown/scripts.pory"
	walk_down
# 141 "data/maps/TelokTown/scripts.pory"
	walk_down
# 141 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 143 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_1:
# 143 "data/maps/TelokTown/scripts.pory"
	walk_down
# 143 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 145 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_2:
# 145 "data/maps/TelokTown/scripts.pory"
	walk_left
# 145 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 152 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_3:
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_up
# 152 "data/maps/TelokTown/scripts.pory"
	walk_up
# 152 "data/maps/TelokTown/scripts.pory"
	walk_up
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
# 152 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 153 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_4:
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_up
# 153 "data/maps/TelokTown/scripts.pory"
	walk_up
# 153 "data/maps/TelokTown/scripts.pory"
	walk_up
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 160 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_5:
# 160 "data/maps/TelokTown/scripts.pory"
	walk_up
# 160 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

# 163 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_6:
# 163 "data/maps/TelokTown/scripts.pory"
	walk_right
# 163 "data/maps/TelokTown/scripts.pory"
	walk_up
# 163 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

TelokTown_EventScript_HideSeekBoy_Text_0:
# 56 "data/maps/TelokTown/scripts.pory"
	.string "We're having a water fight, and A-ma\n"
	.string "started it!$"

TelokTown_EventScript_HideSeekBoy_Text_1:
# 58 "data/maps/TelokTown/scripts.pory"
	.string "The whole town walked to the rally! I\n"
	.string "hid behind the banner.$"

TelokTown_EventScript_HideSeekBoy_Text_2:
# 60 "data/maps/TelokTown/scripts.pory"
	.string "A-ma says hide and seek is fine, but\n"
	.string "water fights are not.$"

TelokTown_EventScript_HideSeekBoy_Text_3:
# 62 "data/maps/TelokTown/scripts.pory"
	.string "I'm playing hide and seek with a-ma!\n"
	.string "She's really good at hiding...$"

TelokTown_EventScript_HideSeekLady_Text_0:
# 70 "data/maps/TelokTown/scripts.pory"
	.string "I'm sure I left my glasses around here\n"
	.string "somewhere... I can't see a thing without\l"
	.string "them!$"

TelokTown_EventScript_HideSeekLady_Text_1:
# 72 "data/maps/TelokTown/scripts.pory"
	.string "I found my glasses! They were in the\n"
	.string "bucket. I'd drunk half of it.$"

TelokTown_EventScript_HideSeekLady_Text_2:
# 74 "data/maps/TelokTown/scripts.pory"
	.string "I put a bucket out for the rain, and now\n"
	.string "I can't find that, either.$"

TelokTown_EventScript_ProfessorGuy_Text_0:
# 88 "data/maps/TelokTown/scripts.pory"
	.string "Other than researchers visiting the\n"
	.string "professor's lab, Telok Town is a\l"
	.string "peaceful place.$"

TelokTown_EventScript_AideLeadsToLab_Text_0:
# 135 "data/maps/TelokTown/scripts.pory"
	.string "Ah, you must be {PLAYER}. Professor\n"
	.string "Palm told me you were coming. If you\l"
	.string "just follow me...$"

TelokTown_Text_SternCall::
# 183 "data/maps/TelokTown/scripts.pory"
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
