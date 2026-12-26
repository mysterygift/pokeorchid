# 1 "data/maps/HolonLake/scripts.pory"

# 2 "data/maps/HolonLake/scripts.pory"
HolonLake_MapScripts::
# 3 "data/maps/HolonLake/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, HolonLake_OnResume
# 4 "data/maps/HolonLake/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, HolonLake_OnTransition
# 5 "data/maps/HolonLake/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, HolonLake_OnLoad
# 6 "data/maps/HolonLake/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, HolonLake_OnFrame
# 7 "data/maps/HolonLake/scripts.pory"
	.byte 0
# 8 "data/maps/HolonLake/scripts.pory"

# 9 "data/maps/HolonLake/scripts.pory"
@ Orchid G15: back from the crystal cave with its light on (VAR_HOLON_LAKE_PILLARS 4), the beam crosses the lake
# 10 "data/maps/HolonLake/scripts.pory"
HolonLake_OnFrame:
# 11 "data/maps/HolonLake/scripts.pory"
	map_script_2 VAR_HOLON_LAKE_PILLARS, 4, HolonLake_EventScript_EastDomeOpens
# 12 "data/maps/HolonLake/scripts.pory"
	.2byte 0
# 13 "data/maps/HolonLake/scripts.pory"

# 14 "data/maps/HolonLake/scripts.pory"
@ Orchid G15: the pillars as far as they're tuned, and the domes that are open (src/holon_places.c)
# 15 "data/maps/HolonLake/scripts.pory"
HolonLake_OnLoad:
# 16 "data/maps/HolonLake/scripts.pory"
	callnative HolonLake_Lay
# 17 "data/maps/HolonLake/scripts.pory"
	end
# 18 "data/maps/HolonLake/scripts.pory"

# 19 "data/maps/HolonLake/scripts.pory"
HolonLake_OnTransition:
# 20 "data/maps/HolonLake/scripts.pory"
	setflag FLAG_VISITED_HOLON_LAKE
# 21 "data/maps/HolonLake/scripts.pory"
	end
# 22 "data/maps/HolonLake/scripts.pory"

# 23 "data/maps/HolonLake/scripts.pory"
HolonLake_OnResume:
# 24 "data/maps/HolonLake/scripts.pory"
	call_if_set HOLON_SPHERE_GLOW_FLAG, HolonLake_EventScript_SphereGlowOn
# 25 "data/maps/HolonLake/scripts.pory"
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, HolonLake_EventScript_TryRemoveGyarados
# 26 "data/maps/HolonLake/scripts.pory"
	end
# 27 "data/maps/HolonLake/scripts.pory"

# 28 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_SphereGlowOn::
# 29 "data/maps/HolonLake/scripts.pory"
	callnative Holon_SetSphereGlow
# 30 "data/maps/HolonLake/scripts.pory"
	return
# 31 "data/maps/HolonLake/scripts.pory"

# 32 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_TryRemoveGyarados::
# 33 "data/maps/HolonLake/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 34 "data/maps/HolonLake/scripts.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
# 35 "data/maps/HolonLake/scripts.pory"
	removeobject VAR_LAST_TALKED
# 36 "data/maps/HolonLake/scripts.pory"
	return
# 37 "data/maps/HolonLake/scripts.pory"

# 38 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_Sphere::
# 39 "data/maps/HolonLake/scripts.pory"
	lock
# 40 "data/maps/HolonLake/scripts.pory"
	goto_if_set HOLON_SPHERE_GLOW_FLAG, HolonLake_EventScript_SphereAwake
# 41 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_Text_SphereDormant, MSGBOX_DEFAULT
# 42 "data/maps/HolonLake/scripts.pory"
	release
# 43 "data/maps/HolonLake/scripts.pory"
	end
# 44 "data/maps/HolonLake/scripts.pory"

# 45 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_SphereAwake::
# 46 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_Text_SphereAwake, MSGBOX_DEFAULT
# 47 "data/maps/HolonLake/scripts.pory"
	release
# 48 "data/maps/HolonLake/scripts.pory"
	end
