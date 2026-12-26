MtDrake_Peak_MapScripts::
# 3 "data/maps/MtDrake_Peak/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 13 "data/maps/MtDrake_Peak/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtDrake_Peak/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_DRAKE
	goto_if 1, MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_TIKSI_SHELLY_PEAK, MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	return

MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/MtDrake_Peak/scripts.pory"
	setobjectxyperm LOCALID_DRAKE_GUARDIAN, 20, 6
	goto MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 9 "data/maps/MtDrake_Peak/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 8 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 14 "data/maps/MtDrake_Peak/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, MtDrake_Peak_EventScript_ShellyArrive
	.2byte 0


MtDrake_Peak_EventScript_ShellyArrive::
# 20 "data/maps/MtDrake_Peak/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 21 "data/maps/MtDrake_Peak/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_eq MtDrake_Peak_EventScript_ShellyArrive_3
MtDrake_Peak_EventScript_ShellyArrive_1:
# 24 "data/maps/MtDrake_Peak/scripts.pory"
	setvar VAR_TEMP_1, 0
	end

MtDrake_Peak_EventScript_ShellyArrive_2:
# 22 "data/maps/MtDrake_Peak/scripts.pory"
	goto MtDrake_Peak_EventScript_ShellyScene
	goto MtDrake_Peak_EventScript_ShellyArrive_1

MtDrake_Peak_EventScript_ShellyArrive_3:
# 21 "data/maps/MtDrake_Peak/scripts.pory"
	compare VAR_0x8005, 26
	goto_if_eq MtDrake_Peak_EventScript_ShellyArrive_2
	goto MtDrake_Peak_EventScript_ShellyArrive_1


MtDrake_Peak_EventScript_Sign::
# 29 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MtDrake_Peak_EventScript_Guardian::
# 34 "data/maps/MtDrake_Peak/scripts.pory"
	lock
# 35 "data/maps/MtDrake_Peak/scripts.pory"
	faceplayer
# 36 "data/maps/MtDrake_Peak/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_DRAKE
	goto_if 1, MtDrake_Peak_EventScript_Guardian_2
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGIELEKI, MtDrake_Peak_EventScript_Guardian_5
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGIROCK, MtDrake_Peak_EventScript_Guardian_5
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGISTEEL, MtDrake_Peak_EventScript_Guardian_5
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGICE, MtDrake_Peak_EventScript_Guardian_5
# 46 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_2, MSGBOX_YESNO
# 47 "data/maps/MtDrake_Peak/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MtDrake_Peak_EventScript_Guardian_14
# 52 "data/maps/MtDrake_Peak/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_DRAKE, MtDrake_Peak_Text_GuardianDefeat
# 53 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_4
# 54 "data/maps/MtDrake_Peak/scripts.pory"
	closemessage
# 55 "data/maps/MtDrake_Peak/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 56 "data/maps/MtDrake_Peak/scripts.pory"
	compare VAR_0x8004, 18
	goto_if_gt MtDrake_Peak_EventScript_Guardian_17
# 59 "data/maps/MtDrake_Peak/scripts.pory"
	applymovement LOCALID_DRAKE_GUARDIAN, MtDrake_Peak_EventScript_Guardian_Movement_1
MtDrake_Peak_EventScript_Guardian_16:
# 61 "data/maps/MtDrake_Peak/scripts.pory"
	waitmovement 0
# 62 "data/maps/MtDrake_Peak/scripts.pory"
	copyobjectxytoperm LOCALID_DRAKE_GUARDIAN
# 63 "data/maps/MtDrake_Peak/scripts.pory"
	release
	return

MtDrake_Peak_EventScript_Guardian_2:
# 37 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_0
# 38 "data/maps/MtDrake_Peak/scripts.pory"
	release
	end

MtDrake_Peak_EventScript_Guardian_5:
# 42 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_1
# 43 "data/maps/MtDrake_Peak/scripts.pory"
	release
	end

MtDrake_Peak_EventScript_Guardian_14:
# 48 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_3
# 49 "data/maps/MtDrake_Peak/scripts.pory"
	release
	end

