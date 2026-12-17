Route401_MapScripts::
# 3 "data/maps/Route401/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route401_MapScripts_MAP_SCRIPT_ON_LOAD
# 10 "data/maps/Route401/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION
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
	goto_if 1, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/Route401/scripts.pory"
	setobjectxyperm LOCALID_GAVANI_GUARDIAN, 16, 28
	return


Route401_EventScript_Sign::
# 18 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_Npc1::
# 22 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route401_EventScript_Guardian::
# 27 "data/maps/Route401/scripts.pory"
	lock
# 28 "data/maps/Route401/scripts.pory"
	faceplayer
# 29 "data/maps/Route401/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, Route401_EventScript_Guardian_2
# 34 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_1, MSGBOX_YESNO
# 35 "data/maps/Route401/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq Route401_EventScript_Guardian_5
# 40 "data/maps/Route401/scripts.pory"
	special HasEnoughMonsForDoubleBattle
# 41 "data/maps/Route401/scripts.pory"
	compare VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS
	goto_if_ne Route401_EventScript_Guardian_8
# 46 "data/maps/Route401/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_GAVANI, Route401_Text_GuardianDefeat
# 47 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_4
# 48 "data/maps/Route401/scripts.pory"
	closemessage
# 49 "data/maps/Route401/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 50 "data/maps/Route401/scripts.pory"
	compare VAR_0x8004, 14
	goto_if_gt Route401_EventScript_Guardian_11
# 53 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_Guardian_Movement_1
Route401_EventScript_Guardian_10:
# 55 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 56 "data/maps/Route401/scripts.pory"
	copyobjectxytoperm LOCALID_GAVANI_GUARDIAN
# 57 "data/maps/Route401/scripts.pory"
	release
	return

Route401_EventScript_Guardian_2:
# 30 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_0
# 31 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_5:
# 36 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_2
# 37 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_8:
# 42 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_3
# 43 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_11:
# 51 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_Guardian_Movement_0
	goto Route401_EventScript_Guardian_10


Route401_EventScript_SignFork::
# 65 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_SignFork_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_SignNorth::
# 69 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_SignNorth_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_Crates::
# 74 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Crates_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_Dmitri::
# 78 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_DMITRI, Route401_Text_DmitriIntro, Route401_Text_DmitriDefeat
# 79 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_DmitriPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Perrin::
# 95 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_PERRIN, Route401_Text_PerrinIntro, Route401_Text_PerrinDefeat
# 96 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_PerrinPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Timo::
# 112 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_TIMO, Route401_Text_TimoIntro, Route401_Text_TimoDefeat
# 113 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_TimoPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Ansel::
# 129 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_ANSEL, Route401_Text_AnselIntro, Route401_Text_AnselDefeat
# 130 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_AnselPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Marit::
# 146 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_MARIT, Route401_Text_MaritIntro, Route401_Text_MaritDefeat
# 147 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_MaritPost, MSGBOX_AUTOCLOSE
	return


Route401_EventScript_Aldous::
# 163 "data/maps/Route401/scripts.pory"
	trainerbattle_single TRAINER_ALDOUS, Route401_Text_AldousIntro, Route401_Text_AldousDefeat
# 164 "data/maps/Route401/scripts.pory"
	msgbox Route401_Text_AldousPost, MSGBOX_AUTOCLOSE
	return


# 51 "data/maps/Route401/scripts.pory"
Route401_EventScript_Guardian_Movement_0:
# 51 "data/maps/Route401/scripts.pory"
	walk_left
# 51 "data/maps/Route401/scripts.pory"
	walk_left
# 51 "data/maps/Route401/scripts.pory"
	face_down
	step_end

# 53 "data/maps/Route401/scripts.pory"
Route401_EventScript_Guardian_Movement_1:
# 53 "data/maps/Route401/scripts.pory"
	walk_right
# 53 "data/maps/Route401/scripts.pory"
	walk_right
# 53 "data/maps/Route401/scripts.pory"
	face_down
	step_end

Route401_EventScript_Sign_Text_0:
# 18 "data/maps/Route401/scripts.pory"
	.string "Route 401\n"
	.string "East: Furong Village$"

Route401_EventScript_Npc1_Text_0:
# 22 "data/maps/Route401/scripts.pory"
	.string "You came on that boat, Outsider?\n"
	.string "Nobody comes to Tiksi on purpose.\l"
	.string "Furong's just east of here, if you need\l"
	.string "a bed.$"

Route401_EventScript_Guardian_Text_0:
# 30 "data/maps/Route401/scripts.pory"
	.string "The thunder giant is restless tonight\n"
	.string "and every night. Tread carefully,\l"
	.string "Outsider.$"

Route401_EventScript_Guardian_Text_1:
# 34 "data/maps/Route401/scripts.pory"
	.string "Stop there, Outsider. I am Ines,\n"
	.string "guardian of Gavani Path.\p"
	.string "The thunder giant has come home to its\n"
	.string "cave. Our elders swore to keep people\l"
	.string "from it, and I keep their word.\p"
	.string "Nobody passes on a promise. They pass\n"
	.string "by beating me, two Pokémon against two.\l"
	.string "Will you try?$"

