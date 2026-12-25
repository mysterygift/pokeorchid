TimahCity_Gym_MapScripts::
# 6 "data/maps/TimahCity_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TimahCity_Gym_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TimahCity_Gym_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_RestoreSprinklers
	return


TimahCity_Gym_EventScript_Leader::
# 12 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, TimahCity_Gym_EventScript_Leader_3
TimahCity_Gym_EventScript_Leader_1:
# 15 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_HANA, TimahCity_Gym_Text_Intro, TimahCity_Gym_Text_Defeat, TimahCity_Gym_EventScript_Defeated, NO_MUSIC
# 16 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_Post, MSGBOX_AUTOCLOSE
	return

TimahCity_Gym_EventScript_Leader_2:
# 13 "data/maps/TimahCity_Gym/scripts.pory"
	goto TimahCity_Gym_EventScript_Rematch
	goto TimahCity_Gym_EventScript_Leader_1

TimahCity_Gym_EventScript_Leader_3:
# 12 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Gym_EventScript_Leader_2
	goto TimahCity_Gym_EventScript_Leader_1


TimahCity_Gym_EventScript_Defeated::
# 20 "data/maps/TimahCity_Gym/scripts.pory"
	setflag FLAG_BADGE01_GET
# 21 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_0x8008, 1
# 22 "data/maps/TimahCity_Gym/scripts.pory"
	call Common_EventScript_SetGymTrainers
# 23 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_ORCHID_RESEARCH, 0
	goto_if_eq TimahCity_Gym_EventScript_Defeated_2
TimahCity_Gym_EventScript_Defeated_1:
# 26 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Defeated_Text_0
# 27 "data/maps/TimahCity_Gym/scripts.pory"
	release
	return

TimahCity_Gym_EventScript_Defeated_2:
# 24 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_ORCHID_RESEARCH, 1
	goto TimahCity_Gym_EventScript_Defeated_1


TimahCity_Gym_EventScript_Guide::
# 31 "data/maps/TimahCity_Gym/scripts.pory"
	lock
# 32 "data/maps/TimahCity_Gym/scripts.pory"
	faceplayer
# 33 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Gym_EventScript_Guide_2
# 36 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Guide_Text_1
TimahCity_Gym_EventScript_Guide_1:
# 38 "data/maps/TimahCity_Gym/scripts.pory"
	release
	return

TimahCity_Gym_EventScript_Guide_2:
# 34 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Guide_Text_0
	goto TimahCity_Gym_EventScript_Guide_1


TimahCity_Gym_EventScript_Statue::
# 42 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Gym_EventScript_Statue_1
# 45 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

TimahCity_Gym_EventScript_Statue_1:
# 43 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


TimahCity_Gym_EventScript_Suria::
# 50 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_SURIA, TimahCity_Gym_Text_SuriaIntro, TimahCity_Gym_Text_SuriaDefeat
# 51 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_SuriaPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_WeiMing::
# 56 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_WEI_MING, TimahCity_Gym_Text_WeiMingIntro, TimahCity_Gym_Text_WeiMingDefeat
# 57 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_WeiMingPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_Kamala::
# 62 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_KAMALA, TimahCity_Gym_Text_KamalaIntro, TimahCity_Gym_Text_KamalaDefeat
# 63 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_KamalaPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_Sprinkler1::
# 72 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 73 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler1_2
# 77 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_ToW
# 78 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_1, 0
TimahCity_Gym_EventScript_Sprinkler1_1:
# 80 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler1_2:
# 74 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_ToE
# 75 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto TimahCity_Gym_EventScript_Sprinkler1_1


