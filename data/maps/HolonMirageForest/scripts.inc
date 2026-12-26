HolonMirageForest_MapScripts::
# 3 "data/maps/HolonMirageForest/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, HolonMirageForest_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/HolonMirageForest/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, HolonMirageForest_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

HolonMirageForest_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/HolonMirageForest/scripts.pory"
	callnative HolonForest_SetWeather
	return

HolonMirageForest_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/HolonMirageForest/scripts.pory"
	callnative HolonForest_LayWeather
	return


HolonMirageForest_EventScript_Sailor::
# 12 "data/maps/HolonMirageForest/scripts.pory"
	lock
# 13 "data/maps/HolonMirageForest/scripts.pory"
	faceplayer
# 15 "data/maps/HolonMirageForest/scripts.pory"
	call Holon_SailorReturnPlaceholder
# 16 "data/maps/HolonMirageForest/scripts.pory"
	release
	return


Holon_SailorReturnPlaceholder::
# 20 "data/maps/HolonMirageForest/scripts.pory"
	msgbox Holon_SailorReturnPlaceholder_Text_0, MSGBOX_DEFAULT
	return


HolonMirageForest_EventScript_Lass::
# 24 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonMirageForest_EventScript_Lass_Text_0, MSGBOX_NPC
	return


HolonMirageForest_EventScript_Sign::
# 28 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonMirageForest_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


HolonForest_EventScript_Adventurer::
# 33 "data/maps/HolonMirageForest/scripts.pory"
	lock
# 34 "data/maps/HolonMirageForest/scripts.pory"
	faceplayer
# 35 "data/maps/HolonMirageForest/scripts.pory"
	goto_if_unset FLAG_TEMP_1, HolonForest_EventScript_Adventurer_2
# 38 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_1, MSGBOX_YESNO
HolonForest_EventScript_Adventurer_1:
# 40 "data/maps/HolonMirageForest/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq HolonForest_EventScript_Adventurer_6
# 45 "data/maps/HolonMirageForest/scripts.pory"
	setflag FLAG_TEMP_1
# 46 "data/maps/HolonMirageForest/scripts.pory"
	message HolonForest_EventScript_Adventurer_Text_3
# 47 "data/maps/HolonMirageForest/scripts.pory"
	waitmessage
# 48 "data/maps/HolonMirageForest/scripts.pory"
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, HolonForest_EventScript_Adventurer_Text_4, HolonForest_EventScript_Adventurer_Text_5, HolonForest_EventScript_Adventurer_Text_6, HolonForest_EventScript_Adventurer_Text_7, HolonForest_EventScript_Adventurer_Text_8
# 49 "data/maps/HolonMirageForest/scripts.pory"
	compare VAR_RESULT, 3
	goto_if_gt HolonForest_EventScript_Adventurer_9
# 54 "data/maps/HolonMirageForest/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 55 "data/maps/HolonMirageForest/scripts.pory"
	closemessage
# 56 "data/maps/HolonMirageForest/scripts.pory"
	playmoncry SPECIES_CASTFORM, CRY_MODE_NORMAL
# 57 "data/maps/HolonMirageForest/scripts.pory"
	waitmoncry
# 58 "data/maps/HolonMirageForest/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 59 "data/maps/HolonMirageForest/scripts.pory"
	callnative HolonForest_ChangeWeather
# 60 "data/maps/HolonMirageForest/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 61 "data/maps/HolonMirageForest/scripts.pory"
	switch VAR_HOLON_FOREST_WEATHER
# 62 "data/maps/HolonMirageForest/scripts.pory"
	case 0, HolonForest_EventScript_Adventurer_13
# 63 "data/maps/HolonMirageForest/scripts.pory"
	case 1, HolonForest_EventScript_Adventurer_14
# 64 "data/maps/HolonMirageForest/scripts.pory"
	case 2, HolonForest_EventScript_Adventurer_15
# 65 "data/maps/HolonMirageForest/scripts.pory"
	case 3, HolonForest_EventScript_Adventurer_16
HolonForest_EventScript_Adventurer_11:
# 67 "data/maps/HolonMirageForest/scripts.pory"
	release
	return

HolonForest_EventScript_Adventurer_2:
# 36 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_0, MSGBOX_YESNO
	goto HolonForest_EventScript_Adventurer_1

HolonForest_EventScript_Adventurer_6:
# 41 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_2, MSGBOX_DEFAULT
# 42 "data/maps/HolonMirageForest/scripts.pory"
	release
	end

