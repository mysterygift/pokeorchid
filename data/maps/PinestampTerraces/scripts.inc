PinestampTerraces_MapScripts::
# 6 "data/maps/PinestampTerraces/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/PinestampTerraces/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampTerraces_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

PinestampTerraces_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_PlaceTerraceObjects
	return

PinestampTerraces_MapScripts_MAP_SCRIPT_ON_LOAD:
# 10 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_DrawTerraces
	return


PinestampTerraces_EventScript_Seng::
# 17 "data/maps/PinestampTerraces/scripts.pory"
	lock
# 18 "data/maps/PinestampTerraces/scripts.pory"
	faceplayer
# 19 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 20 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TERRACE_COUNT
	goto_if_eq PinestampTerraces_EventScript_Seng_2
# 25 "data/maps/PinestampTerraces/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 26 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampTerraces_EventScript_Seng_5
# 30 "data/maps/PinestampTerraces/scripts.pory"
	showmoneybox 17, 0
# 31 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 1
	goto_if_eq PinestampTerraces_EventScript_Seng_11
# 33 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_eq PinestampTerraces_EventScript_Seng_12
# 36 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_5, MSGBOX_YESNO
PinestampTerraces_EventScript_Seng_4:
# 39 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTerraces_EventScript_Seng_9
# 47 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_BuyTerrace
# 48 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampTerraces_EventScript_Seng_17
# 54 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_23
PinestampTerraces_EventScript_Seng_22:
# 58 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_8
# 59 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 60 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_26
PinestampTerraces_EventScript_Seng_25:
# 63 "data/maps/PinestampTerraces/scripts.pory"
	fadescreen FADE_TO_BLACK
# 64 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_VITAL_THROW2
# 65 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_RedrawFarm
# 66 "data/maps/PinestampTerraces/scripts.pory"
	delay 40
# 67 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 68 "data/maps/PinestampTerraces/scripts.pory"
	delay 40
# 69 "data/maps/PinestampTerraces/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 70 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 71 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 72 "data/maps/PinestampTerraces/scripts.pory"
	case 1, PinestampTerraces_EventScript_Seng_30
# 75 "data/maps/PinestampTerraces/scripts.pory"
	case 2, PinestampTerraces_EventScript_Seng_31
# 77 "data/maps/PinestampTerraces/scripts.pory"
	case 3, PinestampTerraces_EventScript_Seng_32
# 80 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_12
# 81 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_13
PinestampTerraces_EventScript_Seng_28:
# 83 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_2:
# 21 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_0
# 22 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_5:
# 27 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_1
# 28 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_2, MSGBOX_YESNO
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_9:
# 40 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne PinestampTerraces_EventScript_Seng_20
PinestampTerraces_EventScript_Seng_19:
# 43 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_6
# 44 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_11:
# 32 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_3, MSGBOX_YESNO
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_12:
# 34 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_4, MSGBOX_YESNO
	goto PinestampTerraces_EventScript_Seng_4

PinestampTerraces_EventScript_Seng_17:
# 49 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
# 50 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_7
# 51 "data/maps/PinestampTerraces/scripts.pory"
	release
	end

PinestampTerraces_EventScript_Seng_20:
# 41 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
	goto PinestampTerraces_EventScript_Seng_19

PinestampTerraces_EventScript_Seng_23:
# 55 "data/maps/PinestampTerraces/scripts.pory"
	updatemoneybox
# 56 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_SHOP
	goto PinestampTerraces_EventScript_Seng_22

PinestampTerraces_EventScript_Seng_26:
# 61 "data/maps/PinestampTerraces/scripts.pory"
	hidemoneybox
	goto PinestampTerraces_EventScript_Seng_25

PinestampTerraces_EventScript_Seng_30:
# 73 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_9
# 74 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_HowRiceWorks
	goto PinestampTerraces_EventScript_Seng_28

PinestampTerraces_EventScript_Seng_31:
# 76 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_10
	goto PinestampTerraces_EventScript_Seng_28

PinestampTerraces_EventScript_Seng_32:
# 78 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Seng_Text_11
	goto PinestampTerraces_EventScript_Seng_28


PinestampTerraces_EventScript_HowRiceWorks::
# 88 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_0
# 89 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_1
# 90 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_HowRiceWorks_Text_2
	return


PinestampTerraces_EventScript_Paddy::
# 97 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 98 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_CheckPaddy
# 99 "data/maps/PinestampTerraces/scripts.pory"
	switch VAR_RESULT
# 100 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_BARE, PinestampTerraces_EventScript_Paddy_3
# 103 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_SEEDLINGS, PinestampTerraces_EventScript_Paddy_4
# 105 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_YOUNG, PinestampTerraces_EventScript_Paddy_5
# 111 "data/maps/PinestampTerraces/scripts.pory"
	case ALLOTMENT_PADDY_RIPE, PinestampTerraces_EventScript_Paddy_6
