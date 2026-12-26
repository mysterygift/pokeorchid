PalmTrain_EventScript_CheckWaiting::
# 13 "data/scripts/palm_train.pory"
	setvar VAR_RESULT, FALSE
# 14 "data/scripts/palm_train.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_OVER
	goto_if_ge PalmTrain_EventScript_CheckWaiting_4
PalmTrain_EventScript_CheckWaiting_1:
	return

PalmTrain_EventScript_CheckWaiting_2:
# 15 "data/scripts/palm_train.pory"
	setvar VAR_RESULT, TRUE
	goto PalmTrain_EventScript_CheckWaiting_1

PalmTrain_EventScript_CheckWaiting_3:
# 14 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_VISITED_SOOTOPOLIS_CITY, PalmTrain_EventScript_CheckWaiting_2
	goto PalmTrain_EventScript_CheckWaiting_1

PalmTrain_EventScript_CheckWaiting_4:
# 14 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_PALM_CORRAL_BOARDED, PalmTrain_EventScript_CheckWaiting_3
	goto PalmTrain_EventScript_CheckWaiting_1


PalmTrain_EventScript_ReadyCall::
# 22 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_CheckWaiting
# 23 "data/scripts/palm_train.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmTrain_EventScript_ReadyCall_3
PalmTrain_EventScript_ReadyCall_1:
	return

PalmTrain_EventScript_ReadyCall_2:
# 24 "data/scripts/palm_train.pory"
	setvar VAR_TEMP_2, 1
	goto PalmTrain_EventScript_ReadyCall_1

PalmTrain_EventScript_ReadyCall_3:
# 23 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_PALM_CORRAL_CALL, PalmTrain_EventScript_ReadyCall_2
	goto PalmTrain_EventScript_ReadyCall_1


PalmTrain_EventScript_Call::
# 30 "data/scripts/palm_train.pory"
	lockall
# 31 "data/scripts/palm_train.pory"
	setvar VAR_TEMP_2, 0
# 32 "data/scripts/palm_train.pory"
	delay 30
# 33 "data/scripts/palm_train.pory"
	playse SE_POKENAV_CALL
# 34 "data/scripts/palm_train.pory"
	waitse
# 35 "data/scripts/palm_train.pory"
	pokenavcall PalmTrain_Text_Call
# 36 "data/scripts/palm_train.pory"
	waitmessage
# 37 "data/scripts/palm_train.pory"
	closemessage
# 38 "data/scripts/palm_train.pory"
	setflag FLAG_PALM_CORRAL_CALL
# 39 "data/scripts/palm_train.pory"
	releaseall
	end


PalmTrain_EventScript_HideFromTelok::
# 49 "data/scripts/palm_train.pory"
	goto_if_set FLAG_PALM_CORRAL_CALL, PalmTrain_EventScript_HideFromTelok_4
PalmTrain_EventScript_HideFromTelok_1:
	return

PalmTrain_EventScript_HideFromTelok_2:
# 50 "data/scripts/palm_train.pory"
	setflag FLAG_TEMP_PETITION_HIDE_NOTABLE
	goto PalmTrain_EventScript_HideFromTelok_1

PalmTrain_EventScript_HideFromTelok_3:
# 49 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_VISITED_SOOTOPOLIS_CITY, PalmTrain_EventScript_HideFromTelok_2
	goto PalmTrain_EventScript_HideFromTelok_1

PalmTrain_EventScript_HideFromTelok_4:
# 49 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_PALM_CORRAL_DONE, PalmTrain_EventScript_HideFromTelok_3
	goto PalmTrain_EventScript_HideFromTelok_1


PalmTrain_EventScript_PlaceAtJuran::
# 58 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_CheckWaiting
# 59 "data/scripts/palm_train.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PalmTrain_EventScript_PlaceAtJuran_2
PalmTrain_EventScript_PlaceAtJuran_1:
	return

PalmTrain_EventScript_PlaceAtJuran_2:
# 60 "data/scripts/palm_train.pory"
	setflag FLAG_TEMP_1
	goto PalmTrain_EventScript_PlaceAtJuran_1


PalmTrain_EventScript_Attendant::
# 66 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_CheckWaiting
# 67 "data/scripts/palm_train.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmTrain_EventScript_Attendant_2
# 74 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_PALM_CORRAL_DONE, PalmTrain_EventScript_Attendant_7
PalmTrain_EventScript_Attendant_4:
# 80 "data/scripts/palm_train.pory"
	goto TosaRail_EventScript_PlatformAttendant
	return

