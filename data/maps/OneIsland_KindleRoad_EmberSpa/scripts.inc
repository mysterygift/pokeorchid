OneIsland_KindleRoad_EmberSpa_MapScripts::
	.byte 0


OneIsland_KindleRoad_EmberSpa_EventScript_OldMan::
# 4 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_3
OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_2:
# 7 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_Text_1, MSGBOX_NPC
	return

OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_1:
# 5 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_Text_0, MSGBOX_NPC
	return

OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_3:
# 4 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_FITTED
	goto_if_lt OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_1
	goto OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_2


OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1::
# 12 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_3
OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_2:
# 15 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_Text_1, MSGBOX_NPC
	return

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_1:
# 13 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_Text_0, MSGBOX_NPC
	return

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_3:
# 12 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_FITTED
	goto_if_lt OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_1
	goto OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_2


OneIsland_KindleRoad_EmberSpa_EventScript_BlackBelt::
# 20 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_BlackBelt_Text_0, MSGBOX_NPC
	return


OneIsland_KindleRoad_EmberSpa_EventScript_OldWoman::
# 24 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


OneIsland_KindleRoad_EmberSpa_EventScript_RockSmashMan::
# 28 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_RockSmashMan_Text_0, MSGBOX_NPC
	return


OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan2::
# 32 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan2_Text_0, MSGBOX_NPC
	return


OneIsland_KindleRoad_EmberSpa_EventScript_Attendant::
# 38 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	lock
# 39 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	faceplayer
# 40 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_2
# 42 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_ASKED
	goto_if_lt OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_3
# 50 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_ASKED
	goto_if_eq OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_4
# 52 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_PART
	goto_if_eq OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_5
# 72 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_FITTED
	goto_if_eq OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_6
# 75 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_10
OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_1:
# 77 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	release
	end

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_2:
# 41 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_0
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_1

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_3:
# 43 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_1, MSGBOX_YESNO
# 44 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_13
# 48 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_3
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_1

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_4:
# 51 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_4
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_1

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_5:
# 53 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	checkitem ITEM_RELAY
# 54 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_17
# 59 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_6
# 60 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	closemessage
# 61 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	removeitem ITEM_RELAY
# 62 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	playse SE_CLICK
# 63 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	waitse
# 64 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	delay 20
# 65 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	playse SE_SWITCH
# 66 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_SPA_FITTED
# 67 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_7
# 68 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	closemessage
# 69 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	applymovement LOCALID_EMBER_SPA_ATTENDANT, Common_Movement_ExclamationMark
# 70 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	waitmovement 0
# 71 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_8
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_1

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_6:
# 73 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_9
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_1

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_13:
# 45 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_SPA_ASKED
# 46 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_2
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_1

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_17:
# 55 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_5
# 56 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	release
	end


OneIsland_KindleRoad_EmberSpa_EventScript_Counter::
# 82 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	lockall
# 83 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_PART
	goto_if_eq OneIsland_KindleRoad_EmberSpa_EventScript_Counter_2
# 85 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_FITTED
	goto_if_lt OneIsland_KindleRoad_EmberSpa_EventScript_Counter_3
# 88 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Counter_Text_2
OneIsland_KindleRoad_EmberSpa_EventScript_Counter_1:
# 90 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	releaseall
	end

OneIsland_KindleRoad_EmberSpa_EventScript_Counter_2:
# 84 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Counter_Text_0
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Counter_1

OneIsland_KindleRoad_EmberSpa_EventScript_Counter_3:
# 86 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	msgbox OneIsland_KindleRoad_EmberSpa_EventScript_Counter_Text_1
	goto OneIsland_KindleRoad_EmberSpa_EventScript_Counter_1


OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_Text_0:
# 5 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Ow! Ow, ow, ow! I've only got one foot in.\n"
	.string "It isn't usually like this, dear, I\l"
	.string "promise you.$"

OneIsland_KindleRoad_EmberSpa_EventScript_OldMan_Text_1:
# 7 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Ahh… Step into the hot water there.\n"
	.string "Your Pokémon will feel brand new.$"

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_Text_0:
# 13 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "I'm as red as a Krabby, look! It'd make a\n"
	.string "lovely soup.$"

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1_Text_1:
# 15 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "The sunsets out here are something\n"
	.string "special.$"

OneIsland_KindleRoad_EmberSpa_EventScript_BlackBelt_Text_0:
# 20 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "A true fighter trains wherever the road\n"
	.string "takes them.$"

OneIsland_KindleRoad_EmberSpa_EventScript_OldWoman_Text_0:
# 24 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Each island has its own character. Have\n"
	.string "you visited them all?$"

OneIsland_KindleRoad_EmberSpa_EventScript_RockSmashMan_Text_0:
# 28 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Mt. Ember's rocks crack under a good\n"
	.string "Rock Smash. There are treasures under\l"
	.string "some.$"

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan2_Text_0:
# 32 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "The Sevii Islands are so peaceful. I\n"
	.string "could stay here forever.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_0:
# 41 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Welcome to Ember Spa, by Grand Table!\n"
	.string "Please walk slowly on the wet rocks, and\l"
	.string "stay as long as you like.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_1:
# 43 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Welcome to Ember Spa, by Grand Table!\n"
	.string "I'm so sorry, but the water's nine\l"
	.string "degrees too hot today.\p"
	.string "The box with the dial looks after the\n"
	.string "temperature, and its relay has burnt\l"
	.string "out. Celio makes them, at the Gym on One\l"
	.string "Island.\p"
	.string "I can't leave the guests. Would you ask\n"
	.string "for a new one, please?$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_2:
# 46 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Thank you! I'll hand out fans until\n"
	.string "you're back.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_3:
# 48 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Of course, you're on holiday! Please\n"
	.string "mind your toes.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_4:
# 51 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Celio's usually at the Gym on One\n"
	.string "Island. Tell them nine degrees!$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_5:
# 55 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Did Celio have a relay for us? I'm sure\n"
	.string "they'll find one.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_6:
# 59 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Is that the relay? Oh, well done! May I?\n"
	.string "It goes in the back of the box, just\l"
	.string "here.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_7:
# 67 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "{PLAYER} handed over the Relay.\p"
	.string "It clicked in. The needle on the box\n"
	.string "swung all the way into the red,\l"
	.string "shivered, and dropped back to green.\p"
	.string "The steam over the pool is thinning out\n"
	.string "already.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_8:
# 71 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Oh, it's lovely again! Does the dial\n"
	.string "always do that, though? I've never seen\l"
	.string "it go red.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_9:
# 73 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Listen to that. Nobody's shouting!\n"
	.string "Please tell Celio it's perfect.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Attendant_Text_10:
# 75 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "Welcome to Ember Spa, by Grand Table!\n"
	.string "The water's just right, and that's\l"
	.string "thanks to you.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Counter_Text_0:
# 84 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "It's a box with a dial, and it smells of\n"
	.string "burnt dust. The attendant will know how\l"
	.string "it opens.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Counter_Text_1:
# 86 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "It's a box with a dial. The needle's\n"
	.string "stuck, and the back's too hot to touch.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

OneIsland_KindleRoad_EmberSpa_EventScript_Counter_Text_2:
# 88 "data/maps/OneIsland_KindleRoad_EmberSpa/scripts.pory"
	.string "The needle's resting in the green. It\n"
	.string "twitches when a Pokémon goes by.$"
