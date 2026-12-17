NightSafari_SmugglersGrove_MapScripts::
# 2 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_SmugglersGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NightSafari_SmugglersGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	setflag FLAG_TEMP_5
	return


NightSafari_SmugglersGrove_EventScript_Grunt1::
# 8 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	trainerbattle_single TRAINER_NIGHT_SAFARI_GRUNT_1, NightSafari_SmugglersGrove_Text_Grunt1Intro, NightSafari_SmugglersGrove_Text_Grunt1Defeat
# 9 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_Text_Grunt1After, MSGBOX_AUTOCLOSE
	return


NightSafari_SmugglersGrove_EventScript_Grunt2::
# 17 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	trainerbattle_single TRAINER_NIGHT_SAFARI_GRUNT_2, NightSafari_SmugglersGrove_Text_Grunt2Intro, NightSafari_SmugglersGrove_Text_Grunt2Defeat
# 18 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_Text_Grunt2After, MSGBOX_AUTOCLOSE
	return


NightSafari_SmugglersGrove_EventScript_Grunt3::
# 26 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	trainerbattle_single TRAINER_NIGHT_SAFARI_GRUNT_3, NightSafari_SmugglersGrove_Text_Grunt3Intro, NightSafari_SmugglersGrove_Text_Grunt3Defeat
# 27 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_Text_Grunt3After, MSGBOX_AUTOCLOSE
	return


NightSafari_SmugglersGrove_EventScript_Grunt4::
# 35 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	trainerbattle_single TRAINER_NIGHT_SAFARI_GRUNT_4, NightSafari_SmugglersGrove_Text_Grunt4Intro, NightSafari_SmugglersGrove_Text_Grunt4Defeat
# 36 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_Text_Grunt4After, MSGBOX_AUTOCLOSE
	return


NightSafari_SmugglersGrove_EventScript_Crates::
# 45 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Crates_Text_0, MSGBOX_SIGN
	return


NightSafari_SmugglersGrove_EventScript_Glimmet::
# 49 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	lock
# 50 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	faceplayer
# 51 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	playmoncry SPECIES_GLIMMET, CRY_MODE_NORMAL
# 52 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Glimmet_Text_0
# 53 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmoncry
# 54 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	release
	return


NightSafari_SmugglersGrove_EventScript_Komala::
# 58 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	lock
# 59 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	faceplayer
# 60 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	playmoncry SPECIES_KOMALA, CRY_MODE_NORMAL
# 61 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Komala_Text_0
# 62 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmoncry
# 63 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	release
	return


NightSafari_SmugglersGrove_EventScript_Sinistea::
# 67 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	lock
# 68 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	faceplayer
# 69 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	playmoncry SPECIES_SINISTEA, CRY_MODE_NORMAL
# 70 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Sinistea_Text_0
# 71 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmoncry
# 72 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	release
	return


NightSafari_SmugglersGrove_EventScript_Tadbulb::
# 76 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	lock
# 77 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	faceplayer
# 78 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	playmoncry SPECIES_TADBULB, CRY_MODE_NORMAL
# 79 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Tadbulb_Text_0
# 80 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmoncry
# 81 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	release
	return


NightSafari_SmugglersGrove_EventScript_Rescuer::
# 85 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Rescuer_Text_0, MSGBOX_NPC
	return


NightSafari_SmugglersGrove_EventScript_ShellyTalk::
# 89 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_ShellyTalk_Text_0, MSGBOX_NPC
	return


# 92 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
NightSafari_SmugglersGrove_Movement_StepLeft:
# 93 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_left
	step_end

# 96 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
NightSafari_SmugglersGrove_Movement_StepUp:
# 97 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
	step_end

# 100 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
NightSafari_SmugglersGrove_Movement_StepDown:
# 101 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_down
	step_end

# 104 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
NightSafari_SmugglersGrove_Movement_IntoClearing:
# 105 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
# 105 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
# 105 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
	step_end

# 108 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
NightSafari_SmugglersGrove_Movement_AttendantIn:
# 109 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
# 109 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
# 109 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
# 109 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
	step_end

# 112 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
NightSafari_SmugglersGrove_Movement_GuideIn:
# 113 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
# 113 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
# 113 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	walk_up
	step_end

