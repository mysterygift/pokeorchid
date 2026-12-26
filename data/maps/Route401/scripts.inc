Route401_MapScripts::
# 3 "data/maps/Route401/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route401_MapScripts_MAP_SCRIPT_ON_LOAD
# 10 "data/maps/Route401/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 24 "data/maps/Route401/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route401_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

Route401_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/Route401/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, Route401_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

Route401_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/Route401/scripts.pory"
	setmetatile 147, 7, 0x0A9, TRUE
# 6 "data/maps/Route401/scripts.pory"
	setmetatile 147, 8, 0x091, TRUE
	return

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/Route401/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 15 "data/maps/Route401/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIELEKI, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_6
Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 19 "data/maps/Route401/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_9
	return

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 12 "data/maps/Route401/scripts.pory"
	setobjectxyperm LOCALID_GAVANI_GUARDIAN, 16, 28
	goto Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 16 "data/maps/Route401/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_4

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_6:
# 15 "data/maps/Route401/scripts.pory"
	goto_if_unset FLAG_TIKSI_INES_TOLD, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	goto Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_4

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_9:
# 20 "data/maps/Route401/scripts.pory"
	setflag FLAG_HIDE_ROUTE401_CRATE_GRUNTS
	return

Route401_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 25 "data/maps/Route401/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, Route401_EventScript_InesArrive
	.2byte 0


Route401_EventScript_Sign::
# 30 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_Npc1::
# 34 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route401_EventScript_Guardian::
# 39 "data/maps/Route401/scripts.pory"
	lock
# 40 "data/maps/Route401/scripts.pory"
	faceplayer
# 41 "data/maps/Route401/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, Route401_EventScript_Guardian_2
# 50 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_2, MSGBOX_YESNO
# 51 "data/maps/Route401/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq Route401_EventScript_Guardian_5
# 56 "data/maps/Route401/scripts.pory"
	special HasEnoughMonsForDoubleBattle
# 57 "data/maps/Route401/scripts.pory"
	compare VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS
	goto_if_ne Route401_EventScript_Guardian_12
# 62 "data/maps/Route401/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_GAVANI, Route401_Text_GuardianDefeat
# 63 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_5
# 64 "data/maps/Route401/scripts.pory"
	closemessage
# 65 "data/maps/Route401/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 66 "data/maps/Route401/scripts.pory"
	compare VAR_0x8004, 14
	goto_if_gt Route401_EventScript_Guardian_15
# 69 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_Guardian_Movement_1
Route401_EventScript_Guardian_14:
# 71 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 72 "data/maps/Route401/scripts.pory"
	copyobjectxytoperm LOCALID_GAVANI_GUARDIAN
# 73 "data/maps/Route401/scripts.pory"
	release
	return

Route401_EventScript_Guardian_2:
# 42 "data/maps/Route401/scripts.pory"
	goto_if_set FLAG_TIKSI_INES_TOLD, Route401_EventScript_Guardian_8
# 45 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_1
Route401_EventScript_Guardian_7:
# 47 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_5:
# 52 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_3
# 53 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_8:
# 43 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_0
	goto Route401_EventScript_Guardian_7

Route401_EventScript_Guardian_12:
# 58 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_4
# 59 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_15:
# 67 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_Guardian_Movement_0
	goto Route401_EventScript_Guardian_14


