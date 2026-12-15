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
	trainerbattle_single TRAINER_LEADER_HANA, TimahCity_Gym_Text_Intro, TimahCity_Gym_Text_Defeat, TimahCity_Gym_EventScript_Defeated, NO_MUSIC
# 13 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_Post, MSGBOX_AUTOCLOSE
	return


TimahCity_Gym_EventScript_Defeated::
# 17 "data/maps/TimahCity_Gym/scripts.pory"
	setflag FLAG_BADGE01_GET
# 18 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_0x8008, 1
# 19 "data/maps/TimahCity_Gym/scripts.pory"
	call Common_EventScript_SetGymTrainers
# 20 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_ORCHID_RESEARCH, 0
	goto_if_eq TimahCity_Gym_EventScript_Defeated_2
TimahCity_Gym_EventScript_Defeated_1:
# 23 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Defeated_Text_0
# 24 "data/maps/TimahCity_Gym/scripts.pory"
	release
	return

TimahCity_Gym_EventScript_Defeated_2:
# 21 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_ORCHID_RESEARCH, 1
	goto TimahCity_Gym_EventScript_Defeated_1


TimahCity_Gym_EventScript_Guide::
# 28 "data/maps/TimahCity_Gym/scripts.pory"
	lock
# 29 "data/maps/TimahCity_Gym/scripts.pory"
	faceplayer
# 30 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Gym_EventScript_Guide_2
# 33 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Guide_Text_1
TimahCity_Gym_EventScript_Guide_1:
# 35 "data/maps/TimahCity_Gym/scripts.pory"
	release
	return

TimahCity_Gym_EventScript_Guide_2:
# 31 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Guide_Text_0
	goto TimahCity_Gym_EventScript_Guide_1


TimahCity_Gym_EventScript_Statue::
# 39 "data/maps/TimahCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_Gym_EventScript_Statue_1
# 42 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

TimahCity_Gym_EventScript_Statue_1:
# 40 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


TimahCity_Gym_EventScript_Suria::
# 47 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_SURIA, TimahCity_Gym_Text_SuriaIntro, TimahCity_Gym_Text_SuriaDefeat
# 48 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_SuriaPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_WeiMing::
# 53 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_WEI_MING, TimahCity_Gym_Text_WeiMingIntro, TimahCity_Gym_Text_WeiMingDefeat
# 54 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_WeiMingPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_Kamala::
# 59 "data/maps/TimahCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_KAMALA, TimahCity_Gym_Text_KamalaIntro, TimahCity_Gym_Text_KamalaDefeat
# 60 "data/maps/TimahCity_Gym/scripts.pory"
	msgbox TimahCity_Gym_Text_KamalaPost, MSGBOX_AUTOCLOSE
	end


TimahCity_Gym_EventScript_Sprinkler1::
# 69 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 70 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler1_2
# 74 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_ToW
# 75 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_1, 0
TimahCity_Gym_EventScript_Sprinkler1_1:
# 77 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler1_2:
# 71 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_ToE
# 72 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto TimahCity_Gym_EventScript_Sprinkler1_1


