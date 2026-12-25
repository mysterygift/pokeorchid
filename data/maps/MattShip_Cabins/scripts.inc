MattShip_Cabins_MapScripts::
	.byte 0


MattShip_Cabins_EventScript_Bunk::
# 8 "data/maps/MattShip_Cabins/scripts.pory"
	lockall
# 9 "data/maps/MattShip_Cabins/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_KEY_CARD, MattShip_Cabins_EventScript_Bunk_2
# 14 "data/maps/MattShip_Cabins/scripts.pory"
	msgbox MattShip_Cabins_EventScript_Bunk_Text_1, MSGBOX_DEFAULT
# 15 "data/maps/MattShip_Cabins/scripts.pory"
	setflag FLAG_MATT_SHIP_KEY_CARD
# 16 "data/maps/MattShip_Cabins/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 17 "data/maps/MattShip_Cabins/scripts.pory"
	msgbox MattShip_Cabins_EventScript_Bunk_Text_2, MSGBOX_DEFAULT
# 18 "data/maps/MattShip_Cabins/scripts.pory"
	waitfanfare
# 19 "data/maps/MattShip_Cabins/scripts.pory"
	releaseall
	return

MattShip_Cabins_EventScript_Bunk_2:
# 10 "data/maps/MattShip_Cabins/scripts.pory"
	msgbox MattShip_Cabins_EventScript_Bunk_Text_0, MSGBOX_DEFAULT
# 11 "data/maps/MattShip_Cabins/scripts.pory"
	releaseall
	end


MattShip_Cabins_EventScript_Chart::
# 23 "data/maps/MattShip_Cabins/scripts.pory"
	msgbox MattShip_Cabins_EventScript_Chart_Text_0, MSGBOX_SIGN
	return


MattShip_Cabins_EventScript_Packer::
# 27 "data/maps/MattShip_Cabins/scripts.pory"
	msgbox MattShip_Cabins_EventScript_Packer_Text_0, MSGBOX_NPC
	return


MattShip_Cabins_EventScript_Grunt::
# 31 "data/maps/MattShip_Cabins/scripts.pory"
	msgbox MattShip_Cabins_EventScript_Grunt_Text_0, MSGBOX_NPC
	return


MattShip_Cabins_EventScript_Bunk_Text_0:
# 10 "data/maps/MattShip_Cabins/scripts.pory"
	.string "Nobody has made the bunk.$"

MattShip_Cabins_EventScript_Bunk_Text_1:
# 14 "data/maps/MattShip_Cabins/scripts.pory"
	.string "There's a key card on the bunk. It has\n"
	.string "the first mate's name on it.$"

MattShip_Cabins_EventScript_Bunk_Text_2:
# 17 "data/maps/MattShip_Cabins/scripts.pory"
	.string "{PLAYER} took the first mate's key\n"
	.string "card.$"

MattShip_Cabins_EventScript_Chart_Text_0:
# 23 "data/maps/MattShip_Cabins/scripts.pory"
	.string "It's a chart of a coast that isn't\n"
	.string "Tosa's.\p"
	.string "Five places on it are ringed in red.$"

MattShip_Cabins_EventScript_Packer_Text_0:
# 27 "data/maps/MattShip_Cabins/scripts.pory"
	.string "I've only got one bag. I'll have to leave\n"
	.string "my good boots behind.$"

MattShip_Cabins_EventScript_Grunt_Text_0:
# 31 "data/maps/MattShip_Cabins/scripts.pory"
	.string "This is the first mate's cabin.\p"
	.string "He's up on the bridge with Matt, so don't\n"
	.string "touch anything.$"
