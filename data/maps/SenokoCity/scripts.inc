SenokoCity_MapScripts::
# 2 "data/maps/SenokoCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SenokoCity_OnTransition
# 3 "data/maps/SenokoCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SenokoCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SenokoCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 4 "data/maps/SenokoCity/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SenokoCity_EventScript_BangAtTheGym
# 5 "data/maps/SenokoCity/scripts.pory"
	map_script_2 VAR_TEMP_1, 2, SenokoCity_EventScript_Bang
	.2byte 0


SenokoCity_OnTransition::
# 12 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_VISITED_MAUVILLE_CITY
# 13 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_TEMP_11
# 14 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 15 "data/maps/SenokoCity/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, SenokoCity_OnTransition_3
SenokoCity_OnTransition_1:
# 18 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_MO_BEATEN
	goto_if_eq SenokoCity_OnTransition_7
SenokoCity_OnTransition_6:
	end

SenokoCity_OnTransition_2:
# 16 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_MO_BEATEN
	goto SenokoCity_OnTransition_1

SenokoCity_OnTransition_3:
# 15 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_CALM
	goto_if_eq SenokoCity_OnTransition_2
	goto SenokoCity_OnTransition_1

SenokoCity_OnTransition_7:
# 19 "data/maps/SenokoCity/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 20 "data/maps/SenokoCity/scripts.pory"
	compare VAR_0x8004, 30
	goto_if_eq SenokoCity_OnTransition_11
SenokoCity_OnTransition_10:
# 23 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 2
	goto SenokoCity_OnTransition_6

SenokoCity_OnTransition_9:
# 21 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto SenokoCity_OnTransition_6

SenokoCity_OnTransition_11:
# 20 "data/maps/SenokoCity/scripts.pory"
	compare VAR_0x8005, 13
	goto_if_eq SenokoCity_OnTransition_9
	goto SenokoCity_OnTransition_10


SenokoCity_EventScript_BangAtTheGym::
# 32 "data/maps/SenokoCity/scripts.pory"
	lockall
# 33 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 34 "data/maps/SenokoCity/scripts.pory"
	hidefollower
# 35 "data/maps/SenokoCity/scripts.pory"
	call SenokoCity_EventScript_Explosion
# 36 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 37 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 38 "data/maps/SenokoCity/scripts.pory"
	opendoor 30, 13
# 39 "data/maps/SenokoCity/scripts.pory"
	waitdooranim
# 40 "data/maps/SenokoCity/scripts.pory"
	clearflag FLAG_TEMP_11
# 41 "data/maps/SenokoCity/scripts.pory"
	addobject LOCALID_SENOKO_CITY_MO
# 42 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_SENOKO_CITY_MO, SenokoCity_Movement_MoRunsOut
# 43 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_PLAYER, SenokoCity_Movement_PushedAside
# 44 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 45 "data/maps/SenokoCity/scripts.pory"
	closedoor 30, 13
# 46 "data/maps/SenokoCity/scripts.pory"
	waitdooranim
# 47 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_SENOKO_CITY_MO, Common_Movement_ExclamationMark
# 48 "data/maps/SenokoCity/scripts.pory"
	playse SE_PIN
# 49 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 50 "data/maps/SenokoCity/scripts.pory"
	delay 30
# 51 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_BangAtTheGym_Text_0
# 52 "data/maps/SenokoCity/scripts.pory"
	closemessage
# 53 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_SENOKO_CITY_MO, SenokoCity_Movement_MoRunsOff
# 54 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 55 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_TEMP_11
# 56 "data/maps/SenokoCity/scripts.pory"
	removeobject LOCALID_SENOKO_CITY_MO
# 57 "data/maps/SenokoCity/scripts.pory"
	fadeinbgm 0
# 58 "data/maps/SenokoCity/scripts.pory"
	releaseall
	end


SenokoCity_EventScript_Bang::
# 63 "data/maps/SenokoCity/scripts.pory"
	lockall
# 64 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 65 "data/maps/SenokoCity/scripts.pory"
	call SenokoCity_EventScript_Explosion
# 66 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Bang_Text_0
# 67 "data/maps/SenokoCity/scripts.pory"
	closemessage
# 68 "data/maps/SenokoCity/scripts.pory"
	fadeinbgm 0
# 69 "data/maps/SenokoCity/scripts.pory"
	releaseall
	end


SenokoCity_EventScript_Explosion::
# 75 "data/maps/SenokoCity/scripts.pory"
	fadeoutbgm 0
# 76 "data/maps/SenokoCity/scripts.pory"
	delay 30
# 77 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8004, 0
# 78 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8005, 6
# 79 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8006, 30
# 80 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8007, 3
# 81 "data/maps/SenokoCity/scripts.pory"
	special ShakeCamera
# 82 "data/maps/SenokoCity/scripts.pory"
	playse SE_M_EXPLOSION
# 83 "data/maps/SenokoCity/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 84 "data/maps/SenokoCity/scripts.pory"
	callnative PowerPlant_HideSprites
# 85 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
# 86 "data/maps/SenokoCity/scripts.pory"
	callnative PowerPlant_ShowSprites
