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
	end
# 12 "data/maps/TelokTown/scripts.pory"

# 13 "data/maps/TelokTown/scripts.pory"
@ A new Champion continues in Telok Town, so Captain Stern's call about Tiksi comes here (VAR_TIKSI_STORY).
# 14 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_ReadySternCall:
# 15 "data/maps/TelokTown/scripts.pory"
	goto_if_ne VAR_TIKSI_STORY, 0, Common_EventScript_NopReturn
# 16 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 1
# 17 "data/maps/TelokTown/scripts.pory"
	return
# 18 "data/maps/TelokTown/scripts.pory"

# 19 "data/maps/TelokTown/scripts.pory"
TelokTown_OnFrame:
# 20 "data/maps/TelokTown/scripts.pory"
	map_script_2 VAR_TIKSI_STORY, 1, TelokTown_EventScript_SternCall
# 21 "data/maps/TelokTown/scripts.pory"
	.2byte 0
# 22 "data/maps/TelokTown/scripts.pory"

# 23 "data/maps/TelokTown/scripts.pory"
@ The aide has gone into Palm Labs; FLAG_TEMP_1 is the aide's hide flag (temp flags reset on every map load)
# 24 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_HideAide:
# 25 "data/maps/TelokTown/scripts.pory"
	setflag FLAG_TEMP_1
# 26 "data/maps/TelokTown/scripts.pory"
	return
# 27 "data/maps/TelokTown/scripts.pory"

# 28 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_TownSign::
# 29 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_TownSign, MSGBOX_SIGN
# 30 "data/maps/TelokTown/scripts.pory"
	end
# 31 "data/maps/TelokTown/scripts.pory"

# 32 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_ExistentialMan::
# 33 "data/maps/TelokTown/scripts.pory"
	lock
# 34 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 35 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_SavingMyProgress, MSGBOX_NPC
# 36 "data/maps/TelokTown/scripts.pory"
	delay 60
# 37 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_Text_WaitWhat, MSGBOX_NPC
# 38 "data/maps/TelokTown/scripts.pory"
	release
# 39 "data/maps/TelokTown/scripts.pory"
	end
# 40 "data/maps/TelokTown/scripts.pory"

# 41 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_SavingMyProgress:
# 42 "data/maps/TelokTown/scripts.pory"
	.string "I want to take a rest, so I'm saving my\n"
# 43 "data/maps/TelokTown/scripts.pory"
	.string "progress.$"
# 44 "data/maps/TelokTown/scripts.pory"

# 45 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_WaitWhat:
# 46 "data/maps/TelokTown/scripts.pory"
	.string "Wait, what am I talking about?$"
# 47 "data/maps/TelokTown/scripts.pory"

# 48 "data/maps/TelokTown/scripts.pory"
TelokTown_Text_TownSign:
# 49 "data/maps/TelokTown/scripts.pory"
	.string "Telok Town\n"
# 50 "data/maps/TelokTown/scripts.pory"
	.string "“Where new journeys take root.”$"

TelokTown_EventScript_HideSeekBoy::
# 54 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekBoy_Text_0, MSGBOX_NPC
# 55 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_HideSeekLady::
# 60 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_HideSeekLady_Text_0, MSGBOX_NPC
# 61 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_ProfessorGuy::
# 66 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_ProfessorGuy_Text_0, MSGBOX_NPC
# 67 "data/maps/TelokTown/scripts.pory"
	release
	end


TelokTown_EventScript_AideTrigger_NoStep::
# 80 "data/maps/TelokTown/scripts.pory"
	lockall
# 81 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 82 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideTrigger_StepUp::
# 86 "data/maps/TelokTown/scripts.pory"
	lockall
# 87 "data/maps/TelokTown/scripts.pory"
	call TelokTown_EventScript_AideNotices
# 88 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideTrigger_StepUp_Movement_0
# 89 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 90 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_Aide::
# 94 "data/maps/TelokTown/scripts.pory"
	lockall
# 95 "data/maps/TelokTown/scripts.pory"
	faceplayer
# 96 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 97 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_Aide_Movement_0
# 98 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 99 "data/maps/TelokTown/scripts.pory"
	delay 24
# 100 "data/maps/TelokTown/scripts.pory"
	goto TelokTown_EventScript_AideLeadsToLab
	return


TelokTown_EventScript_AideNotices::
# 104 "data/maps/TelokTown/scripts.pory"
	playse SE_PIN
# 105 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideNotices_Movement_0
# 106 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideNotices_Movement_1
# 107 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 108 "data/maps/TelokTown/scripts.pory"
	delay 24
	return


TelokTown_EventScript_AideLeadsToLab::
# 113 "data/maps/TelokTown/scripts.pory"
	msgbox TelokTown_EventScript_AideLeadsToLab_Text_0, MSGBOX_DEFAULT
# 114 "data/maps/TelokTown/scripts.pory"
	closemessage
# 117 "data/maps/TelokTown/scripts.pory"
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
# 118 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_2, 8
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_2
# 120 "data/maps/TelokTown/scripts.pory"
	compare VAR_TEMP_1, 18
	goto_if_eq TelokTown_EventScript_AideLeadsToLab_3