PalmTrain_EventScript_Attendant_2:
# 68 "data/scripts/palm_train.pory"
	lock
# 69 "data/scripts/palm_train.pory"
	faceplayer
# 70 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Attendant_Text_0
# 71 "data/scripts/palm_train.pory"
	release
	end

PalmTrain_EventScript_Attendant_5:
# 75 "data/scripts/palm_train.pory"
	lock
# 76 "data/scripts/palm_train.pory"
	faceplayer
# 77 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Attendant_Text_1
# 78 "data/scripts/palm_train.pory"
	closemessage
	goto PalmTrain_EventScript_Attendant_4

PalmTrain_EventScript_Attendant_6:
# 74 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_TRAIN_UNLOCK_CORRAL_CITY, PalmTrain_EventScript_Attendant_5
	goto PalmTrain_EventScript_Attendant_4

PalmTrain_EventScript_Attendant_7:
# 74 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_VISITED_SOOTOPOLIS_CITY, PalmTrain_EventScript_Attendant_6
	goto PalmTrain_EventScript_Attendant_4


PalmTrain_EventScript_Meet::
# 84 "data/scripts/palm_train.pory"
	lockall
# 85 "data/scripts/palm_train.pory"
	setflag FLAG_PALM_CORRAL_CALL
# 86 "data/scripts/palm_train.pory"
	applymovement LOCALID_JURAN_PLATFORM_PALM, Common_Movement_FacePlayer
# 87 "data/scripts/palm_train.pory"
	waitmovement 0
# 88 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Meet_Text_0, MSGBOX_YESNO
# 89 "data/scripts/palm_train.pory"
	compare VAR_RESULT, YES
	goto_if_ne PalmTrain_EventScript_Meet_2
# 95 "data/scripts/palm_train.pory"
	closemessage
# 96 "data/scripts/palm_train.pory"
	applymovement LOCALID_JURAN_PLATFORM_PALM, PalmTrain_EventScript_Meet_Movement_0
# 97 "data/scripts/palm_train.pory"
	waitmovement 0
# 98 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Meet_Text_2
# 99 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Meet_Text_3
# 100 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Meet_Text_4
# 101 "data/scripts/palm_train.pory"
	closemessage
# 102 "data/scripts/palm_train.pory"
	applymovement LOCALID_JURAN_PLATFORM_ATTENDANT, PalmTrain_EventScript_Meet_Movement_1
# 103 "data/scripts/palm_train.pory"
	waitmovement 0
# 104 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Meet_Text_5
# 105 "data/scripts/palm_train.pory"
	closemessage
# 106 "data/scripts/palm_train.pory"
	hidefollower
# 108 "data/scripts/palm_train.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 109 "data/scripts/palm_train.pory"
	compare VAR_0x8005, 5
	goto_if_eq PalmTrain_EventScript_Meet_5
# 112 "data/scripts/palm_train.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PalmTrain_EventScript_Meet_Movement_3
PalmTrain_EventScript_Meet_4:
# 114 "data/scripts/palm_train.pory"
	waitmovement 0
# 115 "data/scripts/palm_train.pory"
	applymovement LOCALID_JURAN_PLATFORM_PALM, PalmTrain_EventScript_Meet_Movement_3
# 116 "data/scripts/palm_train.pory"
	waitmovement 0
# 117 "data/scripts/palm_train.pory"
	setflag FLAG_PALM_CORRAL_BOARDED
# 118 "data/scripts/palm_train.pory"
	setvar VAR_0x8004, TRAIN_STATION_CORRAL_CITY
# 119 "data/scripts/palm_train.pory"
	setvar VAR_0x8005, TRUE
# 120 "data/scripts/palm_train.pory"
	setvar VAR_0x8006, LOCALID_JURAN_PLATFORM_PALM
# 121 "data/scripts/palm_train.pory"
	special TrainTravel_DepartWithCompanion
# 122 "data/scripts/palm_train.pory"
	waitstate
	end

PalmTrain_EventScript_Meet_2:
# 90 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Meet_Text_1
# 91 "data/scripts/palm_train.pory"
	closemessage
# 92 "data/scripts/palm_train.pory"
	releaseall
	end