TimahCity_Gym_EventScript_Sprinkler1_ToE::
# 84 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 85 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x263, TRUE
# 86 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x247, TRUE
# 87 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 88 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 89 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x264, TRUE
# 90 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x256, TRUE
# 91 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 92 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 93 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x265, TRUE
# 94 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x21F, FALSE
# 95 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 96 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 97 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x21D, FALSE
# 98 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 99 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 100 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25F, TRUE
# 101 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 102 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 103 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25E, TRUE
# 104 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 105 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 106 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25D, TRUE
# 107 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 108 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 109 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x257, TRUE
# 110 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 111 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 112 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x266, TRUE
# 113 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 114 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 115 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x258, TRUE
# 116 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x267, TRUE
# 117 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 118 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 119 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x259, TRUE
# 120 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x268, TRUE
# 121 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 122 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 123 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 124 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x23E, TRUE
# 125 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x23F, TRUE
# 126 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler1_ToW::
# 131 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 132 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x247, TRUE
# 133 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x25A, TRUE
# 134 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 135 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 136 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x248, TRUE
# 137 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x25B, TRUE
# 138 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 139 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 140 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x21D, FALSE
# 141 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x25C, TRUE
# 142 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 143 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 144 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x21F, FALSE
# 145 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 146 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 147 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25D, TRUE
# 148 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 149 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 150 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25E, TRUE
# 151 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 152 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 153 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25F, TRUE
# 154 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 155 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 156 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x246, TRUE
# 157 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 158 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 159 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x260, TRUE
# 160 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 161 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 162 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x261, TRUE
# 163 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x245, TRUE
# 164 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 165 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 166 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x262, TRUE
# 167 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x244, TRUE
# 168 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 169 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 170 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 171 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x227, TRUE
# 172 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x228, TRUE
# 173 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler1_SetE::
# 178 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x21D, FALSE
# 179 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x21F, FALSE
# 180 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x256, TRUE
# 181 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x247, TRUE
# 182 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x257, TRUE
# 183 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x258, TRUE
# 184 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x259, TRUE
# 185 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x23E, TRUE
# 186 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x23F, TRUE
	return


TimahCity_Gym_EventScript_Sprinkler2::
# 191 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 192 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_2, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler2_2
# 196 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_ToE
# 197 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_2, 0
TimahCity_Gym_EventScript_Sprinkler2_1:
# 199 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler2_2:
# 193 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_ToW
# 194 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_2, 1
	goto TimahCity_Gym_EventScript_Sprinkler2_1


TimahCity_Gym_EventScript_Sprinkler2_ToW::
# 203 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 204 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x269, TRUE
# 205 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26A, TRUE
# 206 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 207 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 208 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26B, TRUE
# 209 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x25B, TRUE
# 210 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 211 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 212 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x21D, FALSE
# 213 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x25C, TRUE
# 214 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 215 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 216 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x21F, FALSE
# 217 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 218 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 219 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26C, TRUE
# 220 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 221 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 222 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26D, TRUE
# 223 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 224 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 225 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26E, TRUE
# 226 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 227 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 228 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26F, TRUE
# 229 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 230 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 231 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x270, TRUE
# 232 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 233 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 234 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x271, TRUE
# 235 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x272, TRUE
# 236 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 237 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 238 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x262, TRUE
# 239 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x273, TRUE
# 240 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 241 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 242 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 243 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x227, TRUE
# 244 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x228, TRUE
# 245 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler2_ToE::
# 250 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 251 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x274, TRUE
# 252 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x23A, TRUE
# 253 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 254 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 255 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x264, TRUE
# 256 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x239, TRUE
# 257 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 258 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 259 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x265, TRUE
# 260 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x21F, FALSE
# 261 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 262 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 263 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x21D, FALSE
# 264 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 265 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 266 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26E, TRUE
# 267 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 268 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 269 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26D, TRUE
# 270 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 271 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 272 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26C, TRUE
# 273 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 274 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 275 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x23B, TRUE
# 276 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 277 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 278 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x275, TRUE
# 279 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 280 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 281 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x23C, TRUE
# 282 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x276, TRUE
# 283 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 284 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 285 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x23D, TRUE
# 286 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x268, TRUE
# 287 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 288 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 289 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 290 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x23E, TRUE
# 291 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x23F, TRUE
# 292 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler2_SetW::
# 297 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x227, TRUE
# 298 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x228, TRUE
# 299 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x273, TRUE
# 300 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x272, TRUE
# 301 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26F, TRUE
# 302 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x269, TRUE
# 303 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26B, TRUE
# 304 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x21D, FALSE
# 305 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x21F, FALSE
	return


