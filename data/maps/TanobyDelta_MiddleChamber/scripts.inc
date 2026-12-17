TanobyDelta_MiddleChamber_MapScripts::
# 3 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD
# 12 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_ORIGIN, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD_2
TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 7 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_CHAMBER_OF_ORIGIN, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 5 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	call TanobyDelta_MiddleChamber_EventScript_SetDoor
	goto TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1

TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 8 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	call TanobyDelta_MiddleChamber_EventScript_SetWayDown
	return

TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 13 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TEMP_12
# 14 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TEMP_13
# 15 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TEMP_14
# 16 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_ORIGIN, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 16 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_TANOBY_TIME, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 16 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_TANOBY_SPACE, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 16 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_TANOBY_VOID, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 16 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_TANOBY_HEART, TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

TanobyDelta_MiddleChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 17 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TEMP_11
	return


TanobyDelta_MiddleChamber_EventScript_SetDoor::
# 23 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setmetatile 11, 16, 0x3A3, TRUE
# 24 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setmetatile 11, 17, 0x3A6, FALSE
	return


TanobyDelta_MiddleChamber_EventScript_Door::
# 29 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	lockall
# 30 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_ORIGIN, TanobyDelta_MiddleChamber_EventScript_Door_2
# 35 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_TEMP_11, TanobyDelta_MiddleChamber_EventScript_Door_5
# 40 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Door_Text_2
# 41 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Door_Text_3, MSGBOX_YESNO
# 42 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Door_8
# 47 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 48 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	special EnterCode
# 49 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitstate
# 50 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	special Tanoby_CheckWord
# 51 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Door_11
# 57 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 58 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 59 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 60 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_ORIGIN_1
# 61 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_ORIGIN_2
# 62 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_ORIGIN_3
# 63 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_ORIGIN_4
# 64 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_ORIGIN_5
# 65 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_ORIGIN_6
# 66 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TANOBY_ORIGIN
# 67 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	call TanobyDelta_MiddleChamber_EventScript_SetDoor
# 68 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	special DrawWholeMapView
# 69 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 70 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playse SE_DOOR
# 71 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 30
# 72 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Door_Text_5
# 73 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	return

TanobyDelta_MiddleChamber_EventScript_Door_2:
# 31 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Door_Text_0
# 32 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Door_5:
# 36 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Door_Text_1
# 37 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Door_8:
# 43 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 44 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Door_11:
# 52 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playse SE_FAILURE
# 53 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Door_Text_4
# 54 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end


TanobyDelta_MiddleChamber_EventScript_Dialga::
# 80 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	lockall
# 81 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_CAUGHT_DIALGA, TanobyDelta_MiddleChamber_EventScript_Dialga_2
# 86 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_HOLON_FABA_DEFEATED, TanobyDelta_MiddleChamber_EventScript_Dialga_5
# 91 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Dialga_Text_2, MSGBOX_YESNO
# 92 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Dialga_8
# 97 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 98 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 99 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 100 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 101 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	clearflag FLAG_TEMP_12
# 102 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	addobject LOCALID_TANOBY_DIALGA
# 103 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 104 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 20
# 105 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_DIALGA, CRY_MODE_ENCOUNTER
# 106 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 40
# 107 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 108 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setwildbattle SPECIES_DIALGA, 75
# 109 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setvar VAR_LAST_TALKED, LOCALID_TANOBY_DIALGA
# 110 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 111 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitstate
# 112 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 113 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_DIALGA
# 114 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TEMP_12
# 115 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 116 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Dialga_11
# 120 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 121 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Dialga_Text_3
TanobyDelta_MiddleChamber_EventScript_Dialga_10:
# 123 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	return

TanobyDelta_MiddleChamber_EventScript_Dialga_2:
# 82 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Dialga_Text_0
# 83 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Dialga_5:
# 87 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Dialga_Text_1
# 88 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Dialga_8:
# 93 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 94 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Dialga_11:
# 117 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_CAUGHT_DIALGA
# 118 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
	goto TanobyDelta_MiddleChamber_EventScript_Dialga_10


TanobyDelta_MiddleChamber_EventScript_Palkia::
# 127 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	lockall
# 128 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_CAUGHT_PALKIA, TanobyDelta_MiddleChamber_EventScript_Palkia_2
# 133 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, TanobyDelta_MiddleChamber_EventScript_Palkia_5
# 138 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Palkia_Text_2, MSGBOX_YESNO
# 139 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Palkia_8
# 144 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 145 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 146 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 147 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 148 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	clearflag FLAG_TEMP_13
# 149 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	addobject LOCALID_TANOBY_PALKIA
# 150 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 151 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 20
# 152 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_PALKIA, CRY_MODE_ENCOUNTER
# 153 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 40
# 154 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 155 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setwildbattle SPECIES_PALKIA, 75
# 156 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setvar VAR_LAST_TALKED, LOCALID_TANOBY_PALKIA
# 157 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 158 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitstate
# 159 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 160 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_PALKIA
# 161 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TEMP_13
# 162 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 163 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Palkia_11
# 167 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 168 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Dialga_Text_3
TanobyDelta_MiddleChamber_EventScript_Palkia_10:
# 170 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	return