# 118 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_6
PinestampTerraces_EventScript_Paddy_1:
# 120 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 121 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_Paddy_3:
# 101 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_0, MSGBOX_YESNO
# 102 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_Plant
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_4:
# 104 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_1
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_5:
# 106 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_le PinestampTerraces_EventScript_Paddy_8
# 109 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_3
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_6:
# 112 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_CutPaddyHere
# 113 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_SUCCESS
# 114 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_4
# 115 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_5, MSGBOX_YESNO
# 116 "data/maps/PinestampTerraces/scripts.pory"
	call PinestampTerraces_EventScript_Plant
	goto PinestampTerraces_EventScript_Paddy_1

PinestampTerraces_EventScript_Paddy_8:
# 107 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Paddy_Text_2
	goto PinestampTerraces_EventScript_Paddy_1


PinestampTerraces_EventScript_Plant:
# 127 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTerraces_EventScript_Plant_2
# 130 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_PlantPaddyHere
# 131 "data/maps/PinestampTerraces/scripts.pory"
	playse SE_M_WATERFALL
# 132 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Plant_Text_0
	return

PinestampTerraces_EventScript_Plant_2:
	return


PinestampTerraces_EventScript_Ruins::
# 139 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Ruins_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_Aquifer::
# 143 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Aquifer_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_Marker::
# 147 "data/maps/PinestampTerraces/scripts.pory"
	lockall
# 148 "data/maps/PinestampTerraces/scripts.pory"
	callnative Allotment_GetTerraces
# 149 "data/maps/PinestampTerraces/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTerraces_EventScript_Marker_2
# 152 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Marker_Text_1
PinestampTerraces_EventScript_Marker_1:
# 154 "data/maps/PinestampTerraces/scripts.pory"
	closemessage
# 155 "data/maps/PinestampTerraces/scripts.pory"
	releaseall
	end

PinestampTerraces_EventScript_Marker_2:
# 150 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Marker_Text_0
	goto PinestampTerraces_EventScript_Marker_1


PinestampTerraces_EventScript_Scarecrow::
# 160 "data/maps/PinestampTerraces/scripts.pory"
	msgbox PinestampTerraces_EventScript_Scarecrow_Text_0, MSGBOX_SIGN
	return


PinestampTerraces_EventScript_Seng_Text_0:
# 21 "data/maps/PinestampTerraces/scripts.pory"
	.string "Listen to that. Water, all the way down.\p"
	.string "I might sit here a while.$"

PinestampTerraces_EventScript_Seng_Text_1:
# 27 "data/maps/PinestampTerraces/scripts.pory"
	.string "Well. Here they are. It's worse than I\n"
	.string "thought, and better than I feared.\p"
	.string "The walls are down and the weeds are up.\n"
	.string "But the spring's still running, see?\l"
	.string "Right along under the cliff.$"

PinestampTerraces_EventScript_Seng_Text_2:
# 28 "data/maps/PinestampTerraces/scripts.pory"
	.string "We'd start at the bottom and work up,\n"
	.string "one terrace at a time.\p"
	.string "The first one's on me. My mother's was\n"
	.string "the bottom one. Shall we?$"

PinestampTerraces_EventScript_Seng_Text_3:
# 32 "data/maps/PinestampTerraces/scripts.pory"
	.string "One terrace up, three to go. Rebuild the\n"
	.string "next one for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_4:
# 34 "data/maps/PinestampTerraces/scripts.pory"
	.string "Halfway up the hill! Rebuild the third\n"
	.string "one for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_5:
# 36 "data/maps/PinestampTerraces/scripts.pory"
	.string "Just the top one left, right under the\n"
	.string "spring. Rebuild it for ¥{STR_VAR_3}?$"

PinestampTerraces_EventScript_Seng_Text_6:
# 43 "data/maps/PinestampTerraces/scripts.pory"
	.string "No hurry. They've waited this long.$"

PinestampTerraces_EventScript_Seng_Text_7:
# 50 "data/maps/PinestampTerraces/scripts.pory"
	.string "Ah, you're a bit short. Clay's cheap, but\n"
	.string "a digger isn't.$"

PinestampTerraces_EventScript_Seng_Text_8:
# 58 "data/maps/PinestampTerraces/scripts.pory"
	.string "Right! Mind your feet.$"

PinestampTerraces_EventScript_Seng_Text_9:
# 73 "data/maps/PinestampTerraces/scripts.pory"
	.string "Would you look at that! It's holding\n"
	.string "water.\p"
	.string "My mother would've had it planted by\n"
	.string "now.$"