PalmTrain_EventScript_Meet_5:
# 110 "data/scripts/palm_train.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PalmTrain_EventScript_Meet_Movement_2
	goto PalmTrain_EventScript_Meet_4


PalmTrain_EventScript_Ride::
# 129 "data/scripts/palm_train.pory"
	lockall
# 130 "data/scripts/palm_train.pory"
	setvar VAR_TEMP_1, 0
# 131 "data/scripts/palm_train.pory"
	delay 60
# 132 "data/scripts/palm_train.pory"
	applymovement LOCALID_CARRIAGE_PALM, PalmTrain_EventScript_Ride_Movement_0
# 133 "data/scripts/palm_train.pory"
	waitmovement 0
# 134 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_0
# 135 "data/scripts/palm_train.pory"
	closemessage
# 136 "data/scripts/palm_train.pory"
	delay 40
# 137 "data/scripts/palm_train.pory"
	applymovement LOCALID_CARRIAGE_PALM, PalmTrain_EventScript_Ride_Movement_1
# 138 "data/scripts/palm_train.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PalmTrain_EventScript_Ride_Movement_2
# 139 "data/scripts/palm_train.pory"
	waitmovement 0
# 140 "data/scripts/palm_train.pory"
	message PalmTrain_EventScript_Ride_Text_1
# 141 "data/scripts/palm_train.pory"
	waitmessage
# 142 "data/scripts/palm_train.pory"
	dynmultichoice 10, 5, TRUE, 3, 0, DYN_MULTICHOICE_CB_NONE, PalmTrain_EventScript_Ride_Text_2, PalmTrain_EventScript_Ride_Text_3, PalmTrain_EventScript_Ride_Text_4
# 143 "data/scripts/palm_train.pory"
	switch VAR_RESULT
# 144 "data/scripts/palm_train.pory"
	case 0, PalmTrain_EventScript_Ride_3
# 145 "data/scripts/palm_train.pory"
	case 1, PalmTrain_EventScript_Ride_4
# 146 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_7
PalmTrain_EventScript_Ride_1:
# 148 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_AboutPokedex
# 149 "data/scripts/palm_train.pory"
	closemessage
# 150 "data/scripts/palm_train.pory"
	applymovement LOCALID_CARRIAGE_PALM, PalmTrain_EventScript_Ride_Movement_3
# 151 "data/scripts/palm_train.pory"
	waitmovement 0
# 152 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_8
# 153 "data/scripts/palm_train.pory"
	closemessage
# 154 "data/scripts/palm_train.pory"
	applymovement LOCALID_CARRIAGE_PALM, PalmTrain_EventScript_Ride_Movement_4
# 155 "data/scripts/palm_train.pory"
	waitmovement 0
# 156 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_9
# 158 "data/scripts/palm_train.pory"
	setvar VAR_TEMP_3, 0
# 159 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_AboutPetition
# 160 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_AboutTycoonLee
# 161 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_AboutPinestamp
# 162 "data/scripts/palm_train.pory"
	compare VAR_TEMP_3, 3
	goto_if_lt PalmTrain_EventScript_Ride_7
PalmTrain_EventScript_Ride_6:
# 165 "data/scripts/palm_train.pory"
	compare VAR_TEMP_3, 0
	goto_if_eq PalmTrain_EventScript_Ride_10
PalmTrain_EventScript_Ride_9:
# 168 "data/scripts/palm_train.pory"
	bufferleadmonspeciesname STR_VAR_1
# 169 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_11
# 170 "data/scripts/palm_train.pory"
	closemessage
# 171 "data/scripts/palm_train.pory"
	delay 40
# 172 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_12
# 173 "data/scripts/palm_train.pory"
	closemessage
# 174 "data/scripts/palm_train.pory"
	delay 30
# 175 "data/scripts/palm_train.pory"
	playse SE_TRAIN_DOOR_CHIME
# 176 "data/scripts/palm_train.pory"
	delay 70
# 177 "data/scripts/palm_train.pory"
	applymovement LOCALID_CARRIAGE_PALM, PalmTrain_EventScript_Ride_Movement_5
# 178 "data/scripts/palm_train.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PalmTrain_EventScript_Ride_Movement_5
# 179 "data/scripts/palm_train.pory"
	waitmovement 0
# 180 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_13
# 181 "data/scripts/palm_train.pory"
	closemessage
# 182 "data/scripts/palm_train.pory"
	setvar VAR_0x8004, TRAIN_STATION_CORRAL_CITY
