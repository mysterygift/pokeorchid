FiveIsland_Gym_B1F_MapScripts::
# 5 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FiveIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_LOAD
# 12 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, FiveIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

FiveIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	callnative SeviiVault_Enter
# 7 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	setflashlevel VAR_RESULT
	return

FiveIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 10 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	callnative SeviiVault_Draw
	return

FiveIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_RESUME:
# 13 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	callnative SeviiVault_ShowGlows
	return


FiveIsland_Gym_B1F_EventScript_Lit::
# 19 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	lockall
# 20 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	delay 16
# 21 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	callnative SeviiVault_Light
# 22 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	playse SE_M_FLAME_WHEEL
# 23 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq FiveIsland_Gym_B1F_EventScript_Lit_2
# 39 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	waitse
# 40 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Lit_Text_1
FiveIsland_Gym_B1F_EventScript_Lit_1:
# 42 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	releaseall
	end

FiveIsland_Gym_B1F_EventScript_Lit_2:
# 24 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	switch VAR_RESULT
# 25 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	case 0, FiveIsland_Gym_B1F_EventScript_Lit_7
# 28 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	case 1, FiveIsland_Gym_B1F_EventScript_Lit_8
# 32 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	animateflash 2
# 33 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	setflashlevel 2
FiveIsland_Gym_B1F_EventScript_Lit_5:
# 35 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	playse SE_UNLOCK
# 36 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	waitse
# 37 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Lit_Text_0
	goto FiveIsland_Gym_B1F_EventScript_Lit_1

FiveIsland_Gym_B1F_EventScript_Lit_7:
# 26 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	animateflash 0
# 27 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	setflashlevel 0
	goto FiveIsland_Gym_B1F_EventScript_Lit_5

FiveIsland_Gym_B1F_EventScript_Lit_8:
# 29 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	animateflash 1
# 30 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	setflashlevel 1
	goto FiveIsland_Gym_B1F_EventScript_Lit_5


FiveIsland_Gym_B1F_EventScript_Wisp::
# 47 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	lockall
# 48 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	playse SE_M_CONFUSE_RAY
# 49 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	callnative SeviiVault_Touch
# 50 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Wisp_Text_0
# 51 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	releaseall
	end


FiveIsland_Gym_B1F_EventScript_Lantern::
# 56 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Lantern_Text_0, MSGBOX_SIGN
	return


FiveIsland_Gym_B1F_EventScript_Door::
# 60 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Door_Text_0, MSGBOX_SIGN
	return


FiveIsland_Gym_B1F_EventScript_Nettle::
# 64 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	trainerbattle_single TRAINER_NETTLE, FiveIsland_Gym_B1F_Text_NettleIntro, FiveIsland_Gym_B1F_Text_NettleDefeat
# 65 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Nettle_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_Gym_B1F_EventScript_Perpetua::
# 78 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	trainerbattle_single TRAINER_PERPETUA, FiveIsland_Gym_B1F_Text_PerpetuaIntro, FiveIsland_Gym_B1F_Text_PerpetuaDefeat
# 79 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Perpetua_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_Gym_B1F_EventScript_Eamon::
# 92 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	trainerbattle_single TRAINER_EAMON, FiveIsland_Gym_B1F_Text_EamonIntro, FiveIsland_Gym_B1F_Text_EamonDefeat
# 93 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Eamon_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_Gym_B1F_EventScript_Morty::
# 106 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	trainerbattle_single TRAINER_LEADER_MORTY, FiveIsland_Gym_B1F_Text_MortyIntro, FiveIsland_Gym_B1F_Text_MortyDefeat, FiveIsland_Gym_B1F_EventScript_MortyDefeated, NO_MUSIC
# 107 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Morty_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_Gym_B1F_EventScript_MortyDefeated::
# 112 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	setflag FLAG_SEVII_BADGE05_GET
# 113 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	settrainerflag TRAINER_NETTLE
# 114 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	settrainerflag TRAINER_PERPETUA
# 115 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	settrainerflag TRAINER_EAMON
# 116 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	message FiveIsland_Gym_B1F_EventScript_MortyDefeated_Text_0
# 117 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	waitmessage
# 118 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 119 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	waitfanfare
# 120 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_MortyDefeated_Text_1
# 121 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	giveitem ITEM_SPELL_TAG
# 122 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_MortyDefeated_Text_2
# 123 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	release
	end


FiveIsland_Gym_B1F_EventScript_Counter::
# 136 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	lockall
# 137 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, FiveIsland_Gym_B1F_EventScript_Counter_2
# 140 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Counter_Text_1
FiveIsland_Gym_B1F_EventScript_Counter_1:
# 142 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	releaseall
	end

FiveIsland_Gym_B1F_EventScript_Counter_2:
# 138 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	msgbox FiveIsland_Gym_B1F_EventScript_Counter_Text_0
	goto FiveIsland_Gym_B1F_EventScript_Counter_1