TimahCity_Gym_EventScript_Sprinkler3::
# 310 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 311 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_3, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler3_2
# 315 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_ToW
# 316 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_3, 0
TimahCity_Gym_EventScript_Sprinkler3_1:
# 318 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler3_2:
# 312 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_ToE
# 313 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_3, 1
	goto TimahCity_Gym_EventScript_Sprinkler3_1


TimahCity_Gym_EventScript_Sprinkler3_ToE::
# 322 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 323 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x286, TRUE
# 324 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x278, TRUE
# 325 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 326 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 327 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x264, TRUE
# 328 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x277, TRUE
# 329 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 330 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 331 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x265, TRUE
# 332 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x21F, FALSE
# 333 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 334 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 335 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x21D, FALSE
# 336 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 337 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 338 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x283, TRUE
# 339 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 340 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 341 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x282, TRUE
# 342 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 343 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 344 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x281, TRUE
# 345 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 346 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 347 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x279, TRUE
# 348 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 349 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 350 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x287, TRUE
# 351 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 352 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 353 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x27A, TRUE
# 354 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x288, TRUE
# 355 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 356 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 357 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27B, TRUE
# 358 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x289, TRUE
# 359 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 360 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 361 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 362 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27C, TRUE
# 363 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x27D, TRUE
# 364 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler3_ToW::
# 369 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 370 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x22C, TRUE
# 371 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27E, TRUE
# 372 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 373 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 374 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x22C, TRUE
# 375 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27F, TRUE
# 376 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 377 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 378 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x22C, TRUE
# 379 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x280, TRUE
# 380 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 381 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 382 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x22D, TRUE
# 383 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 384 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 385 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x281, TRUE
# 386 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 387 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 388 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x282, TRUE
# 389 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 390 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 391 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x283, TRUE
# 392 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 393 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 394 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x22B, TRUE
# 395 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 396 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 397 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x284, TRUE
# 398 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 399 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 400 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x285, TRUE
# 401 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x22A, TRUE
# 402 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 403 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 404 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x262, TRUE
# 405 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x229, TRUE
# 406 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 407 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 408 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 409 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x227, TRUE
# 410 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x228, TRUE
# 411 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler3_SetE::
# 416 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x21D, FALSE
# 417 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x21F, FALSE
# 418 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x277, TRUE
# 419 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x278, TRUE
# 420 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x279, TRUE
# 421 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x27A, TRUE
# 422 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27B, TRUE
# 423 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27C, TRUE
# 424 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x27D, TRUE
	return


TimahCity_Gym_EventScript_RestoreSprinklers::
# 429 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_1, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_2
TimahCity_Gym_EventScript_RestoreSprinklers_1:
# 432 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_2, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_5
TimahCity_Gym_EventScript_RestoreSprinklers_4:
# 435 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_3, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_8
TimahCity_Gym_EventScript_RestoreSprinklers_7:
	return

TimahCity_Gym_EventScript_RestoreSprinklers_2:
# 430 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_SetE
	goto TimahCity_Gym_EventScript_RestoreSprinklers_1

TimahCity_Gym_EventScript_RestoreSprinklers_5:
# 433 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_SetW
	goto TimahCity_Gym_EventScript_RestoreSprinklers_4

TimahCity_Gym_EventScript_RestoreSprinklers_8:
# 436 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_SetE
	goto TimahCity_Gym_EventScript_RestoreSprinklers_7


TimahCity_Gym_EventScript_Rematch::
# 493 "data/maps/TimahCity_Gym/scripts.pory"
	lock
# 494 "data/maps/TimahCity_Gym/scripts.pory"
	faceplayer
# 495 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_HANA, TimahCity_Gym_EventScript_Rematch_2
# 500 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 501 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TimahCity_Gym_EventScript_Rematch_5
# 506 "data/maps/TimahCity_Gym/scripts.pory"
	closemessage
# 507 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_HANA_2, TimahCity_Gym_Text_RematchDefeat
# 508 "data/maps/TimahCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_HANA
# 509 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_3
# 510 "data/maps/TimahCity_Gym/scripts.pory"
	release
	end

TimahCity_Gym_EventScript_Rematch_2:
# 496 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_0
# 497 "data/maps/TimahCity_Gym/scripts.pory"
	release
	end

TimahCity_Gym_EventScript_Rematch_5:
# 502 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_2
# 503 "data/maps/TimahCity_Gym/scripts.pory"
	release
	end


