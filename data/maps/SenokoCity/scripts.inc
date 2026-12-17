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
	goto_if_set FLAG_POWER_PLANT_SAVED, SenokoCity_OnTransition_2
# 17 "data/maps/SenokoCity/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, SenokoCity_OnTransition_4
SenokoCity_OnTransition_1:
# 20 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_MO_BEATEN
	goto_if_eq SenokoCity_OnTransition_9
SenokoCity_OnTransition_8:
	end

SenokoCity_OnTransition_2:
# 16 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto SenokoCity_OnTransition_1

SenokoCity_OnTransition_3:
# 18 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_MO_BEATEN
	goto SenokoCity_OnTransition_1

SenokoCity_OnTransition_4:
# 17 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_CALM
	goto_if_eq SenokoCity_OnTransition_3
	goto SenokoCity_OnTransition_1

SenokoCity_OnTransition_9:
# 21 "data/maps/SenokoCity/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 22 "data/maps/SenokoCity/scripts.pory"
	compare VAR_0x8004, 30
	goto_if_eq SenokoCity_OnTransition_13
SenokoCity_OnTransition_12:
# 25 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 2
	goto SenokoCity_OnTransition_8

SenokoCity_OnTransition_11:
# 23 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto SenokoCity_OnTransition_8

SenokoCity_OnTransition_13:
# 22 "data/maps/SenokoCity/scripts.pory"
	compare VAR_0x8005, 13
	goto_if_eq SenokoCity_OnTransition_11
	goto SenokoCity_OnTransition_12


SenokoCity_EventScript_BangAtTheGym::
# 34 "data/maps/SenokoCity/scripts.pory"
	lockall
# 35 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 36 "data/maps/SenokoCity/scripts.pory"
	hidefollower
# 37 "data/maps/SenokoCity/scripts.pory"
	call SenokoCity_EventScript_Explosion
# 38 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 39 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 40 "data/maps/SenokoCity/scripts.pory"
	opendoor 30, 13
# 41 "data/maps/SenokoCity/scripts.pory"
	waitdooranim
# 42 "data/maps/SenokoCity/scripts.pory"
	clearflag FLAG_TEMP_11
# 43 "data/maps/SenokoCity/scripts.pory"
	addobject LOCALID_SENOKO_CITY_MO
# 44 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_SENOKO_CITY_MO, SenokoCity_Movement_MoRunsOut
# 45 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_PLAYER, SenokoCity_Movement_PushedAside
# 46 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 47 "data/maps/SenokoCity/scripts.pory"
	closedoor 30, 13
# 48 "data/maps/SenokoCity/scripts.pory"
	waitdooranim
# 49 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_SENOKO_CITY_MO, Common_Movement_ExclamationMark
# 50 "data/maps/SenokoCity/scripts.pory"
	playse SE_PIN
# 51 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 52 "data/maps/SenokoCity/scripts.pory"
	delay 30
# 53 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_BangAtTheGym_Text_0
# 54 "data/maps/SenokoCity/scripts.pory"
	closemessage
# 55 "data/maps/SenokoCity/scripts.pory"
	applymovement LOCALID_SENOKO_CITY_MO, SenokoCity_Movement_MoRunsOff
# 56 "data/maps/SenokoCity/scripts.pory"
	waitmovement 0
# 57 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_TEMP_11
# 58 "data/maps/SenokoCity/scripts.pory"
	removeobject LOCALID_SENOKO_CITY_MO
# 59 "data/maps/SenokoCity/scripts.pory"
	fadeinbgm 0
# 60 "data/maps/SenokoCity/scripts.pory"
	releaseall
	end


SenokoCity_EventScript_Bang::
# 65 "data/maps/SenokoCity/scripts.pory"
	lockall
# 66 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 67 "data/maps/SenokoCity/scripts.pory"
	call SenokoCity_EventScript_Explosion
# 68 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Bang_Text_0
# 69 "data/maps/SenokoCity/scripts.pory"
	closemessage
# 70 "data/maps/SenokoCity/scripts.pory"
	fadeinbgm 0
# 71 "data/maps/SenokoCity/scripts.pory"
	releaseall
	end


SenokoCity_EventScript_Explosion::
# 77 "data/maps/SenokoCity/scripts.pory"
	fadeoutbgm 0
# 78 "data/maps/SenokoCity/scripts.pory"
	delay 30
# 79 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8004, 0
# 80 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8005, 6
# 81 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8006, 30
# 82 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8007, 3
# 83 "data/maps/SenokoCity/scripts.pory"
	special ShakeCamera
# 84 "data/maps/SenokoCity/scripts.pory"
	playse SE_M_EXPLOSION
# 85 "data/maps/SenokoCity/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 86 "data/maps/SenokoCity/scripts.pory"
	callnative PowerPlant_HideSprites
# 87 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
# 88 "data/maps/SenokoCity/scripts.pory"
	callnative PowerPlant_ShowSprites
# 89 "data/maps/SenokoCity/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 90 "data/maps/SenokoCity/scripts.pory"
	waitstate
# 91 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8005, 3
# 92 "data/maps/SenokoCity/scripts.pory"
	setvar VAR_0x8006, 16
