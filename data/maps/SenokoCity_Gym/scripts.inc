SenokoCity_Gym_MapScripts::
# 14 "data/maps/SenokoCity_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SenokoCity_Gym_OnTransition
# 15 "data/maps/SenokoCity_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SenokoCity_Gym_OnLoad
	.byte 0


SenokoCity_Gym_OnTransition::
# 19 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Init
	end


SenokoCity_Gym_OnLoad::
# 24 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Paint
	end


SenokoCity_Gym_EventScript_Switch::
# 31 "data/maps/SenokoCity_Gym/scripts.pory"
	lockall
# 32 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_ReadSwitch
# 33 "data/maps/SenokoCity_Gym/scripts.pory"
	switch VAR_RESULT
# 34 "data/maps/SenokoCity_Gym/scripts.pory"
	case 3, SenokoCity_Gym_EventScript_Switch_3
# 38 "data/maps/SenokoCity_Gym/scripts.pory"
	case 0, SenokoCity_Gym_EventScript_Switch_4
# 43 "data/maps/SenokoCity_Gym/scripts.pory"
	case 1, SenokoCity_Gym_EventScript_Switch_5
# 45 "data/maps/SenokoCity_Gym/scripts.pory"
	case 2, SenokoCity_Gym_EventScript_Switch_6
SenokoCity_Gym_EventScript_Switch_1:
# 48 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 49 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq SenokoCity_Gym_EventScript_Switch_8
SenokoCity_Gym_EventScript_Switch_7:
# 63 "data/maps/SenokoCity_Gym/scripts.pory"
	releaseall
	end

SenokoCity_Gym_EventScript_Switch_3:
# 35 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Switch_Text_0
# 36 "data/maps/SenokoCity_Gym/scripts.pory"
	releaseall
	end

SenokoCity_Gym_EventScript_Switch_4:
# 39 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_FAILURE
# 40 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Switch_Text_1
# 41 "data/maps/SenokoCity_Gym/scripts.pory"
	releaseall
	end

SenokoCity_Gym_EventScript_Switch_5:
# 44 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Switch_Text_2, MSGBOX_YESNO
	goto SenokoCity_Gym_EventScript_Switch_1

SenokoCity_Gym_EventScript_Switch_6:
# 46 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Switch_Text_3, MSGBOX_YESNO
	goto SenokoCity_Gym_EventScript_Switch_1

SenokoCity_Gym_EventScript_Switch_8:
# 50 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_SWITCH
# 51 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 8
# 52 "data/maps/SenokoCity_Gym/scripts.pory"
	special SpawnCameraObject
# 53 "data/maps/SenokoCity_Gym/scripts.pory"
	applymovement LOCALID_CAMERA, gSenokoGym_CameraThere
# 54 "data/maps/SenokoCity_Gym/scripts.pory"
	waitmovement 0
# 55 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 12
# 56 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Flip
# 57 "data/maps/SenokoCity_Gym/scripts.pory"
	call SenokoCity_Gym_EventScript_Flicker
# 58 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 34
# 59 "data/maps/SenokoCity_Gym/scripts.pory"
	applymovement LOCALID_CAMERA, gSenokoGym_CameraBack
# 60 "data/maps/SenokoCity_Gym/scripts.pory"
	waitmovement 0
# 61 "data/maps/SenokoCity_Gym/scripts.pory"
	special RemoveCameraObject
	goto SenokoCity_Gym_EventScript_Switch_7


SenokoCity_Gym_EventScript_Flicker::
# 69 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_TRUCK_DOOR
# 70 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_0x8005, TRUE
# 71 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Flicker
# 72 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 4
# 73 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_0x8005, FALSE
# 74 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Flicker
# 75 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 5
# 76 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_0x8005, TRUE
# 77 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Flicker
# 78 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 3
# 79 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_0x8005, FALSE
# 80 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Flicker
# 81 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 3
# 82 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_0x8005, TRUE
# 83 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Flicker
# 84 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_ShowPeople
	return


SenokoCity_Gym_EventScript_Turbine::
# 89 "data/maps/SenokoCity_Gym/scripts.pory"
	lockall
# 90 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_StartTurbine
# 91 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq SenokoCity_Gym_EventScript_Turbine_2
# 95 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Turbine_Text_1
SenokoCity_Gym_EventScript_Turbine_1:
# 97 "data/maps/SenokoCity_Gym/scripts.pory"
	releaseall
	end

SenokoCity_Gym_EventScript_Turbine_2:
# 92 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_SWITCH
# 93 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Turbine_Text_0
	goto SenokoCity_Gym_EventScript_Turbine_1


