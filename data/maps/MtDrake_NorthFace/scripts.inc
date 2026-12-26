MtDrake_NorthFace_MapScripts::
# 6 "data/maps/MtDrake_NorthFace/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_NorthFace_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_NorthFace_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/MtDrake_NorthFace/scripts.pory"
	goto_if_unset FLAG_TIKSI_TORRENT_PASS, MtDrake_NorthFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 7 "data/maps/MtDrake_NorthFace/scripts.pory"
	goto_if_set FLAG_HIDE_DRAKE_NORTH_GUARD, MtDrake_NorthFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtDrake_NorthFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/MtDrake_NorthFace/scripts.pory"
	setflag FLAG_TEMP_1
	return


MtDrake_NorthFace_EventScript_Sign::
# 15 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MtDrake_NorthFace_EventScript_Npc1::
# 19 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


MtDrake_NorthFace_EventScript_Grigor::
# 23 "data/maps/MtDrake_NorthFace/scripts.pory"
	trainerbattle_single TRAINER_GRIGOR, MtDrake_NorthFace_Text_GrigorIntro, MtDrake_NorthFace_Text_GrigorDefeat
# 24 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_Text_GrigorPost, MSGBOX_AUTOCLOSE
	return


MtDrake_NorthFace_EventScript_Guard::
# 41 "data/maps/MtDrake_NorthFace/scripts.pory"
	goto_if_unset FLAG_TIKSI_TORRENT_PASS, MtDrake_NorthFace_EventScript_Guard_2
# 45 "data/maps/MtDrake_NorthFace/scripts.pory"
	lockall
# 46 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Guard_Text_1
# 47 "data/maps/MtDrake_NorthFace/scripts.pory"
	closemessage
# 48 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Guard_Text_2
# 49 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Guard_Text_3
# 50 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Guard_Text_4
# 51 "data/maps/MtDrake_NorthFace/scripts.pory"
	closemessage
# 52 "data/maps/MtDrake_NorthFace/scripts.pory"
	goto MtDrake_NorthFace_EventScript_GuardBattle
	return

MtDrake_NorthFace_EventScript_Guard_2:
# 42 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Guard_Text_0, MSGBOX_NPC
	end


# 55 "data/maps/MtDrake_NorthFace/scripts.pory"

# 56 "data/maps/MtDrake_NorthFace/scripts.pory"
@ Three each, as at Ferrum Shrine. Backing out of the choice leaves the guards where they are, to talk to again.
# 57 "data/maps/MtDrake_NorthFace/scripts.pory"
MtDrake_NorthFace_EventScript_GuardBattle::
# 58 "data/maps/MtDrake_NorthFace/scripts.pory"
	special SavePlayerParty
# 59 "data/maps/MtDrake_NorthFace/scripts.pory"
	fadescreen FADE_TO_BLACK
# 60 "data/maps/MtDrake_NorthFace/scripts.pory"
	special ChooseHalfPartyForBattle
# 61 "data/maps/MtDrake_NorthFace/scripts.pory"
	goto_if_ne VAR_RESULT, 0, MtDrake_NorthFace_EventScript_GuardMulti
# 62 "data/maps/MtDrake_NorthFace/scripts.pory"
	special LoadPlayerParty
# 63 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_Text_NotYet, MSGBOX_DEFAULT
# 64 "data/maps/MtDrake_NorthFace/scripts.pory"
	releaseall
# 65 "data/maps/MtDrake_NorthFace/scripts.pory"
	end
# 66 "data/maps/MtDrake_NorthFace/scripts.pory"

# 67 "data/maps/MtDrake_NorthFace/scripts.pory"
MtDrake_NorthFace_EventScript_GuardMulti::
# 68 "data/maps/MtDrake_NorthFace/scripts.pory"
	multi_2_vs_2 TRAINER_TORRENT_NORTH_1, MtDrake_NorthFace_Text_Guard1Defeat, TRAINER_TORRENT_NORTH_2, MtDrake_NorthFace_Text_Guard2Defeat, PARTNER_HARU_TIKSI
# 69 "data/maps/MtDrake_NorthFace/scripts.pory"
	switch VAR_RESULT
# 70 "data/maps/MtDrake_NorthFace/scripts.pory"
	case 1, MtDrake_NorthFace_EventScript_GuardsBeaten
# 71 "data/maps/MtDrake_NorthFace/scripts.pory"
	fadescreen FADE_TO_BLACK
# 72 "data/maps/MtDrake_NorthFace/scripts.pory"
	special SetCB2WhiteOut
# 73 "data/maps/MtDrake_NorthFace/scripts.pory"
	waitstate
# 74 "data/maps/MtDrake_NorthFace/scripts.pory"
	end

MtDrake_NorthFace_EventScript_GuardsBeaten::
# 86 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_GuardsBeaten_Text_0
# 87 "data/maps/MtDrake_NorthFace/scripts.pory"
	closemessage
# 88 "data/maps/MtDrake_NorthFace/scripts.pory"
	applymovement LOCALID_NORTH_FACE_GUARD_M, MtDrake_NorthFace_EventScript_GuardsBeaten_Movement_0
# 89 "data/maps/MtDrake_NorthFace/scripts.pory"
	waitmovement 0
# 90 "data/maps/MtDrake_NorthFace/scripts.pory"
	playse SE_EXIT
# 91 "data/maps/MtDrake_NorthFace/scripts.pory"
	removeobject LOCALID_NORTH_FACE_GUARD_M
