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
	setvar VAR_0x8004, 0
# 28 "data/maps/TimahCity_Gym/scripts.pory"
	call Common_EventScript_StampPermit
# 29 "data/maps/TimahCity_Gym/scripts.pory"
	release
	return

TimahCity_Gym_EventScript_Defeated_2:
# 24 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_ORCHID_RESEARCH, 1
	goto TimahCity_Gym_EventScript_Defeated_1


TimahCity_Gym_EventScript_Guide::
# 33 "data/maps/TimahCity_Gym/scripts.pory"
	lock
# 34 "data/maps/TimahCity_Gym/scripts.pory"
	faceplayer
# 35 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Gym_EventScript_Guide_2
# 38 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Guide_Text_1
TimahCity_Gym_EventScript_Guide_1:
# 40 "data/maps/TimahCity_Gym/scripts.pory"
	release
	return

TimahCity_Gym_EventScript_Guide_2:
# 36 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Guide_Text_0
	goto TimahCity_Gym_EventScript_Guide_1


TimahCity_Gym_EventScript_Statue::
# 44 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Gym_EventScript_Statue_1
# 47 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

TimahCity_Gym_EventScript_Statue_1:
# 45 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


TimahCity_Gym_EventScript_Suria::
# 52 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_SURIA, TimahCity_Gym_Text_SuriaIntro, TimahCity_Gym_Text_SuriaDefeat
# 53 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_SuriaPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_WeiMing::
# 58 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_WEI_MING, TimahCity_Gym_Text_WeiMingIntro, TimahCity_Gym_Text_WeiMingDefeat
# 59 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_WeiMingPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_Kamala::
# 64 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_KAMALA, TimahCity_Gym_Text_KamalaIntro, TimahCity_Gym_Text_KamalaDefeat
# 65 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_KamalaPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_Sprinkler1::
# 74 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 75 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler1_2
# 79 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_ToW
# 80 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_1, 0
TimahCity_Gym_EventScript_Sprinkler1_1:
# 82 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler1_2:
# 76 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_ToE
# 77 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto TimahCity_Gym_EventScript_Sprinkler1_1


TimahCity_Gym_EventScript_Sprinkler1_ToE::
# 86 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 87 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x263, TRUE
# 88 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x247, TRUE
# 89 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 90 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 91 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x264, TRUE
# 92 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x256, TRUE
# 93 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 94 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 95 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x265, TRUE
# 96 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x21F, FALSE
# 97 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 98 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 99 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x21D, FALSE
# 100 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 101 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 102 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25F, TRUE
# 103 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 104 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 105 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25E, TRUE
# 106 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 107 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 108 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25D, TRUE
# 109 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 110 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 111 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x257, TRUE
# 112 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 113 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 114 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x266, TRUE
# 115 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 116 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 117 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x258, TRUE
# 118 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x267, TRUE
# 119 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 120 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 121 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x259, TRUE
# 122 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x268, TRUE
# 123 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 124 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 125 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 126 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x23E, TRUE
# 127 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x23F, TRUE
# 128 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler1_ToW::
# 133 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 134 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x247, TRUE
# 135 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x25A, TRUE
# 136 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 137 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 138 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x248, TRUE
# 139 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x25B, TRUE
# 140 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 141 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 142 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x21D, FALSE
# 143 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x25C, TRUE
# 144 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 145 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 146 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x21F, FALSE
# 147 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 148 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 149 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25D, TRUE
# 150 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 151 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 152 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25E, TRUE
# 153 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 154 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 155 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25F, TRUE
# 156 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 157 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 158 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x246, TRUE
# 159 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 160 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 161 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x260, TRUE
# 162 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 163 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 164 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x261, TRUE
# 165 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x245, TRUE
# 166 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 167 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 168 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x262, TRUE
# 169 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x244, TRUE
# 170 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 171 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 172 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 173 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x227, TRUE
# 174 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x228, TRUE
# 175 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler1_SetE::
# 180 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x21D, FALSE
# 181 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x21F, FALSE
# 182 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x256, TRUE
# 183 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x247, TRUE
# 184 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x257, TRUE
# 185 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x258, TRUE
# 186 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x259, TRUE
# 187 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x23E, TRUE
# 188 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x23F, TRUE
	return


TimahCity_Gym_EventScript_Sprinkler2::
# 193 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 194 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_2, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler2_2
# 198 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_ToE
# 199 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_2, 0
TimahCity_Gym_EventScript_Sprinkler2_1:
# 201 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler2_2:
# 195 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_ToW
# 196 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_2, 1
	goto TimahCity_Gym_EventScript_Sprinkler2_1