TimahCity_Gym_EventScript_Sprinkler1_ToE::
# 81 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 82 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x263, TRUE
# 83 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x247, TRUE
# 84 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 85 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 86 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x264, TRUE
# 87 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x256, TRUE
# 88 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 89 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 90 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x265, TRUE
# 91 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x21F, FALSE
# 92 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 93 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 94 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x21D, FALSE
# 95 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 96 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 97 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25F, TRUE
# 98 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 99 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 100 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25E, TRUE
# 101 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 102 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 103 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25D, TRUE
# 104 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 105 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 106 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x257, TRUE
# 107 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 108 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 109 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x266, TRUE
# 110 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 111 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 112 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x258, TRUE
# 113 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x267, TRUE
# 114 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 115 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 116 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x259, TRUE
# 117 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x268, TRUE
# 118 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 119 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 120 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 121 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x23E, TRUE
# 122 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x23F, TRUE
# 123 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler1_ToW::
# 128 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 129 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x247, TRUE
# 130 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x25A, TRUE
# 131 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 132 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 133 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x248, TRUE
# 134 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x25B, TRUE
# 135 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 136 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 137 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x21D, FALSE
# 138 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x25C, TRUE
# 139 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 140 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 141 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x21F, FALSE
# 142 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 143 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 144 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25D, TRUE
# 145 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 146 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 147 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25E, TRUE
# 148 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 149 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 150 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x25F, TRUE
# 151 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 152 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 153 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x246, TRUE
# 154 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 155 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 156 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x260, TRUE
# 157 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 158 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 159 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x261, TRUE
# 160 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x245, TRUE
# 161 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 162 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 163 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x262, TRUE
# 164 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x244, TRUE
# 165 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 166 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 167 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 168 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x227, TRUE
# 169 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x228, TRUE
# 170 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler1_SetE::
# 175 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 16, 0x21D, FALSE
# 176 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 16, 0x21F, FALSE
# 177 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 16, 0x256, TRUE
# 178 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 16, 0x247, TRUE
# 179 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 16, 0x257, TRUE
# 180 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 16, 0x258, TRUE
# 181 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 16, 0x259, TRUE
# 182 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 16, 0x23E, TRUE
# 183 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 16, 0x23F, TRUE
	return


TimahCity_Gym_EventScript_Sprinkler2::
# 188 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 189 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_2, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler2_2
# 193 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_ToE
# 194 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_2, 0
TimahCity_Gym_EventScript_Sprinkler2_1:
# 196 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler2_2:
# 190 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_ToW
# 191 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_2, 1
	goto TimahCity_Gym_EventScript_Sprinkler2_1


TimahCity_Gym_EventScript_Sprinkler2_ToW::
# 200 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 201 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x269, TRUE
# 202 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26A, TRUE
# 203 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 204 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 205 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26B, TRUE
# 206 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x25B, TRUE
# 207 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 208 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 209 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x21D, FALSE
# 210 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x25C, TRUE
# 211 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 212 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 213 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x21F, FALSE
# 214 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 215 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 216 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26C, TRUE
# 217 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 218 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 219 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26D, TRUE
# 220 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 221 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 222 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26E, TRUE
# 223 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 224 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 225 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26F, TRUE
# 226 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 227 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 228 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x270, TRUE
# 229 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 230 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 231 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x271, TRUE
# 232 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x272, TRUE
# 233 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 234 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 235 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x262, TRUE
# 236 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x273, TRUE
# 237 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 238 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 239 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 240 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x227, TRUE
# 241 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x228, TRUE
# 242 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler2_ToE::
# 247 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 248 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x274, TRUE
# 249 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x23A, TRUE
# 250 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 251 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 252 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x264, TRUE
# 253 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x239, TRUE
# 254 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 255 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 256 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x265, TRUE
# 257 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x21F, FALSE
# 258 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 259 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 260 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x21D, FALSE
# 261 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 262 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 263 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26E, TRUE
# 264 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 265 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 266 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26D, TRUE
# 267 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 268 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 269 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26C, TRUE
# 270 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 271 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 272 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x23B, TRUE
# 273 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 274 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 275 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x275, TRUE
# 276 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 277 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 278 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x23C, TRUE
# 279 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x276, TRUE
# 280 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 281 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 282 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x23D, TRUE
# 283 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x268, TRUE
# 284 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 285 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 286 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 287 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x23E, TRUE
# 288 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x23F, TRUE
# 289 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler2_SetW::
# 294 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 11, 0x227, TRUE
# 295 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 11, 0x228, TRUE
# 296 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 11, 0x273, TRUE
# 297 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 11, 0x272, TRUE
# 298 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 11, 0x26F, TRUE
# 299 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 11, 0x269, TRUE
# 300 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 11, 0x26B, TRUE
# 301 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 11, 0x21D, FALSE
# 302 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 11, 0x21F, FALSE
	return


