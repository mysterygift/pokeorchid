SnowboundLodge_MapScripts::
	.byte 0


SnowboundLodge_EventScript_Keeper::
# 5 "data/maps/SnowboundLodge/scripts.pory"
	lock
# 6 "data/maps/SnowboundLodge/scripts.pory"
	faceplayer
# 7 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Keeper_Text_0
# 8 "data/maps/SnowboundLodge/scripts.pory"
	closemessage
# 9 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 10 "data/maps/SnowboundLodge/scripts.pory"
	playfanfare MUS_HEAL
# 11 "data/maps/SnowboundLodge/scripts.pory"
	waitfanfare
# 12 "data/maps/SnowboundLodge/scripts.pory"
	special HealPlayerParty
# 13 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 14 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Keeper_Text_1
# 15 "data/maps/SnowboundLodge/scripts.pory"
	release
	return


SnowboundLodge_EventScript_Guest1::
# 19 "data/maps/SnowboundLodge/scripts.pory"
	lock
# 20 "data/maps/SnowboundLodge/scripts.pory"
	faceplayer
# 21 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Guest1_Text_0
# 22 "data/maps/SnowboundLodge/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGICE, SnowboundLodge_EventScript_Guest1_2
SnowboundLodge_EventScript_Guest1_1:
# 25 "data/maps/SnowboundLodge/scripts.pory"
	release
	return

SnowboundLodge_EventScript_Guest1_2:
# 23 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Guest1_Text_1
	goto SnowboundLodge_EventScript_Guest1_1


SnowboundLodge_EventScript_Guest2::
# 29 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Guest2_Text_0, MSGBOX_NPC
	return


SnowboundLodge_EventScript_Stove::
# 33 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Stove_Text_0, MSGBOX_SIGN
	return


SnowboundLodge_EventScript_Keeper_Text_0:
# 7 "data/maps/SnowboundLodge/scripts.pory"
	.string "In, in, and shut the door! There. You're\n"
	.string "blue, Outsider. So are your Pokémon.\p"
	.string "Sit by the stove. We don't charge for it.\n"
	.string "Out here it wouldn't be right.$"

SnowboundLodge_EventScript_Keeper_Text_1:
# 14 "data/maps/SnowboundLodge/scripts.pory"
	.string "That's better. You've some colour in\n"
	.string "you.\p"
	.string "The cave's at the far end. Up the steps,\n"
	.string "along the top and down again. Signe's on\l"
	.string "the door, and Signe doesn't move for\l"
	.string "anybody.$"

SnowboundLodge_EventScript_Guest1_Text_0:
# 21 "data/maps/SnowboundLodge/scripts.pory"
	.string "We had a crowd in here three nights ago.\n"
	.string "Seven of them, in those big blue coats.\l"
	.string "They didn't give a name and they didn't\l"
	.string "take the coats off.\p"
	.string "They asked how old the cave was. Nobody\n"
	.string "asks that! They ask if it's far.$"

SnowboundLodge_EventScript_Guest1_Text_1:
# 23 "data/maps/SnowboundLodge/scripts.pory"
	.string "I saw one of them drop a list. Five\n"
	.string "names on it, and four were crossed out.$"

SnowboundLodge_EventScript_Guest2_Text_0:
# 29 "data/maps/SnowboundLodge/scripts.pory"
	.string "I only came in to warm my hands. That\n"
	.string "was in March.\p"
	.string "Two things about deep snow, Outsider.\n"
	.string "You can't run in it, and you can't see\l"
	.string "what's living under it.$"

SnowboundLodge_EventScript_Stove_Text_0:
# 33 "data/maps/SnowboundLodge/scripts.pory"
	.string "The stove is roaring. Your face hurts,\n"
	.string "in a good way.$"
