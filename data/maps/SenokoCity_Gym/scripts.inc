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
	trainerbattle_single TRAINER_LEADER_MO, SenokoCity_Gym_Text_Intro, SenokoCity_Gym_Text_Defeat, SenokoCity_Gym_EventScript_Defeated, NO_MUSIC
# 105 "data/maps/SenokoCity_Gym/scripts.pory"
	lock
# 106 "data/maps/SenokoCity_Gym/scripts.pory"
	faceplayer
# 107 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_Gym_EventScript_Leader_2
# 110 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_Text_Post
SenokoCity_Gym_EventScript_Leader_1:
# 112 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_ReadBoard
# 113 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_ne SenokoCity_Gym_EventScript_Leader_6
SenokoCity_Gym_EventScript_Leader_5:
# 117 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Leader_2:
# 108 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Leader_Text_0
	goto SenokoCity_Gym_EventScript_Leader_1

SenokoCity_Gym_EventScript_Leader_6:
# 114 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 115 "data/maps/SenokoCity_Gym/scripts.pory"
	call SenokoCity_Gym_EventScript_LightAll
	goto SenokoCity_Gym_EventScript_Leader_5


SenokoCity_Gym_EventScript_Defeated::
# 122 "data/maps/SenokoCity_Gym/scripts.pory"
	setflag FLAG_BADGE05_GET
# 123 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_CALM
	goto_if_eq SenokoCity_Gym_EventScript_Defeated_2
SenokoCity_Gym_EventScript_Defeated_1:
# 126 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_NIZAM
# 127 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_HUI_MIN
# 128 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_VELU
# 129 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_DANIAL
# 130 "data/maps/SenokoCity_Gym/scripts.pory"
	settrainerflag TRAINER_KOK_WAI
# 131 "data/maps/SenokoCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 132 "data/maps/SenokoCity_Gym/scripts.pory"
	message SenokoCity_Gym_EventScript_Defeated_Text_0
# 133 "data/maps/SenokoCity_Gym/scripts.pory"
	waitfanfare
# 134 "data/maps/SenokoCity_Gym/scripts.pory"
	waitmessage
# 135 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Defeated_Text_1
# 136 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 137 "data/maps/SenokoCity_Gym/scripts.pory"
	call SenokoCity_Gym_EventScript_LightAll
# 138 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_Text_Post
# 139 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Defeated_2:
# 124 "data/maps/SenokoCity_Gym/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_MO_BEATEN
	goto SenokoCity_Gym_EventScript_Defeated_1


SenokoCity_Gym_EventScript_LightAll::
# 144 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_SWITCH
# 145 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 20
# 146 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_LightAll
# 147 "data/maps/SenokoCity_Gym/scripts.pory"
	call SenokoCity_Gym_EventScript_Flicker
# 148 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 40
	return


SenokoCity_Gym_EventScript_Guide::
# 167 "data/maps/SenokoCity_Gym/scripts.pory"
	lock
# 168 "data/maps/SenokoCity_Gym/scripts.pory"
	faceplayer
# 169 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_Gym_EventScript_Guide_3
SenokoCity_Gym_EventScript_Guide_1:
# 174 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_ReadBoard
# 175 "data/maps/SenokoCity_Gym/scripts.pory"
	switch VAR_RESULT
# 176 "data/maps/SenokoCity_Gym/scripts.pory"
	case 0, SenokoCity_Gym_EventScript_Guide_8
# 182 "data/maps/SenokoCity_Gym/scripts.pory"
	case 1, SenokoCity_Gym_EventScript_Guide_9
# 185 "data/maps/SenokoCity_Gym/scripts.pory"
	case 2, SenokoCity_Gym_EventScript_Guide_10
SenokoCity_Gym_EventScript_Guide_6:
# 189 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Guide_2:
# 170 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_0
# 171 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Guide_3:
# 169 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_Gym_EventScript_Guide_2
	goto SenokoCity_Gym_EventScript_Guide_1

SenokoCity_Gym_EventScript_Guide_8:
# 177 "data/maps/SenokoCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, SenokoCity_Gym_EventScript_Guide_11
# 180 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_2
	goto SenokoCity_Gym_EventScript_Guide_6