# 49 "data/maps/HolonLake/scripts.pory"

# 50 "data/maps/HolonLake/scripts.pory"
@ Called once Cynthia is beaten (trainers stream): the sphere's OBJ palette swaps to the glow copy.
# 51 "data/maps/HolonLake/scripts.pory"
Holon_EventScript_AwakenSphere::
# 52 "data/maps/HolonLake/scripts.pory"
	setflag HOLON_SPHERE_GLOW_FLAG
# 53 "data/maps/HolonLake/scripts.pory"
	callnative Holon_SetSphereGlow
# 54 "data/maps/HolonLake/scripts.pory"
	playse SE_M_DETECT
# 55 "data/maps/HolonLake/scripts.pory"
	waitse
# 56 "data/maps/HolonLake/scripts.pory"
	return
# 57 "data/maps/HolonLake/scripts.pory"

# 58 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_Cynthia::
# 59 "data/maps/HolonLake/scripts.pory"
	lock
# 60 "data/maps/HolonLake/scripts.pory"
	faceplayer
# 61 "data/maps/HolonLake/scripts.pory"
	@ TODO(trainers): replace with Cynthia's battle script (encounter music, trainerbattle, then
# 62 "data/maps/HolonLake/scripts.pory"
	@ call Holon_EventScript_AwakenSphere and hide her here / move her to the Changu Battle Cafe)
# 63 "data/maps/HolonLake/scripts.pory"
	goto Common_EventScript_CynthiaHolonLake
# 64 "data/maps/HolonLake/scripts.pory"
	release
# 65 "data/maps/HolonLake/scripts.pory"
	end
# 66 "data/maps/HolonLake/scripts.pory"

# 67 "data/maps/HolonLake/scripts.pory"
Holon_CynthiaPlaceholder::
# 68 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_Text_CynthiaPlaceholder, MSGBOX_DEFAULT
# 69 "data/maps/HolonLake/scripts.pory"
	return
# 70 "data/maps/HolonLake/scripts.pory"

# 71 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_Gyarados::
# 72 "data/maps/HolonLake/scripts.pory"
	lock
# 73 "data/maps/HolonLake/scripts.pory"
	faceplayer
# 74 "data/maps/HolonLake/scripts.pory"
	@ TODO(delta): SPECIES_GYARADOS_DELTA -> SPECIES_GYARADOS_DELTA (shiny Gyarados-delta static, Lv 65)
# 75 "data/maps/HolonLake/scripts.pory"
	waitse
# 76 "data/maps/HolonLake/scripts.pory"
	playmoncry SPECIES_GYARADOS_DELTA, CRY_MODE_ENCOUNTER
# 77 "data/maps/HolonLake/scripts.pory"
	delay 40
# 78 "data/maps/HolonLake/scripts.pory"
	waitmoncry
# 79 "data/maps/HolonLake/scripts.pory"
	setwildbattle SPECIES_GYARADOS_DELTA, 65
# 80 "data/maps/HolonLake/scripts.pory"
	createmon 1, 0, SPECIES_GYARADOS_DELTA, 65, shinyMode=SHINY_MODE_ALWAYS
# 81 "data/maps/HolonLake/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 82 "data/maps/HolonLake/scripts.pory"
	dowildbattle
# 83 "data/maps/HolonLake/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 84 "data/maps/HolonLake/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 85 "data/maps/HolonLake/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, HolonLake_EventScript_GyaradosGone
# 86 "data/maps/HolonLake/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, HolonLake_EventScript_GyaradosStays
# 87 "data/maps/HolonLake/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, HolonLake_EventScript_GyaradosStays
# 88 "data/maps/HolonLake/scripts.pory"
	setflag FLAG_HOLON_HIDE_GYARADOS
# 89 "data/maps/HolonLake/scripts.pory"
	release
# 90 "data/maps/HolonLake/scripts.pory"
	end
# 91 "data/maps/HolonLake/scripts.pory"