NightSafari_SmugglersGrove_EventScript_Showdown::
# 117 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	lockall
# 118 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 119 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	compare VAR_0x8004, 15
	goto_if_eq NightSafari_SmugglersGrove_EventScript_Showdown_2
NightSafari_SmugglersGrove_EventScript_Showdown_1:
# 123 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, NightSafari_SmugglersGrove_Movement_StepUp
# 124 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmovement 0
# 125 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	playse SE_PIN
# 126 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement LOCALID_NIGHT_SAFARI_SHELLY, Common_Movement_ExclamationMark
# 127 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmovement 0
# 128 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement LOCALID_NIGHT_SAFARI_SHELLY, NightSafari_SmugglersGrove_Movement_StepDown
# 129 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmovement 0
# 130 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Showdown_Text_0
# 131 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Showdown_Text_1
# 132 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	trainerbattle_no_intro TRAINER_NIGHT_SAFARI_SHELLY, NightSafari_SmugglersGrove_Text_ShellyDefeat
# 133 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Showdown_Text_2
# 134 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	closemessage
# 135 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 136 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	removeobject LOCALID_NIGHT_SAFARI_SHELLY
# 137 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	removeobject LOCALID_NIGHT_SAFARI_GROVE_GRUNT_1
# 138 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	removeobject LOCALID_NIGHT_SAFARI_GROVE_GRUNT_2
# 139 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	removeobject LOCALID_NIGHT_SAFARI_GROVE_GRUNT_3
# 140 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	removeobject LOCALID_NIGHT_SAFARI_GROVE_GRUNT_4
# 141 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, NightSafari_SmugglersGrove_Movement_IntoClearing
# 142 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmovement 0
# 143 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	setflag FLAG_NIGHT_SAFARI_BUST_DONE
# 144 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	setvar VAR_NIGHT_SAFARI_BUST, 2
# 145 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	clearflag FLAG_TEMP_5
# 146 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	addobject LOCALID_NIGHT_SAFARI_RANGER_M
# 147 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	addobject LOCALID_NIGHT_SAFARI_NURSE
# 148 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	addobject LOCALID_NIGHT_SAFARI_RANGER_F
# 149 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	addobject LOCALID_NIGHT_SAFARI_ATTENDANT
# 150 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	addobject LOCALID_NIGHT_SAFARI_GUIDE
# 151 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	delay 30
# 152 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 153 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Showdown_Text_3
# 154 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Showdown_Text_4
# 155 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Showdown_Text_5
# 156 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	closemessage
# 157 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement LOCALID_NIGHT_SAFARI_ATTENDANT, NightSafari_SmugglersGrove_Movement_AttendantIn
# 158 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmovement 0
# 159 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement LOCALID_NIGHT_SAFARI_GUIDE, NightSafari_SmugglersGrove_Movement_GuideIn
# 160 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 161 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmovement 0
# 162 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	msgbox NightSafari_SmugglersGrove_EventScript_Showdown_Text_6
# 163 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	closemessage
# 164 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	fadescreen FADE_TO_BLACK
# 165 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	warp MAP_NIGHT_SAFARI_GATE, 8, 4
# 166 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitstate
	return

NightSafari_SmugglersGrove_EventScript_Showdown_2:
# 120 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, NightSafari_SmugglersGrove_Movement_StepLeft
# 121 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	waitmovement 0
	goto NightSafari_SmugglersGrove_EventScript_Showdown_1


NightSafari_SmugglersGrove_EventScript_Crates_Text_0:
# 45 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "A wooden crate, with air holes in the lid.\n"
	.string "There's a mark stencilled on it: three\l"
	.string "green waves.$"

NightSafari_SmugglersGrove_EventScript_Glimmet_Text_0:
# 52 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "The Glimmet is huddled against its\n"
	.string "crate. Its crystals have gone dull.$"

NightSafari_SmugglersGrove_EventScript_Komala_Text_0:
# 61 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "The Komala is fast asleep on a crate,\n"
	.string "still clutching its log.$"

NightSafari_SmugglersGrove_EventScript_Sinistea_Text_0:
# 70 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "The Sinistea rattles nervously inside a\n"
	.string "chipped teacup.$"

NightSafari_SmugglersGrove_EventScript_Tadbulb_Text_0:
# 79 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "The Tadbulb is flickering weakly. Its\n"
	.string "light is almost out.$"

