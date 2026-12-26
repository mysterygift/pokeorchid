SnowboundLodge_MapScripts::
# 4 "data/maps/SnowboundLodge/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SnowboundLodge_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SnowboundLodge_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/SnowboundLodge/scripts.pory"
	goto_if_unset FLAG_UBE_SILPH_IMPOSTOR_FLED, SnowboundLodge_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 5 "data/maps/SnowboundLodge/scripts.pory"
	goto_if_set FLAG_LODGE_PRESIDENT_FREED, SnowboundLodge_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 8 "data/maps/SnowboundLodge/scripts.pory"
	checktrainerflag TRAINER_SILPH_IMPOSTOR_LODGE
	goto_if 1, SnowboundLodge_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	return

SnowboundLodge_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/SnowboundLodge/scripts.pory"
	setflag FLAG_TEMP_1
# 7 "data/maps/SnowboundLodge/scripts.pory"
	setflag FLAG_TEMP_2
	return

SnowboundLodge_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 9 "data/maps/SnowboundLodge/scripts.pory"
	setflag FLAG_TEMP_1
	return


SnowboundLodge_EventScript_Keeper::
# 16 "data/maps/SnowboundLodge/scripts.pory"
	lock
# 17 "data/maps/SnowboundLodge/scripts.pory"
	faceplayer
# 18 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Keeper_Text_0
# 19 "data/maps/SnowboundLodge/scripts.pory"
	closemessage
# 20 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 21 "data/maps/SnowboundLodge/scripts.pory"
	playfanfare MUS_HEAL
# 22 "data/maps/SnowboundLodge/scripts.pory"
	waitfanfare
# 23 "data/maps/SnowboundLodge/scripts.pory"
	special HealPlayerParty
# 24 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 25 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Keeper_Text_1
# 26 "data/maps/SnowboundLodge/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_IMPOSTOR_FLED, SnowboundLodge_EventScript_Keeper_3
SnowboundLodge_EventScript_Keeper_1:
# 29 "data/maps/SnowboundLodge/scripts.pory"
	release
	return

SnowboundLodge_EventScript_Keeper_2:
# 27 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Keeper_Text_2
	goto SnowboundLodge_EventScript_Keeper_1

SnowboundLodge_EventScript_Keeper_3:
# 26 "data/maps/SnowboundLodge/scripts.pory"
	goto_if_unset FLAG_LODGE_PRESIDENT_FREED, SnowboundLodge_EventScript_Keeper_2
	goto SnowboundLodge_EventScript_Keeper_1


SnowboundLodge_EventScript_Guest1::
# 33 "data/maps/SnowboundLodge/scripts.pory"
	lock
# 34 "data/maps/SnowboundLodge/scripts.pory"
	faceplayer
# 35 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Guest1_Text_0
# 36 "data/maps/SnowboundLodge/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGICE, SnowboundLodge_EventScript_Guest1_2
SnowboundLodge_EventScript_Guest1_1:
# 39 "data/maps/SnowboundLodge/scripts.pory"
	release
	return

SnowboundLodge_EventScript_Guest1_2:
# 37 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Guest1_Text_1
	goto SnowboundLodge_EventScript_Guest1_1


SnowboundLodge_EventScript_Guest2::
# 43 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Guest2_Text_0, MSGBOX_NPC
	return


SnowboundLodge_EventScript_Stove::
# 47 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Stove_Text_0, MSGBOX_SIGN
	return


SnowboundLodge_EventScript_Impostor::
# 51 "data/maps/SnowboundLodge/scripts.pory"
	lock
# 52 "data/maps/SnowboundLodge/scripts.pory"
	faceplayer
# 53 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Impostor_Text_0
# 54 "data/maps/SnowboundLodge/scripts.pory"
	trainerbattle_no_intro TRAINER_SILPH_IMPOSTOR_LODGE, SnowboundLodge_Text_ImpostorDefeat
# 55 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Impostor_Text_1
# 56 "data/maps/SnowboundLodge/scripts.pory"
	closemessage
# 57 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 58 "data/maps/SnowboundLodge/scripts.pory"
	playse SE_EXIT
# 59 "data/maps/SnowboundLodge/scripts.pory"
	removeobject LOCALID_LODGE_IMPOSTOR
# 60 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 61 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Impostor_Text_2
# 62 "data/maps/SnowboundLodge/scripts.pory"
	call SnowboundLodge_EventScript_Pass
# 63 "data/maps/SnowboundLodge/scripts.pory"
	release
	return


SnowboundLodge_EventScript_Pass::
# 68 "data/maps/SnowboundLodge/scripts.pory"
	goto_if_unset FLAG_TIKSI_TORRENT_PASS, SnowboundLodge_EventScript_Pass_1
	return

SnowboundLodge_EventScript_Pass_1:
# 69 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_Pass_Text_0
# 70 "data/maps/SnowboundLodge/scripts.pory"
	setflag FLAG_TIKSI_TORRENT_PASS
	return


SnowboundLodge_EventScript_President::
# 79 "data/maps/SnowboundLodge/scripts.pory"
	lock
# 80 "data/maps/SnowboundLodge/scripts.pory"
	faceplayer
# 81 "data/maps/SnowboundLodge/scripts.pory"
	checktrainerflag TRAINER_SILPH_IMPOSTOR_LODGE
	goto_if 0, SnowboundLodge_EventScript_President_2
# 86 "data/maps/SnowboundLodge/scripts.pory"
	call SnowboundLodge_EventScript_Pass
# 87 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_President_Text_1
# 88 "data/maps/SnowboundLodge/scripts.pory"
	closemessage
# 89 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 90 "data/maps/SnowboundLodge/scripts.pory"
	playse SE_EXIT