# 92 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_GyaradosGone::
# 93 "data/maps/HolonLake/scripts.pory"
	setflag FLAG_HOLON_HIDE_GYARADOS
# 94 "data/maps/HolonLake/scripts.pory"
	goto Common_EventScript_RemoveStaticPokemon
# 95 "data/maps/HolonLake/scripts.pory"
	end
# 96 "data/maps/HolonLake/scripts.pory"

# 97 "data/maps/HolonLake/scripts.pory"
HolonLake_EventScript_GyaradosStays::
# 98 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_Text_GyaradosDived, MSGBOX_DEFAULT
# 99 "data/maps/HolonLake/scripts.pory"
	release
# 100 "data/maps/HolonLake/scripts.pory"
	end

HolonLake_EventScript_Mentor::
# 120 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Mentor_Text_0, MSGBOX_NPC
	return


HolonLake_EventScript_Researcher1::
# 124 "data/maps/HolonLake/scripts.pory"
	trainerbattle_single TRAINER_HOLON_MATEO, HolonLake_Text_Researcher1Intro, HolonLake_Text_Researcher1Defeat
# 125 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_Text_Researcher1Post, MSGBOX_AUTOCLOSE
	return


HolonLake_EventScript_Researcher2::
# 141 "data/maps/HolonLake/scripts.pory"
	trainerbattle_single TRAINER_HOLON_HENRIK, HolonLake_Text_Researcher2Intro, HolonLake_Text_Researcher2Defeat
# 142 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_Text_Researcher2Post, MSGBOX_AUTOCLOSE
	return


HolonLake_EventScript_Sign::
# 158 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


HolonLake_EventScript_SealedDome::
# 162 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_SealedDome_Text_0, MSGBOX_SIGN
	return


HolonLake_EventScript_DomeResearcher::
# 167 "data/maps/HolonLake/scripts.pory"
	lock
# 168 "data/maps/HolonLake/scripts.pory"
	faceplayer
# 169 "data/maps/HolonLake/scripts.pory"
	goto_if_set FLAG_HOLON_PILLARS_TUNED, HolonLake_EventScript_DomeResearcher_2
# 174 "data/maps/HolonLake/scripts.pory"
	goto_if_unset FLAG_HOLON_GOT_TRANSCEIVER, HolonLake_EventScript_DomeResearcher_5
HolonLake_EventScript_DomeResearcher_4:
# 183 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_DomeResearcher_Text_2, MSGBOX_DEFAULT
# 184 "data/maps/HolonLake/scripts.pory"
	release
	return

HolonLake_EventScript_DomeResearcher_2:
# 170 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_DomeResearcher_Text_0, MSGBOX_DEFAULT
# 171 "data/maps/HolonLake/scripts.pory"
	release
	end

HolonLake_EventScript_DomeResearcher_5:
# 175 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_DomeResearcher_Text_1, MSGBOX_DEFAULT
# 176 "data/maps/HolonLake/scripts.pory"
	giveitem ITEM_HOLON_TRANSCEIVER
# 177 "data/maps/HolonLake/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq HolonLake_EventScript_DomeResearcher_8
# 181 "data/maps/HolonLake/scripts.pory"
	setflag FLAG_HOLON_GOT_TRANSCEIVER
	goto HolonLake_EventScript_DomeResearcher_4

HolonLake_EventScript_DomeResearcher_8:
# 178 "data/maps/HolonLake/scripts.pory"
	release
	end


HolonLake_EventScript_PillarStrong::
# 188 "data/maps/HolonLake/scripts.pory"
	setvar VAR_0x8004, 0
# 189 "data/maps/HolonLake/scripts.pory"
	goto HolonLake_EventScript_Pillar
	return


HolonLake_EventScript_PillarSteady::
# 193 "data/maps/HolonLake/scripts.pory"
	setvar VAR_0x8004, 1
# 194 "data/maps/HolonLake/scripts.pory"
	goto HolonLake_EventScript_Pillar
	return


HolonLake_EventScript_PillarFaint::
# 198 "data/maps/HolonLake/scripts.pory"
	setvar VAR_0x8004, 2