# 123 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_2
TelokTown_EventScript_AideLeadsToLab_1:
# 125 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 126 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_1
# 127 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 130 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_3
# 131 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_4
# 132 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_TELOK_AIDE
# 133 "data/maps/TelokTown/scripts.pory"
	waitmovement LOCALID_PLAYER
# 136 "data/maps/TelokTown/scripts.pory"
	opendoor 31, 6
# 137 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 138 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_TELOK_AIDE, TelokTown_EventScript_AideLeadsToLab_Movement_5
# 139 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 140 "data/maps/TelokTown/scripts.pory"
	removeobject LOCALID_TELOK_AIDE
# 141 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_6
# 142 "data/maps/TelokTown/scripts.pory"
	waitmovement 0
# 143 "data/maps/TelokTown/scripts.pory"
	closedoor 31, 6
# 144 "data/maps/TelokTown/scripts.pory"
	waitdooranim
# 145 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 1
# 146 "data/maps/TelokTown/scripts.pory"
	warp MAP_TELOK_TOWN_PALM_LABS, 6, 12
	return

TelokTown_EventScript_AideLeadsToLab_2:
# 119 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_0
	goto TelokTown_EventScript_AideLeadsToLab_1

TelokTown_EventScript_AideLeadsToLab_3:
# 121 "data/maps/TelokTown/scripts.pory"
	applymovement LOCALID_PLAYER, TelokTown_EventScript_AideLeadsToLab_Movement_1
	goto TelokTown_EventScript_AideLeadsToLab_1


TelokTown_EventScript_SternCall::
# 150 "data/maps/TelokTown/scripts.pory"
	lockall
# 151 "data/maps/TelokTown/scripts.pory"
	delay 40
# 152 "data/maps/TelokTown/scripts.pory"
	playse SE_POKENAV_CALL
# 153 "data/maps/TelokTown/scripts.pory"
	waitse
# 154 "data/maps/TelokTown/scripts.pory"
	pokenavcall TelokTown_Text_SternCall
# 155 "data/maps/TelokTown/scripts.pory"
	waitmessage
# 156 "data/maps/TelokTown/scripts.pory"
	closemessage
# 157 "data/maps/TelokTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 2
# 158 "data/maps/TelokTown/scripts.pory"
	releaseall
	return


# 88 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideTrigger_StepUp_Movement_0:
# 88 "data/maps/TelokTown/scripts.pory"
	walk_up
	step_end

# 97 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_Aide_Movement_0:
# 97 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
	step_end

# 105 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_0:
# 105 "data/maps/TelokTown/scripts.pory"
	face_up
	step_end

# 106 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideNotices_Movement_1:
# 106 "data/maps/TelokTown/scripts.pory"
	emote_exclamation_mark
# 106 "data/maps/TelokTown/scripts.pory"
	face_down
	step_end

# 119 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_0:
# 119 "data/maps/TelokTown/scripts.pory"
	walk_left
# 119 "data/maps/TelokTown/scripts.pory"
	walk_down
# 119 "data/maps/TelokTown/scripts.pory"
	walk_down
# 119 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 121 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_1:
# 121 "data/maps/TelokTown/scripts.pory"
	walk_down
# 121 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 123 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_2:
# 123 "data/maps/TelokTown/scripts.pory"
	walk_left
# 123 "data/maps/TelokTown/scripts.pory"
	face_right
	step_end

# 130 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_3:
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_up
# 130 "data/maps/TelokTown/scripts.pory"
	walk_up
# 130 "data/maps/TelokTown/scripts.pory"
	walk_up
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
# 130 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 131 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_4:
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_up
# 131 "data/maps/TelokTown/scripts.pory"
	walk_up
# 131 "data/maps/TelokTown/scripts.pory"
	walk_up
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
# 131 "data/maps/TelokTown/scripts.pory"
	walk_right
	step_end

# 138 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_5:
# 138 "data/maps/TelokTown/scripts.pory"
	walk_up
# 138 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

# 141 "data/maps/TelokTown/scripts.pory"
TelokTown_EventScript_AideLeadsToLab_Movement_6:
# 141 "data/maps/TelokTown/scripts.pory"
	walk_right
# 141 "data/maps/TelokTown/scripts.pory"
	walk_up
# 141 "data/maps/TelokTown/scripts.pory"
	set_invisible
	step_end

TelokTown_EventScript_HideSeekBoy_Text_0:
# 54 "data/maps/TelokTown/scripts.pory"
	.string "I'm playing hide and seek with a-ma!\n"
	.string "She's really good at hiding...$"

TelokTown_EventScript_HideSeekLady_Text_0:
# 60 "data/maps/TelokTown/scripts.pory"
	.string "I'm sure I left my glasses around here\n"
	.string "somewhere... I can't see a thing without\l"
	.string "them!$"

TelokTown_EventScript_ProfessorGuy_Text_0:
# 66 "data/maps/TelokTown/scripts.pory"
	.string "Other than researchers visiting the\n"
	.string "professor's lab, Telok Town is a\l"
	.string "peaceful place.$"

TelokTown_EventScript_AideLeadsToLab_Text_0:
# 113 "data/maps/TelokTown/scripts.pory"
	.string "Ah, you must be {PLAYER}. Professor\n"
	.string "Palm told me you were coming. If you\l"
	.string "just follow me...$"

TelokTown_Text_SternCall::
# 161 "data/maps/TelokTown/scripts.pory"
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