Route401_EventScript_Guardian_Text_2:
# 36 "data/maps/Route401/scripts.pory"
	.string "Then keep to the road, Outsider. There's\n"
	.string "no shame in it.$"

Route401_EventScript_Guardian_Text_3:
# 42 "data/maps/Route401/scripts.pory"
	.string "You'll need two Pokémon fit to battle,\n"
	.string "Outsider. Come back when you have them.$"

Route401_EventScript_Guardian_Text_4:
# 47 "data/maps/Route401/scripts.pory"
	.string "You didn't flinch. Go in, then, Outsider.\n"
	.string "Keep clear of its sparks.$"

Route401_EventScript_SignFork_Text_0:
# 65 "data/maps/Route401/scripts.pory"
	.string "Route 401\n"
	.string "North: Route 407 and Ube City\p"
	.string "West: Gavani Path$"

Route401_EventScript_SignNorth_Text_0:
# 69 "data/maps/Route401/scripts.pory"
	.string "Route 401\n"
	.string "North: Route 402 and Mt. Drake\p"
	.string "West: Gavani Path$"

Route401_EventScript_Crates_Text_0:
# 74 "data/maps/Route401/scripts.pory"
	.string "A wooden crate, with rope marks and\n"
	.string "dried salt up the sides. It came in by\l"
	.string "boat.\p"
	.string "The stamp on the lid has been scratched\n"
	.string "out. There's straw inside, and a few\l"
	.string "stray feathers.$"

Route401_Text_GuardianDefeat::
# 60 "data/maps/Route401/scripts.pory"
	.string "The storm breaks on you, and you're\n"
	.string "still standing…$"

Route401_Text_DmitriIntro::
# 82 "data/maps/Route401/scripts.pory"
	.string "You walk loud for somebody alone,\n"
	.string "Outsider. Let's see if you hit as hard.$"

Route401_Text_DmitriDefeat::
# 86 "data/maps/Route401/scripts.pory"
	.string "Harder.$"

Route401_Text_DmitriPost::
# 90 "data/maps/Route401/scripts.pory"
	.string "The road forks past here. North for the\n"
	.string "city, west for the thunder cave. West is\l"
	.string "longer.$"

Route401_Text_PerrinIntro::
# 99 "data/maps/Route401/scripts.pory"
	.string "Boats come in after dark and leave\n"
	.string "before light. They don't fish. Are you\l"
	.string "with them, Outsider?$"

Route401_Text_PerrinDefeat::
# 103 "data/maps/Route401/scripts.pory"
	.string "No. They'd have sent somebody worse.$"

Route401_Text_PerrinPost::
# 107 "data/maps/Route401/scripts.pory"
	.string "Those crates turned up in the night. I\n"
	.string "don't touch them, and I sleep with the\l"
	.string "door shut.$"

Route401_Text_TimoIntro::
# 116 "data/maps/Route401/scripts.pory"
	.string "This is my beach! You can stay if you\n"
	.string "beat me, Outsider.$"

Route401_Text_TimoDefeat::
# 120 "data/maps/Route401/scripts.pory"
	.string "All right. You can stay.$"

Route401_Text_TimoPost::
# 124 "data/maps/Route401/scripts.pory"
	.string "My sister says the water's too cold to\n"
	.string "swim in. She's wrong. You just have to\l"
	.string "shout first.$"

Route401_Text_AnselIntro::
# 133 "data/maps/Route401/scripts.pory"
	.string "Up the cliff, down the cliff, up the\n"
	.string "cliff. That's the road, Outsider. Stop\l"
	.string "and catch your breath.$"

Route401_Text_AnselDefeat::
# 137 "data/maps/Route401/scripts.pory"
	.string "I meant sitting down.$"

Route401_Text_AnselPost::
# 141 "data/maps/Route401/scripts.pory"
	.string "They say the road used to run flat\n"
	.string "along the shore. Then the sea took the\l"
	.string "shore.$"

Route401_Text_MaritIntro::
# 150 "data/maps/Route401/scripts.pory"
	.string "The bridge is the last easy thing on\n"
	.string "this road, Outsider. I'm the first hard\l"
	.string "one.$"

Route401_Text_MaritDefeat::
# 154 "data/maps/Route401/scripts.pory"
	.string "I'll tell the mountain you're coming.$"

Route401_Text_MaritPost::
# 158 "data/maps/Route401/scripts.pory"
	.string "North of here the sun gets worse and\n"
	.string "the ground gets steeper. Fill your\l"
	.string "bottle in the river first.$"

Route401_Text_AldousIntro::
# 167 "data/maps/Route401/scripts.pory"
	.string "My grandmother walked here to listen to\n"
	.string "the thunder, Outsider. Show me you can\l"
	.string "stand in front of a storm.$"

Route401_Text_AldousDefeat::
# 171 "data/maps/Route401/scripts.pory"
	.string "You can.$"

Route401_Text_AldousPost::
# 175 "data/maps/Route401/scripts.pory"
	.string "Ines stands at the cave door, as Ines's\n"
	.string "mother did. Be polite. It won't help, but\l"
	.string "be polite.$"