# 199 "data/maps/HolonLake/scripts.pory"
	goto HolonLake_EventScript_Pillar
	return


HolonLake_EventScript_Pillar::
# 203 "data/maps/HolonLake/scripts.pory"
	lock
	checkitem ITEM_HOLON_TRANSCEIVER
# 0 "data/maps/HolonLake/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq HolonLake_EventScript_Pillar_2
# 209 "data/maps/HolonLake/scripts.pory"
	goto_if_set FLAG_HOLON_PILLARS_TUNED, HolonLake_EventScript_Pillar_5
# 214 "data/maps/HolonLake/scripts.pory"
	switch VAR_0x8004
# 215 "data/maps/HolonLake/scripts.pory"
	case 0, HolonLake_EventScript_Pillar_9
# 216 "data/maps/HolonLake/scripts.pory"
	case 1, HolonLake_EventScript_Pillar_10
# 217 "data/maps/HolonLake/scripts.pory"
	case 2, HolonLake_EventScript_Pillar_11
HolonLake_EventScript_Pillar_7:
# 219 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_5, MSGBOX_YESNO
# 220 "data/maps/HolonLake/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq HolonLake_EventScript_Pillar_13
# 224 "data/maps/HolonLake/scripts.pory"
	closemessage
# 225 "data/maps/HolonLake/scripts.pory"
	callnative HolonLake_Tune
# 226 "data/maps/HolonLake/scripts.pory"
	switch VAR_RESULT
# 227 "data/maps/HolonLake/scripts.pory"
	case 0, HolonLake_EventScript_Pillar_17
# 231 "data/maps/HolonLake/scripts.pory"
	case 1, HolonLake_EventScript_Pillar_18
# 235 "data/maps/HolonLake/scripts.pory"
	case 2, HolonLake_EventScript_Pillar_19
# 249 "data/maps/HolonLake/scripts.pory"
	case 3, HolonLake_EventScript_Pillar_20
HolonLake_EventScript_Pillar_15:
# 252 "data/maps/HolonLake/scripts.pory"
	release
	return

HolonLake_EventScript_Pillar_2:
# 205 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_0, MSGBOX_DEFAULT
# 206 "data/maps/HolonLake/scripts.pory"
	release
	end

HolonLake_EventScript_Pillar_5:
# 210 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_1, MSGBOX_DEFAULT
# 211 "data/maps/HolonLake/scripts.pory"
	release
	end

HolonLake_EventScript_Pillar_9:
# 215 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_2, MSGBOX_DEFAULT
	goto HolonLake_EventScript_Pillar_7

HolonLake_EventScript_Pillar_10:
# 216 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_3, MSGBOX_DEFAULT
	goto HolonLake_EventScript_Pillar_7

HolonLake_EventScript_Pillar_11:
# 217 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_4, MSGBOX_DEFAULT
	goto HolonLake_EventScript_Pillar_7

HolonLake_EventScript_Pillar_13:
# 221 "data/maps/HolonLake/scripts.pory"
	release
	end

HolonLake_EventScript_Pillar_17:
# 228 "data/maps/HolonLake/scripts.pory"
	playse SE_FAILURE
# 229 "data/maps/HolonLake/scripts.pory"
	waitse
# 230 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_6, MSGBOX_DEFAULT
	goto HolonLake_EventScript_Pillar_15

HolonLake_EventScript_Pillar_18:
# 232 "data/maps/HolonLake/scripts.pory"
	playse SE_M_DETECT
# 233 "data/maps/HolonLake/scripts.pory"
	waitse
# 234 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_7, MSGBOX_DEFAULT
	goto HolonLake_EventScript_Pillar_15

HolonLake_EventScript_Pillar_19:
# 236 "data/maps/HolonLake/scripts.pory"
	playse SE_M_DETECT
# 237 "data/maps/HolonLake/scripts.pory"
	waitse
# 238 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_8, MSGBOX_DEFAULT
# 239 "data/maps/HolonLake/scripts.pory"
	closemessage
