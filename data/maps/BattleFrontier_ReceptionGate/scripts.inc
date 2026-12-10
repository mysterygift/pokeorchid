BattleFrontier_ReceptionGate_MapScripts::
# 5 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	return

BattleFrontier_ReceptionGate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 9 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	map_script_2 VAR_HAS_ENTERED_BATTLE_FRONTIER, 0, BattleFrontier_ReceptionGate_EventScript_FirstVisit
	.2byte 0


BattleFrontier_ReceptionGate_EventScript_FirstVisit::
# 14 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	lockall
# 15 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	applymovement LOCALID_FRONTIER_RECEPTION_ATTENDANT, Common_Movement_ExclamationMark
# 16 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitmovement 0
# 17 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_FirstVisit_Text_0
# 18 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	call BattleFrontier_ReceptionGate_EventScript_GivePass
# 19 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	releaseall
	return


BattleFrontier_ReceptionGate_EventScript_Attendant::
# 23 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	lock
# 24 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	faceplayer
# 25 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	goto_if_unset FLAG_SYS_FRONTIER_PASS, BattleFrontier_ReceptionGate_EventScript_Attendant_2
# 28 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_Attendant_Text_0
BattleFrontier_ReceptionGate_EventScript_Attendant_1:
# 30 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	release
	return

BattleFrontier_ReceptionGate_EventScript_Attendant_2:
# 26 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	call BattleFrontier_ReceptionGate_EventScript_GivePass
	goto BattleFrontier_ReceptionGate_EventScript_Attendant_1


BattleFrontier_ReceptionGate_EventScript_GivePass::
# 34 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setvar VAR_HAS_ENTERED_BATTLE_FRONTIER, 1
# 35 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_GivePass_Text_0
# 36 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 37 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	message BattleFrontier_ReceptionGate_EventScript_GivePass_Text_1
# 38 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitfanfare
# 39 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	waitmessage
# 40 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	setflag FLAG_SYS_FRONTIER_PASS
# 41 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	msgbox BattleFrontier_ReceptionGate_EventScript_GivePass_Text_2
# 42 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	closemessage
	return


BattleFrontier_ReceptionGate_EventScript_FirstVisit_Text_0:
# 17 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "Welcome to the Battle Park! Is this\n"
	.string "your first visit?$"

BattleFrontier_ReceptionGate_EventScript_Attendant_Text_0:
# 28 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "Every facility on Pokétopia is through\n"
	.string "that door. Show your Pokétopia Pass at\l"
	.string "any counter.$"

BattleFrontier_ReceptionGate_EventScript_GivePass_Text_0:
# 35 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "Here is your Pokétopia Pass. Every\n"
	.string "facility will stamp it when you beat its\l"
	.string "Brain.$"

BattleFrontier_ReceptionGate_EventScript_GivePass_Text_1:
# 37 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "{PLAYER} received the Pokétopia\n"
	.string "Pass!$"

BattleFrontier_ReceptionGate_EventScript_GivePass_Text_2:
# 41 "data/maps/BattleFrontier_ReceptionGate/scripts.pory"
	.string "The park is straight through the north\n"
	.string "door. Enjoy your battles!$"
