ChanguAirport_Tower_MapScripts::
	.byte 0


ChanguAirport_Tower_EventScript_Archie::
# 8 "data/maps/ChanguAirport_Tower/scripts.pory"
	lock
# 10 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Archie_Text_0
# 11 "data/maps/ChanguAirport_Tower/scripts.pory"
	closemessage
# 12 "data/maps/ChanguAirport_Tower/scripts.pory"
	playse SE_PIN
# 13 "data/maps/ChanguAirport_Tower/scripts.pory"
	applymovement LOCALID_CHANGU_TOWER_ARCHIE, Common_Movement_ExclamationMark
# 14 "data/maps/ChanguAirport_Tower/scripts.pory"
	waitmovement 0
# 15 "data/maps/ChanguAirport_Tower/scripts.pory"
	faceplayer
# 16 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Archie_Text_1
# 17 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Archie_Text_2
# 18 "data/maps/ChanguAirport_Tower/scripts.pory"
	trainerbattle_no_intro TRAINER_CHANGU_TOWER_ARCHIE, ChanguAirport_Tower_Text_ArchieDefeat
# 19 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Archie_Text_3
# 20 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Archie_Text_4
# 21 "data/maps/ChanguAirport_Tower/scripts.pory"
	msgbox ChanguAirport_Tower_EventScript_Archie_Text_5
# 22 "data/maps/ChanguAirport_Tower/scripts.pory"
	closemessage
# 23 "data/maps/ChanguAirport_Tower/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 24 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_ARCHIE
# 25 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_1
# 26 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_2
# 27 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_3
# 28 "data/maps/ChanguAirport_Tower/scripts.pory"
	removeobject LOCALID_CHANGU_TOWER_9F_GRUNT_4
# 30 "data/maps/ChanguAirport_Tower/scripts.pory"
	setflag FLAG_CHANGU_TOWER_ARCHIE_DEFEATED
# 31 "data/maps/ChanguAirport_Tower/scripts.pory"
	delay 30
# 32 "data/maps/ChanguAirport_Tower/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 33 "data/maps/ChanguAirport_Tower/scripts.pory"
	release
	end


ChanguAirport_Tower_EventScript_Archie_Text_0:
# 10 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "ARCHIE: Another plane every ninety\n"
	.string "seconds. Another thousand people\l"
	.string "pouring into Tosa, every one of them\l"
	.string "taking something from it.$"

ChanguAirport_Tower_EventScript_Archie_Text_1:
# 16 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "ARCHIE: So you're the kid Shelly keeps\n"
	.string "going on about. You've walked right into\l"
	.string "the middle of Team Torrent's business.$"

ChanguAirport_Tower_EventScript_Archie_Text_2:
# 17 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "ARCHIE: This land belonged to the\n"
	.string "Pokémon long before anyone poured\l"
	.string "concrete over it. I'm only giving it\l"
	.string "back!$"

ChanguAirport_Tower_EventScript_Archie_Text_3:
# 19 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "ARCHIE: Bwahaha! You've got guts, I'll\n"
	.string "give you that.$"

ChanguAirport_Tower_EventScript_Archie_Text_4:
# 20 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "ARCHIE: Enjoy the view from up here\n"
	.string "while it lasts, {PLAYER}. This tower\l"
	.string "was never the prize.$"

ChanguAirport_Tower_EventScript_Archie_Text_5:
# 21 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "ARCHIE: You'll be seeing me again.\n"
	.string "Sooner than you think.$"

ChanguAirport_Tower_Text_ArchieDefeat::
# 37 "data/maps/ChanguAirport_Tower/scripts.pory"
	.string "Heh. Not bad, kid. Not bad at all.$"
