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
	msgbox TelokTown_EventScript_HideSeekBoy_Text_0, MSGBOX_NPC
# 56 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_HideSeekLady::
# 61 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_0, MSGBOX_NPC
# 62 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_ProfessorGuy::
# 67 "data/maps/TelokTown/scripts.pory"
	lock
# 68 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 69 "data/maps/TelokTown/scripts.pory"
	call ChoiStory_EventScript_TelokHint
# 70 "data/maps/TelokTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TelokTown_EventScript_ProfessorGuy_2
# 74 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_ProfessorGuy_Text_0, MSGBOX_NPC
# 75 "data/maps/TelokTown/scripts.pory"
	release
	end

TelokTown_EventScript_ProfessorGuy_2:
# 71 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_AideTrigger_NoStep::
# 88 "data/maps/TelokTown/scripts.pory"
	lockall
# 89 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 90 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideTrigger_StepUp::
# 94 "data/maps/TelokTown/scripts.pory"
	lockall
# 95 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 96 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideTrigger_StepUp_Movement_0
# 97 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 98 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_Aide::
# 102 "data/maps/TelokTown/scripts.pory"
	lockall
# 103 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 104 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 105 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_Aide_Movement_0
# 106 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 107 "data/maps/TelokTown/scripts.pory"
	delay 24
# 108 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideNotices::
# 112 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 113 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideNotices_Movement_0
# 114 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideNotices_Movement_1
# 115 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 116 "data/maps/TelokTown/scripts.pory"
	delay 24
	return


TelokTown_EventScript_AideLeadsToLab::
# 121 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_AideLeadsToLab_Text_0, MSGBOX_DEFAULT
# 122 "data/maps/TelokTown/scripts.pory"
	closemessage
# 125 "data/maps/TelokTown/scripts.pory"
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
# 126 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_2, 8
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_2
# 128 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_1, 18
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_3
# 131 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_2
TelokTown_EventScript_AideLeadsToLab_1:
# 133 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 134 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_1
# 135 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 138 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_3
# 139 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_4
# 140 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_TELOK_AIDE
# 141 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_PLAYER
# 144 "data/maps/TelokTown/scripts.pory"
	opendoor 31, 6
# 145 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 146 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_5
# 147 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 148 "data/maps/TelokTown/scripts.pory"
	removeobject LOCALID_TELOK_AIDE
# 149 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_6
# 150 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 151 "data/maps/TelokTown/scripts.pory"
	closedoor 31, 6
# 152 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 153 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 1
# 154 "data/maps/TelokTown/scripts.pory"
	warp MAP_TELOK_TOWN_PALM_LABS, 6, 12
	return

TelokTown_EventScript_AideLeadsToLab_2:
# 127 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_0
	goto TelokTown_EventScript_AideLeadsToLab_1

TelokTown_EventScript_AideLeadsToLab_3:
# 129 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_1
	goto TelokTown_EventScript_AideLeadsToLab_1


TelokTown_EventScript_SternCall::
# 158 "data/maps/TelokTown/scripts.pory"
	lockall
# 159 "data/maps/TelokTown/scripts.pory"
	delay 40
# 160 "data/maps/TelokTown/scripts.pory"
	playse SE_POKENAV_CALL
# 161 "data/maps/TelokTown/scripts.pory"
	waitse
# 162 "data/maps/TelokTown/scripts.pory"
	pokenavcall TelokTown_Text_SternCall
# 163 "data/maps/TelokTown/scripts.pory"
	waitmessage
# 164 "data/maps/TelokTown/scripts.pory"
	closemessage
# 165 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 2
# 166 "data/maps/TelokTown/scripts.pory"
	releaseall
	return


# 96 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideTrigger_StepUp_Movement_0:
# 96 "data/maps/TelokTown/scripts.pory"
	walk_up
	step_end

# 105 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_Aide_Movement_0:
# 105 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
	step_end

# 113 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_0:
# 113 "data/maps/TelokTown/scripts.pory"
	face_up
	step_end

# 114 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_1:
# 114 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
# 114 "data/maps/TelokTown/scripts.pory"
	face_down
	step_end

# 127 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_0:
# 127 "data/maps/TelokTown/scripts.pory"
	walk_left
# 127 "data/maps/TelokTown/scripts.pory"
	walk_down
# 127 "data/maps/TelokTown/scripts.pory"
	walk_down
# 127 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 129 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_1:
# 129 "data/maps/TelokTown/scripts.pory"
	walk_down
# 129 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 131 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_2:
# 131 "data/maps/TelokTown/scripts.pory"
	walk_left
# 131 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 138 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_3:
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_up
# 138 "data/maps/TelokTown/scripts.pory"
	walk_up
# 138 "data/maps/TelokTown/scripts.pory"
	walk_up
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
# 138 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 139 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_4:
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_up
# 139 "data/maps/TelokTown/scripts.pory"
	walk_up
# 139 "data/maps/TelokTown/scripts.pory"
	walk_up
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
# 139 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 146 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_5:
# 146 "data/maps/TelokTown/scripts.pory"
	walk_up
# 146 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

# 149 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_6:
# 149 "data/maps/TelokTown/scripts.pory"
	walk_right
# 149 "data/maps/TelokTown/scripts.pory"
	walk_up
# 149 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

TelokTown_EventScript_HideSeekBoy_Text_0:
# 55 "data/maps/TelokTown/scripts.pory"
	.string "I'm playing hide and seek with a-ma!\n"
	.string "She's really good at hiding...$"

TelokTown_EventScript_HideSeekLady_Text_0:
# 61 "data/maps/TelokTown/scripts.pory"
	.string "I'm sure I left my glasses around here\n"
	.string "somewhere... I can't see a thing without\l"
	.string "them!$"

TelokTown_EventScript_ProfessorGuy_Text_0:
# 74 "data/maps/TelokTown/scripts.pory"
	.string "Other than researchers visiting the\n"
	.string "professor's lab, Telok Town is a\l"
	.string "peaceful place.$"

TelokTown_EventScript_AideLeadsToLab_Text_0:
# 121 "data/maps/TelokTown/scripts.pory"
	.string "Ah, you must be {PLAYER}. Professor\n"
	.string "Palm told me you were coming. If you\l"
	.string "just follow me...$"

TelokTown_Text_SternCall::
# 169 "data/maps/TelokTown/scripts.pory"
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
