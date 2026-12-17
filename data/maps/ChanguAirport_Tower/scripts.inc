ChanguAirport_Tower_MapScripts::
	.byte 0


ChanguAirport_Tower_EventScript_Matt::
# 8 "data/maps/ChanguAirport_Tower/scripts.pory"
	lock
# 10 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_0
# 11 "data/maps/ChanguAirport_Tower/scripts.pory"
	closemessage
# 12 "data/maps/ChanguAirport_Tower/scripts.pory"
	playse SE_PIN
# 13 "data/maps/ChanguAirport_Tower/scripts.pory"
	applymovement LOCALID_CHANGU_TOWER_MATT, Common_Movement_ExclamationMark
# 14 "data/maps/ChanguAirport_Tower/scripts.pory"
	waitmovement 0
# 15 "data/maps/ChanguAirport_Tower/scripts.pory"
	faceplayer
# 17 "data/maps/ChanguAirport_Tower/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, ChanguAirport_Tower_EventScript_Matt_2
# 20 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_2
ChanguAirport_Tower_EventScript_Matt_1:
# 22 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_3
# 23 "data/maps/ChanguAirport_Tower/scripts.pory"
	trainerbattle_no_intro TRAINER_CHANGU_TOWER_MATT, ChanguAirport_Tower_Text_MattDefeat
# 24 "data/maps/ChanguAirport_Tower/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, ChanguAirport_Tower_EventScript_Matt_6
# 27 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_5
ChanguAirport_Tower_EventScript_Matt_5:
# 29 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_6
# 30 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_7
# 31 "data/maps/ChanguAirport_Tower/scripts.pory"
	closemessage
# 32 "data/maps/ChanguAirport_Tower/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 33 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_MATT
# 34 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_1
# 35 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_2
# 36 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_3
# 37 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_4
# 39 "data/maps/ChanguAirport_Tower/scripts.pory"
	setflag FLAG_CHANGU_TOWER_MATT_DEFEATED
# 40 "data/maps/ChanguAirport_Tower/scripts.pory"
	delay 30
# 41 "data/maps/ChanguAirport_Tower/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 42 "data/maps/ChanguAirport_Tower/scripts.pory"
	release
	end

ChanguAirport_Tower_EventScript_Matt_2:
# 18 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_1
	goto ChanguAirport_Tower_EventScript_Matt_1

ChanguAirport_Tower_EventScript_Matt_6:
# 25 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Matt_Text_4
	goto ChanguAirport_Tower_EventScript_Matt_5


ChanguAirport_Tower_EventScript_Matt_Text_0:
# 10 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: A plane lands here every ninety\n"
	.string "seconds, and it's full of people.\p"
	.string "Every one of them takes something from\n"
	.string "Tosa.$"

ChanguAirport_Tower_EventScript_Matt_Text_1:
# 18 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: It's you again. Somebody had to\n"
	.string "Teleport you out of our last meeting.$"

ChanguAirport_Tower_EventScript_Matt_Text_2:
# 20 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: So you're the one Shelly keeps\n"
	.string "talking about.\p"
	.string "My name is Matt, and these are my\n"
	.string "people.$"

ChanguAirport_Tower_EventScript_Matt_Text_3:
# 22 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: This land belonged to the\n"
	.string "Pokémon first. I'm only giving it back.$"

ChanguAirport_Tower_EventScript_Matt_Text_4:
# 25 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: That's twice now, and I'm starting\n"
	.string "to take it personally.$"

ChanguAirport_Tower_EventScript_Matt_Text_5:
# 27 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: Shelly told me you were good, and\n"
	.string "I should have listened.$"

ChanguAirport_Tower_EventScript_Matt_Text_6:
# 29 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: Enjoy the view, {PLAYER}. This\n"
	.string "tower was never the prize.$"

ChanguAirport_Tower_EventScript_Matt_Text_7:
# 30 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Matt: You'll be seeing me again, and it'll\n"
	.string "be sooner than you think.$"

ChanguAirport_Tower_Text_MattDefeat::
# 46 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Hm. I came all the way up here for some\n"
	.string "peace and quiet.$"