NightSafari_SmugglersGrove_EventScript_Rescuer_Text_0:
# 85 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Easy now. You're safe.$"

NightSafari_SmugglersGrove_EventScript_ShellyTalk_Text_0:
# 89 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "SHELLY: Go home, kid. This is no place\n"
	.string "for tourists.$"

NightSafari_SmugglersGrove_EventScript_Showdown_Text_0:
# 130 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "SHELLY: So you're the kid who got past\n"
	.string "my lookouts. The Night Safari makes\l"
	.string "such a nice front door, don't you think?$"

NightSafari_SmugglersGrove_EventScript_Showdown_Text_1:
# 131 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "SHELLY: Every Pokémon in these crates\n"
	.string "is already sold. I won't let some tourist\l"
	.string "ruin the deal!$"

NightSafari_SmugglersGrove_EventScript_Showdown_Text_2:
# 133 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "SHELLY: Leave the cargo! Everyone, pull\n"
	.string "out now!$"

NightSafari_SmugglersGrove_EventScript_Showdown_Text_3:
# 153 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "RANGER: Ranger patrol, nobody move!\n"
	.string "They've gone already? Did you take on\l"
	.string "that whole gang by yourself?$"

NightSafari_SmugglersGrove_EventScript_Showdown_Text_4:
# 154 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "NURSE: These poor things are cold and\n"
	.string "frightened, but they'll be fine. I'll\l"
	.string "check each of them over right here.$"

NightSafari_SmugglersGrove_EventScript_Showdown_Text_5:
# 155 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "RANGER: Some were shipped in from\n"
	.string "overseas, and some were taken from\l"
	.string "these trails. We'll make sure every one\l"
	.string "gets home.$"

NightSafari_SmugglersGrove_EventScript_Showdown_Text_6:
# 162 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "We had no idea this was going on under\n"
	.string "our noses. Come on, {PLAYER}, we'll\l"
	.string "walk you back to the lodge.$"

NightSafari_SmugglersGrove_Text_Grunt1Intro::
# 12 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Who let you through? Those lookouts\n"
	.string "must be napping again.$"

NightSafari_SmugglersGrove_Text_Grunt1Defeat::
# 13 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "I only signed up to carry crates!$"

NightSafari_SmugglersGrove_Text_Grunt1After::
# 14 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "The boss is waiting in the clearing.\n"
	.string "You'll be sorry you met her.$"

NightSafari_SmugglersGrove_Text_Grunt2Intro::
# 21 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Those crates are full of rare Pokémon\n"
	.string "from overseas. Each one is worth more\l"
	.string "than you!$"

NightSafari_SmugglersGrove_Text_Grunt2Defeat::
# 22 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Ugh, and I broke a nail on that last\n"
	.string "crate too.$"

NightSafari_SmugglersGrove_Text_Grunt2After::
# 23 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Tourists come at night and never notice\n"
	.string "a thing. The safari is the perfect\l"
	.string "cover.$"

NightSafari_SmugglersGrove_Text_Grunt3Intro::
# 30 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "The safari staff never come this far in.\n"
	.string "Nobody will hear you shout.$"

NightSafari_SmugglersGrove_Text_Grunt3Defeat::
# 31 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Okay, somebody might have heard that.$"

NightSafari_SmugglersGrove_Text_Grunt3After::
# 32 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "We grab a few Pokémon from the trails\n"
	.string "on our way out too. Nobody ever counts\l"
	.string "them.$"

NightSafari_SmugglersGrove_Text_Grunt4Intro::
# 39 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Team Torrent says people should leave\n"
	.string "Tosa to the Pokémon. Honestly, I'm here\l"
	.string "for the pay.$"

NightSafari_SmugglersGrove_Text_Grunt4Defeat::
# 40 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Fine, fine. You win this round.$"

NightSafari_SmugglersGrove_Text_Grunt4After::
# 41 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Shelly hates being interrupted. Good\n"
	.string "luck in there.$"

NightSafari_SmugglersGrove_Text_ShellyDefeat::
# 169 "data/maps/NightSafari_SmugglersGrove/scripts.pory"
	.string "Tch! You've cost us an entire shipment.$"