Route401_EventScript_SignFork::
# 81 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_SignFork_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_SignNorth::
# 85 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_SignNorth_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_Crates::
# 90 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Crates_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_Dmitri::
# 94 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_DMITRI, Route401_Text_DmitriIntro, Route401_Text_DmitriDefeat
# 95 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_DmitriPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Perrin::
# 111 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_PERRIN, Route401_Text_PerrinIntro, Route401_Text_PerrinDefeat
# 112 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_PerrinPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Timo::
# 128 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_TIMO, Route401_Text_TimoIntro, Route401_Text_TimoDefeat
# 129 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_TimoPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Ansel::
# 145 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_ANSEL, Route401_Text_AnselIntro, Route401_Text_AnselDefeat
# 146 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_AnselPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Marit::
# 162 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_MARIT, Route401_Text_MaritIntro, Route401_Text_MaritDefeat
# 163 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_MaritPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Aldous::
# 179 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_ALDOUS, Route401_Text_AldousIntro, Route401_Text_AldousDefeat
# 180 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_AldousPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_CrateGrunts::
# 197 "data/maps/Route401/scripts.pory"
	lockall
# 198 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_F, Route401_EventScript_CrateGrunts_Movement_0
# 199 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_M, Route401_EventScript_CrateGrunts_Movement_1
# 200 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 201 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_CrateGrunts_Text_0
# 202 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_CrateGrunts_Text_1
# 203 "data/maps/Route401/scripts.pory"
	closemessage
# 204 "data/maps/Route401/scripts.pory"
	playse SE_PIN
# 205 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_M, Route401_EventScript_CrateGrunts_Movement_2
# 206 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_F, Route401_EventScript_CrateGrunts_Movement_2
# 207 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 208 "data/maps/Route401/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 209 "data/maps/Route401/scripts.pory"
	compare VAR_0x8005, 25
	goto_if_lt Route401_EventScript_CrateGrunts_2
# 213 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_M, Route401_EventScript_CrateGrunts_Movement_4
# 214 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_F, Route401_EventScript_CrateGrunts_Movement_4
Route401_EventScript_CrateGrunts_1:
# 216 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 217 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_CrateGrunts_Text_2
# 218 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_CrateGrunts_Text_3
# 219 "data/maps/Route401/scripts.pory"
	closemessage
# 220 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_M, Route401_EventScript_CrateGrunts_Movement_5
# 221 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_F, Route401_EventScript_CrateGrunts_Movement_6
# 222 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 223 "data/maps/Route401/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 224 "data/maps/Route401/scripts.pory"
	removeobject LOCALID_ROUTE401_GRUNT_M
# 225 "data/maps/Route401/scripts.pory"
	removeobject LOCALID_ROUTE401_GRUNT_F
# 226 "data/maps/Route401/scripts.pory"
	setflag FLAG_HIDE_ROUTE401_CRATE_GRUNTS
# 227 "data/maps/Route401/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 228 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_CrateGrunts_Text_4
# 229 "data/maps/Route401/scripts.pory"
	closemessage
# 230 "data/maps/Route401/scripts.pory"
	releaseall
	return

Route401_EventScript_CrateGrunts_2:
# 210 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_M, Route401_EventScript_CrateGrunts_Movement_3
# 211 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_ROUTE401_GRUNT_F, Route401_EventScript_CrateGrunts_Movement_3
	goto Route401_EventScript_CrateGrunts_1


Route401_EventScript_InesArrive::
# 235 "data/maps/Route401/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 236 "data/maps/Route401/scripts.pory"
	compare VAR_0x8004, 20
	goto_if_lt Route401_EventScript_InesArrive_3
Route401_EventScript_InesArrive_1:
# 239 "data/maps/Route401/scripts.pory"
	setvar VAR_TEMP_1, 0
	end

Route401_EventScript_InesArrive_2:
# 237 "data/maps/Route401/scripts.pory"
	goto Route401_EventScript_InesTells
	goto Route401_EventScript_InesArrive_1

Route401_EventScript_InesArrive_3:
# 236 "data/maps/Route401/scripts.pory"
	compare VAR_0x8005, 25
	goto_if_gt Route401_EventScript_InesArrive_2
	goto Route401_EventScript_InesArrive_1


Route401_EventScript_InesTells::
# 244 "data/maps/Route401/scripts.pory"
	lockall
# 245 "data/maps/Route401/scripts.pory"
	setvar VAR_TEMP_1, 0