TimahCity_Gym_EventScript_Defeated_Text_0:
# 26 "data/maps/TimahCity_Gym/scripts.pory"
	.string "{PLAYER} received the Orchid Badge!$"

TimahCity_Gym_EventScript_Guide_Text_0:
# 34 "data/maps/TimahCity_Gym/scripts.pory"
	.string "You beat Hana! Her garden's never\n"
	.string "looked so well watered.$"

TimahCity_Gym_EventScript_Guide_Text_1:
# 36 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Hey, Challenger! Hana's garden is\n"
	.string "watered by sprinklers, and their spray\l"
	.string "closes off the gaps in the hedges.\p"
	.string "Walk up to a sprinkler and press A to\n"
	.string "swing it round. Turn one, and the gap on\l"
	.string "the other side opens up.\p"
	.string "Hana uses Grass-type Pokémon. Fire,\n"
	.string "Flying or Ice will make short work of\l"
	.string "them!$"

TimahCity_Gym_EventScript_Statue_Text_0:
# 43 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Timah City Pokémon Gym\p"
	.string "Hana's certified Trainers:\n"
	.string "{PLAYER}$"

TimahCity_Gym_EventScript_Statue_Text_1:
# 45 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Timah City Pokémon Gym\p"
	.string "Hana's certified Trainers:\n"
	.string "None yet.$"

TimahCity_Gym_EventScript_Rematch_Text_0:
# 496 "data/maps/TimahCity_Gym/scripts.pory"
	.string "We've battled once today. Let the soil\n"
	.string "rest, and come back tomorrow.$"

TimahCity_Gym_EventScript_Rematch_Text_1:
# 500 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Back in my garden? Everything has\n"
	.string "grown since you were here, my Pokémon\l"
	.string "most of all.\p"
	.string "Shall I show you?$"

TimahCity_Gym_EventScript_Rematch_Text_2:
# 502 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Then stop and smell the orchids on your\n"
	.string "way out.$"

TimahCity_Gym_EventScript_Rematch_Text_3:
# 509 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Come again tomorrow. A garden needs a\n"
	.string "day to recover.$"

TimahCity_Gym_Text_Intro::
# 442 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Welcome to my garden. My orchids bloom\n"
	.string "nowhere else in the world, and neither\l"
	.string "does my battling style!$"

TimahCity_Gym_Text_Defeat::
# 446 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Oh my… you pruned my team right back.$"

TimahCity_Gym_Text_Post::
# 450 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Treat every living thing as gently as an\n"
	.string "orchid and it will grow strong for you.$"

TimahCity_Gym_Text_SuriaIntro::
# 454 "data/maps/TimahCity_Gym/scripts.pory"
	.string "I water these beds every morning. Don't\n"
	.string "you dare trample them!$"

TimahCity_Gym_Text_SuriaDefeat::
# 458 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Wilted…$"

TimahCity_Gym_Text_SuriaPost::
# 462 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Each sprinkler only waters one side at a\n"
	.string "time. Think about which gap you want\l"
	.string "open.$"

TimahCity_Gym_Text_WeiMingIntro::
# 466 "data/maps/TimahCity_Gym/scripts.pory"
	.string "You found your way in here? Then you've\n"
	.string "earned a battle!$"

TimahCity_Gym_Text_WeiMingDefeat::
# 470 "data/maps/TimahCity_Gym/scripts.pory"
	.string "I got lost in the hedges again…$"

TimahCity_Gym_Text_WeiMingPost::
# 474 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Sometimes you have to turn a sprinkler\n"
	.string "you've already turned once.$"

TimahCity_Gym_Text_KamalaIntro::
# 478 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Smell that? Fresh blooms after the rain.\n"
	.string "My Pokémon love it.$"

TimahCity_Gym_Text_KamalaDefeat::
# 482 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Such a lovely battle. Like a breath of\n"
	.string "spring air.$"

TimahCity_Gym_Text_KamalaPost::
# 486 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Hana is just up ahead. Her Iyepure is\n"
	.string "her pride and joy.$"

TimahCity_Gym_Text_RematchDefeat::
# 514 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Pruned right back again! They'll grow\n"
	.string "thicker for it.$"
