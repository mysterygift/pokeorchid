TwoIsland_Gym_MapScripts::
# 7 "data/maps/TwoIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TwoIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 16 "data/maps/TwoIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TwoIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TwoIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/TwoIsland_Gym/scripts.pory"
	setflag FLAG_TEMP_11
# 9 "data/maps/TwoIsland_Gym/scripts.pory"
	checkplayergender
# 10 "data/maps/TwoIsland_Gym/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq TwoIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 13 "data/maps/TwoIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

TwoIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/TwoIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return

TwoIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD:
# 17 "data/maps/TwoIsland_Gym/scripts.pory"
	callnative SeviiMirrorHall_Draw
	return


TwoIsland_Gym_EventScript_Enter::
# 22 "data/maps/TwoIsland_Gym/scripts.pory"
	callnative SeviiMirrorHall_Enter
# 23 "data/maps/TwoIsland_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TwoIsland_Gym_EventScript_Enter_2
TwoIsland_Gym_EventScript_Enter_1:
	end

TwoIsland_Gym_EventScript_Enter_2:
# 24 "data/maps/TwoIsland_Gym/scripts.pory"
	setobjectxyperm LOCALID_MIRROR_REFLECTION, VAR_0x8004, VAR_0x8005
# 25 "data/maps/TwoIsland_Gym/scripts.pory"
	addobject LOCALID_MIRROR_REFLECTION
# 26 "data/maps/TwoIsland_Gym/scripts.pory"
	turnobject LOCALID_MIRROR_REFLECTION, DIR_NORTH
	goto TwoIsland_Gym_EventScript_Enter_1


TwoIsland_Gym_EventScript_Leave::
# 32 "data/maps/TwoIsland_Gym/scripts.pory"
	removeobject LOCALID_MIRROR_REFLECTION
	end


TwoIsland_Gym_EventScript_Pad::
# 37 "data/maps/TwoIsland_Gym/scripts.pory"
	callnative SeviiMirrorHall_Pad
# 38 "data/maps/TwoIsland_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TwoIsland_Gym_EventScript_Pad_2
TwoIsland_Gym_EventScript_Pad_1:
	end

TwoIsland_Gym_EventScript_Pad_2:
# 39 "data/maps/TwoIsland_Gym/scripts.pory"
	lockall
# 40 "data/maps/TwoIsland_Gym/scripts.pory"
	playse SE_PIN
# 41 "data/maps/TwoIsland_Gym/scripts.pory"
	delay 20
# 42 "data/maps/TwoIsland_Gym/scripts.pory"
	callnative SeviiMirrorHall_Draw
# 43 "data/maps/TwoIsland_Gym/scripts.pory"
	special DrawWholeMapView
# 44 "data/maps/TwoIsland_Gym/scripts.pory"
	playse SE_SLIDING_DOOR
# 45 "data/maps/TwoIsland_Gym/scripts.pory"
	waitse
# 46 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Pad_Text_0
# 47 "data/maps/TwoIsland_Gym/scripts.pory"
	releaseall
	goto TwoIsland_Gym_EventScript_Pad_1


TwoIsland_Gym_EventScript_Guide::
# 53 "data/maps/TwoIsland_Gym/scripts.pory"
	lock
# 54 "data/maps/TwoIsland_Gym/scripts.pory"
	faceplayer
# 55 "data/maps/TwoIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE02_GET, TwoIsland_Gym_EventScript_Guide_2
# 58 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Guide_Text_1
TwoIsland_Gym_EventScript_Guide_1:
# 60 "data/maps/TwoIsland_Gym/scripts.pory"
	release
	end

TwoIsland_Gym_EventScript_Guide_2:
# 56 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Guide_Text_0
	goto TwoIsland_Gym_EventScript_Guide_1


TwoIsland_Gym_EventScript_Statue::
# 65 "data/maps/TwoIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE02_GET, TwoIsland_Gym_EventScript_Statue_1
# 68 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