TanobyDelta_MiddleChamber_EventScript_Palkia_2:
# 129 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Palkia_Text_0
# 130 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Palkia_5:
# 134 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Palkia_Text_1
# 135 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Palkia_8:
# 140 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 141 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Palkia_11:
# 164 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_CAUGHT_PALKIA
# 165 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
	goto TanobyDelta_MiddleChamber_EventScript_Palkia_10


TanobyDelta_MiddleChamber_EventScript_Giratina::
# 174 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	lockall
# 175 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_CAUGHT_GIRATINA, TanobyDelta_MiddleChamber_EventScript_Giratina_2
# 180 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_COLLECTED_ALL_SILVER_SYMBOLS, TanobyDelta_MiddleChamber_EventScript_Giratina_5
# 185 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Giratina_Text_2, MSGBOX_YESNO
# 186 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Giratina_8
# 191 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 192 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 193 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 194 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 195 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	clearflag FLAG_TEMP_14
# 196 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	addobject LOCALID_TANOBY_GIRATINA
# 197 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 198 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 20
# 199 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_GIRATINA, CRY_MODE_ENCOUNTER
# 200 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 40
# 201 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 202 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setwildbattle SPECIES_GIRATINA, 78
# 203 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setvar VAR_LAST_TALKED, LOCALID_TANOBY_GIRATINA
# 204 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 205 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitstate
# 206 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 207 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	removeobject LOCALID_TANOBY_GIRATINA
# 208 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TEMP_14
# 209 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 210 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_Giratina_11
# 214 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 215 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Dialga_Text_3
TanobyDelta_MiddleChamber_EventScript_Giratina_10:
# 217 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	return

TanobyDelta_MiddleChamber_EventScript_Giratina_2:
# 176 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Giratina_Text_0
# 177 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Giratina_5:
# 181 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Giratina_Text_1
# 182 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Giratina_8:
# 187 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 188 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_Giratina_11:
# 211 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_CAUGHT_GIRATINA
# 212 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
	goto TanobyDelta_MiddleChamber_EventScript_Giratina_10


TanobyDelta_MiddleChamber_EventScript_SetWayDown::
# 221 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setmetatile 11, 2, 0x3A3, TRUE
# 222 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setmetatile 11, 3, 0x3A6, FALSE
	return


TanobyDelta_MiddleChamber_EventScript_WayDown::
# 228 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	lockall
# 229 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_CHAMBER_OF_ORIGIN, TanobyDelta_MiddleChamber_EventScript_WayDown_2
# 234 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_WayDown_Text_0
# 235 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	goto_if_unset FLAG_COLLECTED_ALL_GOLD_SYMBOLS, TanobyDelta_MiddleChamber_EventScript_WayDown_5
# 239 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	checkspecies SPECIES_DIALGA
# 240 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_WayDown_8
# 244 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	checkspecies SPECIES_PALKIA
# 245 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_WayDown_11
# 249 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	checkspecies SPECIES_GIRATINA
# 250 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_MiddleChamber_EventScript_WayDown_14
# 254 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	closemessage
# 255 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_DIALGA, CRY_MODE_NORMAL
# 256 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 257 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_PALKIA, CRY_MODE_NORMAL
# 258 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 259 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playmoncry SPECIES_GIRATINA, CRY_MODE_NORMAL
# 260 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	waitmoncry
# 261 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 262 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	setflag FLAG_TANOBY_CHAMBER_OF_ORIGIN
# 263 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	call TanobyDelta_MiddleChamber_EventScript_SetWayDown
# 264 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	special DrawWholeMapView
# 265 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 266 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	playse SE_DOOR
# 267 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	delay 30
# 268 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_WayDown_Text_1
# 269 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	return

TanobyDelta_MiddleChamber_EventScript_WayDown_2:
# 230 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	msgbox TanobyDelta_MiddleChamber_EventScript_Door_Text_0
# 231 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_WayDown_5:
# 236 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_WayDown_8:
# 241 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_WayDown_11:
# 246 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end

TanobyDelta_MiddleChamber_EventScript_WayDown_14:
# 251 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	releaseall
	end