# 93 "data/maps/SenokoCity/scripts.pory"
	special ShakeCamera
# 94 "data/maps/SenokoCity/scripts.pory"
	playse SE_THUNDER2
# 95 "data/maps/SenokoCity/scripts.pory"
	waitstate
# 96 "data/maps/SenokoCity/scripts.pory"
	delay 40
	return


# 100 "data/maps/SenokoCity/scripts.pory"
SenokoCity_Movement_MoRunsOut:
# 101 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
	step_end

# 104 "data/maps/SenokoCity/scripts.pory"
SenokoCity_Movement_PushedAside:
# 105 "data/maps/SenokoCity/scripts.pory"
	lock_facing_direction
# 106 "data/maps/SenokoCity/scripts.pory"
	walk_fast_right
# 107 "data/maps/SenokoCity/scripts.pory"
	unlock_facing_direction
# 108 "data/maps/SenokoCity/scripts.pory"
	walk_in_place_faster_left
	step_end

# 111 "data/maps/SenokoCity/scripts.pory"
SenokoCity_Movement_MoRunsOff:
# 112 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 112 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 113 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 113 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 113 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 113 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 113 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 113 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 113 "data/maps/SenokoCity/scripts.pory"
	walk_fast_left
# 114 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 114 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
# 114 "data/maps/SenokoCity/scripts.pory"
	walk_fast_down
	step_end

SenokoCity_EventScript_TownSign::
# 120 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_GymSign::
# 124 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_Sign3::
# 128 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_Npc1::
# 132 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc1_5
SenokoCity_EventScript_Npc1_4:
# 134 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_EventScript_Npc1_2
# 137 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc1_1:
# 133 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc1_2:
# 135 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc1_5:
# 132 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc1_1
	goto SenokoCity_EventScript_Npc1_4


SenokoCity_EventScript_Npc2::
# 142 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc2_5
SenokoCity_EventScript_Npc2_4:
# 144 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_EventScript_Npc2_2
# 147 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc2_1:
# 143 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc2_2:
# 145 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc2_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc2_5:
# 142 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc2_1
	goto SenokoCity_EventScript_Npc2_4


SenokoCity_EventScript_Npc3::
# 152 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc3_3
SenokoCity_EventScript_Npc3_2:
# 155 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc3_1:
# 153 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc3_3:
# 152 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc3_1
	goto SenokoCity_EventScript_Npc3_2


SenokoCity_EventScript_Npc4::
# 160 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc4_11
SenokoCity_EventScript_Npc4_10:
# 162 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq SenokoCity_EventScript_Npc4_2
# 164 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq SenokoCity_EventScript_Npc4_3
# 166 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge SenokoCity_EventScript_Npc4_4
# 168 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_EventScript_Npc4_5
# 171 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_5, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_1:
# 161 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_2:
# 163 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_3:
# 165 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_4:
# 167 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_3, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_5:
# 169 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_4, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_11:
# 160 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc4_1
	goto SenokoCity_EventScript_Npc4_10


SenokoCity_EventScript_Npc5::
# 176 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_Npc5_3
SenokoCity_EventScript_Npc5_2:
# 179 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc5_Text_1, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc5_1:
# 177 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc5_3:
# 176 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_Npc5_1
	goto SenokoCity_EventScript_Npc5_2


SenokoCity_EventScript_CaptainHassan::
# 185 "data/maps/SenokoCity/scripts.pory"
	lock
# 186 "data/maps/SenokoCity/scripts.pory"
	faceplayer
# 187 "data/maps/SenokoCity/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_SURF, SenokoCity_EventScript_CaptainHassan_2
SenokoCity_EventScript_CaptainHassan_1:
# 197 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_EventScript_CaptainHassan_6
SenokoCity_EventScript_CaptainHassan_4:
# 202 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_3
# 203 "data/maps/SenokoCity/scripts.pory"
	release
	return

SenokoCity_EventScript_CaptainHassan_2:
# 188 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_0
# 189 "data/maps/SenokoCity/scripts.pory"
	giveitem ITEM_HM_SURF
# 190 "data/maps/SenokoCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SenokoCity_EventScript_CaptainHassan_10
# 195 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_RECEIVED_HM_SURF
	goto SenokoCity_EventScript_CaptainHassan_1

SenokoCity_EventScript_CaptainHassan_5:
# 198 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_2
# 199 "data/maps/SenokoCity/scripts.pory"
	release
	end

SenokoCity_EventScript_CaptainHassan_6:
# 197 "data/maps/SenokoCity/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_EventScript_CaptainHassan_5
	goto SenokoCity_EventScript_CaptainHassan_4

SenokoCity_EventScript_CaptainHassan_10:
# 191 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_1
# 192 "data/maps/SenokoCity/scripts.pory"
	release
	end


SenokoCity_EventScript_BangAtTheGym_Text_0:
# 53 "data/maps/SenokoCity/scripts.pory"
	.string "Mo: What was THAT?!\p"
	.string "That came from the Power Plant! Stay\n"
	.string "h... No. You beat me. Come on!$"