# 87 "data/maps/SenokoCity/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 88 "data/maps/SenokoCity/scripts.pory"
	waitstate
# 89 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8005, 3
# 90 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8006, 16
# 91 "data/maps/SenokoCity/scripts.pory"
	special ShakeCamera
# 92 "data/maps/SenokoCity/scripts.pory"
	playse SE_THUNDER2
# 93 "data/maps/SenokoCity/scripts.pory"
	waitstate
# 94 "data/maps/SenokoCity/scripts.pory"
	delay 40
	return


# 98 "data/maps/SenokoCity/scripts.pory"
SenokoCity_Movement_MoRunsOut:
# 99 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
	step_end

# 102 "data/maps/SenokoCity/scripts.pory"
SenokoCity_Movement_PushedAside:
# 103 "data/maps/SenokoCity/scripts.pory"
	lock_facing_direction
# 104 "data/maps/SenokoCity/scripts.pory"
	walk_fast_right
# 105 "data/maps/SenokoCity/scripts.pory"
	unlock_facing_direction
# 106 "data/maps/SenokoCity/scripts.pory"
	walk_in_place_faster_left
	step_end

# 109 "data/maps/SenokoCity/scripts.pory"
SenokoCity_Movement_MoRunsOff:
# 110 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 110 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 111 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 111 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 111 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 111 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 111 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 111 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 111 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 112 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 112 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 112 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
	step_end

SenokoCity_EventScript_TownSign::
# 118 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_GymSign::
# 122 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_Sign3::
# 126 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_Npc1::
# 130 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc1_5
SenokoCity_EventScript_Npc1_4:
# 132 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_EventScript_Npc1_2
# 135 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc1_1:
# 131 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc1_2:
# 133 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc1_5:
# 130 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc1_1
	goto SenokoCity_EventScript_Npc1_4


SenokoCity_EventScript_Npc2::
# 140 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc2_5
SenokoCity_EventScript_Npc2_4:
# 142 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_EventScript_Npc2_2
# 145 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc2_1:
# 141 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc2_2:
# 143 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc2_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc2_5:
# 140 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc2_1
	goto SenokoCity_EventScript_Npc2_4


SenokoCity_EventScript_Npc3::
# 150 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc3_3
SenokoCity_EventScript_Npc3_2:
# 153 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc3_1:
# 151 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc3_3:
# 150 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc3_1
	goto SenokoCity_EventScript_Npc3_2


SenokoCity_EventScript_Npc4::
# 158 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc4_11
SenokoCity_EventScript_Npc4_10:
# 160 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq SenokoCity_EventScript_Npc4_2
# 162 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq SenokoCity_EventScript_Npc4_3
# 164 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge SenokoCity_EventScript_Npc4_4
# 166 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_EventScript_Npc4_5
# 169 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_5, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_1:
# 159 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_2:
# 161 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_3:
# 163 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_4:
# 165 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_3, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_5:
# 167 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_4, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_11:
# 158 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc4_1
	goto SenokoCity_EventScript_Npc4_10


SenokoCity_EventScript_Npc5::
# 174 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc5_3
SenokoCity_EventScript_Npc5_2:
# 177 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc5_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc5_1:
# 175 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc5_3:
# 174 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc5_1
	goto SenokoCity_EventScript_Npc5_2


SenokoCity_EventScript_CaptainHassan::
# 183 "data/maps/SenokoCity/scripts.pory"
	lock
# 184 "data/maps/SenokoCity/scripts.pory"
	faceplayer
# 185 "data/maps/SenokoCity/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_SURF, SenokoCity_EventScript_CaptainHassan_2
SenokoCity_EventScript_CaptainHassan_1:
# 195 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_CaptainHassan_6
SenokoCity_EventScript_CaptainHassan_4:
# 200 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_3
# 201 "data/maps/SenokoCity/scripts.pory"
	release
	return

SenokoCity_EventScript_CaptainHassan_2:
# 186 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_0
# 187 "data/maps/SenokoCity/scripts.pory"
	giveitem ITEM_HM_SURF
# 188 "data/maps/SenokoCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SenokoCity_EventScript_CaptainHassan_10
# 193 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_RECEIVED_HM_SURF
	goto SenokoCity_EventScript_CaptainHassan_1

SenokoCity_EventScript_CaptainHassan_5:
# 196 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_2
# 197 "data/maps/SenokoCity/scripts.pory"
	release
	end

SenokoCity_EventScript_CaptainHassan_6:
# 195 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_CaptainHassan_5
	goto SenokoCity_EventScript_CaptainHassan_4

SenokoCity_EventScript_CaptainHassan_10:
# 189 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_1
# 190 "data/maps/SenokoCity/scripts.pory"
	release
	end


SenokoCity_EventScript_BangAtTheGym_Text_0:
# 51 "data/maps/SenokoCity/scripts.pory"
	.string "Mo: What was THAT?!\p"
	.string "That came from the Power Plant! Stay\n"
	.string "h... No. You beat me. Come on!$"