TanobyDelta_MiddleChamber_EventScript_Door_Text_0:
# 31 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "The eye on the door is open.$"

TanobyDelta_MiddleChamber_EventScript_Door_Text_1:
# 36 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "The door is shut, and there's nobody\n"
	.string "here. Six worn squares have been cut\l"
	.string "round the floor, in a ring.\p"
	.string "Four marks on the door. One for each of\n"
	.string "the other chambers.$"

TanobyDelta_MiddleChamber_EventScript_Door_Text_2:
# 40 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "Six Unown have come, and they're\n"
	.string "standing in a ring. There's a line cut\l"
	.string "over the door.\p"
	.string "“READ US AS THE SUN GOES ROUND, FROM\n"
	.string "THE TOP. WHERE DID YOU COME FROM?”$"

TanobyDelta_MiddleChamber_EventScript_Door_Text_3:
# 41 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "Say a word to the door?$"

TanobyDelta_MiddleChamber_EventScript_Door_Text_4:
# 53 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "Nothing. The Unown turned to look at\n"
	.string "you, all at once, and turned away again.$"

TanobyDelta_MiddleChamber_EventScript_Door_Text_5:
# 72 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "The Unown are gone, and the stone went\n"
	.string "with them. The way in is open.$"

TanobyDelta_MiddleChamber_EventScript_Dialga_Text_0:
# 82 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "TIME is cut into the stone. It's quiet\n"
	.string "now.$"

TanobyDelta_MiddleChamber_EventScript_Dialga_Text_1:
# 87 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "TIME is cut into the stone, and under\n"
	.string "it:\p"
	.string "“SOMEBODY FAR AWAY IS STEALING LIGHT\n"
	.string "OUT OF THE GROUND. I WILL NOT WAKE\l"
	.string "UNTIL IT IS GIVEN BACK.”$"

TanobyDelta_MiddleChamber_EventScript_Dialga_Text_2:
# 91 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "TIME is cut into the stone. It's\n"
	.string "humming, and your shadow is pointing\l"
	.string "the wrong way.\p"
	.string "Touch it?$"

TanobyDelta_MiddleChamber_EventScript_Dialga_Text_3:
# 121 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "It went back the way it came. The stone\n"
	.string "is still humming.$"

TanobyDelta_MiddleChamber_EventScript_Palkia_Text_0:
# 129 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "SPACE is cut into the stone. It's quiet\n"
	.string "now.$"

TanobyDelta_MiddleChamber_EventScript_Palkia_Text_1:
# 134 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "SPACE is cut into the stone, and under\n"
	.string "it:\p"
	.string "“THE SEA TURNS OVER IN ITS SLEEP, AND\n"
	.string "SO DOES THE FIRE, OUT AMONG SEVEN\l"
	.string "ISLANDS. UNTIL THEY ARE SETTLED I HAVE\l"
	.string "NO ROOM.”$"

TanobyDelta_MiddleChamber_EventScript_Palkia_Text_2:
# 138 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "SPACE is cut into the stone. It's\n"
	.string "humming. The walls look further away\l"
	.string "than they did.\p"
	.string "Touch it?$"

TanobyDelta_MiddleChamber_EventScript_Giratina_Text_0:
# 176 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "VOID is cut into the stone. It's quiet\n"
	.string "now.$"

TanobyDelta_MiddleChamber_EventScript_Giratina_Text_1:
# 181 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "VOID is cut into the stone, and under\n"
	.string "it:\p"
	.string "“SEVEN DOORS, SEVEN MASTERS, SEVEN\n"
	.string "MARKS OF SILVER. BRING THEM AND I WILL\l"
	.string "LOOK BACK AT YOU.”$"

TanobyDelta_MiddleChamber_EventScript_Giratina_Text_2:
# 185 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "VOID is cut into the stone. It's\n"
	.string "humming, and it has no reflection. Nor\l"
	.string "has anything near it.\p"
	.string "Touch it?$"

TanobyDelta_MiddleChamber_EventScript_WayDown_Text_0:
# 234 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "A door with no word to it, only three\n"
	.string "hollows, and seven marks that were gold\l"
	.string "once.\p"
	.string "“TIME, AND SPACE, AND WHAT IS UNDER\n"
	.string "THEM. ALL THREE AT MY DOOR TOGETHER,\l"
	.string "AND NOT BEFORE THE GOLD.”$"

TanobyDelta_MiddleChamber_EventScript_WayDown_Text_1:
# 268 "data/maps/TanobyDelta_MiddleChamber/scripts.pory"
	.string "The door is open. There's no sound from\n"
	.string "below. There's no sound from anywhere.$"
