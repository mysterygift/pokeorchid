ThreeIsland_BerryForest_MapScripts::
# 2 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_BerryForest_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ThreeIsland_BerryForest_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	compare VAR_SEVII_TWO, SEVII_TWO_ASKED
	goto_if_ne ThreeIsland_BerryForest_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

ThreeIsland_BerryForest_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	setflag FLAG_TEMP_11
	return


ThreeIsland_BerryForest_EventScript_Scene::
# 11 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	lockall
# 12 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, Common_Movement_FacePlayer
# 13 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 14 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_0
# 15 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	closemessage
# 16 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, Common_Movement_FaceUp
# 17 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 18 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_1
# 19 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	closemessage
# 20 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_JANINE, ThreeIsland_BerryForest_Movement_Nod
# 21 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 22 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_2
# 23 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_3
# 24 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	closemessage
# 25 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	playse SE_M_PSYBEAM
# 26 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_HYPNO, ThreeIsland_BerryForest_Movement_Swing
# 27 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 28 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	delay 30
# 29 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_BOY, Common_Movement_ExclamationMark
# 30 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 31 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_BOY, Common_Movement_FaceDown
# 32 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 33 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_4
# 34 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_5
# 35 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_JANINE, ThreeIsland_BerryForest_Movement_Nod
# 36 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 37 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_6
# 38 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	closemessage
# 39 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	playse SE_M_JUMP_KICK
# 40 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_JANINE, ThreeIsland_BerryForest_Movement_Leap
# 41 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 42 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	removeobject LOCALID_BERRY_FOREST_JANINE
# 43 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	delay 20
# 44 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, Common_Movement_FacePlayer
# 45 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	waitmovement 0
# 46 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_Scene_Text_7
# 47 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	closemessage
# 48 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 49 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	removeobject LOCALID_BERRY_FOREST_LOSTELLE
# 50 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	removeobject LOCALID_BERRY_FOREST_BOY
# 51 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	removeobject LOCALID_BERRY_FOREST_HYPNO
# 52 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	setflag FLAG_TEMP_11
# 53 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	setvar VAR_SEVII_TWO, SEVII_TWO_GYM_OPEN
# 54 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	delay 30
# 55 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 56 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	releaseall
	end


# 60 "data/maps/ThreeIsland_BerryForest/scripts.pory"
ThreeIsland_BerryForest_Movement_Nod:
# 61 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	walk_in_place_left
# 62 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	delay_8
# 63 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	walk_in_place_left
	step_end

# 66 "data/maps/ThreeIsland_BerryForest/scripts.pory"
ThreeIsland_BerryForest_Movement_Swing:
# 67 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	walk_in_place_slow_left
# 68 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	delay_16
# 69 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	walk_in_place_slow_left
# 70 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	delay_16
# 71 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	walk_in_place_slow_left
	step_end

# 74 "data/maps/ThreeIsland_BerryForest/scripts.pory"
ThreeIsland_BerryForest_Movement_Leap:
# 75 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	jump_2_up
# 76 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	set_invisible
	step_end

ThreeIsland_BerryForest_EventScript_BewareSign::
# 80 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_BewareSign_Text_0, MSGBOX_SIGN
	return


ThreeIsland_BerryForest_EventScript_WelcomeSign::
# 85 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	msgbox ThreeIsland_BerryForest_EventScript_WelcomeSign_Text_0, MSGBOX_SIGN
	return


ThreeIsland_BerryForest_EventScript_Scene_Text_0:
# 14 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "Shh! Don't shout. He's still asleep, and\n"
	.string "I don't want him to fall over.\p"
	.string "I'm Lostelle. Did my dad send you? He\n"
	.string "did, didn't he? He worries.$"

ThreeIsland_BerryForest_EventScript_Scene_Text_1:
# 18 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "That's Toby. And that's my Hypno. I know\n"
	.string "how it looks! Everyone sees a Hypno and\l"
	.string "a child and thinks the worst.\p"
	.string "But Hypno didn't bring him here. Hypno's\n"
	.string "the one trying to wake him up.$"

ThreeIsland_BerryForest_EventScript_Scene_Text_2:
# 22 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "It's true. I was in that tree when the\n"
	.string "boy walked in. The Hypno came after him,\l"
	.string "not before.\p"
	.string "I kept the Ariados off the path. He\n"
	.string "never knew they were there.$"

ThreeIsland_BerryForest_EventScript_Scene_Text_3:
# 23 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "This is Janine, from the Gym here. Don't\n"
	.string "ask which tree. Nobody's ever spotted\l"
	.string "her yet.\p"
	.string "Now then. Hypno, gently. One more time…$"

ThreeIsland_BerryForest_EventScript_Scene_Text_4:
# 33 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "Huh? Where's my bed?\p"
	.string "I was on a boat, Lostelle. It was all\n"
	.string "dark. Somebody was asleep at the\l"
	.string "bottom of the sea, and they were having\l"
	.string "a bad dream, and they wanted to get up.\p"
	.string "So I got up. And then I was here.$"

ThreeIsland_BerryForest_EventScript_Scene_Text_5:
# 34 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "I know, Toby. We've all had that one. But\n"
	.string "you're awake now, and I've got biscuits\l"
	.string "in my bag.$"

ThreeIsland_BerryForest_EventScript_Scene_Text_6:
# 37 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "The same dream, on every side of the\n"
	.string "island… I don't like that. It started\l"
	.string "the week those boxes were put in our\l"
	.string "Gyms.\p"
	.string "I'll keep my ears open. Excuse me.$"

ThreeIsland_BerryForest_EventScript_Scene_Text_7:
# 46 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "She does that.\p"
	.string "Right! I'm taking this one home. You\n"
	.string "came for the League, didn't you? You've\l"
	.string "got that look.\p"
	.string "Give me time to get back to Two Island,\n"
	.string "and the Gym's yours. And thank you. It's\l"
	.string "nice not to be in here on my own.$"

ThreeIsland_BerryForest_EventScript_BewareSign_Text_0:
# 80 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "Beware of wild Pokémon!\n"
	.string "Don't stray from the path.$"

ThreeIsland_BerryForest_EventScript_WelcomeSign_Text_0:
# 85 "data/maps/ThreeIsland_BerryForest/scripts.pory"
	.string "Welcome to Berry Forest.\n"
	.string "Please leave the Berries for the\l"
	.string "Pokémon.$"
