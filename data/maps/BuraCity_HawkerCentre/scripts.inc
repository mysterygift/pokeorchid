BuraCity_HawkerCentre_MapScripts::
# 9 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BuraCity_HawkerCentre_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

BuraCity_HawkerCentre_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 10 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	call BuraCity_HawkerCentre_EventScript_PlaceLee
	return


BuraCity_HawkerCentre_EventScript_PlaceLee:
# 15 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	callnative JuranCasino_GetState
# 16 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	goto_if_set FLAG_BURA_LEE_HAWKER_SCENE, BuraCity_HawkerCentre_EventScript_PlaceLee_2
# 16 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHUT
	goto_if_ne BuraCity_HawkerCentre_EventScript_PlaceLee_2
# 19 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	setflag FLAG_TEMP_1
BuraCity_HawkerCentre_EventScript_PlaceLee_1:
	return

BuraCity_HawkerCentre_EventScript_PlaceLee_2:
# 17 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	setflag FLAG_TEMP_2
	goto BuraCity_HawkerCentre_EventScript_PlaceLee_1


BuraCity_HawkerCentre_EventScript_Lee::
# 25 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	lock
# 26 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	goto BuraCity_HawkerCentre_EventScript_LeeScene
	return


BuraCity_HawkerCentre_EventScript_Auntie::
# 30 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	lock
# 31 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	goto_if_unset FLAG_TEMP_2, BuraCity_HawkerCentre_EventScript_Auntie_2
BuraCity_HawkerCentre_EventScript_Auntie_1:
# 34 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	faceplayer
# 35 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	callnative JuranCasino_GetState
# 36 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge BuraCity_HawkerCentre_EventScript_Auntie_5
# 38 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	goto_if_set FLAG_BURA_LEE_HAWKER_SCENE, BuraCity_HawkerCentre_EventScript_Auntie_6
# 41 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_Auntie_Text_2
BuraCity_HawkerCentre_EventScript_Auntie_4:
# 43 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	release
	end

BuraCity_HawkerCentre_EventScript_Auntie_2:
# 32 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	goto BuraCity_HawkerCentre_EventScript_LeeScene
	goto BuraCity_HawkerCentre_EventScript_Auntie_1

BuraCity_HawkerCentre_EventScript_Auntie_5:
# 37 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_Auntie_Text_0
	goto BuraCity_HawkerCentre_EventScript_Auntie_4

BuraCity_HawkerCentre_EventScript_Auntie_6:
# 39 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_Auntie_Text_1
	goto BuraCity_HawkerCentre_EventScript_Auntie_4


BuraCity_HawkerCentre_EventScript_LeeScene:
# 49 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_GRAND_TABLE
# 50 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_0
# 51 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_1
# 52 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_2
# 53 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_3
# 54 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	closemessage
# 55 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	applymovement LOCALID_BURA_HAWKER_LEE, BuraCity_HawkerCentre_EventScript_LeeScene_Movement_0
# 56 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	waitmovement 0
# 57 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	callnative Allotment_GetTycoon
# 58 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OFFER
	goto_if_ge BuraCity_HawkerCentre_EventScript_LeeScene_2
# 61 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_5, MSGBOX_YESNO
BuraCity_HawkerCentre_EventScript_LeeScene_1:
# 63 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq BuraCity_HawkerCentre_EventScript_LeeScene_6
# 66 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_7
BuraCity_HawkerCentre_EventScript_LeeScene_5:
# 68 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_8
# 69 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_9
# 70 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	closemessage
# 71 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	applymovement LOCALID_BURA_HAWKER_LEE, BuraCity_HawkerCentre_EventScript_LeeScene_Movement_1
# 72 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	waitmovement 0
# 73 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	delay 30
# 74 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	applymovement LOCALID_BURA_HAWKER_LEE, BuraCity_HawkerCentre_EventScript_LeeScene_Movement_0
# 75 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	waitmovement 0
# 76 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_10
# 77 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	closemessage
# 78 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	setflag FLAG_BURA_LEE_HAWKER_SCENE
# 79 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 80 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	playse SE_EXIT
# 81 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	removeobject LOCALID_BURA_HAWKER_LEE
# 82 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	delay 30
# 83 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 84 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_11
# 85 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	release
	end

