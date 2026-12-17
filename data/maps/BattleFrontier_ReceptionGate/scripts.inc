BattleFrontier_ReceptionGate_MapScripts::
# 8 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 17 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 10 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
# 11 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setvar VAR_TEMP_1, 1
# 12 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	compare VAR_HAS_ENTERED_BATTLE_FRONTIER, 0
	goto_if_eq BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
	return

BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 13 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setvar VAR_TEMP_2, 1
	return

BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 18 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, BattleFrontier_ReceptionGate_EventScript_FirstVisit
	.2byte 0


BattleFrontier_ReceptionGate_EventScript_Shut::
# 23 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	lockall
# 24 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 25 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	compare VAR_RESULT, DIR_NORTH
	goto_if_eq BattleFrontier_ReceptionGate_EventScript_Shut_2
BattleFrontier_ReceptionGate_EventScript_Shut_1:
# 33 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	releaseall
	return

BattleFrontier_ReceptionGate_EventScript_Shut_2:
# 26 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	applymovement LOCALID_FRONTIER_RECEPTION_ATTENDANT, Common_Movement_ExclamationMark
# 27 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitmovement 0
# 28 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_Shut_Text_0
# 29 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	closemessage
# 30 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	applymovement LOCALID_PLAYER, BattleFrontier_ReceptionGate_EventScript_Shut_Movement_0
# 31 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitmovement 0
	goto BattleFrontier_ReceptionGate_EventScript_Shut_1


BattleFrontier_ReceptionGate_EventScript_FirstVisit::
# 37 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	lockall
# 38 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setvar VAR_TEMP_2, 0
# 39 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	applymovement LOCALID_FRONTIER_RECEPTION_ATTENDANT, Common_Movement_ExclamationMark
# 40 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitmovement 0
# 41 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_FirstVisit_Text_0
# 42 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	call BattleFrontier_ReceptionGate_EventScript_GivePass
# 43 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	releaseall
	return


BattleFrontier_ReceptionGate_EventScript_Attendant::
# 47 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	lock
# 48 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	faceplayer
# 49 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, BattleFrontier_ReceptionGate_EventScript_Attendant_2
# 51 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	goto_if_unset FLAG_SYS_FRONTIER_PASS, BattleFrontier_ReceptionGate_EventScript_Attendant_3
# 54 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_Attendant_Text_1
BattleFrontier_ReceptionGate_EventScript_Attendant_1:
# 56 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	release
	return

BattleFrontier_ReceptionGate_EventScript_Attendant_2:
# 50 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_Attendant_Text_0
	goto BattleFrontier_ReceptionGate_EventScript_Attendant_1

BattleFrontier_ReceptionGate_EventScript_Attendant_3:
# 52 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	call BattleFrontier_ReceptionGate_EventScript_GivePass
	goto BattleFrontier_ReceptionGate_EventScript_Attendant_1


BattleFrontier_ReceptionGate_EventScript_GivePass::
# 60 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setvar VAR_HAS_ENTERED_BATTLE_FRONTIER, 1
# 61 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_GivePass_Text_0
# 62 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 63 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	message BattleFrontier_ReceptionGate_EventScript_GivePass_Text_1
# 64 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitfanfare
# 65 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitmessage
# 66 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setflag FLAG_SYS_FRONTIER_PASS
# 67 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_GivePass_Text_2
# 68 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	closemessage
	return


# 30 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
BattleFrontier_ReceptionGate_EventScript_Shut_Movement_0:
# 30 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	walk_down
	step_end

BattleFrontier_ReceptionGate_EventScript_Shut_Text_0:
# 28 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "I'm so sorry, the Battle Park isn't open\n"
	.string "yet! It's finished, but we're still\l"
	.string "waiting for somebody to open it.\p"
	.string "They do say it'll be worth the wait.$"

BattleFrontier_ReceptionGate_EventScript_FirstVisit_Text_0:
# 41 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "Welcome to the Battle Park! Is this\n"
	.string "your first visit?$"

BattleFrontier_ReceptionGate_EventScript_Attendant_Text_0:
# 50 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "The Battle Park isn't open yet. The\n"
	.string "attractions are ready and so are we,\l"
	.string "but nobody has cut the ribbon!$"

BattleFrontier_ReceptionGate_EventScript_Attendant_Text_1:
# 54 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "All six attractions are through that\n"
	.string "door. Show your Pokétopia Pass at any\l"
	.string "counter.$"

BattleFrontier_ReceptionGate_EventScript_GivePass_Text_0:
# 61 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "Here is your Pokétopia Pass. Every\n"
	.string "attraction will stamp it when you beat\l"
	.string "its Brain.$"

BattleFrontier_ReceptionGate_EventScript_GivePass_Text_1:
# 63 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "{PLAYER} received the Pokétopia\n"
	.string "Pass!$"

BattleFrontier_ReceptionGate_EventScript_GivePass_Text_2:
# 67 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "The park is straight through the north\n"
	.string "door. Enjoy your battles!$"