# 183 "data/scripts/palm_train.pory"
	setvar VAR_0x8006, LOCALID_CORRAL_PLATFORM_PALM
# 184 "data/scripts/palm_train.pory"
	special TrainTravel_LeaveCarriage
# 185 "data/scripts/palm_train.pory"
	waitstate
	end

PalmTrain_EventScript_Ride_3:
# 144 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_5
	goto PalmTrain_EventScript_Ride_1

PalmTrain_EventScript_Ride_4:
# 145 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_6
	goto PalmTrain_EventScript_Ride_1

PalmTrain_EventScript_Ride_7:
# 163 "data/scripts/palm_train.pory"
	call PalmTrain_EventScript_AboutChoisShip
	goto PalmTrain_EventScript_Ride_6

PalmTrain_EventScript_Ride_10:
# 166 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Ride_Text_10
	goto PalmTrain_EventScript_Ride_9


PalmTrain_EventScript_AboutPokedex:
# 190 "data/scripts/palm_train.pory"
	setvar VAR_0x8004, 1
# 191 "data/scripts/palm_train.pory"
	specialvar VAR_RESULT, ScriptGetPokedexInfo
# 192 "data/scripts/palm_train.pory"
	buffernumberstring STR_VAR_1, VAR_0x8006
# 193 "data/scripts/palm_train.pory"
	compare VAR_0x8006, 25
	goto_if_lt PalmTrain_EventScript_AboutPokedex_2
# 195 "data/scripts/palm_train.pory"
	compare VAR_0x8006, 70
	goto_if_lt PalmTrain_EventScript_AboutPokedex_3
# 198 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPokedex_Text_2
PalmTrain_EventScript_AboutPokedex_1:
	return

PalmTrain_EventScript_AboutPokedex_2:
# 194 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPokedex_Text_0
	goto PalmTrain_EventScript_AboutPokedex_1

PalmTrain_EventScript_AboutPokedex_3:
# 196 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPokedex_Text_1
	goto PalmTrain_EventScript_AboutPokedex_1


PalmTrain_EventScript_AboutPetition:
# 204 "data/scripts/palm_train.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq PalmTrain_EventScript_AboutPetition_2
# 206 "data/scripts/palm_train.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq PalmTrain_EventScript_AboutPetition_3
# 208 "data/scripts/palm_train.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_eq PalmTrain_EventScript_AboutPetition_4
	return

PalmTrain_EventScript_AboutPetition_1:
# 213 "data/scripts/palm_train.pory"
	addvar VAR_TEMP_3, 1
	return

PalmTrain_EventScript_AboutPetition_2:
# 205 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPetition_Text_0
	goto PalmTrain_EventScript_AboutPetition_1

PalmTrain_EventScript_AboutPetition_3:
# 207 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPetition_Text_1
	goto PalmTrain_EventScript_AboutPetition_1

PalmTrain_EventScript_AboutPetition_4:
# 209 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPetition_Text_2
	goto PalmTrain_EventScript_AboutPetition_1


PalmTrain_EventScript_AboutTycoonLee:
# 218 "data/scripts/palm_train.pory"
	callnative JuranCasino_GetState
# 219 "data/scripts/palm_train.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge PalmTrain_EventScript_AboutTycoonLee_2
# 221 "data/scripts/palm_train.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PalmTrain_EventScript_AboutTycoonLee_3
# 223 "data/scripts/palm_train.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_REFUSED
	goto_if_eq PalmTrain_EventScript_AboutTycoonLee_4
# 225 "data/scripts/palm_train.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_ENDED
	goto_if_eq PalmTrain_EventScript_AboutTycoonLee_5
	return

PalmTrain_EventScript_AboutTycoonLee_1:
# 230 "data/scripts/palm_train.pory"
	addvar VAR_TEMP_3, 1
	return

PalmTrain_EventScript_AboutTycoonLee_2:
# 220 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutTycoonLee_Text_0
	goto PalmTrain_EventScript_AboutTycoonLee_1

PalmTrain_EventScript_AboutTycoonLee_3:
# 222 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutTycoonLee_Text_1
	goto PalmTrain_EventScript_AboutTycoonLee_1

PalmTrain_EventScript_AboutTycoonLee_4:
# 224 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutTycoonLee_Text_2
	goto PalmTrain_EventScript_AboutTycoonLee_1