# 91 "data/maps/SnowboundLodge/scripts.pory"
	removeobject LOCALID_LODGE_PRESIDENT
# 92 "data/maps/SnowboundLodge/scripts.pory"
	setflag FLAG_LODGE_PRESIDENT_FREED
# 93 "data/maps/SnowboundLodge/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 94 "data/maps/SnowboundLodge/scripts.pory"
	release
	return

SnowboundLodge_EventScript_President_2:
# 82 "data/maps/SnowboundLodge/scripts.pory"
	msgbox SnowboundLodge_EventScript_President_Text_0
# 83 "data/maps/SnowboundLodge/scripts.pory"
	release
	end


SnowboundLodge_EventScript_Keeper_Text_0:
# 18 "data/maps/SnowboundLodge/scripts.pory"
	.string "In, in, and shut the door! There. You're\n"
	.string "blue, Outsider. So are your Pokémon.\p"
	.string "Sit by the stove. We don't charge for it.\n"
	.string "Out here it wouldn't be right.$"

SnowboundLodge_EventScript_Keeper_Text_1:
# 25 "data/maps/SnowboundLodge/scripts.pory"
	.string "That's better. You've some colour in\n"
	.string "you.\p"
	.string "The cave's at the far end. Up the steps,\n"
	.string "along the top and down again. Signe's on\l"
	.string "the door, and Signe doesn't move for\l"
	.string "anybody.$"

SnowboundLodge_EventScript_Keeper_Text_2:
# 27 "data/maps/SnowboundLodge/scripts.pory"
	.string "The gentleman's brother turned up this\n"
	.string "morning, in a suit and no coat. In this\l"
	.string "weather! Twins, they must be. I can't\l"
	.string "tell them apart.$"

SnowboundLodge_EventScript_Guest1_Text_0:
# 35 "data/maps/SnowboundLodge/scripts.pory"
	.string "We had a crowd in here three nights ago.\n"
	.string "Seven of them, in those big blue coats.\l"
	.string "They didn't give a name and they didn't\l"
	.string "take the coats off.\p"
	.string "They asked how old the cave was. Nobody\n"
	.string "asks that! They ask if it's far.$"

SnowboundLodge_EventScript_Guest1_Text_1:
# 37 "data/maps/SnowboundLodge/scripts.pory"
	.string "I saw one of them drop a list. Five\n"
	.string "names on it, and four were crossed out.$"

SnowboundLodge_EventScript_Guest2_Text_0:
# 43 "data/maps/SnowboundLodge/scripts.pory"
	.string "I only came in to warm my hands. That\n"
	.string "was in March.\p"
	.string "Two things about deep snow, Outsider.\n"
	.string "You can't run in it, and you can't see\l"
	.string "what's living under it.$"

SnowboundLodge_EventScript_Stove_Text_0:
# 47 "data/maps/SnowboundLodge/scripts.pory"
	.string "The stove is roaring. Your face hurts,\n"
	.string "in a good way.$"

SnowboundLodge_EventScript_Impostor_Text_0:
# 53 "data/maps/SnowboundLodge/scripts.pory"
	.string "You! How did you get up here? It's\n"
	.string "snowed in!\p"
	.string "This is a private holiday. Mine. I'm the\n"
	.string "President of Silph. Ask anyone. Ask him!$"

SnowboundLodge_EventScript_Impostor_Text_1:
# 55 "data/maps/SnowboundLodge/scripts.pory"
	.string "Matt can find somebody else to wear the\n"
	.string "tie. It itches.$"

SnowboundLodge_EventScript_Impostor_Text_2:
# 61 "data/maps/SnowboundLodge/scripts.pory"
	.string "He ran out into the snow, still in the\n"
	.string "suit.$"

SnowboundLodge_EventScript_Pass_Text_0:
# 69 "data/maps/SnowboundLodge/scripts.pory"
	.string "Something fell out of his pocket on the\n"
	.string "way. A card on a cord.\p"
	.string "Team Torrent's mark is on the front, and\n"
	.string "on the back: “Let this one up. M.”\p"
	.string "{PLAYER} picked up the Torrent pass.$"

SnowboundLodge_EventScript_President_Text_0:
# 82 "data/maps/SnowboundLodge/scripts.pory"
	.string "Don't listen to him. I'm Harlan, the\n"
	.string "President of Silph. The real one. He's\l"
	.string "been wearing my suit since March.\p"
	.string "The keeper thinks we're brothers. I've\n"
	.string "stopped trying to explain.$"

SnowboundLodge_EventScript_President_Text_1:
# 87 "data/maps/SnowboundLodge/scripts.pory"
	.string "Thank you, Outsider. They took me off\n"
	.string "the boat in March, and I've been kept\l"
	.string "here ever since.\p"
	.string "They needed my name on the orders.\n"
	.string "Years ago Silph built a signal set for\l"
	.string "the mines. It sends a call through solid\l"
	.string "rock, so the diggers can talk through a\l"
	.string "mountain.\p"
	.string "Team Torrent wanted one, with the cable\n"
	.string "to run it. They made me sign for it, and\l"
	.string "sent him to Ube in my suit to see it\l"
	.string "delivered.\p"
	.string "I can't think what anybody wants with a\n"
	.string "signal through rock on top of Mt. Drake.\l"
	.string "I don't like it.\p"
	.string "That pass will get you up the mountain,\n"
	.string "I should think. They showed it to me\l"
	.string "often enough.\p"
	.string "I'm going home. Come up to the top floor\n"
	.string "when you're in Ube. I'll make the tea\l"
	.string "properly.$"

SnowboundLodge_Text_ImpostorDefeat::
# 74 "data/maps/SnowboundLodge/scripts.pory"
	.string "Fine! Have him back! All he talks about\n"
	.string "is Porygon.$"