MtDrake_Peak_EventScript_Guardian_17:
# 57 "data/maps/MtDrake_Peak/scripts.pory"
	applymovement LOCALID_DRAKE_GUARDIAN, MtDrake_Peak_EventScript_Guardian_Movement_0
	goto MtDrake_Peak_EventScript_Guardian_16


MtDrake_Peak_EventScript_ShellyScene::
# 72 "data/maps/MtDrake_Peak/scripts.pory"
	lockall
# 73 "data/maps/MtDrake_Peak/scripts.pory"
	setvar VAR_TEMP_1, 0
# 74 "data/maps/MtDrake_Peak/scripts.pory"
	applymovement LOCALID_PEAK_SHELLY, MtDrake_Peak_EventScript_ShellyScene_Movement_0
# 75 "data/maps/MtDrake_Peak/scripts.pory"
	waitmovement 0
# 76 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_ShellyScene_Text_0
# 77 "data/maps/MtDrake_Peak/scripts.pory"
	closemessage
# 78 "data/maps/MtDrake_Peak/scripts.pory"
	applymovement LOCALID_PLAYER, MtDrake_Peak_EventScript_ShellyScene_Movement_1
# 79 "data/maps/MtDrake_Peak/scripts.pory"
	waitmovement 0
# 80 "data/maps/MtDrake_Peak/scripts.pory"
	call MtDrake_Peak_EventScript_ShellyTells
# 81 "data/maps/MtDrake_Peak/scripts.pory"
	releaseall
	return


MtDrake_Peak_EventScript_Shelly::
# 85 "data/maps/MtDrake_Peak/scripts.pory"
	lock
# 86 "data/maps/MtDrake_Peak/scripts.pory"
	faceplayer
# 87 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_set FLAG_TIKSI_SHELLY_PEAK, MtDrake_Peak_EventScript_Shelly_2
# 92 "data/maps/MtDrake_Peak/scripts.pory"
	call MtDrake_Peak_EventScript_ShellyTells
# 93 "data/maps/MtDrake_Peak/scripts.pory"
	release
	return

MtDrake_Peak_EventScript_Shelly_2:
# 88 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Shelly_Text_0
# 89 "data/maps/MtDrake_Peak/scripts.pory"
	release
	end


MtDrake_Peak_EventScript_ShellyTells::
# 97 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_ShellyTells_Text_0
# 98 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_ShellyTells_Text_1
# 99 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_ShellyTells_Text_2
# 100 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_ShellyTells_Text_3
# 101 "data/maps/MtDrake_Peak/scripts.pory"
	closemessage
# 102 "data/maps/MtDrake_Peak/scripts.pory"
	setflag FLAG_TIKSI_SHELLY_PEAK
	return


# 57 "data/maps/MtDrake_Peak/scripts.pory"
MtDrake_Peak_EventScript_Guardian_Movement_0:
# 57 "data/maps/MtDrake_Peak/scripts.pory"
	walk_left
# 57 "data/maps/MtDrake_Peak/scripts.pory"
	walk_left
# 57 "data/maps/MtDrake_Peak/scripts.pory"
	face_down
	step_end

# 59 "data/maps/MtDrake_Peak/scripts.pory"
MtDrake_Peak_EventScript_Guardian_Movement_1:
# 59 "data/maps/MtDrake_Peak/scripts.pory"
	walk_right
# 59 "data/maps/MtDrake_Peak/scripts.pory"
	walk_right
# 59 "data/maps/MtDrake_Peak/scripts.pory"
	face_down
	step_end

# 74 "data/maps/MtDrake_Peak/scripts.pory"
MtDrake_Peak_EventScript_ShellyScene_Movement_0:
# 74 "data/maps/MtDrake_Peak/scripts.pory"
	face_left
	step_end

# 78 "data/maps/MtDrake_Peak/scripts.pory"
MtDrake_Peak_EventScript_ShellyScene_Movement_1:
# 78 "data/maps/MtDrake_Peak/scripts.pory"
	walk_right
# 78 "data/maps/MtDrake_Peak/scripts.pory"
	walk_right
	step_end