# 246 "data/maps/Route401/scripts.pory"
	setflag FLAG_TIKSI_INES_TOLD
# 247 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_CrateGrunts_Movement_0
# 248 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 249 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_PLAYER, Route401_EventScript_CrateGrunts_Movement_1
# 250 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 251 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_InesTells_Text_0
# 252 "data/maps/Route401/scripts.pory"
	closemessage
# 253 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_CrateGrunts_Movement_4
# 254 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 255 "data/maps/Route401/scripts.pory"
	releaseall
	return


# 67 "data/maps/Route401/scripts.pory"
Route401_EventScript_Guardian_Movement_0:
# 67 "data/maps/Route401/scripts.pory"
	walk_left
# 67 "data/maps/Route401/scripts.pory"
	walk_left
# 67 "data/maps/Route401/scripts.pory"
	face_down
	step_end

# 69 "data/maps/Route401/scripts.pory"
Route401_EventScript_Guardian_Movement_1:
# 69 "data/maps/Route401/scripts.pory"
	walk_right
# 69 "data/maps/Route401/scripts.pory"
	walk_right
# 69 "data/maps/Route401/scripts.pory"
	face_down
	step_end

# 198 "data/maps/Route401/scripts.pory"
Route401_EventScript_CrateGrunts_Movement_0:
# 198 "data/maps/Route401/scripts.pory"
	face_left
	step_end

# 199 "data/maps/Route401/scripts.pory"
Route401_EventScript_CrateGrunts_Movement_1:
# 199 "data/maps/Route401/scripts.pory"
	face_right
	step_end

# 205 "data/maps/Route401/scripts.pory"
Route401_EventScript_CrateGrunts_Movement_2:
# 205 "data/maps/Route401/scripts.pory"
	emote_exclamation_mark
	step_end

# 210 "data/maps/Route401/scripts.pory"
Route401_EventScript_CrateGrunts_Movement_3:
# 210 "data/maps/Route401/scripts.pory"
	face_up
	step_end

# 213 "data/maps/Route401/scripts.pory"
Route401_EventScript_CrateGrunts_Movement_4:
# 213 "data/maps/Route401/scripts.pory"
	face_down
	step_end

# 220 "data/maps/Route401/scripts.pory"
Route401_EventScript_CrateGrunts_Movement_5:
# 220 "data/maps/Route401/scripts.pory"
	face_up
# 220 "data/maps/Route401/scripts.pory"
	walk_fast_up
# 220 "data/maps/Route401/scripts.pory"
	walk_fast_up
# 220 "data/maps/Route401/scripts.pory"
	walk_fast_up
# 220 "data/maps/Route401/scripts.pory"
	walk_fast_up
	step_end

# 221 "data/maps/Route401/scripts.pory"
Route401_EventScript_CrateGrunts_Movement_6:
# 221 "data/maps/Route401/scripts.pory"
	face_up
# 221 "data/maps/Route401/scripts.pory"
	walk_fast_up
# 221 "data/maps/Route401/scripts.pory"
	walk_fast_up
# 221 "data/maps/Route401/scripts.pory"
	walk_fast_up
	step_end

Route401_EventScript_Sign_Text_0:
# 30 "data/maps/Route401/scripts.pory"
	.string "Route 401\n"
	.string "East: Furong Village$"

Route401_EventScript_Npc1_Text_0:
# 34 "data/maps/Route401/scripts.pory"
	.string "You came on that boat, Outsider?\n"
	.string "Nobody comes to Tiksi on purpose.\l"
	.string "Furong's just east of here, if you need\l"
	.string "a bed.$"

Route401_EventScript_Guardian_Text_0:
# 43 "data/maps/Route401/scripts.pory"
	.string "While they sleep, it sleeps. I'd like them\n"
	.string "to go on sleeping, Outsider.$"