TwoIsland_Gym_EventScript_Statue_1:
# 66 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


TwoIsland_Gym_EventScript_Counter::
# 73 "data/maps/TwoIsland_Gym/scripts.pory"
	lockall
# 74 "data/maps/TwoIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE02_GET, TwoIsland_Gym_EventScript_Counter_2
# 77 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Counter_Text_1
TwoIsland_Gym_EventScript_Counter_1:
# 79 "data/maps/TwoIsland_Gym/scripts.pory"
	releaseall
	end

TwoIsland_Gym_EventScript_Counter_2:
# 75 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Counter_Text_0
	goto TwoIsland_Gym_EventScript_Counter_1


TwoIsland_Gym_EventScript_Lostelle::
# 86 "data/maps/TwoIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, TwoIsland_Gym_EventScript_Lostelle_3
TwoIsland_Gym_EventScript_Lostelle_1:
# 89 "data/maps/TwoIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_LOSTELLE, TwoIsland_Gym_Text_Intro, TwoIsland_Gym_Text_Defeat, TwoIsland_Gym_EventScript_Defeated, NO_MUSIC
# 90 "data/maps/TwoIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, TwoIsland_Gym_EventScript_Lostelle_7
# 93 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Lostelle_Text_1, MSGBOX_AUTOCLOSE
TwoIsland_Gym_EventScript_Lostelle_6:
	end

TwoIsland_Gym_EventScript_Lostelle_2:
# 87 "data/maps/TwoIsland_Gym/scripts.pory"
	goto TwoIsland_Gym_EventScript_Rematch
	goto TwoIsland_Gym_EventScript_Lostelle_1

TwoIsland_Gym_EventScript_Lostelle_3:
# 86 "data/maps/TwoIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE02_GET, TwoIsland_Gym_EventScript_Lostelle_2
	goto TwoIsland_Gym_EventScript_Lostelle_1

TwoIsland_Gym_EventScript_Lostelle_7:
# 91 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Lostelle_Text_0, MSGBOX_AUTOCLOSE
	goto TwoIsland_Gym_EventScript_Lostelle_6


TwoIsland_Gym_EventScript_Defeated::
# 99 "data/maps/TwoIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE02_GET
# 100 "data/maps/TwoIsland_Gym/scripts.pory"
	settrainerflag TRAINER_ELIO
# 101 "data/maps/TwoIsland_Gym/scripts.pory"
	settrainerflag TRAINER_MARLA
# 102 "data/maps/TwoIsland_Gym/scripts.pory"
	settrainerflag TRAINER_ISOLDE
# 103 "data/maps/TwoIsland_Gym/scripts.pory"
	message TwoIsland_Gym_EventScript_Defeated_Text_0
# 104 "data/maps/TwoIsland_Gym/scripts.pory"
	waitmessage
# 105 "data/maps/TwoIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 106 "data/maps/TwoIsland_Gym/scripts.pory"
	waitfanfare
# 107 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Defeated_Text_1
# 108 "data/maps/TwoIsland_Gym/scripts.pory"
	giveitem ITEM_TWISTED_SPOON
# 109 "data/maps/TwoIsland_Gym/scripts.pory"
	release
	end


TwoIsland_Gym_EventScript_Elio::
# 124 "data/maps/TwoIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_ELIO, TwoIsland_Gym_Text_ElioIntro, TwoIsland_Gym_Text_ElioDefeat
# 125 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Elio_Text_0, MSGBOX_AUTOCLOSE
	end


TwoIsland_Gym_EventScript_Marla::
# 138 "data/maps/TwoIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_MARLA, TwoIsland_Gym_Text_MarlaIntro, TwoIsland_Gym_Text_MarlaDefeat
# 139 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Marla_Text_0, MSGBOX_AUTOCLOSE
	end