TimahCity_Gym_EventScript_Sprinkler3::
# 307 "data/maps/TimahCity_Gym/scripts.pory"
	lockall
# 308 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_3, 0
	goto_if_eq TimahCity_Gym_EventScript_Sprinkler3_2
# 312 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_ToW
# 313 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_3, 0
TimahCity_Gym_EventScript_Sprinkler3_1:
# 315 "data/maps/TimahCity_Gym/scripts.pory"
	releaseall
	return

TimahCity_Gym_EventScript_Sprinkler3_2:
# 309 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_ToE
# 310 "data/maps/TimahCity_Gym/scripts.pory"
	setvar VAR_TEMP_3, 1
	goto TimahCity_Gym_EventScript_Sprinkler3_1


TimahCity_Gym_EventScript_Sprinkler3_ToE::
# 319 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 320 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x286, TRUE
# 321 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x278, TRUE
# 322 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 323 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 324 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x264, TRUE
# 325 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x277, TRUE
# 326 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 327 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 328 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x265, TRUE
# 329 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x21F, FALSE
# 330 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 331 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 332 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x21D, FALSE
# 333 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 334 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 335 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x283, TRUE
# 336 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 337 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 338 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x282, TRUE
# 339 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 340 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 341 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x281, TRUE
# 342 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 343 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 344 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x279, TRUE
# 345 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 346 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 347 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x287, TRUE
# 348 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 349 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 350 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x27A, TRUE
# 351 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x288, TRUE
# 352 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 353 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 354 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27B, TRUE
# 355 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x289, TRUE
# 356 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 357 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 358 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 359 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27C, TRUE
# 360 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x27D, TRUE
# 361 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler3_ToW::
# 366 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_SWITCH
# 367 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x22C, TRUE
# 368 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27E, TRUE
# 369 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 370 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 371 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x22C, TRUE
# 372 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27F, TRUE
# 373 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 374 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 375 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x22C, TRUE
# 376 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x280, TRUE
# 377 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 378 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 379 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x22D, TRUE
# 380 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 381 "data/maps/TimahCity_Gym/scripts.pory"
	delay 6
# 382 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x281, TRUE
# 383 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 384 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 385 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x282, TRUE
# 386 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 387 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 388 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x283, TRUE
# 389 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 390 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 391 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x22B, TRUE
# 392 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 393 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 394 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x284, TRUE
# 395 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 396 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 397 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x285, TRUE
# 398 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x22A, TRUE
# 399 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 400 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 401 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x262, TRUE
# 402 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x229, TRUE
# 403 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
# 404 "data/maps/TimahCity_Gym/scripts.pory"
	playse SE_PUDDLE
# 405 "data/maps/TimahCity_Gym/scripts.pory"
	delay 4
# 406 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x227, TRUE
# 407 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x228, TRUE
# 408 "data/maps/TimahCity_Gym/scripts.pory"
	special DrawWholeMapView
	return


TimahCity_Gym_EventScript_Sprinkler3_SetE::
# 413 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 3, 6, 0x21D, FALSE
# 414 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 4, 6, 0x21F, FALSE
# 415 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 5, 6, 0x277, TRUE
# 416 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 6, 6, 0x278, TRUE
# 417 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 7, 6, 0x279, TRUE
# 418 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 8, 6, 0x27A, TRUE
# 419 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 9, 6, 0x27B, TRUE
# 420 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 10, 6, 0x27C, TRUE
# 421 "data/maps/TimahCity_Gym/scripts.pory"
	setmetatile 11, 6, 0x27D, TRUE
	return


TimahCity_Gym_EventScript_RestoreSprinklers::
# 426 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_1, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_2
TimahCity_Gym_EventScript_RestoreSprinklers_1:
# 429 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_2, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_5
TimahCity_Gym_EventScript_RestoreSprinklers_4:
# 432 "data/maps/TimahCity_Gym/scripts.pory"
	compare VAR_TEMP_3, 1
	goto_if_eq TimahCity_Gym_EventScript_RestoreSprinklers_8
