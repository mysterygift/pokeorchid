SevenIsland_TanobyRuins_Heart_MapScripts::
# 5 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_LOAD
# 8 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 16 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_LOAD:
# 6 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	special Tanoby_DrawHeartLight
	return

SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	setflag FLAG_TEMP_13
# 10 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	goto_if_unset FLAG_UNOWN_CYNTHIA_JOINED, SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 10 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	goto_if_set FLAG_RECEIVED_ALPH_KEY, SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 13 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	setflag FLAG_TEMP_12
	return

SevenIsland_TanobyRuins_Heart_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 17 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SevenIsland_TanobyRuins_Heart_EventScript_Ring
	.2byte 0


SevenIsland_TanobyRuins_Heart_EventScript_Ring::
# 22 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	lockall
# 23 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	setvar VAR_TEMP_1, 0
# 24 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	delay 30
# 25 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_0
# 26 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	closemessage
# 27 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_1, SevenIsland_TanobyRuins_Heart_Movement_Lap1
# 28 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_2, SevenIsland_TanobyRuins_Heart_Movement_Lap2
# 29 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_3, SevenIsland_TanobyRuins_Heart_Movement_Lap3
# 30 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_4, SevenIsland_TanobyRuins_Heart_Movement_Lap4
# 31 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_5, SevenIsland_TanobyRuins_Heart_Movement_Lap5
# 32 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_6, SevenIsland_TanobyRuins_Heart_Movement_Lap6
# 33 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_7, SevenIsland_TanobyRuins_Heart_Movement_Lap7
# 34 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_UNOWN_8, SevenIsland_TanobyRuins_Heart_Movement_Lap8
# 35 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	waitmovement 0
# 36 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_1
# 37 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	closemessage
# 38 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_ENCOUNTER
# 39 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	waitmoncry
# 40 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 41 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_1
# 42 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_2
# 43 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_3
# 44 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_4
# 45 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_5
# 46 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_6
# 47 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_7
# 48 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_UNOWN_8
# 49 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	setflag FLAG_RECEIVED_ALPH_KEY
# 50 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	special DrawWholeMapView
# 51 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	clearflag FLAG_TEMP_13
# 52 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	addobject LOCALID_HEART_KEY
# 53 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	delay 30
# 54 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 55 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_2
# 56 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	closemessage
# 57 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, SevenIsland_TanobyRuins_Heart_Movement_ToKey
# 58 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_CYNTHIA, SevenIsland_TanobyRuins_Heart_Movement_ToKey
# 59 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	waitmovement 0
# 60 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_KEY
# 61 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	setflag FLAG_TEMP_13
# 62 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	giveitem ITEM_ALPH_KEY
# 63 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 64 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	applymovement LOCALID_HEART_CYNTHIA, Common_Movement_WalkInPlaceFasterLeft
# 65 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	waitmovement 0
# 66 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_3
# 67 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_4
# 68 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	closemessage
# 69 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 70 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	removeobject LOCALID_HEART_CYNTHIA
# 71 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	playse SE_EXIT
# 72 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	delay 30
# 73 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 74 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	releaseall
	end


# 78 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_ToKey:
# 79 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 80 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 81 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
	step_end

# 84 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap1:
# 85 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 86 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 87 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 88 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 89 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 90 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 91 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 92 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 93 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 94 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 95 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 96 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 97 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 98 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 99 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 100 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 101 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 102 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 103 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 104 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 105 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 106 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 107 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 108 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
	step_end

# 111 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap2:
# 112 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 113 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 114 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 115 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 116 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 117 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 118 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 119 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 120 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 121 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 122 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 123 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 124 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 125 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 126 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 127 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 128 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 129 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 130 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 131 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 132 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 133 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 134 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 135 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
	step_end

# 138 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap3:
# 139 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 140 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 141 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 142 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 143 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 144 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 145 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 146 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 147 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 148 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 149 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 150 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 151 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 152 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 153 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 154 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 155 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 156 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 157 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 158 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 159 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 160 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 161 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 162 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
	step_end

# 165 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap4:
# 166 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 167 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 168 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 169 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 170 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 171 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 172 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 173 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 174 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 175 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 176 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 177 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 178 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 179 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 180 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 181 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 182 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 183 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 184 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 185 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 186 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 187 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 188 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 189 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
	step_end

# 192 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap5:
# 193 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 194 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 195 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 196 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 197 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 198 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 199 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 200 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 201 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 202 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 203 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 204 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 205 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 206 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 207 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 208 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 209 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 210 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 211 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 212 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 213 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 214 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 215 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 216 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
	step_end

# 219 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap6:
# 220 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 221 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 222 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 223 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 224 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 225 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 226 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 227 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 228 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 229 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 230 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 231 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 232 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 233 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 234 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 235 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 236 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 237 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 238 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 239 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 240 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 241 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 242 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 243 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
	step_end

# 246 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap7:
# 247 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 248 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 249 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 250 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 251 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 252 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 253 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 254 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 255 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 256 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 257 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 258 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 259 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 260 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 261 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 262 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 263 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 264 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 265 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 266 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 267 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 268 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 269 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 270 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
	step_end

# 273 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
SevenIsland_TanobyRuins_Heart_Movement_Lap8:
# 274 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 275 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 276 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 277 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 278 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 279 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 280 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
# 281 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 282 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 283 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 284 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 285 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 286 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_down
# 287 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 288 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 289 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 290 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 291 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 292 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_left
# 293 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 294 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 295 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 296 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_up
# 297 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	walk_right
	step_end

SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_0:
# 25 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	.string "Unown. A ring of them, turning round a\n"
	.string "light.$"

SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_1:
# 36 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	.string "Cynthia: Don't move, {PLAYER}. I think\n"
	.string "they've been waiting for this a long\l"
	.string "time.$"

SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_2:
# 55 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	.string "The Unown are gone, every one of them\n"
	.string "at once. The light has gone out with\l"
	.string "them.\p"
	.string "There's something lying where it was.$"

SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_3:
# 66 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	.string "Cynthia: The Alph Key. It's warm, isn't\n"
	.string "it? Like a stone that's been out in the\l"
	.string "sun.\p"
	.string "I've seen carvings like these once\n"
	.string "before, on five doors in a river delta\l"
	.string "out in Tiksi. Tanoby Delta. Nobody's\l"
	.string "been through them in living memory.\p"
	.string "I think that's what this is for.$"

SevenIsland_TanobyRuins_Heart_EventScript_Ring_Text_4:
# 67 "data/maps/SevenIsland_TanobyRuins_Heart/scripts.pory"
	.string "Cynthia: Thank you for bringing me,\n"
	.string "{PLAYER}. I'll be at the café in\l"
	.string "Changu, writing all of this down before\l"
	.string "I forget a word of it.\p"
	.string "Tell me what's behind those doors.$"
