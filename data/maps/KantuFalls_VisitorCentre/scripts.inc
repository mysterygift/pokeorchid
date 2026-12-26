KantuFalls_VisitorCentre_MapScripts::
# 9 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_LOAD
# 16 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_LOAD:
# 10 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	goto_if_set FLAG_KANTU_COURTNEY_GOODBYE, KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_LOAD_2
KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 13 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	special PalmQuests_DrawWall
	return

KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 11 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	setmetatile 12, 9, 0x27E, TRUE
	goto KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_LOAD_1

KantuFalls_VisitorCentre_MapScripts_MAP_SCRIPT_ON_RESUME:
# 17 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	special PalmQuests_ShowWallPhotos
	return


KantuFalls_VisitorCentre_EventScript_Clerk::
# 22 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Clerk_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_RangerFalls::
# 26 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_RangerFalls_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_RangerMarsh::
# 31 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_RangerMarsh_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_RangerPlain::
# 35 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_RangerPlain_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_RangerReef::
# 39 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_RangerReef_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_RangerCave::
# 43 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_RangerCave_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_Boy::
# 47 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Boy_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_Girl::
# 51 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Girl_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_LittleBoy::
# 55 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_LittleBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_Dad::
# 59 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Dad_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_Mom::
# 63 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Mom_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_TrainerF::
# 67 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_TrainerF_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_TrainerM::
# 71 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_TrainerM_Text_0, MSGBOX_NPC
	return


KantuFalls_VisitorCentre_EventScript_Names::
# 76 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Names_Text_0, MSGBOX_SIGN
# 77 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq KantuFalls_VisitorCentre_EventScript_Names_1
# 79 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq KantuFalls_VisitorCentre_EventScript_Names_2
# 82 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Names_Text_3, MSGBOX_SIGN
	return

KantuFalls_VisitorCentre_EventScript_Names_1:
# 78 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Names_Text_1, MSGBOX_SIGN
	return

KantuFalls_VisitorCentre_EventScript_Names_2:
# 80 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Names_Text_2, MSGBOX_SIGN
	return


KantuFalls_VisitorCentre_EventScript_Rail::
# 87 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	goto_if_set FLAG_KANTU_COURTNEY_GOODBYE, KantuFalls_VisitorCentre_EventScript_Rail_1
# 90 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Rail_Text_1, MSGBOX_SIGN
	return

KantuFalls_VisitorCentre_EventScript_Rail_1:
# 88 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Rail_Text_0, MSGBOX_SIGN
	return


KantuFalls_VisitorCentre_EventScript_Courtney::
# 96 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	lock
# 97 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	faceplayer
# 98 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Courtney_Text_0
# 102 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	applymovement LOCALID_CENTRE_COURTNEY, KantuFalls_VisitorCentre_EventScript_Courtney_Movement_0
# 103 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	waitmovement 0
# 104 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Courtney_Text_1
# 106 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	applymovement LOCALID_CENTRE_COURTNEY, KantuFalls_VisitorCentre_EventScript_Courtney_Movement_1
# 107 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	waitmovement 0
# 108 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Courtney_Text_2
# 111 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	applymovement LOCALID_CENTRE_COURTNEY, KantuFalls_VisitorCentre_EventScript_Courtney_Movement_2
# 112 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	waitmovement 0
# 113 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	playse SE_CLICK
# 114 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	setmetatile 12, 9, 0x27E, TRUE
# 115 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	special DrawWholeMapView
# 116 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	delay 30
# 117 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	applymovement LOCALID_CENTRE_COURTNEY, KantuFalls_VisitorCentre_EventScript_Courtney_Movement_1
# 118 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	waitmovement 0
# 119 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	msgbox KantuFalls_VisitorCentre_EventScript_Courtney_Text_3
# 120 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	closemessage
# 122 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 123 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	compare VAR_0x8004, 10
	goto_if_eq KantuFalls_VisitorCentre_EventScript_Courtney_2
# 126 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	applymovement LOCALID_CENTRE_COURTNEY, KantuFalls_VisitorCentre_EventScript_Courtney_Movement_4
KantuFalls_VisitorCentre_EventScript_Courtney_1:
# 128 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	waitmovement 0
# 129 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	playse SE_EXIT
# 130 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	removeobject LOCALID_CENTRE_COURTNEY
# 131 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	setflag FLAG_KANTU_COURTNEY_GOODBYE
# 132 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	release
	return

KantuFalls_VisitorCentre_EventScript_Courtney_2:
# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	applymovement LOCALID_CENTRE_COURTNEY, KantuFalls_VisitorCentre_EventScript_Courtney_Movement_3
	goto KantuFalls_VisitorCentre_EventScript_Courtney_1


# 102 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
KantuFalls_VisitorCentre_EventScript_Courtney_Movement_0:
# 102 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	face_left
	step_end

# 106 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
KantuFalls_VisitorCentre_EventScript_Courtney_Movement_1:
# 106 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	face_player
	step_end

# 111 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
KantuFalls_VisitorCentre_EventScript_Courtney_Movement_2:
# 111 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	face_up
	step_end

# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
KantuFalls_VisitorCentre_EventScript_Courtney_Movement_3:
# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_right
# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 124 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
	step_end