SenokoCity_Gym_EventScript_Guide_9:
# 183 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_3, MSGBOX_YESNO
# 184 "data/maps/SenokoCity_Gym/scripts.pory"
	goto SenokoCity_Gym_EventScript_Reset
	goto SenokoCity_Gym_EventScript_Guide_6

SenokoCity_Gym_EventScript_Guide_10:
# 186 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_4, MSGBOX_YESNO
# 187 "data/maps/SenokoCity_Gym/scripts.pory"
	goto SenokoCity_Gym_EventScript_Reset
	goto SenokoCity_Gym_EventScript_Guide_6

SenokoCity_Gym_EventScript_Guide_11:
# 178 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Guide_Text_1
	goto SenokoCity_Gym_EventScript_Guide_6


SenokoCity_Gym_EventScript_Reset::
# 194 "data/maps/SenokoCity_Gym/scripts.pory"
	closemessage
# 195 "data/maps/SenokoCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq SenokoCity_Gym_EventScript_Reset_2
SenokoCity_Gym_EventScript_Reset_1:
# 201 "data/maps/SenokoCity_Gym/scripts.pory"
	release
	end

SenokoCity_Gym_EventScript_Reset_2:
# 196 "data/maps/SenokoCity_Gym/scripts.pory"
	playse SE_SWITCH
# 197 "data/maps/SenokoCity_Gym/scripts.pory"
	callnative SenokoGym_Reset
# 198 "data/maps/SenokoCity_Gym/scripts.pory"
	delay 30
# 199 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Reset_Text_0
	goto SenokoCity_Gym_EventScript_Reset_1


SenokoCity_Gym_EventScript_Nizam::
# 208 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_NIZAM, SenokoCity_Gym_Text_NizamIntro, SenokoCity_Gym_Text_NizamDefeat
# 209 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Nizam_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_HuiMin::
# 222 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_HUI_MIN, SenokoCity_Gym_Text_HuiMinIntro, SenokoCity_Gym_Text_HuiMinDefeat
# 223 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_HuiMin_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_Velu::
# 236 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_VELU, SenokoCity_Gym_Text_VeluIntro, SenokoCity_Gym_Text_VeluDefeat
# 237 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Velu_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_Danial::
# 250 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_DANIAL, SenokoCity_Gym_Text_DanialIntro, SenokoCity_Gym_Text_DanialDefeat
# 251 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_Danial_Text_0, MSGBOX_AUTOCLOSE
	end


SenokoCity_Gym_EventScript_KokWai::
# 264 "data/maps/SenokoCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_KOK_WAI, SenokoCity_Gym_Text_KokWaiIntro, SenokoCity_Gym_Text_KokWaiDefeat
# 265 "data/maps/SenokoCity_Gym/scripts.pory"
	msgbox SenokoCity_Gym_EventScript_KokWai_Text_0, MSGBOX_AUTOCLOSE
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
# 108 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "You put the lights back on, you know. I\n"
	.string "only run the place.$"

SenokoCity_Gym_EventScript_Defeated_Text_0:
# 132 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "{PLAYER} received the Lamp Badge!$"

SenokoCity_Gym_EventScript_Defeated_Text_1:
# 135 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "With that Badge, your Pokémon can use\n"
	.string "Surf outside of battle.\p"
	.string "And nobody walks home in the dark from\n"
	.string "my Gym. All generators online!$"

SenokoCity_Gym_EventScript_Guide_Text_0:
# 170 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Did the whole Gym just go dark, or was\n"
	.string "that me?\p"
	.string "Mo went straight out. I've never seen\n"
	.string "him run before.$"

SenokoCity_Gym_EventScript_Guide_Text_1:
# 178 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Same board, same 6 MW. Mo's waiting at\n"
	.string "the far end!$"

