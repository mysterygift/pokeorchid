UbeCity_SilphCo_1F_MapScripts::
	.byte 0


UbeCity_SilphCo_1F_EventScript_Sales::
# 5 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	lock
# 6 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, UbeCity_SilphCo_1F_EventScript_Sales_2
# 14 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	message UbeCity_SilphCo_1F_EventScript_Sales_Text_2
# 15 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitmessage
# 16 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	pokemart UbeCity_SilphCo_1F_Mart
# 17 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Sales_Text_3
# 18 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	return

UbeCity_SilphCo_1F_EventScript_Sales_2:
# 7 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	message UbeCity_SilphCo_1F_EventScript_Sales_Text_0
# 8 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitmessage
# 9 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	pokemart UbeCity_SilphCo_1F_MartAfter
# 10 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Sales_Text_1
# 11 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	end


	.align 2
# 21 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
UbeCity_SilphCo_1F_MartAfter:
# 22 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_QUICK_BALL
# 23 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUSK_BALL
# 24 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_TIMER_BALL
# 25 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REPEAT_BALL
# 26 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_METAL_COAT
# 27 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_PROTECTOR
# 28 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ELECTIRIZER
# 29 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_MAGMARIZER
# 30 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUBIOUS_DISC
# 31 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REAPER_CLOTH
# 32 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_UPGRADE
# 33 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_LINKING_CORD
# 34 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_LUXURY_BALL
# 35 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_EVIOLITE
# 36 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_SAFETY_GOGGLES
# 37 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_HEAVY_DUTY_BOOTS
# 38 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_EJECT_BUTTON
# 39 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ASSAULT_VEST
# 40 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_FOCUS_SASH
# 41 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_NONE

	.align 2
# 44 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
UbeCity_SilphCo_1F_Mart:
# 45 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_QUICK_BALL
# 46 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUSK_BALL
# 47 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_TIMER_BALL
# 48 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REPEAT_BALL
# 49 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_METAL_COAT
# 50 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_PROTECTOR
# 51 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ELECTIRIZER
# 52 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_MAGMARIZER
# 53 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUBIOUS_DISC
# 54 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REAPER_CLOTH
	.2byte ITEM_NONE

UbeCity_SilphCo_1F_EventScript_Samples::
# 58 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	lock
# 59 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	faceplayer
# 60 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, UbeCity_SilphCo_1F_EventScript_Samples_2
# 63 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Samples_Text_0
UbeCity_SilphCo_1F_EventScript_Samples_1:
# 65 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	return

UbeCity_SilphCo_1F_EventScript_Samples_2:
# 61 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	goto UbeCity_SilphCo_1F_EventScript_Fossils
	goto UbeCity_SilphCo_1F_EventScript_Samples_1


UbeCity_SilphCo_1F_EventScript_Worker::
# 69 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Worker_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_1F_EventScript_Ball::
# 73 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Ball_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_1F_EventScript_Shelf::
# 77 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Shelf_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_1F_EventScript_Florian::
# 81 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	trainerbattle_single TRAINER_FLORIAN, UbeCity_SilphCo_1F_Text_FlorianIntro, UbeCity_SilphCo_1F_Text_FlorianDefeat
# 82 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_Text_FlorianPost, MSGBOX_AUTOCLOSE
	return