SenokoCity_EventScript_Bang_Text_0:
# 66 "data/maps/SenokoCity/scripts.pory"
	.string "That came from the Power Plant, south\n"
	.string "of the city!$"

SenokoCity_EventScript_TownSign_Text_0:
# 118 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko City\n"
	.string "“Powering Tosa, one turbine at a time.”$"

SenokoCity_EventScript_GymSign_Text_0:
# 122 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko City Pokémon Gym\n"
	.string "Leader: Mo. Electric-type Pokémon.$"

SenokoCity_EventScript_Sign3_Text_0:
# 126 "data/maps/SenokoCity/scripts.pory"
	.string "TOSA NATIONAL GRID\n"
	.string "Senoko control office.$"

SenokoCity_EventScript_Npc1_Text_0:
# 131 "data/maps/SenokoCity/scripts.pory"
	.string "That was a transformer. I've heard one\n"
	.string "go before. Not that loud.$"

SenokoCity_EventScript_Npc1_Text_1:
# 133 "data/maps/SenokoCity/scripts.pory"
	.string "They say you walked right down into the\n"
	.string "basement.$"

SenokoCity_EventScript_Npc1_Text_2:
# 135 "data/maps/SenokoCity/scripts.pory"
	.string "Mo runs the national power grid from\n"
	.string "Senoko. If the lights go out anywhere\l"
	.string "in Tosa, he's the one who gets the call.$"

SenokoCity_EventScript_Npc2_Text_0:
# 141 "data/maps/SenokoCity/scripts.pory"
	.string "The lights went brown, then white, then\n"
	.string "off. That isn't a fault. Somebody did\l"
	.string "that.$"

SenokoCity_EventScript_Npc2_Text_1:
# 143 "data/maps/SenokoCity/scripts.pory"
	.string "Fifty hertz, steady as anything.\n"
	.string "Lovely.$"

SenokoCity_EventScript_Npc2_Text_2:
# 145 "data/maps/SenokoCity/scripts.pory"
	.string "The wind farms around town spin day and\n"
	.string "night. Electric Pokémon love napping by\l"
	.string "the turbines.$"

SenokoCity_EventScript_Npc3_Text_0:
# 151 "data/maps/SenokoCity/scripts.pory"
	.string "The ground jumped! Was that thunder?\n"
	.string "Please tell me that was thunder.$"

SenokoCity_EventScript_Npc3_Text_1:
# 153 "data/maps/SenokoCity/scripts.pory"
	.string "When the wind drops, Mo sends his\n"
	.string "Electric Pokémon to the Power Plant to\l"
	.string "help out. True story!$"

SenokoCity_EventScript_Npc4_Text_0:
# 159 "data/maps/SenokoCity/scripts.pory"
	.string "I was counting the turbines again and\n"
	.string "they all STOPPED. I didn't do it!$"

SenokoCity_EventScript_Npc4_Text_1:
# 161 "data/maps/SenokoCity/scripts.pory"
	.string "We've got forty-one turbines, and one's\n"
	.string "just for the new plant at Inka.$"

SenokoCity_EventScript_Npc4_Text_2:
# 163 "data/maps/SenokoCity/scripts.pory"
	.string "The new plant won't burn a thing! It'll\n"
	.string "run on our turbines. I told them all.$"

SenokoCity_EventScript_Npc4_Text_3:
# 165 "data/maps/SenokoCity/scripts.pory"
	.string "We've all the power you like, and there's\n"
	.string "not a drop to pump with it.$"

SenokoCity_EventScript_Npc4_Text_4:
# 167 "data/maps/SenokoCity/scripts.pory"
	.string "Forty-one! I got to forty-one!$"

SenokoCity_EventScript_Npc4_Text_5:
# 169 "data/maps/SenokoCity/scripts.pory"
	.string "I counted forty turbines on the hill!\n"
	.string "Then I lost count.$"

SenokoCity_EventScript_Npc5_Text_0:
# 175 "data/maps/SenokoCity/scripts.pory"
	.string "Thirty years of wind, and never a sound\n"
	.string "like that. I don't like it.$"

SenokoCity_EventScript_Npc5_Text_1:
# 177 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko was a sleepy place before the\n"
	.string "turbines. Now it powers the whole\l"
	.string "region.$"

SenokoCity_EventScript_CaptainHassan_Text_0:
# 186 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: I ran the ferry from\n"
	.string "here to Corral City for twenty years.\l"
	.string "Then the trains came.\p"
	.string "The sea's still there, though. Take this,\n"
	.string "and let your Pokémon be the ferry.$"

SenokoCity_EventScript_CaptainHassan_Text_1:
# 189 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: No room in your Bag?\n"
	.string "Sort it out, then come back.$"

SenokoCity_EventScript_CaptainHassan_Text_2:
# 196 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: I saw the flash over\n"
	.string "the water. Go with Mo, if he'll have you.\l"
	.string "I'll keep people off the quay.$"

SenokoCity_EventScript_CaptainHassan_Text_3:
# 200 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: Your Pokémon won't\n"
	.string "Surf for you until you have five Badges.\l"
	.string "Mo's makes the fifth.$"