PalmTrain_EventScript_AboutTycoonLee_5:
# 226 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutTycoonLee_Text_3
	goto PalmTrain_EventScript_AboutTycoonLee_1


PalmTrain_EventScript_AboutPinestamp:
# 235 "data/scripts/palm_train.pory"
	callnative Ranch_GetState
# 236 "data/scripts/palm_train.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmTrain_EventScript_AboutPinestamp_2
# 241 "data/scripts/palm_train.pory"
	callnative Allotment_GetState
# 242 "data/scripts/palm_train.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PalmTrain_EventScript_AboutPinestamp_5
PalmTrain_EventScript_AboutPinestamp_4:
	return

PalmTrain_EventScript_AboutPinestamp_2:
# 237 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPinestamp_Text_0
# 238 "data/scripts/palm_train.pory"
	addvar VAR_TEMP_3, 1
	return

PalmTrain_EventScript_AboutPinestamp_5:
# 243 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutPinestamp_Text_1
# 244 "data/scripts/palm_train.pory"
	addvar VAR_TEMP_3, 1
	goto PalmTrain_EventScript_AboutPinestamp_4


PalmTrain_EventScript_AboutChoisShip:
# 250 "data/scripts/palm_train.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_ge PalmTrain_EventScript_AboutChoisShip_2
PalmTrain_EventScript_AboutChoisShip_1:
	return

PalmTrain_EventScript_AboutChoisShip_2:
# 251 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_AboutChoisShip_Text_0
# 252 "data/scripts/palm_train.pory"
	addvar VAR_TEMP_3, 1
	goto PalmTrain_EventScript_AboutChoisShip_1


PalmTrain_EventScript_PlaceAtCorral::
# 260 "data/scripts/palm_train.pory"
	goto_if_set FLAG_PALM_CORRAL_BOARDED, PalmTrain_EventScript_PlaceAtCorral_4
PalmTrain_EventScript_PlaceAtCorral_3:
# 263 "data/scripts/palm_train.pory"
	setflag FLAG_TEMP_1
PalmTrain_EventScript_PlaceAtCorral_1:
	return

PalmTrain_EventScript_PlaceAtCorral_2:
# 261 "data/scripts/palm_train.pory"
	setvar VAR_TEMP_1, 1
	goto PalmTrain_EventScript_PlaceAtCorral_1

PalmTrain_EventScript_PlaceAtCorral_4:
# 260 "data/scripts/palm_train.pory"
	goto_if_unset FLAG_PALM_CORRAL_DONE, PalmTrain_EventScript_PlaceAtCorral_2
	goto PalmTrain_EventScript_PlaceAtCorral_3


PalmTrain_EventScript_Goodbye::
# 269 "data/scripts/palm_train.pory"
	lockall
# 270 "data/scripts/palm_train.pory"
	setvar VAR_TEMP_1, 0
# 271 "data/scripts/palm_train.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PalmTrain_EventScript_Goodbye_Movement_0
# 272 "data/scripts/palm_train.pory"
	waitmovement 0
# 273 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Goodbye_Text_0
# 274 "data/scripts/palm_train.pory"
	msgbox PalmTrain_EventScript_Goodbye_Text_1
# 275 "data/scripts/palm_train.pory"
	closemessage
# 276 "data/scripts/palm_train.pory"
	applymovement LOCALID_CORRAL_PLATFORM_PALM, PalmTrain_EventScript_Goodbye_Movement_1
# 277 "data/scripts/palm_train.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PalmTrain_EventScript_Goodbye_Movement_2
# 278 "data/scripts/palm_train.pory"
	waitmovement LOCALID_CORRAL_PLATFORM_PALM
# 279 "data/scripts/palm_train.pory"
	removeobject LOCALID_CORRAL_PLATFORM_PALM
# 280 "data/scripts/palm_train.pory"
	waitmovement 0
# 281 "data/scripts/palm_train.pory"
	settrainstation TRAIN_STATION_POKETOPIA_GATE, TRAIN_ACCESS_OPEN
# 282 "data/scripts/palm_train.pory"
	settrainstation TRAIN_STATION_CORRAL_CITY, TRAIN_ACCESS_OPEN
# 283 "data/scripts/palm_train.pory"
	setflag FLAG_PALM_CORRAL_DONE
# 284 "data/scripts/palm_train.pory"
	releaseall
	end


# 96 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Meet_Movement_0:
# 96 "data/scripts/palm_train.pory"
	face_right