# 126 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
KantuFalls_VisitorCentre_EventScript_Courtney_Movement_4:
# 126 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 126 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 126 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 126 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
# 126 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	walk_down
	step_end

KantuFalls_VisitorCentre_EventScript_Clerk_Text_0:
# 22 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "It's you! There's nothing to sign this\n"
	.string "time. You just walk in.$"

KantuFalls_VisitorCentre_EventScript_RangerFalls_Text_0:
# 26 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Lotad carry smaller Pokémon across the\n"
	.string "pond.\p"
	.string "If the pond shrinks, nobody crosses.\p"
	.string "You don't have to keep away. You only\n"
	.string "have to notice them.$"

KantuFalls_VisitorCentre_EventScript_RangerMarsh_Text_0:
# 31 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "A marsh holds on to the rain, so\n"
	.string "Moongrove doesn't flood.\p"
	.string "It asks for nothing.$"

KantuFalls_VisitorCentre_EventScript_RangerPlain_Text_0:
# 35 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Phanpy dig for water in the dry months,\n"
	.string "and everybody else drinks after them.$"

KantuFalls_VisitorCentre_EventScript_RangerReef_Text_0:
# 39 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Corsola only grow where the sea is\n"
	.string "clean. If you see one, we're doing well.$"

KantuFalls_VisitorCentre_EventScript_RangerCave_Text_0:
# 43 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Aron eat iron, so please take your cans\n"
	.string "home. They can't tell which are ours.$"

KantuFalls_VisitorCentre_EventScript_Boy_Text_0:
# 47 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "I'm going to be a Ranger, or a Lotad. I\n"
	.string "haven't decided yet.$"

KantuFalls_VisitorCentre_EventScript_Girl_Text_0:
# 51 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Mum, that one's WATCHING us! Can we\n"
	.string "stay until it blinks?$"

KantuFalls_VisitorCentre_EventScript_LittleBoy_Text_0:
# 55 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "That Wooper has a whole pond to itself.\n"
	.string "I only get the bath on Sundays.$"

KantuFalls_VisitorCentre_EventScript_Dad_Text_0:
# 59 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "We only came in for the toilet. That was\n"
	.string "three hours ago.$"

KantuFalls_VisitorCentre_EventScript_Mom_Text_0:
# 63 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "We walked all the way up from the road.\n"
	.string "Now none of them want to go home.$"

KantuFalls_VisitorCentre_EventScript_TrainerF_Text_0:
# 67 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "I've caught one of these, and I never\n"
	.string "once asked what it eats.$"

KantuFalls_VisitorCentre_EventScript_TrainerM_Text_0:
# 71 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "I came up here to see the falls. Now I\n"
	.string "can't stop reading the names.$"

KantuFalls_VisitorCentre_EventScript_Names_Text_0:
# 76 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "It's the petition, framed. Every page of\n"
	.string "it is on the wall.$"

KantuFalls_VisitorCentre_EventScript_Names_Text_1:
# 78 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Your name is on page nine, under “for”.\n"
	.string "There's still a blot beside it.$"

KantuFalls_VisitorCentre_EventScript_Names_Text_2:
# 80 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Your name is on page nine, under\n"
	.string "“against”.\p"
	.string "Somebody has drawn a Lotad beside it.$"

KantuFalls_VisitorCentre_EventScript_Names_Text_3:
# 82 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "There's an empty line on page nine. It's\n"
	.string "about the right length for your name.$"

KantuFalls_VisitorCentre_EventScript_Rail_Text_0:
# 88 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "A gauge from the sea plant lies on the\n"
	.string "rail. Its needle is on zero.$"

KantuFalls_VisitorCentre_EventScript_Rail_Text_1:
# 90 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Kantu Falls and the Reserve's ponds, in\n"
	.string "painted wood and glass.$"

KantuFalls_VisitorCentre_EventScript_Courtney_Text_0:
# 98 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Courtney: You are early. I did not allow\n"
	.string "for that.\p"
	.string "They let me go. The Rangers spoke up\n"
	.string "for me. I did not plan for that.\p"
	.string "I showed them where to put the water,\n"
	.string "so that nobody has to dig.\p"
	.string "I used to think that a place was only\n"
	.string "safe with nobody in it.$"

KantuFalls_VisitorCentre_EventScript_Courtney_Text_1:
# 104 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Courtney: That boy has been talking to\n"
	.string "a model Lotad for ten minutes.\p"
	.string "He will never build on a pond. No flood\n"
	.string "could have done that.$"

KantuFalls_VisitorCentre_EventScript_Courtney_Text_2:
# 108 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Courtney: Shelly still rings every night\n"
	.string "to ask. Now I tell her what I had.\p"
	.string "Matt has gone, and for once nobody\n"
	.string "needs me to be on time.\p"
	.string "So I am going for a walk. I would like to\n"
	.string "see it all for myself.$"

KantuFalls_VisitorCentre_EventScript_Courtney_Text_3:
# 119 "data/maps/KantuFalls_VisitorCentre/scripts.pory"
	.string "Courtney: Goodbye, {PLAYER}. Thank\n"
	.string "you for being in the way.$"