FiveIsland_Gym_B1F_EventScript_Lit_Text_0:
# 37 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "Every lantern in the room is lit, and it's\n"
	.string "a little less dark. The door has opened!$"

FiveIsland_Gym_B1F_EventScript_Lit_Text_1:
# 40 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "The wisp has gone into the lantern!$"

FiveIsland_Gym_B1F_EventScript_Wisp_Text_0:
# 50 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "It's as cold as a wet stone. It jumped,\n"
	.string "and it's gone back to where it came\l"
	.string "from!$"

FiveIsland_Gym_B1F_EventScript_Lantern_Text_0:
# 56 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "It's a stone lantern. Something has\n"
	.string "been in here before, and it liked it.$"

FiveIsland_Gym_B1F_EventScript_Door_Text_0:
# 60 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "It's an iron door with a lantern's shape\n"
	.string "cut in it. It won't open in the dark.$"

FiveIsland_Gym_B1F_EventScript_Nettle_Text_0:
# 65 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "I've named that wisp. It doesn't answer\n"
	.string "to it. I've decided that's a good sign.$"

FiveIsland_Gym_B1F_EventScript_Perpetua_Text_0:
# 79 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "They're only lonely, you know. That's\n"
	.string "why they come when you leave.$"

FiveIsland_Gym_B1F_EventScript_Eamon_Text_0:
# 93 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "I came here from Ecruteak, with Morty. I\n"
	.string "thought he'd go home once he'd seen\l"
	.string "that the nest was empty.\p"
	.string "He saw the pillar, and asked the old man\n"
	.string "if he could help with the polishing.$"

FiveIsland_Gym_B1F_EventScript_Morty_Text_0:
# 107 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "I went up to the pillar last night. They\n"
	.string "were all there, going round.\p"
	.string "…\p"
	.string "I counted them twice. There's one more\n"
	.string "than there was. I don't think it's ours.\p"
	.string "It can stay, of course.$"

FiveIsland_Gym_B1F_EventScript_MortyDefeated_Text_0:
# 116 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "{PLAYER} received the Wisp Badge\n"
	.string "from Morty!$"

FiveIsland_Gym_B1F_EventScript_MortyDefeated_Text_1:
# 120 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "It's shaped like one of them. They all\n"
	.string "wanted to pose for it. It took weeks.\p"
	.string "This is for you, as well. It's very old.\n"
	.string "I've never found out who it was for.$"

FiveIsland_Gym_B1F_EventScript_MortyDefeated_Text_2:
# 122 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "I waited most of my life for one\n"
	.string "Pokémon to come back to a tower. It\l"
	.string "didn't.\p"
	.string "Then somebody told me that it had\n"
	.string "nested out here, at Navel Rock. So I\l"
	.string "came. I was about ten years late.\p"
	.string "…\p"
	.string "It's all right. I'd have missed the\n"
	.string "pillar, if I'd been on time.\p"
	.string "If you go there yourself, go quietly.\n"
	.string "You never know who's only just left.$"

FiveIsland_Gym_B1F_EventScript_Counter_Text_0:
# 138 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "It's a Grand Table counter, with its\n"
	.string "needle deep in the red.\p"
	.string "There isn't a wisp within six feet of it.$"

FiveIsland_Gym_B1F_EventScript_Counter_Text_1:
# 140 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "It's a Grand Table counter. Morty has\n"
	.string "turned it round to face the wall.\p"
	.string "The needle's in the green.$"

FiveIsland_Gym_B1F_Text_NettleIntro::
# 69 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "Shh! You'll make it look round. Battle me\n"
	.string "instead, and do it quietly.$"

FiveIsland_Gym_B1F_Text_NettleDefeat::
# 73 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "That wasn't quiet at all!$"

FiveIsland_Gym_B1F_Text_PerpetuaIntro::
# 83 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "Somebody's walking behind you. No, don't\n"
	.string "look! They've come such a long way.$"

FiveIsland_Gym_B1F_Text_PerpetuaDefeat::
# 87 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "You looked. Everybody looks.$"

FiveIsland_Gym_B1F_Text_EamonIntro::
# 97 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "There are two of them in the next room,\n"
	.string "and neither will wait for the other.\l"
	.string "Have some practice first.$"

FiveIsland_Gym_B1F_Text_EamonDefeat::
# 101 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "Ah. You'll manage.$"

FiveIsland_Gym_B1F_Text_MortyIntro::
# 127 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "You came through the dark, and you\n"
	.string "didn't once run. They noticed. They talk\l"
	.string "about people, you know.\p"
	.string "…\p"
	.string "Thank you for the other night. I'm not\n"
	.string "going to go easy on you because of it.\l"
	.string "They'd be so disappointed.$"

FiveIsland_Gym_B1F_Text_MortyDefeat::
# 131 "data/maps/FiveIsland_Gym_B1F/scripts.pory"
	.string "…Yes. I thought I saw this.$"
