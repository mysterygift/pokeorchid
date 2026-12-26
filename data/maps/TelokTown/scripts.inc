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
	map_script_2 VAR_TIKSI_STORY, 1, TelokTown_EventScript_SternCall
# 23 "data/maps/TelokTown/scripts.pory"
	.2byte 0
# 24 "data/maps/TelokTown/scripts.pory"

# 25 "data/maps/TelokTown/scripts.pory"
@ The aide has gone into Palm Labs; FLAG_TEMP_1 is the aide's hide flag (temp flags reset on every map load)
# 26 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_HideAide:
# 27 "data/maps/TelokTown/scripts.pory"
	setflag FLAG_TEMP_1
# 28 "data/maps/TelokTown/scripts.pory"
	return
# 29 "data/maps/TelokTown/scripts.pory"

# 30 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_TownSign::
# 31 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_TownSign, MSGBOX_SIGN
# 32 "data/maps/TelokTown/scripts.pory"
	end
# 33 "data/maps/TelokTown/scripts.pory"

# 34 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_ExistentialMan::
# 35 "data/maps/TelokTown/scripts.pory"
	lock
# 36 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 37 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_SavingMyProgress, MSGBOX_NPC
# 38 "data/maps/TelokTown/scripts.pory"
	delay 60
# 39 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_WaitWhat, MSGBOX_NPC
# 40 "data/maps/TelokTown/scripts.pory"
	release
# 41 "data/maps/TelokTown/scripts.pory"
	end
# 42 "data/maps/TelokTown/scripts.pory"

# 43 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_SavingMyProgress:
# 44 "data/maps/TelokTown/scripts.pory"
	.string "I want to take a rest, so I'm saving my\n"
# 45 "data/maps/TelokTown/scripts.pory"
	.string "progress.$"
# 46 "data/maps/TelokTown/scripts.pory"

# 47 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_WaitWhat:
# 48 "data/maps/TelokTown/scripts.pory"
	.string "Wait, what am I talking about?$"
# 49 "data/maps/TelokTown/scripts.pory"

# 50 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_TownSign:
# 51 "data/maps/TelokTown/scripts.pory"
	.string "Telok Town\n"
# 52 "data/maps/TelokTown/scripts.pory"
	.string "“Where new journeys take root.”$"

TelokTown_EventScript_HideSeekBoy::
# 56 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TelokTown_EventScript_HideSeekBoy_2
# 58 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq TelokTown_EventScript_HideSeekBoy_3
# 60 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge TelokTown_EventScript_HideSeekBoy_4
# 63 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_3, MSGBOX_NPC
TelokTown_EventScript_HideSeekBoy_1:
# 65 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_HideSeekBoy_2:
# 57 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_0, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1

TelokTown_EventScript_HideSeekBoy_3:
# 59 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_1, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1

TelokTown_EventScript_HideSeekBoy_4:
# 61 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_2, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekBoy_1


TelokTown_EventScript_HideSeekLady::
# 70 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 70 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TelokTown_EventScript_HideSeekLady_2
# 72 "data/maps/TelokTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge TelokTown_EventScript_HideSeekLady_3
# 75 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_2, MSGBOX_NPC
TelokTown_EventScript_HideSeekLady_1:
# 77 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_HideSeekLady_2:
# 71 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_0, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1

TelokTown_EventScript_HideSeekLady_3:
# 73 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_1, MSGBOX_NPC
	goto TelokTown_EventScript_HideSeekLady_1


TelokTown_EventScript_ProfessorGuy::
# 82 "data/maps/TelokTown/scripts.pory"
	lock
# 83 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 84 "data/maps/TelokTown/scripts.pory"
	call ChoiStory_EventScript_TelokHint
# 85 "data/maps/TelokTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TelokTown_EventScript_ProfessorGuy_2
# 89 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_ProfessorGuy_Text_0, MSGBOX_NPC
# 90 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_ProfessorGuy_2:
# 86 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_AideTrigger_NoStep::
# 103 "data/maps/TelokTown/scripts.pory"
	lockall
# 104 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 105 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideTrigger_StepUp::
# 109 "data/maps/TelokTown/scripts.pory"
	lockall
# 110 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 111 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideTrigger_StepUp_Movement_0
# 112 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 113 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_Aide::
# 117 "data/maps/TelokTown/scripts.pory"
	lockall
# 118 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 119 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 120 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_Aide_Movement_0
# 121 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 122 "data/maps/TelokTown/scripts.pory"
	delay 24
# 123 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideNotices::
# 127 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 128 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideNotices_Movement_0
# 129 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideNotices_Movement_1
# 130 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 131 "data/maps/TelokTown/scripts.pory"
	delay 24
	return


TelokTown_EventScript_AideLeadsToLab::
# 136 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_AideLeadsToLab_Text_0, MSGBOX_DEFAULT
# 137 "data/maps/TelokTown/scripts.pory"
	closemessage
# 140 "data/maps/TelokTown/scripts.pory"
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
# 141 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_2, 8
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_2
# 143 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_1, 18
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_3
# 146 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_2
TelokTown_EventScript_AideLeadsToLab_1:
# 148 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 149 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_1
# 150 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 153 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_3
# 154 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_4
# 155 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_TELOK_AIDE
# 156 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_PLAYER
# 159 "data/maps/TelokTown/scripts.pory"
	opendoor 31, 6