HolonForest_EventScript_Adventurer_9:
# 50 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_9, MSGBOX_DEFAULT
# 51 "data/maps/HolonMirageForest/scripts.pory"
	release
	end

HolonForest_EventScript_Adventurer_13:
# 62 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_10, MSGBOX_DEFAULT
	goto HolonForest_EventScript_Adventurer_11

HolonForest_EventScript_Adventurer_14:
# 63 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_11, MSGBOX_DEFAULT
	goto HolonForest_EventScript_Adventurer_11

HolonForest_EventScript_Adventurer_15:
# 64 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_12, MSGBOX_DEFAULT
	goto HolonForest_EventScript_Adventurer_11

HolonForest_EventScript_Adventurer_16:
# 65 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Adventurer_Text_13, MSGBOX_DEFAULT
	goto HolonForest_EventScript_Adventurer_11


HolonForest_EventScript_Castform::
# 71 "data/maps/HolonMirageForest/scripts.pory"
	lock
# 72 "data/maps/HolonMirageForest/scripts.pory"
	faceplayer
# 73 "data/maps/HolonMirageForest/scripts.pory"
	playmoncry SPECIES_CASTFORM, CRY_MODE_NORMAL
# 74 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Castform_Text_0, MSGBOX_DEFAULT
# 75 "data/maps/HolonMirageForest/scripts.pory"
	waitmoncry
# 76 "data/maps/HolonMirageForest/scripts.pory"
	release
	return


HolonForest_EventScript_Fisherman::
# 80 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_Fisherman_Text_0, MSGBOX_NPC
	return


HolonForest_EventScript_CamperNorth::
# 84 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_CamperNorth_Text_0, MSGBOX_NPC
	return


HolonForest_EventScript_CamperEast::
# 88 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_EventScript_CamperEast_Text_0, MSGBOX_NPC
	return


HolonForest_EventScript_Picnicker::
# 93 "data/maps/HolonMirageForest/scripts.pory"
	trainerbattle_single TRAINER_HOLON_WREN, HolonForest_Text_WrenIntro, HolonForest_Text_WrenDefeat
# 94 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_Text_WrenPost, MSGBOX_AUTOCLOSE
	return


HolonForest_EventScript_BlackBelt::
# 110 "data/maps/HolonMirageForest/scripts.pory"
	trainerbattle_single TRAINER_HOLON_TARO, HolonForest_Text_TaroIntro, HolonForest_Text_TaroDefeat
# 111 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_Text_TaroPost, MSGBOX_AUTOCLOSE
	return


HolonForest_EventScript_Hiker::
# 127 "data/maps/HolonMirageForest/scripts.pory"
	trainerbattle_single TRAINER_HOLON_ORIN, HolonForest_Text_OrinIntro, HolonForest_Text_OrinDefeat
# 128 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_Text_OrinPost, MSGBOX_AUTOCLOSE
	return


HolonForest_EventScript_BugCatcher::
# 144 "data/maps/HolonMirageForest/scripts.pory"
	trainerbattle_single TRAINER_HOLON_PIP, HolonForest_Text_PipIntro, HolonForest_Text_PipDefeat
# 145 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonForest_Text_PipPost, MSGBOX_AUTOCLOSE
	return


HolonMirageForest_EventScript_Researcher1::
# 161 "data/maps/HolonMirageForest/scripts.pory"
	trainerbattle_single TRAINER_HOLON_IDO, HolonMirageForest_Text_Researcher1Intro, HolonMirageForest_Text_Researcher1Defeat
# 162 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonMirageForest_Text_Researcher1Post, MSGBOX_AUTOCLOSE
	return


HolonMirageForest_EventScript_Researcher2::
# 178 "data/maps/HolonMirageForest/scripts.pory"
	trainerbattle_single TRAINER_HOLON_CHRISTOPHE, HolonMirageForest_Text_Researcher2Intro, HolonMirageForest_Text_Researcher2Defeat
# 180 "data/maps/HolonMirageForest/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonMirageForest_EventScript_Researcher2_3
HolonMirageForest_EventScript_Researcher2_1:
# 184 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonMirageForest_Text_Researcher2Post, MSGBOX_AUTOCLOSE
	return

HolonMirageForest_EventScript_Researcher2_2:
# 181 "data/maps/HolonMirageForest/scripts.pory"
	msgbox HolonMirageForest_Text_Researcher2Mew, MSGBOX_AUTOCLOSE
	end