# 240 "data/maps/HolonLake/scripts.pory"
	setflag FLAG_HOLON_PILLARS_TUNED
# 241 "data/maps/HolonLake/scripts.pory"
	callnative Holon_SetSphereGlow
# 242 "data/maps/HolonLake/scripts.pory"
	playse SE_M_REFLECT
# 243 "data/maps/HolonLake/scripts.pory"
	waitse
# 244 "data/maps/HolonLake/scripts.pory"
	delay 30
# 245 "data/maps/HolonLake/scripts.pory"
	playse SE_M_ROCK_THROW
# 246 "data/maps/HolonLake/scripts.pory"
	callnative HolonLake_OpenWestDome
# 247 "data/maps/HolonLake/scripts.pory"
	waitse
# 248 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_9, MSGBOX_DEFAULT
	goto HolonLake_EventScript_Pillar_15

HolonLake_EventScript_Pillar_20:
# 250 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_Pillar_Text_10, MSGBOX_DEFAULT
	goto HolonLake_EventScript_Pillar_15


HolonLake_EventScript_EastDomeOpens::
# 257 "data/maps/HolonLake/scripts.pory"
	lockall
# 258 "data/maps/HolonLake/scripts.pory"
	playse SE_M_REFLECT
# 259 "data/maps/HolonLake/scripts.pory"
	waitse
# 260 "data/maps/HolonLake/scripts.pory"
	callnative HolonLake_OpenEastDome
# 261 "data/maps/HolonLake/scripts.pory"
	playse SE_M_ROCK_THROW
# 262 "data/maps/HolonLake/scripts.pory"
	waitse
# 263 "data/maps/HolonLake/scripts.pory"
	msgbox HolonLake_EventScript_EastDomeOpens_Text_0, MSGBOX_DEFAULT
# 264 "data/maps/HolonLake/scripts.pory"
	setvar VAR_HOLON_LAKE_PILLARS, 5
# 265 "data/maps/HolonLake/scripts.pory"
	releaseall
	return


HolonLake_EventScript_Mentor_Text_0:
# 120 "data/maps/HolonLake/scripts.pory"
	.string "Those stone domes by the shore have\n"
	.string "been sealed since before my\l"
	.string "grandmother's time. Whatever's inside is\l"
	.string "meant to stay there.$"

HolonLake_EventScript_Sign_Text_0:
# 158 "data/maps/HolonLake/scripts.pory"
	.string "Holon Lake\n"
	.string "Please do not disturb the stone pillars.$"

HolonLake_EventScript_SealedDome_Text_0:
# 162 "data/maps/HolonLake/scripts.pory"
	.string "The doorway is sealed with a carved\n"
	.string "stone slab. A diamond is cut into its\l"
	.string "face.$"

HolonLake_EventScript_DomeResearcher_Text_0:
# 170 "data/maps/HolonLake/scripts.pory"
	.string "The dome opened the moment the last\n"
	.string "pillar sang. I've been standing here\l"
	.string "with my mouth open ever since.$"

HolonLake_EventScript_DomeResearcher_Text_1:
# 175 "data/maps/HolonLake/scripts.pory"
	.string "The pillars out on the lake hum, all\n"
	.string "three of them, but not the same. This\l"
	.string "dome's been sealed as long as anyone\l"
	.string "remembers.\p"
	.string "Take this. It picks up the hum, so you\n"
	.string "can hear it for yourself.$"

HolonLake_EventScript_DomeResearcher_Text_2:
# 183 "data/maps/HolonLake/scripts.pory"
	.string "The loudest one leads.$"

HolonLake_EventScript_Pillar_Text_0:
# 205 "data/maps/HolonLake/scripts.pory"
	.string "A tall carved pillar rising out of the\n"
	.string "lake. It hums faintly.$"

HolonLake_EventScript_Pillar_Text_1:
# 210 "data/maps/HolonLake/scripts.pory"
	.string "The pillar's band of light is steady. The\n"
	.string "Transceiver hums along with it.$"