SenokoCity_Gym_EventScript_Guide_Text_2:
# 180 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Hey, Challenger! Mo, who uses\n"
	.string "Electric-type Pokémon, runs the\l"
	.string "National Grid. This floor is a model of\l"
	.string "Tosa, and it's short of power.\p"
	.string "You can only walk where the lights are\n"
	.string "on. Each switch feeds another town, and\l"
	.string "the gate on a road opens when the\l"
	.string "towns at both ends have power.\p"
	.string "The turbines at sea make 6 MW. Every\n"
	.string "town you light uses some of it, so you'll\l"
	.string "have to cut one to light another. A\l"
	.string "switch always tells you how much is\l"
	.string "spare.\p"
	.string "There's a turbine in Timah and one in\n"
	.string "Telok. Start them, and that's 1 MW more\l"
	.string "from each.\p"
	.string "In a muddle? Come back and I'll reset\n"
	.string "the board. Ground moves hit Electric\l"
	.string "types hard, but mind Mo's Rotom!$"

SenokoCity_Gym_EventScript_Guide_Text_3:
# 183 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "In a muddle? I can put the board back\n"
	.string "as it was when you came in. Shall I?$"

SenokoCity_Gym_EventScript_Guide_Text_4:
# 186 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "That's the fifth Badge, and the whole\n"
	.string "of Tosa's lit up!\p"
	.string "Want another go at the board? I can\n"
	.string "switch everything off again. Shall I?$"

SenokoCity_Gym_EventScript_Reset_Text_0:
# 199 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "There. Only Tosa Port has power now.$"

SenokoCity_Gym_EventScript_Nizam_Text_0:
# 209 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Moongrove uses 2 MW. Once you're past\n"
	.string "it, ask yourself if you still need it.$"

SenokoCity_Gym_EventScript_HuiMin_Text_0:
# 223 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Did you start the turbine? Once it's\n"
	.string "turning it never stops, even if Timah\l"
	.string "goes dark again.$"

SenokoCity_Gym_EventScript_Velu_Text_0:
# 237 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Everybody tries the switch to\n"
	.string "Pinestamp. Go and look at what it costs\l"
	.string "you.$"

SenokoCity_Gym_EventScript_Danial_Text_0:
# 251 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "The switch over there lights Senoko.\n"
	.string "But lighting it and getting there are\l"
	.string "two different things.$"

SenokoCity_Gym_EventScript_KokWai_Text_0:
# 265 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Eight megawatts for a whole region, and\n"
	.string "you made it work. I'll put that in my\l"
	.string "report.$"

SenokoCity_Gym_Text_Intro::
# 152 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "I keep the lights on across the whole\n"
	.string "of Tosa. Let's see if you can handle the\l"
	.string "full voltage!$"

SenokoCity_Gym_Text_Defeat::
# 156 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Wahahah! You've short-circuited me!$"

SenokoCity_Gym_Text_Post::
# 160 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Every turbine on the hill turns a little\n"
	.string "faster when a good battle's going on.$"

SenokoCity_Gym_Text_NizamIntro::
# 213 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "The lights are on in Moongrove! Now I\n"
	.string "can see who I'm battling!$"

SenokoCity_Gym_Text_NizamDefeat::
# 217 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Lights out for me.$"

SenokoCity_Gym_Text_HuiMinIntro::
# 227 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "I was having a picnic under the turbine\n"
	.string "when the power went. My Pokémon are\l"
	.string "fully charged, though!$"

SenokoCity_Gym_Text_HuiMinDefeat::
# 231 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "And now they're flat.$"

SenokoCity_Gym_Text_VeluIntro::
# 241 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "You put my crane back on? Then I owe\n"
	.string "you something. How about a battle?$"

SenokoCity_Gym_Text_VeluDefeat::
# 245 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "That's me unloaded.$"

SenokoCity_Gym_Text_DanialIntro::
# 255 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "My amp's working again! You can be my\n"
	.string "first audience!$"

SenokoCity_Gym_Text_DanialDefeat::
# 259 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "No encore, then.$"

SenokoCity_Gym_Text_KokWaiIntro::
# 269 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "I check the National Grid's bills, and\n"
	.string "yours is adding up fast. Let's settle it!$"

SenokoCity_Gym_Text_KokWaiDefeat::
# 273 "data/maps/SenokoCity_Gym/scripts.pory"
	.string "Paid in full.$"