TwoIsland_Gym_EventScript_Isolde::
# 152 "data/maps/TwoIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_ISOLDE, TwoIsland_Gym_Text_IsoldeIntro, TwoIsland_Gym_Text_IsoldeDefeat
# 153 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Isolde_Text_0, MSGBOX_AUTOCLOSE
	end


TwoIsland_Gym_EventScript_Rematch::
# 168 "data/maps/TwoIsland_Gym/scripts.pory"
	lock
# 169 "data/maps/TwoIsland_Gym/scripts.pory"
	faceplayer
# 170 "data/maps/TwoIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_DAILY_LOSTELLE, TwoIsland_Gym_EventScript_Rematch_2
# 175 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 176 "data/maps/TwoIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TwoIsland_Gym_EventScript_Rematch_5
# 181 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Rematch_Text_3
# 182 "data/maps/TwoIsland_Gym/scripts.pory"
	closemessage
# 183 "data/maps/TwoIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LOSTELLE_2, TwoIsland_Gym_Text_RematchDefeat
# 184 "data/maps/TwoIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_DAILY_LOSTELLE
# 185 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Rematch_Text_4
# 186 "data/maps/TwoIsland_Gym/scripts.pory"
	release
	end

TwoIsland_Gym_EventScript_Rematch_2:
# 171 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Rematch_Text_0
# 172 "data/maps/TwoIsland_Gym/scripts.pory"
	release
	end

TwoIsland_Gym_EventScript_Rematch_5:
# 177 "data/maps/TwoIsland_Gym/scripts.pory"
	msgbox TwoIsland_Gym_EventScript_Rematch_Text_2
# 178 "data/maps/TwoIsland_Gym/scripts.pory"
	release
	end


TwoIsland_Gym_EventScript_Pad_Text_0:
# 46 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "You and your reflection are both in\n"
	.string "place. The glass door slid open!$"

TwoIsland_Gym_EventScript_Guide_Text_0:
# 56 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Did your reflection get a Badge too? I'd\n"
	.string "check, if I were you.$"

TwoIsland_Gym_EventScript_Guide_Text_1:
# 58 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Hey, Champion! Don't be startled, but\n"
	.string "there's somebody behind the glass in\l"
	.string "here, and it's you.\p"
	.string "It copies every step, left for right.\n"
	.string "Put yourself on one pad and your\l"
	.string "reflection on the other, both at once,\l"
	.string "and the door opens.\p"
	.string "If a mirror stops you, nobody moves. If\n"
	.string "a mirror stops only your reflection, you\l"
	.string "can walk on without it. That's the trick!\p"
	.string "Muddled? Go back out of the room and\n"
	.string "start again.\p"
	.string "Lostelle uses Psychic-type Pokémon.\n"
	.string "Dark, Ghost and Bug moves are what you\l"
	.string "want.$"

TwoIsland_Gym_EventScript_Statue_Text_0:
# 66 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Two Island Pokémon Gym\p"
	.string "Lostelle's certified Trainers:\n"
	.string "{PLAYER}$"

TwoIsland_Gym_EventScript_Statue_Text_1:
# 68 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Two Island Pokémon Gym\p"
	.string "Lostelle's certified Trainers:\n"
	.string "None yet.$"

TwoIsland_Gym_EventScript_Counter_Text_0:
# 75 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "The dial's needle is trembling in the\n"
	.string "red.\p"
	.string "Put your ear to the box and you can\n"
	.string "hear it humming.$"

TwoIsland_Gym_EventScript_Counter_Text_1:
# 77 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "It's a Grand Table counter. The needle's\n"
	.string "in the green, and somebody's put a pot\l"
	.string "plant's saucer on top of it.$"

TwoIsland_Gym_EventScript_Lostelle_Text_0:
# 91 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "You've got Janine's Badge as well! Did\n"
	.string "you spot Janine straight away, or did\l"
	.string "you have to be told?$"

TwoIsland_Gym_EventScript_Lostelle_Text_1:
# 93 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Going to Three Island next? Look out\n"
	.string "for Janine. No, I mean really look.\l"
	.string "That's my only hint!$"