PinestampTerraces_EventScript_Seng_Text_10:
# 76 "data/maps/PinestampTerraces/scripts.pory"
	.string "Two! It's starting to look like a\n"
	.string "hillside again.$"

PinestampTerraces_EventScript_Seng_Text_11:
# 78 "data/maps/PinestampTerraces/scripts.pory"
	.string "Three! You can hardly see where the\n"
	.string "walls came down.$"

PinestampTerraces_EventScript_Seng_Text_12:
# 80 "data/maps/PinestampTerraces/scripts.pory"
	.string "That's it. That's all four, and the\n"
	.string "spring running down every one of them.\p"
	.string "I was seven the last time I saw that.$"

PinestampTerraces_EventScript_Seng_Text_13:
# 81 "data/maps/PinestampTerraces/scripts.pory"
	.string "Go up to the top step and have a look at\n"
	.string "where the water comes from.\p"
	.string "I'll be down at the allotments if you\n"
	.string "want me. With my tea.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_0:
# 88 "data/maps/PinestampTerraces/scripts.pory"
	.string "Rice is easy, once there's a wall to keep\n"
	.string "the water in. Step off the stair and\l"
	.string "wade along the middle.\p"
	.string "You plant a whole strip at once, and you\n"
	.string "cut it all at once. There's one each side\l"
	.string "of the stair.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_1:
# 89 "data/maps/PinestampTerraces/scripts.pory"
	.string "It takes about sixteen hours, and you\n"
	.string "never have to water it. It's standing in\l"
	.string "the stuff!\p"
	.string "I've seed rice enough for the whole hill,\n"
	.string "so don't go buying any.$"

PinestampTerraces_EventScript_HowRiceWorks_Text_2:
# 90 "data/maps/PinestampTerraces/scripts.pory"
	.string "The kueh seller's always after rice, and\n"
	.string "so is the greengrocer.\p"
	.string "Put it through the hand mill in the barn\n"
	.string "and you've got rice flour, too.$"

PinestampTerraces_EventScript_Paddy_Text_0:
# 101 "data/maps/PinestampTerraces/scripts.pory"
	.string "The paddy's full of water. Plant the\n"
	.string "whole strip?$"

PinestampTerraces_EventScript_Paddy_Text_1:
# 104 "data/maps/PinestampTerraces/scripts.pory"
	.string "Rice seedlings, in neat rows.\nReady to cut in about {STR_VAR_1} hours.$"

PinestampTerraces_EventScript_Paddy_Text_2:
# 107 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is nearly up to your waist.\nReady to cut within the hour.$"

PinestampTerraces_EventScript_Paddy_Text_3:
# 109 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is coming up thick and green.\nReady to cut in about {STR_VAR_1} hours.$"

PinestampTerraces_EventScript_Paddy_Text_4:
# 114 "data/maps/PinestampTerraces/scripts.pory"
	.string "{PLAYER} cut {STR_VAR_1} bundles of rice!\nThey went into the farm store.$"

PinestampTerraces_EventScript_Paddy_Text_5:
# 115 "data/maps/PinestampTerraces/scripts.pory"
	.string "Plant the strip again?$"

PinestampTerraces_EventScript_Paddy_Text_6:
# 118 "data/maps/PinestampTerraces/scripts.pory"
	.string "The rice is ready to cut. But the farm\nstore hasn't room for a whole strip.$"

PinestampTerraces_EventScript_Plant_Text_0:
# 132 "data/maps/PinestampTerraces/scripts.pory"
	.string "{PLAYER} planted a strip of rice!\nIt'll be ready in about 16 hours.$"

PinestampTerraces_EventScript_Ruins_Text_0:
# 139 "data/maps/PinestampTerraces/scripts.pory"
	.string "The wall's come down, and the weeds\n"
	.string "have had it ever since.\p"
	.string "It used to be a rice terrace.$"

PinestampTerraces_EventScript_Aquifer_Text_0:
# 143 "data/maps/PinestampTerraces/scripts.pory"
	.string "There's a dark band in the rock, and\nwater runs out of it all the way along.\pIt's cold, and it never stops.$"

PinestampTerraces_EventScript_Marker_Text_0:
# 150 "data/maps/PinestampTerraces/scripts.pory"
	.string "“Pinestamp Rice Terraces”\p"
	.string "Somebody has added “(1 to 4, from the\n"
	.string "bottom)” in pencil.$"

PinestampTerraces_EventScript_Marker_Text_1:
# 152 "data/maps/PinestampTerraces/scripts.pory"
	.string "“Pinestamp Rice Terraces: {PLAYER}”$"

PinestampTerraces_EventScript_Scarecrow_Text_0:
# 160 "data/maps/PinestampTerraces/scripts.pory"
	.string "A scarecrow. It's looking at the rice,\n"
	.string "and the rice is fine.$"