# 96 "data/scripts/palm_train.pory"
	delay_16
	step_end

# 102 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Meet_Movement_1:
# 102 "data/scripts/palm_train.pory"
	face_down
# 102 "data/scripts/palm_train.pory"
	delay_16
# 102 "data/scripts/palm_train.pory"
	delay_16
# 102 "data/scripts/palm_train.pory"
	delay_16
# 102 "data/scripts/palm_train.pory"
	face_left
	step_end

# 110 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Meet_Movement_2:
# 110 "data/scripts/palm_train.pory"
	walk_down
# 110 "data/scripts/palm_train.pory"
	face_up
	step_end

# 112 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Meet_Movement_3:
# 112 "data/scripts/palm_train.pory"
	walk_left
# 112 "data/scripts/palm_train.pory"
	face_up
	step_end

# 132 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Ride_Movement_0:
# 132 "data/scripts/palm_train.pory"
	face_left
# 132 "data/scripts/palm_train.pory"
	delay_16
# 132 "data/scripts/palm_train.pory"
	face_right
# 132 "data/scripts/palm_train.pory"
	delay_16
# 132 "data/scripts/palm_train.pory"
	face_down
	step_end

# 137 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Ride_Movement_1:
# 137 "data/scripts/palm_train.pory"
	face_left
	step_end

# 138 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Ride_Movement_2:
# 138 "data/scripts/palm_train.pory"
	delay_8
# 138 "data/scripts/palm_train.pory"
	face_right
	step_end

# 150 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Ride_Movement_3:
# 150 "data/scripts/palm_train.pory"
	face_up
# 150 "data/scripts/palm_train.pory"
	delay_16
# 150 "data/scripts/palm_train.pory"
	delay_16
# 150 "data/scripts/palm_train.pory"
	delay_16
# 150 "data/scripts/palm_train.pory"
	delay_16
	step_end

# 154 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Ride_Movement_4:
# 154 "data/scripts/palm_train.pory"
	delay_16
# 154 "data/scripts/palm_train.pory"
	delay_16
# 154 "data/scripts/palm_train.pory"
	face_left
	step_end

# 177 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Ride_Movement_5:
# 177 "data/scripts/palm_train.pory"
	face_down
	step_end

# 271 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Goodbye_Movement_0:
# 271 "data/scripts/palm_train.pory"
	face_right
	step_end

# 276 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Goodbye_Movement_1:
# 276 "data/scripts/palm_train.pory"
	walk_down
# 276 "data/scripts/palm_train.pory"
	walk_down
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
# 276 "data/scripts/palm_train.pory"
	walk_left
	step_end

# 277 "data/scripts/palm_train.pory"
PalmTrain_EventScript_Goodbye_Movement_2:
# 277 "data/scripts/palm_train.pory"
	delay_16
# 277 "data/scripts/palm_train.pory"
	delay_16
# 277 "data/scripts/palm_train.pory"
	face_down
# 277 "data/scripts/palm_train.pory"
	delay_16
# 277 "data/scripts/palm_train.pory"
	face_left
	step_end

PalmTrain_EventScript_Attendant_Text_0:
# 70 "data/scripts/palm_train.pory"
	.string "One moment, please. I think this\n"
	.string "gentleman's waiting for you.$"

PalmTrain_EventScript_Attendant_Text_1:
# 77 "data/scripts/palm_train.pory"
	.string "The sea line to Pokétopia and Corral\n"
	.string "City is shut while they check the\l"
	.string "bridge. The other lines are running.$"

PalmTrain_EventScript_Meet_Text_0:
# 88 "data/scripts/palm_train.pory"
	.string "{PLAYER}! There you are. How have\n"
	.string "you… No, don't tell me yet. Save it for\l"
	.string "the train.\p"
	.string "Corral City is right across the water.\n"
	.string "Are you ready to go?$"

PalmTrain_EventScript_Meet_Text_1:
# 90 "data/scripts/palm_train.pory"
	.string "Take your time. The sea isn't going\n"
	.string "anywhere.$"

PalmTrain_EventScript_Meet_Text_2:
# 98 "data/scripts/palm_train.pory"
	.string "Two for Corral City, please.$"

PalmTrain_EventScript_Meet_Text_3:
# 99 "data/scripts/palm_train.pory"
	.string "Guard: I'm sorry, sir. Nobody goes out\n"
	.string "on the sea line until the bridge is\l"
	.string "passed as safe.$"

