AbandonedHouse_House1_MapScripts::
# 3 "data/maps/AbandonedHouse_House1/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/AbandonedHouse_House1/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/AbandonedHouse_House1/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_NURSERY_GIRL, AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	return

AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/AbandonedHouse_House1/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/AbandonedHouse_House1/scripts.pory"
	goto_if_unset FLAG_MANOR_ANSWERED_PHONE, AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

AbandonedHouse_House1_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 10 "data/maps/AbandonedHouse_House1/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, AbandonedHouse_House1_EventScript_PhoneRings
	.2byte 0


AbandonedHouse_House1_EventScript_PhoneRings::
# 15 "data/maps/AbandonedHouse_House1/scripts.pory"
	lockall
# 16 "data/maps/AbandonedHouse_House1/scripts.pory"
	setvar VAR_TEMP_1, 2
# 17 "data/maps/AbandonedHouse_House1/scripts.pory"
	delay 40
# 18 "data/maps/AbandonedHouse_House1/scripts.pory"
	playse SE_PIN
# 19 "data/maps/AbandonedHouse_House1/scripts.pory"
	delay 16
# 20 "data/maps/AbandonedHouse_House1/scripts.pory"
	playse SE_PIN
# 21 "data/maps/AbandonedHouse_House1/scripts.pory"
	delay 50
# 22 "data/maps/AbandonedHouse_House1/scripts.pory"
	playse SE_PIN
# 23 "data/maps/AbandonedHouse_House1/scripts.pory"
	delay 16
# 24 "data/maps/AbandonedHouse_House1/scripts.pory"
	playse SE_PIN
# 25 "data/maps/AbandonedHouse_House1/scripts.pory"
	waitse
# 26 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_PhoneRings_Text_0, MSGBOX_DEFAULT
# 27 "data/maps/AbandonedHouse_House1/scripts.pory"
	releaseall
	return


AbandonedHouse_House1_EventScript_Npc1::
# 32 "data/maps/AbandonedHouse_House1/scripts.pory"
	setflag FLAG_HIDE_MANOR_HALL_GUEST
# 33 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


AbandonedHouse_House1_EventScript_Npc2::
# 37 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


AbandonedHouse_House1_EventScript_Clock::
# 41 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Clock_Text_0, MSGBOX_SIGN
	return


AbandonedHouse_House1_EventScript_VisitorsBook::
# 45 "data/maps/AbandonedHouse_House1/scripts.pory"
	lockall
# 46 "data/maps/AbandonedHouse_House1/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_DINERS, AbandonedHouse_House1_EventScript_VisitorsBook_2
# 49 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_VisitorsBook_Text_1, MSGBOX_DEFAULT
AbandonedHouse_House1_EventScript_VisitorsBook_1:
# 51 "data/maps/AbandonedHouse_House1/scripts.pory"
	releaseall
	return

AbandonedHouse_House1_EventScript_VisitorsBook_2:
# 47 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_VisitorsBook_Text_0, MSGBOX_DEFAULT
	goto AbandonedHouse_House1_EventScript_VisitorsBook_1


AbandonedHouse_House1_EventScript_Telephone::
# 55 "data/maps/AbandonedHouse_House1/scripts.pory"
	lockall
# 56 "data/maps/AbandonedHouse_House1/scripts.pory"
	compare VAR_TEMP_1, 2
	goto_if_eq AbandonedHouse_House1_EventScript_Telephone_2
# 63 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Telephone_Text_2, MSGBOX_DEFAULT
AbandonedHouse_House1_EventScript_Telephone_1:
# 65 "data/maps/AbandonedHouse_House1/scripts.pory"
	releaseall
	return

AbandonedHouse_House1_EventScript_Telephone_2:
# 57 "data/maps/AbandonedHouse_House1/scripts.pory"
	setvar VAR_TEMP_1, 0
# 58 "data/maps/AbandonedHouse_House1/scripts.pory"
	setflag FLAG_MANOR_ANSWERED_PHONE
# 59 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Telephone_Text_0, MSGBOX_DEFAULT
# 60 "data/maps/AbandonedHouse_House1/scripts.pory"
	delay 30
# 61 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Telephone_Text_1, MSGBOX_DEFAULT
	goto AbandonedHouse_House1_EventScript_Telephone_1


AbandonedHouse_House1_EventScript_Portrait::
# 69 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Portrait_Text_0, MSGBOX_SIGN
	return


AbandonedHouse_House1_EventScript_Hole::
# 73 "data/maps/AbandonedHouse_House1/scripts.pory"
	msgbox AbandonedHouse_House1_EventScript_Hole_Text_0, MSGBOX_SIGN
	return


AbandonedHouse_House1_EventScript_PhoneRings_Text_0:
# 26 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "The telephone in the hall is ringing.$"

AbandonedHouse_House1_EventScript_Npc1_Text_0:
# 33 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "…Hello? Is someone there?\p"
	.string "…Oh. It's only you. I thought I heard\n"
	.string "footsteps upstairs. There is no\l"
	.string "upstairs.$"

AbandonedHouse_House1_EventScript_Npc2_Text_0:
# 37 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "…\p"
	.string "(It stares at you without blinking.)$"

AbandonedHouse_House1_EventScript_Clock_Text_0:
# 41 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "The clock's stopped. The pendulum is\n"
	.string "still swinging.$"

AbandonedHouse_House1_EventScript_VisitorsBook_Text_0:
# 47 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "The visitors' book. There's a new name\n"
	.string "at the bottom of the page: {PLAYER}.\p"
	.string "It's your handwriting.$"

AbandonedHouse_House1_EventScript_VisitorsBook_Text_1:
# 49 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "A visitors' book. One name for every\n"
	.string "night, going back years.\p"
	.string "There's a column for the day each guest\n"
	.string "left. Nobody has filled it in.$"

AbandonedHouse_House1_EventScript_Telephone_Text_0:
# 59 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "You pick it up. Somebody's breathing on\n"
	.string "the other end.\p"
	.string "“…Hello? Is someone there?”\p"
	.string "It's your voice.$"

AbandonedHouse_House1_EventScript_Telephone_Text_1:
# 61 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "The line's dead. The cord was cut a long\n"
	.string "time ago. There's dust on the end of it.$"

AbandonedHouse_House1_EventScript_Telephone_Text_2:
# 63 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "A telephone. Its cord's been cut, and\n"
	.string "there's dust on the end of it.$"

AbandonedHouse_House1_EventScript_Portrait_Text_0:
# 69 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "A portrait of the master of the house.\n"
	.string "He looks as if he's trying to remember\l"
	.string "who you are.$"

AbandonedHouse_House1_EventScript_Hole_Text_0:
# 73 "data/maps/AbandonedHouse_House1/scripts.pory"
	.string "The boards have given way. It's a long\n"
	.string "way down to where the cellar ought to\l"
	.string "be.$"