HolonMirageForest_EventScript_Researcher2_3:
# 180 "data/maps/HolonMirageForest/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MEW, HolonMirageForest_EventScript_Researcher2_2
	goto HolonMirageForest_EventScript_Researcher2_1


Holon_SailorReturnPlaceholder_Text_0:
# 20 "data/maps/HolonMirageForest/scripts.pory"
	.string "Ahoy! Whenever you're ready to head\n"
	.string "home, just say the word.\p"
	.string "(Placeholder: the voyage return menu is\n"
	.string "added by the core voyage stream.)$"

HolonMirageForest_EventScript_Lass_Text_0:
# 24 "data/maps/HolonMirageForest/scripts.pory"
	.string "Folks call this the Mirage Forest. The\n"
	.string "trails twist so much they seem to move.\l"
	.string "Both of them come out at the gatehouse\l"
	.string "to Holon Village in the end.$"

HolonMirageForest_EventScript_Sign_Text_0:
# 28 "data/maps/HolonMirageForest/scripts.pory"
	.string "Mirage Forest\n"
	.string "Holon Village: follow either trail east.$"

HolonForest_EventScript_Adventurer_Text_0:
# 36 "data/maps/HolonMirageForest/scripts.pory"
	.string "I've walked this forest for years. It\n"
	.string "looks different in every weather, and\l"
	.string "so do its paths.\p"
	.string "My Castform can bring on any weather\n"
	.string "you like. Shall we change it?$"

HolonForest_EventScript_Adventurer_Text_1:
# 38 "data/maps/HolonMirageForest/scripts.pory"
	.string "Another change of weather?$"

HolonForest_EventScript_Adventurer_Text_2:
# 41 "data/maps/HolonMirageForest/scripts.pory"
	.string "The forest will keep.$"

HolonForest_EventScript_Adventurer_Text_3:
# 46 "data/maps/HolonMirageForest/scripts.pory"
	.string "Which weather?$"

HolonForest_EventScript_Adventurer_Text_4:
# 48 "data/maps/HolonMirageForest/scripts.pory"
	.string "Clear skies$"

HolonForest_EventScript_Adventurer_Text_5:
# 48 "data/maps/HolonMirageForest/scripts.pory"
	.string "Harsh sun$"

HolonForest_EventScript_Adventurer_Text_6:
# 48 "data/maps/HolonMirageForest/scripts.pory"
	.string "Rain$"

HolonForest_EventScript_Adventurer_Text_7:
# 48 "data/maps/HolonMirageForest/scripts.pory"
	.string "Hail$"

HolonForest_EventScript_Adventurer_Text_8:
# 48 "data/maps/HolonMirageForest/scripts.pory"
	.string "Leave it$"

HolonForest_EventScript_Adventurer_Text_9:
# 50 "data/maps/HolonMirageForest/scripts.pory"
	.string "Then we'll leave it as it is.$"

HolonForest_EventScript_Adventurer_Text_10:
# 62 "data/maps/HolonMirageForest/scripts.pory"
	.string "There. The forest as most people know\n"
	.string "it.$"

HolonForest_EventScript_Adventurer_Text_11:
# 63 "data/maps/HolonMirageForest/scripts.pory"
	.string "Feel that heat. Things that were full of\n"
	.string "water won't be for long.$"

HolonForest_EventScript_Adventurer_Text_12:
# 64 "data/maps/HolonMirageForest/scripts.pory"
	.string "Rain, and plenty of it. Dry places won't\n"
	.string "stay dry.$"

HolonForest_EventScript_Adventurer_Text_13:
# 65 "data/maps/HolonMirageForest/scripts.pory"
	.string "The lagoon will freeze over in this. Out\n"
	.string "on the ice, start from the shrine and\l"
	.string "work back.$"

HolonForest_EventScript_Castform_Text_0:
# 74 "data/maps/HolonMirageForest/scripts.pory"
	.string "Castform: Fwoo!$"

HolonForest_EventScript_Fisherman_Text_0:
# 80 "data/maps/HolonMirageForest/scripts.pory"
	.string "The coral down here only grows where\n"
	.string "the forest meets the sea. Holon's the\l"
	.string "only place I've seen it so pale.$"