SenokoCity_EventScript_Bang_Text_0:
# 68 "data/maps/SenokoCity/scripts.pory"
	.string "That came from the Power Plant, south\n"
	.string "of the city!$"

SenokoCity_EventScript_TownSign_Text_0:
# 120 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko City\n"
	.string "“Powering Tosa, one turbine at a time.”$"

SenokoCity_EventScript_GymSign_Text_0:
# 124 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko City Pokémon Gym\n"
	.string "Leader: Mo. Electric-type Pokémon.$"

SenokoCity_EventScript_Sign3_Text_0:
# 128 "data/maps/SenokoCity/scripts.pory"
	.string "TOSA NATIONAL GRID\n"
	.string "Senoko control office.$"

SenokoCity_EventScript_Npc1_Text_0:
# 133 "data/maps/SenokoCity/scripts.pory"
	.string "That was a transformer. I've heard one\n"
	.string "go before. Not that loud.$"

SenokoCity_EventScript_Npc1_Text_1:
# 135 "data/maps/SenokoCity/scripts.pory"
	.string "They say you walked right down into the\n"
	.string "basement.$"

SenokoCity_EventScript_Npc1_Text_2:
# 137 "data/maps/SenokoCity/scripts.pory"
	.string "Mo runs the national power grid from\n"
	.string "Senoko. If the lights go out anywhere\l"
	.string "in Tosa, he's the one who gets the call.$"

SenokoCity_EventScript_Npc2_Text_0:
# 143 "data/maps/SenokoCity/scripts.pory"
	.string "The lights went brown, then white, then\n"
	.string "off. That isn't a fault. Somebody did\l"
	.string "that.$"

SenokoCity_EventScript_Npc2_Text_1:
# 145 "data/maps/SenokoCity/scripts.pory"
	.string "Fifty hertz, steady as anything.\n"
	.string "Lovely.$"

SenokoCity_EventScript_Npc2_Text_2:
# 147 "data/maps/SenokoCity/scripts.pory"
	.string "The wind farms around town spin day and\n"
	.string "night. Electric Pokémon love napping by\l"
	.string "the turbines.$"

SenokoCity_EventScript_Npc3_Text_0:
# 153 "data/maps/SenokoCity/scripts.pory"
	.string "The ground jumped! Was that thunder?\n"
	.string "Please tell me that was thunder.$"

SenokoCity_EventScript_Npc3_Text_1:
# 155 "data/maps/SenokoCity/scripts.pory"
	.string "When the wind drops, Mo sends his\n"
	.string "Electric Pokémon to the Power Plant to\l"
	.string "help out. True story!$"

SenokoCity_EventScript_Npc4_Text_0:
# 161 "data/maps/SenokoCity/scripts.pory"
	.string "I was counting the turbines again and\n"
	.string "they all STOPPED. I didn't do it!$"

SenokoCity_EventScript_Npc4_Text_1:
# 163 "data/maps/SenokoCity/scripts.pory"
	.string "We've got forty-one turbines, and one's\n"
	.string "just for the new plant at Inka.$"

SenokoCity_EventScript_Npc4_Text_2:
# 165 "data/maps/SenokoCity/scripts.pory"
	.string "The new plant won't burn a thing! It'll\n"
	.string "run on our turbines. I told them all.$"

SenokoCity_EventScript_Npc4_Text_3:
# 167 "data/maps/SenokoCity/scripts.pory"
	.string "We've all the power you like, and there's\n"
	.string "not a drop to pump with it.$"

SenokoCity_EventScript_Npc4_Text_4:
# 169 "data/maps/SenokoCity/scripts.pory"
	.string "Forty-one! I got to forty-one!$"

SenokoCity_EventScript_Npc4_Text_5:
# 171 "data/maps/SenokoCity/scripts.pory"
	.string "I counted forty turbines on the hill!\n"
	.string "Then I lost count.$"

SenokoCity_EventScript_Npc5_Text_0:
# 177 "data/maps/SenokoCity/scripts.pory"
	.string "Thirty years of wind, and never a sound\n"
	.string "like that. I don't like it.$"

SenokoCity_EventScript_Npc5_Text_1:
# 179 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko was a sleepy place before the\n"
	.string "turbines. Now it powers the whole\l"
	.string "region.$"

SenokoCity_EventScript_CaptainHassan_Text_0:
# 188 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: I ran the ferry from\n"
	.string "here to Corral City for twenty years.\l"
	.string "Then the trains came.\p"
	.string "The sea's still there, though. Take this,\n"
	.string "and let your Pokémon be the ferry.$"

SenokoCity_EventScript_CaptainHassan_Text_1:
# 191 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: No room in your Bag?\n"
	.string "Sort it out, then come back.$"

SenokoCity_EventScript_CaptainHassan_Text_2:
# 198 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: I saw the flash over\n"
	.string "the water. Go with Mo, if he'll have you.\l"
	.string "I'll keep people off the quay.$"

SenokoCity_EventScript_CaptainHassan_Text_3:
# 202 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: Your Pokémon won't\n"
	.string "Surf for you until you have five Badges.\l"
	.string "Mo's makes the fifth.$"