HolonLake_EventScript_Pillar_Text_2:
# 215 "data/maps/HolonLake/scripts.pory"
	.string "The Transceiver crackles. This pillar's\n"
	.string "hum is strong.$"

HolonLake_EventScript_Pillar_Text_3:
# 216 "data/maps/HolonLake/scripts.pory"
	.string "The Transceiver crackles. This pillar's\n"
	.string "hum is steady.$"

HolonLake_EventScript_Pillar_Text_4:
# 217 "data/maps/HolonLake/scripts.pory"
	.string "The Transceiver crackles. This pillar's\n"
	.string "hum is faint.$"

HolonLake_EventScript_Pillar_Text_5:
# 219 "data/maps/HolonLake/scripts.pory"
	.string "Tune the Transceiver to it?$"

HolonLake_EventScript_Pillar_Text_6:
# 230 "data/maps/HolonLake/scripts.pory"
	.string "The hum stuttered... Every pillar on the\n"
	.string "lake went dark.$"

HolonLake_EventScript_Pillar_Text_7:
# 234 "data/maps/HolonLake/scripts.pory"
	.string "The pillar's carving lit up!$"

HolonLake_EventScript_Pillar_Text_8:
# 238 "data/maps/HolonLake/scripts.pory"
	.string "The pillar's carving lit up!\p"
	.string "All three pillars are humming together...$"

HolonLake_EventScript_Pillar_Text_9:
# 248 "data/maps/HolonLake/scripts.pory"
	.string "Somewhere across the lake, stone\n"
	.string "ground against stone.$"

HolonLake_EventScript_Pillar_Text_10:
# 250 "data/maps/HolonLake/scripts.pory"
	.string "This pillar is already humming along.$"

HolonLake_EventScript_EastDomeOpens_Text_0:
# 263 "data/maps/HolonLake/scripts.pory"
	.string "A beam of light shot out of the west\n"
	.string "dome, straight across the lake...\p"
	.string "The slab over the east dome slid aside!$"

HolonLake_Text_SphereDormant::
# 103 "data/maps/HolonLake/scripts.pory"
	.string "A great stone sphere rests in the\n"
	.string "plinth's socket. Diamonds are carved all\l"
	.string "over it. It feels cold.$"

HolonLake_Text_SphereAwake::
# 107 "data/maps/HolonLake/scripts.pory"
	.string "The stone sphere is glowing with a soft\n"
	.string "blue light. The air around it hums.$"

HolonLake_Text_CynthiaPlaceholder::
# 111 "data/maps/HolonLake/scripts.pory"
	.string "...\p"
	.string "(Placeholder: Cynthia's battle script is\n"
	.string "added by the trainers stream.)$"

HolonLake_Text_GyaradosDived::
# 115 "data/maps/HolonLake/scripts.pory"
	.string "The Gyarados dived back under the\n"
	.string "surface...$"

HolonLake_Text_Researcher1Intro::
# 128 "data/maps/HolonLake/scripts.pory"
	.string "The marsh readings are off the charts!\n"
	.string "Don't trample my instruments!$"

HolonLake_Text_Researcher1Defeat::
# 132 "data/maps/HolonLake/scripts.pory"
	.string "I'll have to recalibrate everything...$"

HolonLake_Text_Researcher1Post::
# 136 "data/maps/HolonLake/scripts.pory"
	.string "The pillars channel the lake's energy\n"
	.string "into that sphere. We just collect what\l"
	.string "spills over.$"

HolonLake_Text_Researcher2Intro::
# 145 "data/maps/HolonLake/scripts.pory"
	.string "A visitor? This part of the shore is\n"
	.string "closed for research!$"

HolonLake_Text_Researcher2Defeat::
# 149 "data/maps/HolonLake/scripts.pory"
	.string "Hmph. Fine, look around. Just don't\n"
	.string "touch the pillars.$"

HolonLake_Text_Researcher2Post::
# 153 "data/maps/HolonLake/scripts.pory"
	.string "The domes by the shore? Sealed. We've\n"
	.string "never found a way in, and the elders\l"
	.string "won't say.$"