BuraCity_HawkerCentre_EventScript_LeeScene_2:
# 59 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_4, MSGBOX_YESNO
	goto BuraCity_HawkerCentre_EventScript_LeeScene_1

BuraCity_HawkerCentre_EventScript_LeeScene_6:
# 64 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	msgbox BuraCity_HawkerCentre_EventScript_LeeScene_Text_6
	goto BuraCity_HawkerCentre_EventScript_LeeScene_5


# 55 "data/maps/BuraCity_HawkerCentre/scripts.pory"
BuraCity_HawkerCentre_EventScript_LeeScene_Movement_0:
# 55 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	face_player
	step_end

# 71 "data/maps/BuraCity_HawkerCentre/scripts.pory"
BuraCity_HawkerCentre_EventScript_LeeScene_Movement_1:
# 71 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	face_up
	step_end

BuraCity_HawkerCentre_EventScript_Auntie_Text_0:
# 37 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: Chicken rice? Roasted or\n"
	.string "steamed? The chilli is the secret.\p"
	.string "My son writes to me from an island now.\n"
	.string "He says the hotel food there is\l"
	.string "terrible. Good. He'll come home when he's\l"
	.string "hungry enough.$"

BuraCity_HawkerCentre_EventScript_Auntie_Text_1:
# 39 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: Chicken rice? Roasted or\n"
	.string "steamed? The chilli is the secret.\p"
	.string "Forty years on this spot, and my son\n"
	.string "wants to put it on the top floor of a\l"
	.string "hotel and call it “heritage”. I'll give\l"
	.string "him heritage.$"

BuraCity_HawkerCentre_EventScript_Auntie_Text_2:
# 41 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: Chicken rice. Roasted or\n"
	.string "steamed?\p"
	.string "The chilli is the secret.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_0:
# 50 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "{STR_VAR_1}: Ma, be reasonable. I'm\n"
	.string "offering for the whole centre. Every\l"
	.string "stall, every table, every stool.\p"
	.string "“Grand Table Hawker Hall”, on the top\n"
	.string "floor of my hotel, with\l"
	.string "air-conditioning. You'd have the best\l"
	.string "pitch in the house.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_1:
# 51 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: I've got the best pitch in Bura.\n"
	.string "I've had it for forty years. No.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_2:
# 52 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "{STR_VAR_1}: Think of the\n"
	.string "customers, Ma! Clean tablecloths. A\l"
	.string "pianist. A young man to pull out your\l"
	.string "chair.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_3:
# 53 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: My customers pull out their own\n"
	.string "chairs. Eat your rice.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_4:
# 59 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "{STR_VAR_1}: Ah! My favourite\n"
	.string "grower. You'll back me up. Wouldn't you\l"
	.string "pay twice as much for this, on a nice\l"
	.string "plate?$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_5:
# 61 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "{STR_VAR_1}: Ah! A customer. You'll\n"
	.string "back me up. Wouldn't you pay twice as\l"
	.string "much for this, on a nice plate?$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_6:
# 64 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "{STR_VAR_1}: There, Ma. You heard.\p"
	.string "AUNTIE: Then they can pay twice for\n"
	.string "their own plate, and you can pay for\l"
	.string "yours. You never have.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_7:
# 66 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: You see? Even the young ones\n"
	.string "know.\p"
	.string "{STR_VAR_1}: Everybody says no, Ma,\n"
	.string "right up until the number's big enough.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_8:
# 68 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: Not everything's for sale, son.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_9:
# 69 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "{STR_VAR_1}: Everything is, Ma.\n"
	.string "That's the first thing I ever learned,\l"
	.string "and I learned it at this counter.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_10:
# 76 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "{STR_VAR_1}: Lee, of the Grand\n"
	.string "Juran Hotel. Opening soon, in Juran\l"
	.string "City. Do come. I always have a table for\l"
	.string "somebody with an appetite.$"

BuraCity_HawkerCentre_EventScript_LeeScene_Text_11:
# 84 "data/maps/BuraCity_HawkerCentre/scripts.pory"
	.string "AUNTIE: He left the chicken. He always\n"
	.string "leaves the chicken.\p"
	.string "Forty years, and he's never once\n"
	.string "finished a plate.$"
