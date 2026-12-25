EightIsland_FossilLab_MapScripts::
	.byte 0


EightIsland_FossilLab_EventScript_Director::
# 5 "data/maps/EightIsland_FossilLab/scripts.pory"
	lock
# 6 "data/maps/EightIsland_FossilLab/scripts.pory"
	faceplayer
# 7 "data/maps/EightIsland_FossilLab/scripts.pory"
	goto_if_unset FLAG_EIGHT_LAB_GIFT, EightIsland_FossilLab_EventScript_Director_2
# 15 "data/maps/EightIsland_FossilLab/scripts.pory"
	goto EightIsland_FossilLab_EventScript_Revive
	return

EightIsland_FossilLab_EventScript_Director_2:
# 8 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Director_Text_0
# 9 "data/maps/EightIsland_FossilLab/scripts.pory"
	giveitem ITEM_FOSSILIZED_BIRD
# 10 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Director_Text_1
# 11 "data/maps/EightIsland_FossilLab/scripts.pory"
	setflag FLAG_EIGHT_LAB_GIFT
# 12 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end


EightIsland_FossilLab_EventScript_Revive::
# 19 "data/maps/EightIsland_FossilLab/scripts.pory"
	setvar VAR_0x8004, EIGHT_LIST_FOSSILS
# 20 "data/maps/EightIsland_FossilLab/scripts.pory"
	callnative EightIsland_PushHeld
# 21 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq EightIsland_FossilLab_EventScript_Revive_2
# 26 "data/maps/EightIsland_FossilLab/scripts.pory"
	message EightIsland_FossilLab_EventScript_Revive_Text_1
# 27 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitmessage
# 28 "data/maps/EightIsland_FossilLab/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 29 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq EightIsland_FossilLab_EventScript_Revive_5
# 34 "data/maps/EightIsland_FossilLab/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 35 "data/maps/EightIsland_FossilLab/scripts.pory"
	callnative EightIsland_FossilSpecies
# 36 "data/maps/EightIsland_FossilLab/scripts.pory"
	bufferitemname STR_VAR_1, VAR_0x8008
# 37 "data/maps/EightIsland_FossilLab/scripts.pory"
	bufferspeciesname STR_VAR_2, VAR_0x8009
# 38 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Revive_Text_3
# 39 "data/maps/EightIsland_FossilLab/scripts.pory"
	closemessage
# 40 "data/maps/EightIsland_FossilLab/scripts.pory"
	playse SE_M_CHARGE
# 41 "data/maps/EightIsland_FossilLab/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 42 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitse
# 43 "data/maps/EightIsland_FossilLab/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 44 "data/maps/EightIsland_FossilLab/scripts.pory"
	givemon VAR_0x8009, 60
# 45 "data/maps/EightIsland_FossilLab/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 46 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_0x8005, MON_CANT_GIVE
	goto_if_eq EightIsland_FossilLab_EventScript_Revive_8
# 51 "data/maps/EightIsland_FossilLab/scripts.pory"
	removeitem VAR_0x8008
# 52 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Revive_Text_5
# 53 "data/maps/EightIsland_FossilLab/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 54 "data/maps/EightIsland_FossilLab/scripts.pory"
	message EightIsland_FossilLab_EventScript_Revive_Text_6
# 55 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitmessage
# 56 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitfanfare
# 57 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_0x8005, MON_GIVEN_TO_PC
	goto_if_eq EightIsland_FossilLab_EventScript_Revive_11
EightIsland_FossilLab_EventScript_Revive_10:
# 60 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	return

EightIsland_FossilLab_EventScript_Revive_2:
# 22 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Revive_Text_0
# 23 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Revive_5:
# 30 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Revive_Text_2
# 31 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Revive_8:
# 47 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Revive_Text_4
# 48 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Revive_11:
# 58 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Revive_Text_7
	goto EightIsland_FossilLab_EventScript_Revive_10


EightIsland_FossilLab_EventScript_Restorer::
# 65 "data/maps/EightIsland_FossilLab/scripts.pory"
	lock
# 66 "data/maps/EightIsland_FossilLab/scripts.pory"
	faceplayer
# 67 "data/maps/EightIsland_FossilLab/scripts.pory"
	goto_if_unset FLAG_EIGHT_RESTORER_MET, EightIsland_FossilLab_EventScript_Restorer_2
EightIsland_FossilLab_EventScript_Restorer_1:
# 71 "data/maps/EightIsland_FossilLab/scripts.pory"
	callnative EightIsland_HalvesHeld