TwoIsland_Gym_EventScript_Defeated_Text_0:
# 103 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Mirage Badge\n"
	.string "from Lostelle!$"

TwoIsland_Gym_EventScript_Defeated_Text_1:
# 107 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "There! It looks like one thing, and it's\n"
	.string "another. Tilt it and see.\p"
	.string "I'm putting you on the wall next to\n"
	.string "Toby's drawing of a boat. That's the\l"
	.string "best spot I've got.\p"
	.string "Nobody's had the dream since we\n"
	.string "brought Toby home, you know. I hope it\l"
	.string "stays away. Hypno still sits up at\l"
	.string "night, just in case.$"

TwoIsland_Gym_EventScript_Elio_Text_0:
# 125 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Work out where your reflection has to\n"
	.string "wait. Then give it something to bump\l"
	.string "into.$"

TwoIsland_Gym_EventScript_Marla_Text_0:
# 139 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "This room's longer than the first. I only\n"
	.string "come in here to do my hair.$"

TwoIsland_Gym_EventScript_Isolde_Text_0:
# 153 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "In my dream there was a light a long way\n"
	.string "down in the sea. I've never told\l"
	.string "Lostelle that part.$"

TwoIsland_Gym_EventScript_Rematch_Text_0:
# 171 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Not today. My Pokémon have done their\n"
	.string "thinking for the day. Tomorrow!$"

TwoIsland_Gym_EventScript_Rematch_Text_1:
# 175 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "You came back! I knew you would. Well, I\n"
	.string "guessed. A battle?$"

TwoIsland_Gym_EventScript_Rematch_Text_2:
# 177 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Ah. I didn't see that coming. That's\n"
	.string "twice now.$"

TwoIsland_Gym_EventScript_Rematch_Text_3:
# 181 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "I'll try not to read your mind. I can't\n"
	.string "promise.$"

TwoIsland_Gym_EventScript_Rematch_Text_4:
# 185 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Same time tomorrow? I've a feeling\n"
	.string "you'll say yes.$"

TwoIsland_Gym_Text_Intro::
# 113 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "You made it! How was the other you? Not\n"
	.string "too much trouble, I hope?\p"
	.string "When I was seven, I followed a Hypno\n"
	.string "into Berry Forest because it looked\l"
	.string "like a friend. Everybody came out with\l"
	.string "lamps to find me.\p"
	.string "The silly thing is that it was a friend,\n"
	.string "in the end. It's been with me ever since.\p"
	.string "So that's what I teach here. Look twice!\n"
	.string "Now, show me what Tosa's Champion can\l"
	.string "do.$"

TwoIsland_Gym_Text_Defeat::
# 117 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Ha! I didn't see that coming, and seeing\n"
	.string "things coming is my whole job!$"

TwoIsland_Gym_Text_ElioIntro::
# 129 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "I knew you'd come round that corner. I'd\n"
	.string "also have said so if you hadn't.$"

TwoIsland_Gym_Text_ElioDefeat::
# 133 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "I knew that as well. I was hoping to be\n"
	.string "wrong.$"

TwoIsland_Gym_Text_MarlaIntro::
# 143 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "So many mirrors, and every one of them\n"
	.string "likes me. Will you?$"

TwoIsland_Gym_Text_MarlaDefeat::
# 147 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "Seven years' bad luck!$"

TwoIsland_Gym_Text_IsoldeIntro::
# 157 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "I had the dream too, you know. The boat\n"
	.string "and the dark water. You weren't in it.\l"
	.string "Let's put you in it.$"

TwoIsland_Gym_Text_IsoldeDefeat::
# 161 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "I'm awake now.$"

TwoIsland_Gym_Text_RematchDefeat::
# 190 "data/maps/TwoIsland_Gym/scripts.pory"
	.string "I saw that one coming and I still\n"
	.string "couldn't stop it.$"