SenokoCity_Gym_EventScript_Leader::
# 104 "data/maps/SenokoCity_Gym/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, SenokoCity_Gym_EventScript_Leader_3
SenokoCity_Gym_EventScript_Leader_1:
# 107 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_MO, SenokoCity_Gym_Text_Intro, SenokoCity_Gym_Text_Defeat, SenokoCity_Gym_EventScript_Defeated, NO_MUSIC
# 108 "data/maps/SenokoCity_Gym/scripts.pory"
	lock
# 109 "data/maps/SenokoCity_Gym/scripts.pory"
	faceplayer
# 110 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_Gym_EventScript_Leader_7
# 113 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_Text_Post
SenokoCity_Gym_EventScript_Leader_6:
# 115 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_ReadBoard
# 116 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_ne SenokoCity_Gym_EventScript_Leader_11
SenokoCity_Gym_EventScript_Leader_10:
# 120 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Leader_2:
# 105 "data/maps/SenokoCity_Gym/scripts.pory"
	goto SenokoCity_Gym_EventScript_Rematch
	goto SenokoCity_Gym_EventScript_Leader_1

SenokoCity_Gym_EventScript_Leader_3:
# 104 "data/maps/SenokoCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, SenokoCity_Gym_EventScript_Leader_2
	goto SenokoCity_Gym_EventScript_Leader_1

SenokoCity_Gym_EventScript_Leader_7:
# 111 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Leader_Text_0
	goto SenokoCity_Gym_EventScript_Leader_6

SenokoCity_Gym_EventScript_Leader_11:
# 117 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 118 "data/maps/SenokoCity_Gym/scripts.pory"
	call SenokoCity_Gym_EventScript_LightAll
	goto SenokoCity_Gym_EventScript_Leader_10


SenokoCity_Gym_EventScript_Defeated::
# 125 "data/maps/SenokoCity_Gym/scripts.pory"
	setflag FLAG_BADGE05_GET
# 126 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_CALM
	goto_if_eq SenokoCity_Gym_EventScript_Defeated_2
SenokoCity_Gym_EventScript_Defeated_1:
# 129 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_NIZAM
# 130 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_HUI_MIN
# 131 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_VELU
# 132 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_DANIAL
# 133 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_KOK_WAI
# 134 "data/maps/SenokoCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 135 "data/maps/SenokoCity_Gym/scripts.pory"
	message SenokoCity_Gym_EventScript_Defeated_Text_0
# 136 "data/maps/SenokoCity_Gym/scripts.pory"
	waitfanfare
# 137 "data/maps/SenokoCity_Gym/scripts.pory"
	waitmessage
# 138 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Defeated_Text_1
# 139 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 140 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_0x8004, 2
# 141 "data/maps/SenokoCity_Gym/scripts.pory"
	call Common_EventScript_StampPermit
# 142 "data/maps/SenokoCity_Gym/scripts.pory"
	call SenokoCity_Gym_EventScript_LightAll
# 143 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_Text_Post
# 144 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Defeated_2:
# 127 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_MO_BEATEN
	goto SenokoCity_Gym_EventScript_Defeated_1


SenokoCity_Gym_EventScript_LightAll::
# 149 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_SWITCH
# 150 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 20
# 151 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_LightAll
# 152 "data/maps/SenokoCity_Gym/scripts.pory"
	call SenokoCity_Gym_EventScript_Flicker
# 153 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 40
	return


SenokoCity_Gym_EventScript_Guide::
# 172 "data/maps/SenokoCity_Gym/scripts.pory"
	lock
# 173 "data/maps/SenokoCity_Gym/scripts.pory"
	faceplayer
# 174 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_Gym_EventScript_Guide_3
SenokoCity_Gym_EventScript_Guide_1:
# 179 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_ReadBoard
# 180 "data/maps/SenokoCity_Gym/scripts.pory"
	switch VAR_RESULT
# 181 "data/maps/SenokoCity_Gym/scripts.pory"
	case 0, SenokoCity_Gym_EventScript_Guide_8
# 187 "data/maps/SenokoCity_Gym/scripts.pory"
	case 1, SenokoCity_Gym_EventScript_Guide_9
# 190 "data/maps/SenokoCity_Gym/scripts.pory"
	case 2, SenokoCity_Gym_EventScript_Guide_10
SenokoCity_Gym_EventScript_Guide_6:
# 194 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Guide_2:
# 175 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_0
# 176 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Guide_3:
# 174 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_Gym_EventScript_Guide_2
	goto SenokoCity_Gym_EventScript_Guide_1

SenokoCity_Gym_EventScript_Guide_8:
# 182 "data/maps/SenokoCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, SenokoCity_Gym_EventScript_Guide_11
# 185 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_2
	goto SenokoCity_Gym_EventScript_Guide_6