PalmTrain_EventScript_Meet_Text_4:
# 100 "data/scripts/palm_train.pory"
	.string "Palm: It was passed this morning. Here's\n"
	.string "the report. I wrote the chapter on\l"
	.string "barnacles.$"

PalmTrain_EventScript_Meet_Text_5:
# 104 "data/scripts/palm_train.pory"
	.string "Guard: …So you did. All fourteen pages\n"
	.string "of it.\p"
	.string "Guard: You'll be the first ones across,\n"
	.string "then. Stand back from the edge, please!$"

PalmTrain_EventScript_Ride_Text_0:
# 134 "data/scripts/palm_train.pory"
	.string "A whole train to ourselves! I should\n"
	.string "write about barnacles more often.$"

PalmTrain_EventScript_Ride_Text_1:
# 140 "data/scripts/palm_train.pory"
	.string "So, {PLAYER}. You've seen a good deal\n"
	.string "of Tosa by now. How are you finding it?$"

PalmTrain_EventScript_Ride_Text_2:
# 142 "data/scripts/palm_train.pory"
	.string "It's beautiful.$"

PalmTrain_EventScript_Ride_Text_3:
# 142 "data/scripts/palm_train.pory"
	.string "It's hard work.$"

PalmTrain_EventScript_Ride_Text_4:
# 142 "data/scripts/palm_train.pory"
	.string "It's not what I expected.$"

PalmTrain_EventScript_Ride_Text_5:
# 144 "data/scripts/palm_train.pory"
	.string "It is, isn't it? I came here to study for\n"
	.string "one summer. That was a very long time\l"
	.string "ago.$"

PalmTrain_EventScript_Ride_Text_6:
# 145 "data/scripts/palm_train.pory"
	.string "It is. I won't pretend it isn't. But look\n"
	.string "how far you've come since the day you\l"
	.string "walked into my lab.$"

PalmTrain_EventScript_Ride_Text_7:
# 146 "data/scripts/palm_train.pory"
	.string "No. The brochures do leave a few things\n"
	.string "out. I'm glad that you've seen it as it\l"
	.string "really is.$"

PalmTrain_EventScript_Ride_Text_8:
# 152 "data/scripts/palm_train.pory"
	.string "You can't see the plant from this side.\n"
	.string "I keep looking for it anyway.$"

PalmTrain_EventScript_Ride_Text_9:
# 156 "data/scripts/palm_train.pory"
	.string "I spent years writing letters about\n"
	.string "that stretch of coast. You ran in and\l"
	.string "got people out of it. I know which did\l"
	.string "more good.$"

PalmTrain_EventScript_Ride_Text_10:
# 166 "data/scripts/palm_train.pory"
	.string "You've gone from one Gym to the next,\n"
	.string "haven't you? There's no harm in that.\l"
	.string "But the best things in Tosa tend to be\l"
	.string "down a side road.$"

PalmTrain_EventScript_Ride_Text_11:
# 169 "data/scripts/palm_train.pory"
	.string "Your {STR_VAR_1} looks well, too.\n"
	.string "That tells me more about a Trainer than\l"
	.string "any Badge does.$"

PalmTrain_EventScript_Ride_Text_12:
# 172 "data/scripts/palm_train.pory"
	.string "I asked you here to count Pokémon,\n"
	.string "{PLAYER}. That's all I asked.\p"
	.string "You've done a great deal more than\n"
	.string "that. Thank you.$"

PalmTrain_EventScript_Ride_Text_13:
# 180 "data/scripts/palm_train.pory"
	.string "Ah! That'll be us. Mind the gap.$"

PalmTrain_EventScript_AboutPokedex_Text_0:
# 194 "data/scripts/palm_train.pory"
	.string "A bell rings in the lab whenever you\n"
	.string "catch something new. It's been rather a\l"
	.string "quiet bell, so far. There's no hurry!$"

PalmTrain_EventScript_AboutPokedex_Text_1:
# 196 "data/scripts/palm_train.pory"
	.string "A bell rings in the lab whenever you\n"
	.string "catch something new. {STR_VAR_1}\l"
	.string "times, so far! My assistant jumps at\l"
	.string "every one.$"