# 160 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 161 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_5
# 162 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 163 "data/maps/TelokTown/scripts.pory"
	removeobject LOCALID_TELOK_AIDE
# 164 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_6
# 165 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 166 "data/maps/TelokTown/scripts.pory"
	closedoor 31, 6
# 167 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 168 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 1
# 169 "data/maps/TelokTown/scripts.pory"
	warp MAP_TELOK_TOWN_PALM_LABS, 6, 12
	return

TelokTown_EventScript_AideLeadsToLab_2:
# 142 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_0
	goto TelokTown_EventScript_AideLeadsToLab_1

TelokTown_EventScript_AideLeadsToLab_3:
# 144 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_1
	goto TelokTown_EventScript_AideLeadsToLab_1


TelokTown_EventScript_SternCall::
# 173 "data/maps/TelokTown/scripts.pory"
	lockall
# 174 "data/maps/TelokTown/scripts.pory"
	delay 40
# 175 "data/maps/TelokTown/scripts.pory"
	playse SE_POKENAV_CALL
# 176 "data/maps/TelokTown/scripts.pory"
	waitse
# 177 "data/maps/TelokTown/scripts.pory"
	pokenavcall TelokTown_Text_SternCall
# 178 "data/maps/TelokTown/scripts.pory"
	waitmessage
# 179 "data/maps/TelokTown/scripts.pory"
	closemessage
# 180 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 2
# 181 "data/maps/TelokTown/scripts.pory"
	releaseall
	return


# 111 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideTrigger_StepUp_Movement_0:
# 111 "data/maps/TelokTown/scripts.pory"
	walk_up
	step_end

# 120 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_Aide_Movement_0:
# 120 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
	step_end

# 128 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_0:
# 128 "data/maps/TelokTown/scripts.pory"
	face_up
	step_end

# 129 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_1:
# 129 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
# 129 "data/maps/TelokTown/scripts.pory"
	face_down
	step_end

# 142 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_0:
# 142 "data/maps/TelokTown/scripts.pory"
	walk_left
# 142 "data/maps/TelokTown/scripts.pory"
	walk_down
# 142 "data/maps/TelokTown/scripts.pory"
	walk_down
# 142 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 144 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_1:
# 144 "data/maps/TelokTown/scripts.pory"
	walk_down
# 144 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 146 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_2:
# 146 "data/maps/TelokTown/scripts.pory"
	walk_left
# 146 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 153 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_3:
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
# 153 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 154 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_4:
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
	step_end

# 161 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_5:
# 161 "data/maps/TelokTown/scripts.pory"
	walk_up
# 161 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

# 164 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_6:
# 164 "data/maps/TelokTown/scripts.pory"
	walk_right
# 164 "data/maps/TelokTown/scripts.pory"
	walk_up
# 164 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

TelokTown_EventScript_HideSeekBoy_Text_0:
# 57 "data/maps/TelokTown/scripts.pory"
	.string "We're having a water fight, and A-ma\n"
	.string "started it!$"

TelokTown_EventScript_HideSeekBoy_Text_1:
# 59 "data/maps/TelokTown/scripts.pory"
	.string "The whole town walked to the rally! I\n"
	.string "hid behind the banner.$"

TelokTown_EventScript_HideSeekBoy_Text_2:
# 61 "data/maps/TelokTown/scripts.pory"
	.string "A-ma says hide and seek is fine, but\n"
	.string "water fights are not.$"

TelokTown_EventScript_HideSeekBoy_Text_3:
# 63 "data/maps/TelokTown/scripts.pory"
	.string "I'm playing hide and seek with a-ma!\n"
	.string "She's really good at hiding...$"

TelokTown_EventScript_HideSeekLady_Text_0:
# 71 "data/maps/TelokTown/scripts.pory"
	.string "I'm sure I left my glasses around here\n"
	.string "somewhere... I can't see a thing without\l"
	.string "them!$"

TelokTown_EventScript_HideSeekLady_Text_1:
# 73 "data/maps/TelokTown/scripts.pory"
	.string "I found my glasses! They were in the\n"
	.string "bucket. I'd drunk half of it.$"

TelokTown_EventScript_HideSeekLady_Text_2:
# 75 "data/maps/TelokTown/scripts.pory"
	.string "I put a bucket out for the rain, and now\n"
	.string "I can't find that, either.$"

TelokTown_EventScript_ProfessorGuy_Text_0:
# 89 "data/maps/TelokTown/scripts.pory"
	.string "Other than researchers visiting the\n"
	.string "professor's lab, Telok Town is a\l"
	.string "peaceful place.$"

TelokTown_EventScript_AideLeadsToLab_Text_0:
# 136 "data/maps/TelokTown/scripts.pory"
	.string "Ah, you must be {PLAYER}. Professor\n"
	.string "Palm told me you were coming. If you\l"
	.string "just follow me...$"

TelokTown_Text_SternCall::
# 184 "data/maps/TelokTown/scripts.pory"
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