TimahCity_Gym_EventScript_RestoreSprinklers_7:
	return

TimahCity_Gym_EventScript_RestoreSprinklers_2:
# 427 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler1_SetE
	goto TimahCity_Gym_EventScript_RestoreSprinklers_1

TimahCity_Gym_EventScript_RestoreSprinklers_5:
# 430 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler2_SetW
	goto TimahCity_Gym_EventScript_RestoreSprinklers_4

TimahCity_Gym_EventScript_RestoreSprinklers_8:
# 433 "data/maps/TimahCity_Gym/scripts.pory"
	call TimahCity_Gym_EventScript_Sprinkler3_SetE
	goto TimahCity_Gym_EventScript_RestoreSprinklers_7


TimahCity_Gym_EventScript_Defeated_Text_0:
# 23 "data/maps/TimahCity_Gym/scripts.pory"
	.string "{PLAYER} received the Hana Gym\n"
	.string "Badge!\p"
	.string "(Placeholder Gym: the badge flag is\n"
	.string "set.)$"

TimahCity_Gym_EventScript_Guide_Text_0:
# 31 "data/maps/TimahCity_Gym/scripts.pory"
	.string "You beat Hana! Her garden's never\n"
	.string "looked so well watered.$"

TimahCity_Gym_EventScript_Guide_Text_1:
# 33 "data/maps/TimahCity_Gym/scripts.pory"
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
# 40 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Timah City Pokémon Gym\p"
	.string "Hana's certified Trainers:\n"
	.string "{PLAYER}$"

TimahCity_Gym_EventScript_Statue_Text_1:
# 42 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Timah City Pokémon Gym\p"
	.string "Hana's certified Trainers:\n"
	.string "None yet.$"

TimahCity_Gym_Text_Intro::
# 439 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Welcome to my garden. My orchids bloom\n"
	.string "nowhere else in the world, and neither\l"
	.string "does my battling style!$"

TimahCity_Gym_Text_Defeat::
# 443 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Oh my… you pruned my team right back.$"

TimahCity_Gym_Text_Post::
# 447 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Treat every living thing as gently as an\n"
	.string "orchid and it will grow strong for you.$"

TimahCity_Gym_Text_SuriaIntro::
# 451 "data/maps/TimahCity_Gym/scripts.pory"
	.string "I water these beds every morning. Don't\n"
	.string "you dare trample them!$"

TimahCity_Gym_Text_SuriaDefeat::
# 455 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Wilted…$"

TimahCity_Gym_Text_SuriaPost::
# 459 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Each sprinkler only waters one side at a\n"
	.string "time. Think about which gap you want\l"
	.string "open.$"

TimahCity_Gym_Text_WeiMingIntro::
# 463 "data/maps/TimahCity_Gym/scripts.pory"
	.string "You found your way in here? Then you've\n"
	.string "earned a battle!$"

TimahCity_Gym_Text_WeiMingDefeat::
# 467 "data/maps/TimahCity_Gym/scripts.pory"
	.string "I got lost in the hedges again…$"

TimahCity_Gym_Text_WeiMingPost::
# 471 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Sometimes you have to turn a sprinkler\n"
	.string "you've already turned once.$"

TimahCity_Gym_Text_KamalaIntro::
# 475 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Smell that? Fresh blooms after the rain.\n"
	.string "My Pokémon love it.$"

TimahCity_Gym_Text_KamalaDefeat::
# 479 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Such a lovely battle. Like a breath of\n"
	.string "spring air.$"

TimahCity_Gym_Text_KamalaPost::
# 483 "data/maps/TimahCity_Gym/scripts.pory"
	.string "Hana is just up ahead. Her Iyepure is\n"
	.string "her pride and joy.$"