HolonForest_EventScript_CamperNorth_Text_0:
# 84 "data/maps/HolonMirageForest/scripts.pory"
	.string "That shrine on the lagoon's island...\n"
	.string "nobody goes near it. They say the cave\l"
	.string "behind it comes out somewhere else\l"
	.string "entirely.$"

HolonForest_EventScript_CamperEast_Text_0:
# 88 "data/maps/HolonMirageForest/scripts.pory"
	.string "See the mountain? There's a cave right\n"
	.string "up under its peak. It's warm inside, even\l"
	.string "at night.$"

HolonForest_Text_WrenIntro::
# 97 "data/maps/HolonMirageForest/scripts.pory"
	.string "I came for the coral and stayed for the\n"
	.string "Pokémon! Have you seen what lives out\l"
	.string "here?$"

HolonForest_Text_WrenDefeat::
# 101 "data/maps/HolonMirageForest/scripts.pory"
	.string "You've seen them now, anyway.$"

HolonForest_Text_WrenPost::
# 105 "data/maps/HolonMirageForest/scripts.pory"
	.string "The colours here are all wrong, but in a\n"
	.string "nice way. Like a picture someone\l"
	.string "painted from memory.$"

HolonForest_Text_TaroIntro::
# 114 "data/maps/HolonMirageForest/scripts.pory"
	.string "I train on the long trail. Up and round,\n"
	.string "up and round! Show me your stamina!$"

HolonForest_Text_TaroDefeat::
# 118 "data/maps/HolonMirageForest/scripts.pory"
	.string "You've got legs and fists both.$"

HolonForest_Text_TaroPost::
# 122 "data/maps/HolonMirageForest/scripts.pory"
	.string "The trail goes the long way round on\n"
	.string "purpose. It's good for you.$"

HolonForest_Text_OrinIntro::
# 131 "data/maps/HolonMirageForest/scripts.pory"
	.string "These hills are made of the same rock as\n"
	.string "the volcano. Same as my Pokémon, near\l"
	.string "enough!$"

HolonForest_Text_OrinDefeat::
# 135 "data/maps/HolonMirageForest/scripts.pory"
	.string "Crumbled like old ash.$"

HolonForest_Text_OrinPost::
# 139 "data/maps/HolonMirageForest/scripts.pory"
	.string "The gully's dry most days. After a good\n"
	.string "rain you'd hardly know it.$"

HolonForest_Text_PipIntro::
# 148 "data/maps/HolonMirageForest/scripts.pory"
	.string "Shh! You'll scare them off! Well, now you\n"
	.string "have to battle me.$"

HolonForest_Text_PipDefeat::
# 152 "data/maps/HolonMirageForest/scripts.pory"
	.string "They all flew off anyway.$"

HolonForest_Text_PipPost::
# 156 "data/maps/HolonMirageForest/scripts.pory"
	.string "The bugs in the south woods hide under\n"
	.string "the big leaves when it rains.$"

HolonMirageForest_Text_Researcher1Intro::
# 165 "data/maps/HolonMirageForest/scripts.pory"
	.string "These ruins sit on a Power Spot. You're\n"
	.string "standing right on my sensor line!$"

HolonMirageForest_Text_Researcher1Defeat::
# 169 "data/maps/HolonMirageForest/scripts.pory"
	.string "My readings... scrambled completely.$"

HolonMirageForest_Text_Researcher1Post::
# 173 "data/maps/HolonMirageForest/scripts.pory"
	.string "The old track here carried carved stone\n"
	.string "down to the lake, long before our tower\l"
	.string "was built.$"

HolonMirageForest_Text_Researcher2Mew::
# 187 "data/maps/HolonMirageForest/scripts.pory"
	.string "Mew lives past those two trees up\n"
	.string "there, they say. It can look like\l"
	.string "anything, but it never keeps still.$"

HolonMirageForest_Text_Researcher2Intro::
# 191 "data/maps/HolonMirageForest/scripts.pory"
	.string "Delta Species gather wherever the\n"
	.string "Power Spot energy runs strong. Let me\l"
	.string "show you mine!$"

HolonMirageForest_Text_Researcher2Defeat::
# 195 "data/maps/HolonMirageForest/scripts.pory"
	.string "Fascinating. Your Pokémon adapt so\n"
	.string "quickly.$"

HolonMirageForest_Text_Researcher2Post::
# 199 "data/maps/HolonMirageForest/scripts.pory"
	.string "The energy changes a Pokémon's type,\n"
	.string "but never its heart. Or so we hope.$"