Route401_EventScript_Guardian_Text_1:
# 45 "data/maps/Route401/scripts.pory"
	.string "The thunder giant is restless tonight\n"
	.string "and every night. Tread carefully,\l"
	.string "Outsider.$"

Route401_EventScript_Guardian_Text_2:
# 50 "data/maps/Route401/scripts.pory"
	.string "Stop there, Outsider. I am Ines,\n"
	.string "guardian of Gavani Path.\p"
	.string "The thunder giant has come home to its\n"
	.string "cave. Our elders swore to keep people\l"
	.string "from it, and I keep their word.\p"
	.string "Nobody passes on a promise. They pass\n"
	.string "by beating me, two Pokémon against two.\l"
	.string "Will you try?$"

Route401_EventScript_Guardian_Text_3:
# 52 "data/maps/Route401/scripts.pory"
	.string "Then keep to the road, Outsider. There's\n"
	.string "no shame in it.$"

Route401_EventScript_Guardian_Text_4:
# 58 "data/maps/Route401/scripts.pory"
	.string "You'll need two Pokémon fit to battle,\n"
	.string "Outsider. Come back when you have them.$"

Route401_EventScript_Guardian_Text_5:
# 63 "data/maps/Route401/scripts.pory"
	.string "You didn't flinch. Go in, then, Outsider.\n"
	.string "Keep clear of its sparks.$"

Route401_EventScript_SignFork_Text_0:
# 81 "data/maps/Route401/scripts.pory"
	.string "Route 401\n"
	.string "North: Route 407 and Ube City\p"
	.string "West: Gavani Path$"

Route401_EventScript_SignNorth_Text_0:
# 85 "data/maps/Route401/scripts.pory"
	.string "Route 401\n"
	.string "North: Route 402 and Mt. Drake\p"
	.string "West: Gavani Path$"

Route401_EventScript_Crates_Text_0:
# 90 "data/maps/Route401/scripts.pory"
	.string "A wooden crate, with rope marks and\n"
	.string "dried salt up the sides. It came in by\l"
	.string "boat.\p"
	.string "Inside are coils of steel cable as thick\n"
	.string "as your wrist, and a length of anchor\l"
	.string "chain. No fishing boat could lift it.$"

Route401_EventScript_CrateGrunts_Text_0:
# 201 "data/maps/Route401/scripts.pory"
	.string "Grunt: Cable. Cable. Chain. More cable.\p"
	.string "Who goes fishing with anchor chain?\n"
	.string "There's enough here to tie down a ship.$"

Route401_EventScript_CrateGrunts_Text_1:
# 202 "data/maps/Route401/scripts.pory"
	.string "Grunt: It's not for fishing, and it's not\n"
	.string "for a ship. Count it and shut the lid.\l"
	.string "Those are the orders.$"

Route401_EventScript_CrateGrunts_Text_2:
# 217 "data/maps/Route401/scripts.pory"
	.string "Grunt: {PLAYER}? From Tosa? You're a\n"
	.string "long way from your Gym Badges.\p"
	.string "We're not here, all right? Nobody's here.\n"
	.string "Somebody else will fetch the crates.$"

Route401_EventScript_CrateGrunts_Text_3:
# 218 "data/maps/Route401/scripts.pory"
	.string "Grunt: Come on. The boss wants us at Mt.\n"
	.string "Drake by dark.$"

Route401_EventScript_CrateGrunts_Text_4:
# 228 "data/maps/Route401/scripts.pory"
	.string "They hurried off north, towards the\n"
	.string "mountain.$"

Route401_EventScript_InesTells_Text_0:
# 251 "data/maps/Route401/scripts.pory"
	.string "Ines: You've faced it, then. I felt the\n"
	.string "air go still.\p"
	.string "There's something my family has always\n"
	.string "been told, Outsider. We never tell it to\l"
	.string "anyone who hasn't met a giant.\p"
	.string "The giants didn't make themselves.\n"
	.string "Something far greater made them, and\l"
	.string "laid them down in the rock.\p"
	.string "While they sleep, it sleeps. That's the\n"
	.string "whole of it. Nobody ever told us what it\l"
	.string "was.$"