# 72 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq EightIsland_FossilLab_EventScript_Restorer_5
# 77 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq EightIsland_FossilLab_EventScript_Restorer_8
# 82 "data/maps/EightIsland_FossilLab/scripts.pory"
	message EightIsland_FossilLab_EventScript_Restorer_Text_3
# 83 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitmessage
# 84 "data/maps/EightIsland_FossilLab/scripts.pory"
	setvar VAR_0x8004, EIGHT_LIST_TOPS
# 85 "data/maps/EightIsland_FossilLab/scripts.pory"
	callnative EightIsland_PushHeld
# 86 "data/maps/EightIsland_FossilLab/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 87 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq EightIsland_FossilLab_EventScript_Restorer_11
# 91 "data/maps/EightIsland_FossilLab/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 92 "data/maps/EightIsland_FossilLab/scripts.pory"
	message EightIsland_FossilLab_EventScript_Restorer_Text_4
# 93 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitmessage
# 94 "data/maps/EightIsland_FossilLab/scripts.pory"
	setvar VAR_0x8004, EIGHT_LIST_BOTTOMS
# 95 "data/maps/EightIsland_FossilLab/scripts.pory"
	callnative EightIsland_PushHeld
# 96 "data/maps/EightIsland_FossilLab/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 97 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq EightIsland_FossilLab_EventScript_Restorer_14
# 101 "data/maps/EightIsland_FossilLab/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 102 "data/maps/EightIsland_FossilLab/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8006
# 103 "data/maps/EightIsland_FossilLab/scripts.pory"
	callnative EightIsland_JoinHalves
# 104 "data/maps/EightIsland_FossilLab/scripts.pory"
	bufferspeciesname STR_VAR_2, VAR_0x800A
# 105 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Restorer_Text_5
# 106 "data/maps/EightIsland_FossilLab/scripts.pory"
	closemessage
# 107 "data/maps/EightIsland_FossilLab/scripts.pory"
	playse SE_M_CHARGE
# 108 "data/maps/EightIsland_FossilLab/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 109 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitse
# 110 "data/maps/EightIsland_FossilLab/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 111 "data/maps/EightIsland_FossilLab/scripts.pory"
	givemon VAR_0x800A, 60
# 112 "data/maps/EightIsland_FossilLab/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 113 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_0x8005, MON_CANT_GIVE
	goto_if_eq EightIsland_FossilLab_EventScript_Restorer_17
# 118 "data/maps/EightIsland_FossilLab/scripts.pory"
	removeitem VAR_0x8008
# 119 "data/maps/EightIsland_FossilLab/scripts.pory"
	removeitem VAR_0x8009
# 120 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Restorer_Text_7
# 121 "data/maps/EightIsland_FossilLab/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 122 "data/maps/EightIsland_FossilLab/scripts.pory"
	message EightIsland_FossilLab_EventScript_Revive_Text_6
# 123 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitmessage
# 124 "data/maps/EightIsland_FossilLab/scripts.pory"
	waitfanfare
# 125 "data/maps/EightIsland_FossilLab/scripts.pory"
	compare VAR_0x8005, MON_GIVEN_TO_PC
	goto_if_eq EightIsland_FossilLab_EventScript_Restorer_20
EightIsland_FossilLab_EventScript_Restorer_19:
# 128 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	return

EightIsland_FossilLab_EventScript_Restorer_2:
# 68 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Restorer_Text_0
# 69 "data/maps/EightIsland_FossilLab/scripts.pory"
	setflag FLAG_EIGHT_RESTORER_MET
	goto EightIsland_FossilLab_EventScript_Restorer_1

EightIsland_FossilLab_EventScript_Restorer_5:
# 73 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Restorer_Text_1
# 74 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Restorer_8:
# 78 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Restorer_Text_2
# 79 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Restorer_11:
# 88 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Restorer_14:
# 98 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Restorer_17:
# 114 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Restorer_Text_6
# 115 "data/maps/EightIsland_FossilLab/scripts.pory"
	release
	end

EightIsland_FossilLab_EventScript_Restorer_20:
# 126 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Revive_Text_7
	goto EightIsland_FossilLab_EventScript_Restorer_19


EightIsland_FossilLab_EventScript_Aide::
# 132 "data/maps/EightIsland_FossilLab/scripts.pory"
	goto_if_set FLAG_RUINS_ENTERED, EightIsland_FossilLab_EventScript_Aide_2
# 136 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Aide_Text_1, MSGBOX_NPC
	return

EightIsland_FossilLab_EventScript_Aide_2:
# 133 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Aide_Text_0, MSGBOX_NPC
	end