SenokoCity_Gym_EventScript_Guide_9:
# 188 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_3, MSGBOX_YESNO
# 189 "data/maps/SenokoCity_Gym/scripts.pory"
	goto SenokoCity_Gym_EventScript_Reset
	goto SenokoCity_Gym_EventScript_Guide_6

SenokoCity_Gym_EventScript_Guide_10:
# 191 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_4, MSGBOX_YESNO
# 192 "data/maps/SenokoCity_Gym/scripts.pory"
	goto SenokoCity_Gym_EventScript_Reset
	goto SenokoCity_Gym_EventScript_Guide_6

SenokoCity_Gym_EventScript_Guide_11:
# 183 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_1
	goto SenokoCity_Gym_EventScript_Guide_6


SenokoCity_Gym_EventScript_Reset::
# 199 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 200 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq SenokoCity_Gym_EventScript_Reset_2
SenokoCity_Gym_EventScript_Reset_1:
# 206 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Reset_2:
# 201 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_SWITCH
# 202 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Reset
# 203 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 30
# 204 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Reset_Text_0
	goto SenokoCity_Gym_EventScript_Reset_1


SenokoCity_Gym_EventScript_Nizam::
# 213 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_NIZAM, SenokoCity_Gym_Text_NizamIntro, SenokoCity_Gym_Text_NizamDefeat
# 214 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Nizam_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_HuiMin::
# 227 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_HUI_MIN, SenokoCity_Gym_Text_HuiMinIntro, SenokoCity_Gym_Text_HuiMinDefeat
# 228 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_HuiMin_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_Velu::
# 241 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_VELU, SenokoCity_Gym_Text_VeluIntro, SenokoCity_Gym_Text_VeluDefeat
# 242 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Velu_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_Danial::
# 255 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_DANIAL, SenokoCity_Gym_Text_DanialIntro, SenokoCity_Gym_Text_DanialDefeat
# 256 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Danial_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_KokWai::
# 269 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_KOK_WAI, SenokoCity_Gym_Text_KokWaiIntro, SenokoCity_Gym_Text_KokWaiDefeat
# 270 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_KokWai_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_Rematch::
# 285 "data/maps/SenokoCity_Gym/scripts.pory"
	lock
# 286 "data/maps/SenokoCity_Gym/scripts.pory"
	faceplayer
# 287 "data/maps/SenokoCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_MO, SenokoCity_Gym_EventScript_Rematch_2
# 292 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 293 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq SenokoCity_Gym_EventScript_Rematch_5
# 298 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 299 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MO_2, SenokoCity_Gym_Text_RematchDefeat
# 300 "data/maps/SenokoCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_MO
# 301 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Rematch_Text_3
# 302 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Rematch_2:
# 288 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Rematch_Text_0
# 289 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Rematch_5:
# 294 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Rematch_Text_2
# 295 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end


SenokoCity_Gym_EventScript_Switch_Text_0:
# 35 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "{STR_VAR_1} has all the power it\n"
	.string "needs.$"

SenokoCity_Gym_EventScript_Switch_Text_1:
# 40 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "{STR_VAR_1}: {STR_VAR_2} MW. Spare: {STR_VAR_3} MW.\nNot enough power!$"

SenokoCity_Gym_EventScript_Switch_Text_2:
# 44 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "{STR_VAR_1}: {STR_VAR_2} MW. Spare: {STR_VAR_3} MW.\nSwitch the power on?$"

SenokoCity_Gym_EventScript_Switch_Text_3:
# 46 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "{STR_VAR_1}: {STR_VAR_2} MW. Spare: {STR_VAR_3} MW.\nCut the power?$"

SenokoCity_Gym_EventScript_Turbine_Text_0:
# 93 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "The turbine starts to turn.\n"
	.string "1 MW more for the grid!$"

SenokoCity_Gym_EventScript_Turbine_Text_1:
# 95 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "The turbine is turning. It adds 1 MW to\n"
	.string "the grid.$"

SenokoCity_Gym_EventScript_Leader_Text_0:
# 111 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "You put the lights back on, you know. I\n"
	.string "only run the place.$"

SenokoCity_Gym_EventScript_Defeated_Text_0:
# 135 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "{PLAYER} received the Lamp Badge!$"

SenokoCity_Gym_EventScript_Defeated_Text_1:
# 138 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "With that Badge, your Pokémon can use\n"
	.string "Surf outside of battle.\p"
	.string "And nobody walks home in the dark from\n"
	.string "my Gym. All generators online!$"

SenokoCity_Gym_EventScript_Guide_Text_0:
# 175 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Did the whole Gym just go dark, or was\n"
	.string "that me?\p"
	.string "Mo went straight out. I've never seen\n"
	.string "him run before.$"

SenokoCity_Gym_EventScript_Guide_Text_1:
# 183 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Same board, same 6 MW. Mo's waiting at\n"
	.string "the far end!$"