TimahCity_Gym_EventScript_Sprinkler2_ToW::
# 205 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 206 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x269, TRUE
# 207 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26A, TRUE
# 208 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 209 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 210 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26B, TRUE
# 211 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x25B, TRUE
# 212 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 213 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 214 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x21D, FALSE
# 215 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x25C, TRUE
# 216 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 217 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 218 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x21F, FALSE
# 219 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 220 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 221 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26C, TRUE
# 222 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 223 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 224 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26D, TRUE
# 225 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 226 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 227 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26E, TRUE
# 228 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 229 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 230 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26F, TRUE
# 231 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 232 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 233 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x270, TRUE
# 234 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 235 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 236 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x271, TRUE
# 237 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x272, TRUE
# 238 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 239 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 240 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x262, TRUE
# 241 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x273, TRUE
# 242 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 243 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 244 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 245 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x227, TRUE
# 246 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x228, TRUE
# 247 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler2_ToE::
# 252 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 253 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x274, TRUE
# 254 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x23A, TRUE
# 255 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 256 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 257 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x264, TRUE
# 258 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x239, TRUE
# 259 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 260 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 261 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x265, TRUE
# 262 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x21F, FALSE
# 263 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 264 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 265 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x21D, FALSE
# 266 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 267 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 268 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26E, TRUE
# 269 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 270 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 271 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26D, TRUE
# 272 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 273 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 274 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26C, TRUE
# 275 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 276 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 277 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x23B, TRUE
# 278 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 279 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 280 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x275, TRUE
# 281 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 282 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 283 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x23C, TRUE
# 284 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x276, TRUE
# 285 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 286 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 287 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x23D, TRUE
# 288 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x268, TRUE
# 289 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 290 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 291 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 292 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x23E, TRUE
# 293 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x23F, TRUE
# 294 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler2_SetW::
# 299 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x227, TRUE
# 300 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x228, TRUE
# 301 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x273, TRUE
# 302 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x272, TRUE
# 303 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26F, TRUE
# 304 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x269, TRUE
# 305 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26B, TRUE
# 306 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x21D, FALSE
# 307 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x21F, FALSE
	return


TimahCity_Gym_EventScript_Sprinkler3::
# 312 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 313 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_3, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler3_2
# 317 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_ToW
# 318 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_3, 0
TimahCity_Gym_EventScript_Sprinkler3_1:
# 320 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler3_2:
# 314 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_ToE
# 315 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_3, 1
	goto TimahCity_Gym_EventScript_Sprinkler3_1


TimahCity_Gym_EventScript_Sprinkler3_ToE::
# 324 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 325 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x286, TRUE
# 326 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x278, TRUE
# 327 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 328 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 329 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x264, TRUE
# 330 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x277, TRUE
# 331 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 332 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 333 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x265, TRUE
# 334 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x21F, FALSE
# 335 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 336 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 337 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x21D, FALSE
# 338 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 339 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 340 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x283, TRUE
# 341 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 342 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 343 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x282, TRUE
# 344 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 345 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 346 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x281, TRUE
# 347 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 348 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 349 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x279, TRUE
# 350 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 351 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 352 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x287, TRUE
# 353 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 354 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 355 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x27A, TRUE
# 356 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x288, TRUE
# 357 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 358 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 359 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27B, TRUE
# 360 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x289, TRUE
# 361 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 362 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 363 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 364 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27C, TRUE
# 365 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x27D, TRUE
# 366 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler3_ToW::
# 371 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 372 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x22C, TRUE
# 373 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27E, TRUE
# 374 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 375 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 376 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x22C, TRUE
# 377 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27F, TRUE
# 378 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 379 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 380 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x22C, TRUE
# 381 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x280, TRUE
# 382 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 383 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 384 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x22D, TRUE
# 385 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 386 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 387 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x281, TRUE
# 388 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 389 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 390 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x282, TRUE
# 391 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 392 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 393 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x283, TRUE
# 394 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 395 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 396 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x22B, TRUE
# 397 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 398 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 399 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x284, TRUE
# 400 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 401 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 402 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x285, TRUE
# 403 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x22A, TRUE
# 404 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 405 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 406 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x262, TRUE
# 407 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x229, TRUE
# 408 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 409 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 410 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 411 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x227, TRUE
# 412 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x228, TRUE
# 413 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler3_SetE::
# 418 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x21D, FALSE
# 419 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x21F, FALSE
# 420 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x277, TRUE
# 421 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x278, TRUE
# 422 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x279, TRUE
# 423 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x27A, TRUE
# 424 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27B, TRUE
# 425 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27C, TRUE
# 426 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x27D, TRUE
	return


TimahCity_Gym_EventScript_RestoreSprinklers::
# 431 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_1, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_2
TimahCity_Gym_EventScript_RestoreSprinklers_1:
# 434 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_2, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_5
TimahCity_Gym_EventScript_RestoreSprinklers_4:
# 437 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_3, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_8
TimahCity_Gym_EventScript_RestoreSprinklers_7:
	return

TimahCity_Gym_EventScript_RestoreSprinklers_2:
# 432 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_SetE
	goto TimahCity_Gym_EventScript_RestoreSprinklers_1

TimahCity_Gym_EventScript_RestoreSprinklers_5:
# 435 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_SetW
	goto TimahCity_Gym_EventScript_RestoreSprinklers_4