PalmTrain_EventScript_AboutPokedex_Text_2:
# 198 "data/scripts/palm_train.pory"
	.string "A bell rings in the lab whenever you\n"
	.string "catch something new. {STR_VAR_1}\l"
	.string "times, so far! My assistant has put a\l"
	.string "sock in it.$"

PalmTrain_EventScript_AboutPetition_Text_0:
# 205 "data/scripts/palm_train.pory"
	.string "I saw your name on the petition, under\n"
	.string "mine. It isn't easy to say no when\l"
	.string "people are thirsty. I know that it cost\l"
	.string "you something.$"

PalmTrain_EventScript_AboutPetition_Text_1:
# 207 "data/scripts/palm_train.pory"
	.string "I saw your name on the petition, in the\n"
	.string "other column. No, don't look like that!\l"
	.string "People are thirsty, and you didn't look\l"
	.string "away. I wish there'd been a third column.$"

PalmTrain_EventScript_AboutPetition_Text_2:
# 209 "data/scripts/palm_train.pory"
	.string "There's a petition going round, about\n"
	.string "digging for water in the Reserve. Read\l"
	.string "it twice before you sign it. Whichever\l"
	.string "way you sign.$"

PalmTrain_EventScript_AboutTycoonLee_Text_0:
# 220 "data/scripts/palm_train.pory"
	.string "They say that Tycoon Lee left Tosa in a\n"
	.string "hurry, and that a young Trainer had\l"
	.string "something to do with it. I don't suppose\l"
	.string "you'd know who?$"

PalmTrain_EventScript_AboutTycoonLee_Text_1:
# 222 "data/scripts/palm_train.pory"
	.string "I hear that you're growing vegetables\n"
	.string "for Grand Table. They do pay on time.\l"
	.string "Just keep an eye on what else they ask\l"
	.string "for.$"

PalmTrain_EventScript_AboutTycoonLee_Text_2:
# 224 "data/scripts/palm_train.pory"
	.string "Tycoon Lee made you an offer, and you\n"
	.string "turned it down? Hah! I'd have paid to\l"
	.string "see that face.$"

PalmTrain_EventScript_AboutTycoonLee_Text_3:
# 226 "data/scripts/palm_train.pory"
	.string "You tore up a contract with Tycoon\n"
	.string "Lee? Half of Juran City would like to\l"
	.string "shake your hand.$"

PalmTrain_EventScript_AboutPinestamp_Text_0:
# 237 "data/scripts/palm_train.pory"
	.string "And you've a ranch now, out by\n"
	.string "Pinestamp! Pokémon with room to run\l"
	.string "about. If I could put that in a report,\l"
	.string "I'd never need to write another.$"

PalmTrain_EventScript_AboutPinestamp_Text_1:
# 243 "data/scripts/palm_train.pory"
	.string "Is that soil under your nails? Uncle\n"
	.string "Seng told me that he'd found somebody\l"
	.string "for his allotment. He didn't say that it\l"
	.string "was you!$"

PalmTrain_EventScript_AboutChoisShip_Text_0:
# 251 "data/scripts/palm_train.pory"
	.string "Oh, and there's a ship at Tosa Port\n"
	.string "that's carrying rice again, with a star\l"
	.string "sanded off her bow. Nobody will tell me\l"
	.string "why. They only say to ask you.$"

PalmTrain_EventScript_Goodbye_Text_0:
# 273 "data/scripts/palm_train.pory"
	.string "Smell that? Salt, sun cream, and\n"
	.string "somebody frying something. That's\l"
	.string "Corral City.\p"
	.string "I'll be out on the reef with a bucket\n"
	.string "and a notebook. You'll want to meet\l"
	.string "Marina. She runs the Gym, and she knows\l"
	.string "this water better than any book of\l"
	.string "mine.$"

PalmTrain_EventScript_Goodbye_Text_1:
# 274 "data/scripts/palm_train.pory"
	.string "The trains will be running both ways\n"
	.string "from now on. Do have a swim, {PLAYER}.\l"
	.string "Call it research!$"

PalmTrain_Text_Call::
# 43 "data/scripts/palm_train.pory"
	.string "PALM: {PLAYER}, it's Palm! I've\n"
	.string "just heard about the plant. I'm\l"
	.string "so glad that you're in one piece.\p"
	.string "I'm off to Corral City to see how\n"
	.string "the reef is doing, and I'd love\l"
	.string "some company.\p"
	.string "Come and find me at Juran City's\n"
	.string "station. I'll be down on the\l"
	.string "platform.$"