SenokoCity_Gym_EventScript_Guide_Text_2:
# 185 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Hey, Challenger! Mo, who uses\n"
	.string "Electric-type Pokémon, runs the\l"
	.string "National Grid. This floor is a model of\l"
	.string "Tosa, and it's short of power.\p"
	.string "You can only walk where the lights are\n"
	.string "on. See if you can light a way through\l"
	.string "to Mo.\p"
	.string "In a muddle? Come back and I'll reset\n"
	.string "the board. Ground moves hit Electric\l"
	.string "types hard, but mind Mo's Rotom!$"

SenokoCity_Gym_EventScript_Guide_Text_3:
# 188 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "In a muddle? I can put the board back\n"
	.string "as it was when you came in. Shall I?$"

SenokoCity_Gym_EventScript_Guide_Text_4:
# 191 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "That's the fifth Badge, and the whole\n"
	.string "of Tosa's lit up!\p"
	.string "Want another go at the board? I can\n"
	.string "switch everything off again. Shall I?$"

SenokoCity_Gym_EventScript_Reset_Text_0:
# 204 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "There. Only Tosa Port has power now.$"

SenokoCity_Gym_EventScript_Nizam_Text_0:
# 214 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Moongrove uses 2 MW. Once you're past\n"
	.string "it, ask yourself if you still need it.$"

SenokoCity_Gym_EventScript_HuiMin_Text_0:
# 228 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Did you start the turbine? Once it's\n"
	.string "turning it never stops, even if Timah\l"
	.string "goes dark again.$"

SenokoCity_Gym_EventScript_Velu_Text_0:
# 242 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Everybody tries the switch to\n"
	.string "Pinestamp. Go and look at what it costs\l"
	.string "you.$"

SenokoCity_Gym_EventScript_Danial_Text_0:
# 256 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "The switch over there lights Senoko.\n"
	.string "But lighting it and getting there are\l"
	.string "two different things.$"

SenokoCity_Gym_EventScript_KokWai_Text_0:
# 270 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Eight megawatts for a whole region, and\n"
	.string "you made it work. I'll put that in my\l"
	.string "report.$"

SenokoCity_Gym_EventScript_Rematch_Text_0:
# 288 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "My team's recharging. The overnight\n"
	.string "rate's cheaper. Tomorrow!$"

SenokoCity_Gym_EventScript_Rematch_Text_1:
# 292 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Wahahah! The Champion! The turbines\n"
	.string "are flat out today. Want the full\l"
	.string "voltage again?$"

SenokoCity_Gym_EventScript_Rematch_Text_2:
# 294 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Fine, fine. I'll keep it on standby.$"

SenokoCity_Gym_EventScript_Rematch_Text_3:
# 301 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Come back tomorrow. I'll have the grid\n"
	.string "charged up again.$"

SenokoCity_Gym_Text_Intro::
# 157 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "I keep the lights on across the whole\n"
	.string "of Tosa. Let's see if you can handle the\l"
	.string "full voltage!$"

SenokoCity_Gym_Text_Defeat::
# 161 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Wahahah! You've short-circuited me!$"

SenokoCity_Gym_Text_Post::
# 165 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Every turbine on the hill turns a little\n"
	.string "faster when a good battle's going on.$"

SenokoCity_Gym_Text_NizamIntro::
# 218 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "The lights are on in Moongrove! Now I\n"
	.string "can see who I'm battling!$"

SenokoCity_Gym_Text_NizamDefeat::
# 222 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Lights out for me.$"

SenokoCity_Gym_Text_HuiMinIntro::
# 232 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "I was having a picnic under the turbine\n"
	.string "when the power went. My Pokémon are\l"
	.string "fully charged, though!$"

SenokoCity_Gym_Text_HuiMinDefeat::
# 236 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "And now they're flat.$"

SenokoCity_Gym_Text_VeluIntro::
# 246 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "You put my crane back on? Then I owe\n"
	.string "you something. How about a battle?$"

SenokoCity_Gym_Text_VeluDefeat::
# 250 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "That's me unloaded.$"

SenokoCity_Gym_Text_DanialIntro::
# 260 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "My amp's working again! You can be my\n"
	.string "first audience!$"

SenokoCity_Gym_Text_DanialDefeat::
# 264 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "No encore, then.$"

SenokoCity_Gym_Text_KokWaiIntro::
# 274 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "I check the National Grid's bills, and\n"
	.string "yours is adding up fast. Let's settle it!$"

SenokoCity_Gym_Text_KokWaiDefeat::
# 278 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Paid in full.$"

SenokoCity_Gym_Text_RematchDefeat::
# 306 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Wahahah! Short-circuited twice!$"