TimahCity_Gym_EventScript_RestoreSprinklers_8:
# 438 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_SetE
	goto TimahCity_Gym_EventScript_RestoreSprinklers_7


TimahCity_Gym_EventScript_Rematch::
# 495 "data/maps/TimahCity_Gym/scripts.pory"
	lock
# 496 "data/maps/TimahCity_Gym/scripts.pory"
	faceplayer
# 497 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_HANA, TimahCity_Gym_EventScript_Rematch_2
# 502 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 503 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TimahCity_Gym_EventScript_Rematch_5
# 508 "data/maps/TimahCity_Gym/scripts.pory"
	closemessage
# 509 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_HANA_2, TimahCity_Gym_Text_RematchDefeat
# 510 "data/maps/TimahCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_HANA
# 511 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_3
# 512 "data/maps/TimahCity_Gym/scripts.pory"
	release
	end

TimahCity_Gym_EventScript_Rematch_2:
# 498 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_0
# 499 "data/maps/TimahCity_Gym/scripts.pory"
	release
	end

TimahCity_Gym_EventScript_Rematch_5:
# 504 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Rematch_Text_2
# 505 "data/maps/TimahCity_Gym/scripts.pory"
	release
	end


TimahCity_Gym_EventScript_Defeated_Text_0:
# 26 "data/maps/TimahCity_Gym/scripts.pory"
	.string "{PLAYER} received the Orchid Badge!$"

TimahCity_Gym_EventScript_Guide_Text_0:
# 36 "data/maps/TimahCity_Gym/scripts.pory"
	.string "You beat Hana! Her garden's never\n"
	.string "looked so well watered.$"

TimahCity_Gym_EventScript_Guide_Text_1:
# 38 "data/maps/TimahCity_Gym/scripts.pory"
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
# 45 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Timah City Pokémon Gym\p"
	.string "Hana's certified Trainers:\n"
	.string "{PLAYER}$"

TimahCity_Gym_EventScript_Statue_Text_1:
# 47 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Timah City Pokémon Gym\p"
	.string "Hana's certified Trainers:\n"
	.string "None yet.$"

TimahCity_Gym_EventScript_Rematch_Text_0:
# 498 "data/maps/TimahCity_Gym/scripts.pory"
	.string "We've battled once today. Let the soil\n"
	.string "rest, and come back tomorrow.$"

TimahCity_Gym_EventScript_Rematch_Text_1:
# 502 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Back in my garden? Everything has\n"
	.string "grown since you were here, my Pokémon\l"
	.string "most of all.\p"
	.string "Shall I show you?$"

TimahCity_Gym_EventScript_Rematch_Text_2:
# 504 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Then stop and smell the orchids on your\n"
	.string "way out.$"

TimahCity_Gym_EventScript_Rematch_Text_3:
# 511 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Come again tomorrow. A garden needs a\n"
	.string "day to recover.$"

TimahCity_Gym_Text_Intro::
# 444 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Welcome to my garden. My orchids bloom\n"
	.string "nowhere else in the world, and neither\l"
	.string "does my battling style!$"

TimahCity_Gym_Text_Defeat::
# 448 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Oh my… you pruned my team right back.$"

TimahCity_Gym_Text_Post::
# 452 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Treat every living thing as gently as an\n"
	.string "orchid and it will grow strong for you.$"

TimahCity_Gym_Text_SuriaIntro::
# 456 "data/maps/TimahCity_Gym/scripts.pory"
	.string "I water these beds every morning. Don't\n"
	.string "you dare trample them!$"

TimahCity_Gym_Text_SuriaDefeat::
# 460 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Wilted…$"

TimahCity_Gym_Text_SuriaPost::
# 464 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Each sprinkler only waters one side at a\n"
	.string "time. Think about which gap you want\l"
	.string "open.$"

TimahCity_Gym_Text_WeiMingIntro::
# 468 "data/maps/TimahCity_Gym/scripts.pory"
	.string "You found your way in here? Then you've\n"
	.string "earned a battle!$"

TimahCity_Gym_Text_WeiMingDefeat::
# 472 "data/maps/TimahCity_Gym/scripts.pory"
	.string "I got lost in the hedges again…$"

TimahCity_Gym_Text_WeiMingPost::
# 476 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Sometimes you have to turn a sprinkler\n"
	.string "you've already turned once.$"

TimahCity_Gym_Text_KamalaIntro::
# 480 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Smell that? Fresh blooms after the rain.\n"
	.string "My Pokémon love it.$"

TimahCity_Gym_Text_KamalaDefeat::
# 484 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Such a lovely battle. Like a breath of\n"
	.string "spring air.$"

TimahCity_Gym_Text_KamalaPost::
# 488 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Hana is just up ahead. Her Iyepure is\n"
	.string "her pride and joy.$"

TimahCity_Gym_Text_RematchDefeat::
# 516 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Pruned right back again! They'll grow\n"
	.string "thicker for it.$"