UbeCity_SilphCo_1F_EventScript_Fossils::
# 99 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_NONE
# 100 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_SAIL_FOSSIL
# 101 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_2
UbeCity_SilphCo_1F_EventScript_Fossils_1:
# 105 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_JAW_FOSSIL
# 106 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_5
UbeCity_SilphCo_1F_EventScript_Fossils_4:
# 110 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_PLUME_FOSSIL
# 111 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_8
UbeCity_SilphCo_1F_EventScript_Fossils_7:
# 115 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_COVER_FOSSIL
# 116 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_11
UbeCity_SilphCo_1F_EventScript_Fossils_10:
# 120 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_ARMOR_FOSSIL
# 121 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_14
UbeCity_SilphCo_1F_EventScript_Fossils_13:
# 125 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_SKULL_FOSSIL
# 126 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_17
UbeCity_SilphCo_1F_EventScript_Fossils_16:
# 130 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_CLAW_FOSSIL
# 131 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_20
UbeCity_SilphCo_1F_EventScript_Fossils_19:
# 135 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_ROOT_FOSSIL
# 136 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_23
UbeCity_SilphCo_1F_EventScript_Fossils_22:
# 140 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_OLD_AMBER
# 141 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_26
UbeCity_SilphCo_1F_EventScript_Fossils_25:
# 145 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_DOME_FOSSIL
# 146 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_29
UbeCity_SilphCo_1F_EventScript_Fossils_28:
# 150 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	checkitem ITEM_HELIX_FOSSIL
# 151 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_32
UbeCity_SilphCo_1F_EventScript_Fossils_31:
# 155 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_0x8008, ITEM_NONE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_35
# 160 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	bufferitemname STR_VAR_1, VAR_0x8008
# 161 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	bufferspeciesname STR_VAR_2, VAR_0x8009
# 162 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Fossils_Text_1, MSGBOX_YESNO
# 163 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_38
# 168 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	closemessage
# 169 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	playse SE_M_CHARGE
# 170 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	fadescreen FADE_TO_WHITE
# 171 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitse
# 172 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 173 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	givemon VAR_0x8009, 60
# 174 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, MON_CANT_GIVE
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_41
# 179 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	removeitem VAR_0x8008
# 180 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 181 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	message UbeCity_SilphCo_1F_EventScript_Fossils_Text_4
# 182 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitmessage
# 183 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitfanfare
# 184 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	compare VAR_RESULT, MON_GIVEN_TO_PC
	goto_if_eq UbeCity_SilphCo_1F_EventScript_Fossils_44
UbeCity_SilphCo_1F_EventScript_Fossils_43:
# 187 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Fossils_Text_6
# 188 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	return

UbeCity_SilphCo_1F_EventScript_Fossils_2:
# 102 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_SAIL_FOSSIL
# 103 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_AMAURA
	goto UbeCity_SilphCo_1F_EventScript_Fossils_1

UbeCity_SilphCo_1F_EventScript_Fossils_5:
# 107 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_JAW_FOSSIL
# 108 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_TYRUNT
	goto UbeCity_SilphCo_1F_EventScript_Fossils_4

UbeCity_SilphCo_1F_EventScript_Fossils_8:
# 112 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_PLUME_FOSSIL
# 113 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_ARCHEN
	goto UbeCity_SilphCo_1F_EventScript_Fossils_7

UbeCity_SilphCo_1F_EventScript_Fossils_11:
# 117 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_COVER_FOSSIL
# 118 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_TIRTOUGA
	goto UbeCity_SilphCo_1F_EventScript_Fossils_10

UbeCity_SilphCo_1F_EventScript_Fossils_14:
# 122 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_ARMOR_FOSSIL
# 123 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_SHIELDON
	goto UbeCity_SilphCo_1F_EventScript_Fossils_13

UbeCity_SilphCo_1F_EventScript_Fossils_17:
# 127 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_SKULL_FOSSIL
# 128 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_CRANIDOS
	goto UbeCity_SilphCo_1F_EventScript_Fossils_16

UbeCity_SilphCo_1F_EventScript_Fossils_20:
# 132 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_CLAW_FOSSIL
# 133 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_ANORITH
	goto UbeCity_SilphCo_1F_EventScript_Fossils_19

UbeCity_SilphCo_1F_EventScript_Fossils_23:
# 137 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_ROOT_FOSSIL
# 138 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_LILEEP
	goto UbeCity_SilphCo_1F_EventScript_Fossils_22

UbeCity_SilphCo_1F_EventScript_Fossils_26:
# 142 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_OLD_AMBER
# 143 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_AERODACTYL
	goto UbeCity_SilphCo_1F_EventScript_Fossils_25

UbeCity_SilphCo_1F_EventScript_Fossils_29:
# 147 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_DOME_FOSSIL
# 148 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_KABUTO
	goto UbeCity_SilphCo_1F_EventScript_Fossils_28

UbeCity_SilphCo_1F_EventScript_Fossils_32:
# 152 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8008, ITEM_HELIX_FOSSIL
# 153 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	setvar VAR_0x8009, SPECIES_OMANYTE
	goto UbeCity_SilphCo_1F_EventScript_Fossils_31