Route401_Text_GuardianDefeat::
# 76 "data/maps/Route401/scripts.pory"
	.string "The storm breaks on you, and you're\n"
	.string "still standing…$"

Route401_Text_DmitriIntro::
# 98 "data/maps/Route401/scripts.pory"
	.string "You walk loud for somebody alone,\n"
	.string "Outsider. Let's see if you hit as hard.$"

Route401_Text_DmitriDefeat::
# 102 "data/maps/Route401/scripts.pory"
	.string "Harder.$"

Route401_Text_DmitriPost::
# 106 "data/maps/Route401/scripts.pory"
	.string "The road forks past here. North for the\n"
	.string "city, west for the thunder cave. West is\l"
	.string "longer.$"

Route401_Text_PerrinIntro::
# 115 "data/maps/Route401/scripts.pory"
	.string "Boats come in after dark and leave\n"
	.string "before light. They don't fish. Are you\l"
	.string "with them, Outsider?$"

Route401_Text_PerrinDefeat::
# 119 "data/maps/Route401/scripts.pory"
	.string "No. They'd have sent somebody worse.$"

Route401_Text_PerrinPost::
# 123 "data/maps/Route401/scripts.pory"
	.string "Those crates turned up in the night. I\n"
	.string "don't touch them, and I sleep with the\l"
	.string "door shut.$"

Route401_Text_TimoIntro::
# 132 "data/maps/Route401/scripts.pory"
	.string "This is my beach! You can stay if you\n"
	.string "beat me, Outsider.$"

Route401_Text_TimoDefeat::
# 136 "data/maps/Route401/scripts.pory"
	.string "All right. You can stay.$"

Route401_Text_TimoPost::
# 140 "data/maps/Route401/scripts.pory"
	.string "My sister says the water's too cold to\n"
	.string "swim in. She's wrong. You just have to\l"
	.string "shout first.$"

Route401_Text_AnselIntro::
# 149 "data/maps/Route401/scripts.pory"
	.string "Up the cliff, down the cliff, up the\n"
	.string "cliff. That's the road, Outsider. Stop\l"
	.string "and catch your breath.$"

Route401_Text_AnselDefeat::
# 153 "data/maps/Route401/scripts.pory"
	.string "I meant sitting down.$"

Route401_Text_AnselPost::
# 157 "data/maps/Route401/scripts.pory"
	.string "They say the road used to run flat\n"
	.string "along the shore. Then the sea took the\l"
	.string "shore.$"

Route401_Text_MaritIntro::
# 166 "data/maps/Route401/scripts.pory"
	.string "The bridge is the last easy thing on\n"
	.string "this road, Outsider. I'm the first hard\l"
	.string "one.$"

Route401_Text_MaritDefeat::
# 170 "data/maps/Route401/scripts.pory"
	.string "I'll tell the mountain you're coming.$"

Route401_Text_MaritPost::
# 174 "data/maps/Route401/scripts.pory"
	.string "North of here the sun gets worse and\n"
	.string "the ground gets steeper. Fill your\l"
	.string "bottle in the river first.$"

Route401_Text_AldousIntro::
# 183 "data/maps/Route401/scripts.pory"
	.string "My grandmother walked here to listen to\n"
	.string "the thunder, Outsider. Show me you can\l"
	.string "stand in front of a storm.$"

Route401_Text_AldousDefeat::
# 187 "data/maps/Route401/scripts.pory"
	.string "You can.$"

Route401_Text_AldousPost::
# 191 "data/maps/Route401/scripts.pory"
	.string "Ines stands at the cave door, as Ines's\n"
	.string "mother did. Be polite. It won't help, but\l"
	.string "be polite.$"