# 92 "data/maps/MtDrake_NorthFace/scripts.pory"
	applymovement LOCALID_NORTH_FACE_GUARD_F, MtDrake_NorthFace_EventScript_GuardsBeaten_Movement_1
# 93 "data/maps/MtDrake_NorthFace/scripts.pory"
	waitmovement 0
# 94 "data/maps/MtDrake_NorthFace/scripts.pory"
	playse SE_EXIT
# 95 "data/maps/MtDrake_NorthFace/scripts.pory"
	removeobject LOCALID_NORTH_FACE_GUARD_F
# 96 "data/maps/MtDrake_NorthFace/scripts.pory"
	setflag FLAG_HIDE_DRAKE_NORTH_GUARD
# 97 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_GuardsBeaten_Text_1
# 98 "data/maps/MtDrake_NorthFace/scripts.pory"
	closemessage
# 99 "data/maps/MtDrake_NorthFace/scripts.pory"
	applymovement LOCALID_NORTH_FACE_HARU, MtDrake_NorthFace_EventScript_GuardsBeaten_Movement_2
# 100 "data/maps/MtDrake_NorthFace/scripts.pory"
	waitmovement 0
# 101 "data/maps/MtDrake_NorthFace/scripts.pory"
	removeobject LOCALID_NORTH_FACE_HARU
# 102 "data/maps/MtDrake_NorthFace/scripts.pory"
	releaseall
	return


# 88 "data/maps/MtDrake_NorthFace/scripts.pory"
MtDrake_NorthFace_EventScript_GuardsBeaten_Movement_0:
# 88 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_up
	step_end

# 92 "data/maps/MtDrake_NorthFace/scripts.pory"
MtDrake_NorthFace_EventScript_GuardsBeaten_Movement_1:
# 92 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_left
# 92 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_up
	step_end

# 99 "data/maps/MtDrake_NorthFace/scripts.pory"
MtDrake_NorthFace_EventScript_GuardsBeaten_Movement_2:
# 99 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_up
# 99 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_right
# 99 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_right
# 99 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_right
# 99 "data/maps/MtDrake_NorthFace/scripts.pory"
	walk_right
	step_end

MtDrake_NorthFace_EventScript_Sign_Text_0:
# 15 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Mt. Drake\n"
	.string "North Face. Drake Base Camp is just\l"
	.string "ahead.$"

MtDrake_NorthFace_EventScript_Npc1_Text_0:
# 19 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Climbers rest at Drake Base Camp before\n"
	.string "trying for the peak. Smart ones, anyway.\l"
	.string "Are you a smart one, Outsider?$"

MtDrake_NorthFace_EventScript_Guard_Text_0:
# 42 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Cave's shut! Nobody goes in this way\n"
	.string "and nobody comes out.\p"
	.string "There's a lake on the ground floor, if\n"
	.string "you want to get wet. Not that it'll help\l"
	.string "you, {PLAYER}. We've got the ladder.$"

MtDrake_NorthFace_EventScript_Guard_Text_1:
# 46 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Haru: {PLAYER}! Is that it? The pass?\p"
	.string "Then this is the easy part. Let me do\n"
	.string "the talking. No. You do it. They'll\l"
	.string "believe you.$"

MtDrake_NorthFace_EventScript_Guard_Text_2:
# 48 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "{PLAYER} showed the guards the\n"
	.string "Torrent pass.$"

MtDrake_NorthFace_EventScript_Guard_Text_3:
# 49 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Grunt: That's a real one. Harlan's own.\n"
	.string "The boss signed it himself.\p"
	.string "Where did a kid get… Hang on. Hang ON. I\n"
	.string "know that face off the posters. That's\l"
	.string "the Champion!$"

MtDrake_NorthFace_EventScript_Guard_Text_4:
# 50 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Grunt: It's a trick! Nobody goes up! Get\n"
	.string "them!$"

MtDrake_NorthFace_EventScript_GuardsBeaten_Text_0:
# 86 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Grunt: Fine! Go up, then. Go and see\n"
	.string "what he's doing up there. We never\l"
	.string "could.\p"
	.string "He's had the lot of us carrying cable\n"
	.string "for a month, and he won't say what it's\l"
	.string "for.$"

MtDrake_NorthFace_EventScript_GuardsBeaten_Text_1:
# 97 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Haru: Ha! We make a good team,\n"
	.string "{PLAYER}.\p"
	.string "Listen. I brought the police from Tosa,\n"
	.string "and they're no good on a wall of\l"
	.string "handholds. There's an old climbers' path\l"
	.string "round the north side. I'll take them up\l"
	.string "that way.\p"
	.string "You go up through the mountain. Don't\n"
	.string "wait for us. We'll meet you at the top!$"

MtDrake_NorthFace_Text_GrigorIntro::
# 27 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "The wind gets up this side and it never\n"
	.string "sits down, Outsider. Neither do I!$"

MtDrake_NorthFace_Text_GrigorDefeat::
# 31 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "I'm sitting.$"

MtDrake_NorthFace_Text_GrigorPost::
# 35 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "That ridge to the west? Folk used to\n"
	.string "climb over it to the shrine. The\l"
	.string "handholds are still there.$"

MtDrake_NorthFace_Text_Guard1Defeat::
# 77 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "The boss said nobody would come up\n"
	.string "here. The boss said a lot of things.$"

MtDrake_NorthFace_Text_Guard2Defeat::
# 81 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Two of us. And we still lost.$"

MtDrake_NorthFace_Text_NotYet::
# 105 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Haru: Not yet? All right. They're not\n"
	.string "going anywhere, and neither are we.$"
