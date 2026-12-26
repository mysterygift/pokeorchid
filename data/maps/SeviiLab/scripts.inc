SeviiLab_MapScripts::
	.byte 0


SeviiLab_EventScript_Arken::
# 6 "data/maps/SeviiLab/scripts.pory"
	trainerbattle_single TRAINER_ARKEN, SeviiLab_Text_ArkenIntro, SeviiLab_Text_ArkenDefeat
# 7 "data/maps/SeviiLab/scripts.pory"
	msgbox SeviiLab_EventScript_Arken_Text_0, MSGBOX_AUTOCLOSE
	end


SeviiLab_EventScript_Tove::
# 20 "data/maps/SeviiLab/scripts.pory"
	trainerbattle_single TRAINER_TOVE, SeviiLab_Text_ToveIntro, SeviiLab_Text_ToveDefeat
# 21 "data/maps/SeviiLab/scripts.pory"
	msgbox SeviiLab_EventScript_Tove_Text_0, MSGBOX_AUTOCLOSE
	end


SeviiLab_EventScript_Mirel::
# 34 "data/maps/SeviiLab/scripts.pory"
	trainerbattle_single TRAINER_MIREL, SeviiLab_Text_MirelIntro, SeviiLab_Text_MirelDefeat
# 35 "data/maps/SeviiLab/scripts.pory"
	msgbox SeviiLab_EventScript_Mirel_Text_0, MSGBOX_AUTOCLOSE
	end


SeviiLab_EventScript_Computer::
# 48 "data/maps/SeviiLab/scripts.pory"
	compare VAR_SEVII_LAB, SEVII_LAB_OFF
	goto_if_ge SeviiLab_EventScript_Computer_1
# 51 "data/maps/SeviiLab/scripts.pory"
	msgbox SeviiLab_EventScript_Computer_Text_1, MSGBOX_SIGN
	return

SeviiLab_EventScript_Computer_1:
# 49 "data/maps/SeviiLab/scripts.pory"
	msgbox SeviiLab_EventScript_Computer_Text_0, MSGBOX_SIGN
	return


SeviiLab_EventScript_Shelves::
# 56 "data/maps/SeviiLab/scripts.pory"
	msgbox SeviiLab_EventScript_Shelves_Text_0, MSGBOX_SIGN
	return


SeviiLab_EventScript_Arken_Text_0:
# 7 "data/maps/SeviiLab/scripts.pory"
	.string "The doctor says the machine will thank\n"
	.string "us all one day. I've never heard him\l"
	.string "thank anybody.$"

SeviiLab_EventScript_Tove_Text_0:
# 21 "data/maps/SeviiLab/scripts.pory"
	.string "The domes catch every big battle in the\n"
	.string "islands. Yours were the biggest by far.\l"
	.string "He was ever so pleased.$"

SeviiLab_EventScript_Mirel_Text_0:
# 35 "data/maps/SeviiLab/scripts.pory"
	.string "Sun on one side, rain on the other. The\n"
	.string "doctor calls it the pull. Down here you\l"
	.string "can feel it in your teeth.$"

SeviiLab_EventScript_Computer_Text_0:
# 49 "data/maps/SeviiLab/scripts.pory"
	.string "The screen shows eight Gyms. Under\n"
	.string "each is an empty bar.$"

SeviiLab_EventScript_Computer_Text_1:
# 51 "data/maps/SeviiLab/scripts.pory"
	.string "The screen shows eight Gyms. Under\n"
	.string "each is a bar, and every bar is full.$"

SeviiLab_EventScript_Shelves_Text_0:
# 56 "data/maps/SeviiLab/scripts.pory"
	.string "Ring binders, every one of them labelled\n"
	.string "HOLON. On each, somebody has crossed it\l"
	.string "out and written SEVII.$"

SeviiLab_Text_ArkenIntro::
# 11 "data/maps/SeviiLab/scripts.pory"
	.string "Visitors use the other door! This one's\n"
	.string "for staff.\p"
	.string "There isn't another door. You can't come\n"
	.string "in at all.$"

SeviiLab_Text_ArkenDefeat::
# 15 "data/maps/SeviiLab/scripts.pory"
	.string "I should have stayed in Holon.$"

SeviiLab_Text_ToveIntro::
# 25 "data/maps/SeviiLab/scripts.pory"
	.string "You came through the Dotted Hole? I've\n"
	.string "been here a month and I still get lost in\l"
	.string "it!$"

SeviiLab_Text_ToveDefeat::
# 29 "data/maps/SeviiLab/scripts.pory"
	.string "And now I've lost this, too.$"

SeviiLab_Text_MirelIntro::
# 39 "data/maps/SeviiLab/scripts.pory"
	.string "The gems have been humming all week.\n"
	.string "That means he's pleased. Don't spoil it!$"

SeviiLab_Text_MirelDefeat::
# 43 "data/maps/SeviiLab/scripts.pory"
	.string "He won't be pleased now.$"