MtDrake_Peak_EventScript_Sign_Text_0:
# 29 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Mt. Drake\n"
	.string "The peak. The summit cave is above.$"

MtDrake_Peak_EventScript_Guardian_Text_0:
# 37 "data/maps/MtDrake_Peak/scripts.pory"
	.string "The dragon giant waits at the top,\n"
	.string "Outsider. Be ready.$"

MtDrake_Peak_EventScript_Guardian_Text_1:
# 42 "data/maps/MtDrake_Peak/scripts.pory"
	.string "I am Alric, guardian of the summit. The\n"
	.string "dragon giant waits above, and I can't\l"
	.string "let you go to it. Not yet, Outsider.\p"
	.string "Four giants sleep below us: thunder,\n"
	.string "rock, steel and ice. Face all four. Then\l"
	.string "come back to me.$"

MtDrake_Peak_EventScript_Guardian_Text_2:
# 46 "data/maps/MtDrake_Peak/scripts.pory"
	.string "You've faced thunder, rock, steel and\n"
	.string "ice. Every guardian in Tiksi has sent\l"
	.string "word of you, Outsider.\p"
	.string "I am Alric, guardian of the summit. The\n"
	.string "last giant is above us, and I am the last\l"
	.string "door.\p"
	.string "Are you ready?$"

MtDrake_Peak_EventScript_Guardian_Text_3:
# 48 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Rest, then. The mountain isn't going\n"
	.string "anywhere, Outsider.$"

MtDrake_Peak_EventScript_Guardian_Text_4:
# 53 "data/maps/MtDrake_Peak/scripts.pory"
	.string "The old trail climbs from here to the\n"
	.string "summit. Climb well, Outsider.$"

MtDrake_Peak_EventScript_ShellyScene_Text_0:
# 76 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Shelly: {PLAYER}. Over here.$"

MtDrake_Peak_EventScript_Shelly_Text_0:
# 88 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Shelly: The cable, {PLAYER}. Where it\n"
	.string "goes into the water. Pull it out of the\l"
	.string "box.\p"
	.string "And if you see my Pokémon up there, I'd\n"
	.string "like them back.$"

MtDrake_Peak_EventScript_ShellyTells_Text_0:
# 97 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Shelly: Don't look at me like that. I'm\n"
	.string "fine. I'm cold, that's all.\p"
	.string "I came up ahead of you. I thought if\n"
	.string "anybody could talk him down, it was me.\l"
	.string "I've known him longer than anybody left\l"
	.string "in Torrent.\p"
	.string "I found him at the top, with the\n"
	.string "machine. And I said it to his face. That\l"
	.string "this was never what he wanted.$"

MtDrake_Peak_EventScript_ShellyTells_Text_1:
# 98 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Shelly: He didn't shout. He never\n"
	.string "shouts. He said, “Take her Pokémon,”\l"
	.string "and they did. Two of his own, holding my\l"
	.string "arms, while he watched.\p"
	.string "Then they walked me down here and left\n"
	.string "me.$"

MtDrake_Peak_EventScript_ShellyTells_Text_2:
# 99 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Shelly: Listen, because I'm only saying\n"
	.string "this once.\p"
	.string "Silph's machine sends a call down into\n"
	.string "the rock. The same five notes, over and\l"
	.string "over, one for each giant. While it calls,\l"
	.string "they answer. While they answer, the king\l"
	.string "under them wakes a little more.\p"
	.string "The call goes down one cable, into the\n"
	.string "water and through the mountain. Pull\l"
	.string "that cable out of the box, and it's just\l"
	.string "a box.$"

MtDrake_Peak_EventScript_ShellyTells_Text_3:
# 100 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Shelly: Go on. I'd go myself, but I'd only\n"
	.string "be in the way without my Pokémon.\p"
	.string "And {PLAYER}… if you see them up\n"
	.string "there, I'd like them back.$"

MtDrake_Peak_Text_GuardianDefeat::
# 66 "data/maps/MtDrake_Peak/scripts.pory"
	.string "In all my years… nobody from over the\n"
	.string "water has ever stood where you're\l"
	.string "standing.$"