UbeCity_SilphCo_1F_EventScript_Fossils_35:
# 156 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Fossils_Text_0
# 157 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	end

UbeCity_SilphCo_1F_EventScript_Fossils_38:
# 164 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Fossils_Text_2
# 165 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	end

UbeCity_SilphCo_1F_EventScript_Fossils_41:
# 175 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Fossils_Text_3
# 176 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	end

UbeCity_SilphCo_1F_EventScript_Fossils_44:
# 185 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Fossils_Text_5
	goto UbeCity_SilphCo_1F_EventScript_Fossils_43


UbeCity_SilphCo_1F_EventScript_Sales_Text_0:
# 7 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Silph Co., Tiksi Sales Office, under new\n"
	.string "management! Everything on the list now\l"
	.string "exists, Outsider. Head office sent us\l"
	.string "the good catalogue.$"

UbeCity_SilphCo_1F_EventScript_Sales_Text_1:
# 10 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Thank you! Did you see? I had to ring\n"
	.string "the till twice today.$"

UbeCity_SilphCo_1F_EventScript_Sales_Text_2:
# 14 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Silph Co., Tiksi Sales Office! You're our\n"
	.string "first customer since… well, welcome,\l"
	.string "Outsider! Please look. Please buy\l"
	.string "something.$"

UbeCity_SilphCo_1F_EventScript_Sales_Text_3:
# 17 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Thank you! Tell everyone. Tell anyone.$"

UbeCity_SilphCo_1F_EventScript_Samples_Text_0:
# 63 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "These are only samples, so please don't\n"
	.string "open them. We had thirty once, Outsider.\l"
	.string "The sand gets into the hinges.$"

UbeCity_SilphCo_1F_EventScript_Worker_Text_0:
# 69 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "I carry the boxes in, and then I carry\n"
	.string "them out again. Business, they call it.$"

UbeCity_SilphCo_1F_EventScript_Ball_Text_0:
# 73 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "A sample Poké Ball. It's glued to the\n"
	.string "table.$"

UbeCity_SilphCo_1F_EventScript_Shelf_Text_0:
# 77 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Folders and folders of orders that were\n"
	.string "never placed.$"

UbeCity_SilphCo_1F_EventScript_Fossils_Text_0:
# 156 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "The old manager had a machine in the\n"
	.string "back room, under a sheet, Outsider. It\l"
	.string "wakes up fossils! It had never once\l"
	.string "been plugged in.\p"
	.string "If you dig one up, bring it to me. Please.\n"
	.string "I've read the handbook four times.$"

UbeCity_SilphCo_1F_EventScript_Fossils_Text_1:
# 162 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Is that… may I? That's a real\n"
	.string "{STR_VAR_1}, Outsider! There's a\l"
	.string "{STR_VAR_2} asleep in there. Shall I\l"
	.string "wake it up?$"

UbeCity_SilphCo_1F_EventScript_Fossils_Text_2:
# 164 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "No, you're right. It's been a hundred\n"
	.string "million years. What's one more day?$"

UbeCity_SilphCo_1F_EventScript_Fossils_Text_3:
# 175 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "It's ready, but you've nowhere to put\n"
	.string "it, Outsider. Make some room first. I'll\l"
	.string "hold the switch.$"

UbeCity_SilphCo_1F_EventScript_Fossils_Text_4:
# 181 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "{PLAYER} received {STR_VAR_2}!$"

UbeCity_SilphCo_1F_EventScript_Fossils_Text_5:
# 185 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Your party's full, so it's gone to your\n"
	.string "PC.$"

UbeCity_SilphCo_1F_EventScript_Fossils_Text_6:
# 187 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "It blinked at me! Did you see? It\n"
	.string "BLINKED!$"

UbeCity_SilphCo_1F_Text_FlorianIntro::
# 85 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Are you buying, Outsider? No? Then\n"
	.string "you've time to amuse me.$"

UbeCity_SilphCo_1F_Text_FlorianDefeat::
# 89 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Worth every coin.$"

UbeCity_SilphCo_1F_Text_FlorianPost::
# 93 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "I collect things that nobody else in\n"
	.string "Tiksi has. The manager upstairs sends\l"
	.string "me a list. Lately it's been a very odd\l"
	.string "list.$"
