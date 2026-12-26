MattShip_Hold_MapScripts::
	.byte 0


MattShip_Hold_EventScript_Crate::
# 10 "data/maps/MattShip_Hold/scripts.pory"
	msgbox MattShip_Hold_EventScript_Crate_Text_0, MSGBOX_SIGN
	return


MattShip_Hold_EventScript_Grunt::
# 14 "data/maps/MattShip_Hold/scripts.pory"
	lock
# 15 "data/maps/MattShip_Hold/scripts.pory"
	faceplayer
# 16 "data/maps/MattShip_Hold/scripts.pory"
	msgbox MattShip_Hold_EventScript_Grunt_Text_0, MSGBOX_DEFAULT
# 17 "data/maps/MattShip_Hold/scripts.pory"
	msgbox MattShip_Hold_EventScript_Grunt_Text_1, MSGBOX_DEFAULT
# 18 "data/maps/MattShip_Hold/scripts.pory"
	closemessage
# 19 "data/maps/MattShip_Hold/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 20 "data/maps/MattShip_Hold/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_lt MattShip_Hold_EventScript_Grunt_2
# 23 "data/maps/MattShip_Hold/scripts.pory"
	applymovement LOCALID_HOLD_GRUNT, MattShip_Hold_Movement_AsideUp
MattShip_Hold_EventScript_Grunt_1:
# 25 "data/maps/MattShip_Hold/scripts.pory"
	waitmovement 0
# 26 "data/maps/MattShip_Hold/scripts.pory"
	release
	return

MattShip_Hold_EventScript_Grunt_2:
# 21 "data/maps/MattShip_Hold/scripts.pory"
	applymovement LOCALID_HOLD_GRUNT, MattShip_Hold_Movement_AsideDown
	goto MattShip_Hold_EventScript_Grunt_1


# 30 "data/maps/MattShip_Hold/scripts.pory"
MattShip_Hold_Movement_AsideDown:
# 31 "data/maps/MattShip_Hold/scripts.pory"
	walk_down
# 32 "data/maps/MattShip_Hold/scripts.pory"
	walk_down
# 33 "data/maps/MattShip_Hold/scripts.pory"
	walk_right
# 34 "data/maps/MattShip_Hold/scripts.pory"
	face_left
	step_end

# 37 "data/maps/MattShip_Hold/scripts.pory"
MattShip_Hold_Movement_AsideUp:
# 38 "data/maps/MattShip_Hold/scripts.pory"
	walk_up
# 39 "data/maps/MattShip_Hold/scripts.pory"
	walk_right
# 40 "data/maps/MattShip_Hold/scripts.pory"
	face_left
	step_end

MattShip_Hold_EventScript_Crate_Text_0:
# 10 "data/maps/MattShip_Hold/scripts.pory"
	.string "It's a drum of water on a wheeled pallet.\n"
	.string "It moves when you push it.$"

MattShip_Hold_EventScript_Grunt_Text_0:
# 16 "data/maps/MattShip_Hold/scripts.pory"
	.string "I've had enough of this ship. Go on, I\n"
	.string "won't stop you.$"

MattShip_Hold_EventScript_Grunt_Text_1:
# 17 "data/maps/MattShip_Hold/scripts.pory"
	.string "Push the drums down the aisles. They\n"
	.string "don't come back by themselves.$"