EightIsland_FossilLab_EventScript_Visitor::
# 140 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Visitor_Text_0, MSGBOX_NPC
	return


EightIsland_FossilLab_EventScript_Machine::
# 144 "data/maps/EightIsland_FossilLab/scripts.pory"
	msgbox EightIsland_FossilLab_EventScript_Machine_Text_0, MSGBOX_SIGN
	return


EightIsland_FossilLab_EventScript_Director_Text_0:
# 8 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "Welcome to the Pokémon Fossil Lab! We\n"
	.string "wake up Pokémon that have been asleep\l"
	.string "in stone for a very, very long time.\p"
	.string "Silph Co. in Ube City sent us their\n"
	.string "machine. It works better by the sea.\l"
	.string "Bring me any fossil and I'll do the rest.\p"
	.string "And since you came all this way, take\n"
	.string "this. It washed up on the beach.$"

EightIsland_FossilLab_EventScript_Director_Text_1:
# 10 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "It's only the top half of something. We\n"
	.string "can't wake half a Pokémon, but maybe\l"
	.string "you'll find the rest.$"

EightIsland_FossilLab_EventScript_Revive_Text_0:
# 22 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "No fossils today? I hear the ruins\n"
	.string "under the sea are full of old things.$"

EightIsland_FossilLab_EventScript_Revive_Text_1:
# 26 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "Have you brought a fossil?$"

EightIsland_FossilLab_EventScript_Revive_Text_2:
# 30 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "Another time, then. They've waited this\n"
	.string "long.$"

EightIsland_FossilLab_EventScript_Revive_Text_3:
# 38 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "Oh, the {STR_VAR_1}! Leave it with\n"
	.string "me.$"

EightIsland_FossilLab_EventScript_Revive_Text_4:
# 47 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "It's awake, but you've nowhere to put\n"
	.string "it. Make some room, and I'll keep it warm\l"
	.string "for you.$"

EightIsland_FossilLab_EventScript_Revive_Text_5:
# 52 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "…There! Take good care of it. It hasn't\n"
	.string "seen the sun in a long time.$"

EightIsland_FossilLab_EventScript_Revive_Text_6:
# 54 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "{PLAYER} received {STR_VAR_2}!$"

EightIsland_FossilLab_EventScript_Revive_Text_7:
# 58 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "Your party's full, so it's gone to your\n"
	.string "PC.$"

EightIsland_FossilLab_EventScript_Restorer_Text_0:
# 68 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "I put fossils back together. Some come\n"
	.string "in halves, a top and a bottom, and they\l"
	.string "don't always match.\p"
	.string "Bring me a top and a bottom and I'll join\n"
	.string "them. What comes out is a surprise\l"
	.string "every time.$"

EightIsland_FossilLab_EventScript_Restorer_Text_1:
# 73 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "No halves today? The sea floor here is\n"
	.string "full of them, if you dig.$"

EightIsland_FossilLab_EventScript_Restorer_Text_2:
# 78 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "I need a top half and a bottom half.\n"
	.string "You've only got one kind.$"

EightIsland_FossilLab_EventScript_Restorer_Text_3:
# 82 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "Which top half?$"

EightIsland_FossilLab_EventScript_Restorer_Text_4:
# 92 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "And which bottom half?$"

EightIsland_FossilLab_EventScript_Restorer_Text_5:
# 105 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "{STR_VAR_1} on top, {STR_VAR_3}\n"
	.string "on the bottom. Here goes!$"

EightIsland_FossilLab_EventScript_Restorer_Text_6:
# 114 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "It's together, but you've nowhere to\n"
	.string "put it. Make some room and come back.$"

EightIsland_FossilLab_EventScript_Restorer_Text_7:
# 120 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "…It's alive! It's a bit odd, but it's\n"
	.string "alive!$"

EightIsland_FossilLab_EventScript_Aide_Text_0:
# 133 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "You've been down to the ruins? The\n"
	.string "Director says the people there kept\l"
	.string "Pokémon we only know from fossils.$"

EightIsland_FossilLab_EventScript_Aide_Text_1:
# 136 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "Welcome! The Lab's open to everyone.\n"
	.string "The Director's in the back.$"

EightIsland_FossilLab_EventScript_Visitor_Text_0:
# 140 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "I came all the way from Four Island to\n"
	.string "see a Kabutops in person. It looked at\l"
	.string "me! I think it liked me.$"

EightIsland_FossilLab_EventScript_Machine_Text_0:
# 144 "data/maps/EightIsland_FossilLab/scripts.pory"
	.string "A big machine. A fossil turns slowly on\n"
	.string "its screen.$"
