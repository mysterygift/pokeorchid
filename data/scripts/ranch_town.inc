RanchTown_EventScript_OpenPage::
# 9 "data/scripts/ranch_town.pory"
	setvar VAR_0x8004, 0
# 10 "data/scripts/ranch_town.pory"
	closemessage
# 11 "data/scripts/ranch_town.pory"
	fadescreen FADE_TO_BLACK
# 12 "data/scripts/ranch_town.pory"
	callnative Ranch_OpenTownScreen
# 13 "data/scripts/ranch_town.pory"
	waitstate
RanchTown_EventScript_OpenPage_2:
# 14 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, RANCH_SCREEN_CLOSED
	goto_if_ne RanchTown_EventScript_OpenPage_3
	return

RanchTown_EventScript_OpenPage_3:
# 15 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 16 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, RANCH_SCREEN_CONTRACT
	goto_if_eq RanchTown_EventScript_OpenPage_6
# 19 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Project
# 20 "data/scripts/ranch_town.pory"
	subvar VAR_0x8009, RANCH_PROJECT_FIRST - RANCH_CONTRACT_COUNT
RanchTown_EventScript_OpenPage_5:
# 22 "data/scripts/ranch_town.pory"
	closemessage
# 23 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 24 "data/scripts/ranch_town.pory"
	fadescreen FADE_TO_BLACK
# 25 "data/scripts/ranch_town.pory"
	callnative Ranch_OpenTownScreen
# 26 "data/scripts/ranch_town.pory"
	waitstate
	goto RanchTown_EventScript_OpenPage_2

RanchTown_EventScript_OpenPage_6:
# 17 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Contract
	goto RanchTown_EventScript_OpenPage_5


RanchTown_EventScript_Contract:
# 33 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 34 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetOfferHere
# 35 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Contract_Text_0
# 36 "data/scripts/ranch_town.pory"
	waitmessage
# 37 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Ask
# 38 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_ne RanchTown_EventScript_Contract_2
# 42 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 43 "data/scripts/ranch_town.pory"
	callnative RanchTown_SignHere
# 44 "data/scripts/ranch_town.pory"
	playse SE_SUCCESS
# 45 "data/scripts/ranch_town.pory"
	waitse
# 46 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Contract_Text_2
	return

RanchTown_EventScript_Contract_2:
# 39 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Contract_Text_1
	return


RanchTown_EventScript_Project:
# 52 "data/scripts/ranch_town.pory"
	showmoneybox 17, 0
# 53 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 54 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetProjectHere
# 55 "data/scripts/ranch_town.pory"
	switch VAR_0x8009
# 56 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_LAMPS, RanchTown_EventScript_Project_3
# 58 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_GARDEN, RanchTown_EventScript_Project_4
# 61 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_2
RanchTown_EventScript_Project_1:
# 63 "data/scripts/ranch_town.pory"
	waitmessage
# 64 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Ask
# 65 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_ne RanchTown_EventScript_Project_7
# 70 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 71 "data/scripts/ranch_town.pory"
	callnative RanchTown_PayHere
# 72 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_ne RanchTown_EventScript_Project_10
# 77 "data/scripts/ranch_town.pory"
	playse SE_SHOP
# 78 "data/scripts/ranch_town.pory"
	updatemoneybox
# 79 "data/scripts/ranch_town.pory"
	waitse
# 80 "data/scripts/ranch_town.pory"
	hidemoneybox
# 81 "data/scripts/ranch_town.pory"
	playfanfare MUS_OBTAIN_ITEM
# 82 "data/scripts/ranch_town.pory"
	switch VAR_0x8009
# 83 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_LAMPS, RanchTown_EventScript_Project_14
# 84 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_GARDEN, RanchTown_EventScript_Project_15
# 85 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_7
RanchTown_EventScript_Project_12:
# 87 "data/scripts/ranch_town.pory"
	waitfanfare
# 88 "data/scripts/ranch_town.pory"
	waitmessage
# 89 "data/scripts/ranch_town.pory"
	switch VAR_0x8009
# 90 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_LAMPS, RanchTown_EventScript_Project_19
# 91 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_GARDEN, RanchTown_EventScript_Project_20
# 92 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_10
RanchTown_EventScript_Project_17:
	return

RanchTown_EventScript_Project_3:
# 57 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_0
	goto RanchTown_EventScript_Project_1

RanchTown_EventScript_Project_4:
# 59 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_1
	goto RanchTown_EventScript_Project_1

RanchTown_EventScript_Project_7:
# 66 "data/scripts/ranch_town.pory"
	hidemoneybox
# 67 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_3
	return

RanchTown_EventScript_Project_10:
# 73 "data/scripts/ranch_town.pory"
	hidemoneybox
# 74 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_4
	return

RanchTown_EventScript_Project_14:
# 83 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_5
	goto RanchTown_EventScript_Project_12

RanchTown_EventScript_Project_15:
# 84 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_6
	goto RanchTown_EventScript_Project_12

RanchTown_EventScript_Project_19:
# 90 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_8
	goto RanchTown_EventScript_Project_17

RanchTown_EventScript_Project_20:
# 91 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_9
	goto RanchTown_EventScript_Project_17


RanchTown_EventScript_Ask:
# 99 "data/scripts/ranch_town.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, RanchTown_EventScript_Ask_Text_0, RanchTown_EventScript_Ask_Text_1
	return


RanchTown_EventScript_TellLevel::
# 107 "data/scripts/ranch_town.pory"
	callnative RanchTown_TellLevelHere
# 108 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq RanchTown_EventScript_TellLevel_2
# 111 "data/scripts/ranch_town.pory"
	switch VAR_0x8005
# 112 "data/scripts/ranch_town.pory"
	case 2, RanchTown_EventScript_TellLevel_6
# 113 "data/scripts/ranch_town.pory"
	case 3, RanchTown_EventScript_TellLevel_7
# 114 "data/scripts/ranch_town.pory"
	case 4, RanchTown_EventScript_TellLevel_8
# 115 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_3
RanchTown_EventScript_TellLevel_4:
	return

RanchTown_EventScript_TellLevel_2:
	return

RanchTown_EventScript_TellLevel_6:
# 112 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_0
	goto RanchTown_EventScript_TellLevel_4

RanchTown_EventScript_TellLevel_7:
# 113 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_1
	goto RanchTown_EventScript_TellLevel_4

RanchTown_EventScript_TellLevel_8:
# 114 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_2
	goto RanchTown_EventScript_TellLevel_4


RanchTown_EventScript_GardenChild::
# 139 "data/scripts/ranch_town.pory"
	lock
# 140 "data/scripts/ranch_town.pory"
	faceplayer
# 141 "data/scripts/ranch_town.pory"
	callnative RanchTown_TakeCropsHere
# 142 "data/scripts/ranch_town.pory"
	switch VAR_RESULT
# 143 "data/scripts/ranch_town.pory"
	case RANCH_GARDEN_CROPS, RanchTown_EventScript_GardenChild_3
# 150 "data/scripts/ranch_town.pory"
	case RANCH_GARDEN_STORE_FULL, RanchTown_EventScript_GardenChild_4
# 153 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_4
RanchTown_EventScript_GardenChild_1:
# 155 "data/scripts/ranch_town.pory"
	release
	end

RanchTown_EventScript_GardenChild_3:
# 144 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_0
# 145 "data/scripts/ranch_town.pory"
	playfanfare MUS_OBTAIN_ITEM
# 146 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_GardenChild_Text_1
# 147 "data/scripts/ranch_town.pory"
	waitfanfare
# 148 "data/scripts/ranch_town.pory"
	waitmessage
# 149 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_2
	goto RanchTown_EventScript_GardenChild_1

RanchTown_EventScript_GardenChild_4:
# 151 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_3
	goto RanchTown_EventScript_GardenChild_1


RanchTown_EventScript_GardenSign::
# 160 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetState
# 161 "data/scripts/ranch_town.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq RanchTown_EventScript_GardenSign_2
RanchTown_EventScript_GardenSign_1:
	end

RanchTown_EventScript_GardenSign_2:
# 162 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenSign_Text_0, MSGBOX_SIGN
	goto RanchTown_EventScript_GardenSign_1


RanchTown_EventScript_Tripper1::
# 168 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Tripper1_Text_0, MSGBOX_NPC
	return


RanchTown_EventScript_Tripper2::
# 172 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Tripper2_Text_0, MSGBOX_NPC
	return


RanchTown_EventScript_Tripper3::
# 176 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Tripper3_Text_0, MSGBOX_NPC
	return


RanchTown_EventScript_Niece::
# 184 "data/scripts/ranch_town.pory"
	lock
# 185 "data/scripts/ranch_town.pory"
	faceplayer
# 186 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 187 "data/scripts/ranch_town.pory"
	switch VAR_RESULT
# 188 "data/scripts/ranch_town.pory"
	case DAYCARE_EGG_WAITING, RanchTown_EventScript_Niece_3
# 190 "data/scripts/ranch_town.pory"
	case DAYCARE_NO_MONS, RanchTown_EventScript_Niece_4
# 198 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_HowTheyAre
# 199 "data/scripts/ranch_town.pory"
	dynmultipush RanchTown_EventScript_Niece_Text_2, 0
# 200 "data/scripts/ranch_town.pory"
	dynmultipush RanchTown_EventScript_Niece_Text_3, 1
# 201 "data/scripts/ranch_town.pory"
	dynmultipush RanchTown_EventScript_Niece_Text_4, MULTI_B_PRESSED
# 202 "data/scripts/ranch_town.pory"
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 203 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_eq RanchTown_EventScript_Niece_9
# 210 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 1
	goto_if_eq RanchTown_EventScript_Niece_10
# 213 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_6
RanchTown_EventScript_Niece_1:
# 216 "data/scripts/ranch_town.pory"
	release
	end

RanchTown_EventScript_Niece_3:
# 189 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_NiecesEgg
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_4:
# 191 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_0, MSGBOX_YESNO
# 192 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, YES
	goto_if_eq RanchTown_EventScript_Niece_6
# 195 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_1
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_6:
# 193 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_LeaveMon
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_9:
# 204 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 205 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_TWO_MONS
	goto_if_eq RanchTown_EventScript_Niece_14
# 208 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_LeaveMon
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_10:
# 211 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_TakeMon
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_14:
# 206 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_5
	goto RanchTown_EventScript_Niece_1


RanchTown_EventScript_HowTheyAre:
# 221 "data/scripts/ranch_town.pory"
	special GetDaycareMonNicknames
# 222 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 223 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_TWO_MONS
	goto_if_eq RanchTown_EventScript_HowTheyAre_2
# 230 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_HowTheyAre_Text_1
RanchTown_EventScript_HowTheyAre_1:
# 232 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_HowTheyAre_Text_2
# 233 "data/scripts/ranch_town.pory"
	waitmessage
	return

RanchTown_EventScript_HowTheyAre_2:
# 224 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_HowTheyAre_Text_0
# 225 "data/scripts/ranch_town.pory"
	special SetDaycareCompatibilityString
# 226 "data/scripts/ranch_town.pory"
	special ShowFieldMessageStringVar4
# 227 "data/scripts/ranch_town.pory"
	waitmessage
# 228 "data/scripts/ranch_town.pory"
	waitbuttonpress
	goto RanchTown_EventScript_HowTheyAre_1


RanchTown_EventScript_NiecesEgg:
# 238 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_0, MSGBOX_YESNO
# 239 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, NO
	goto_if_eq RanchTown_EventScript_NiecesEgg_2
# 243 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CalculatePlayerPartyCount
# 244 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq RanchTown_EventScript_NiecesEgg_5
# 248 "data/scripts/ranch_town.pory"
	playfanfare MUS_LEVEL_UP
# 249 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_NiecesEgg_Text_3
# 250 "data/scripts/ranch_town.pory"
	waitfanfare
# 251 "data/scripts/ranch_town.pory"
	waitbuttonpress
# 252 "data/scripts/ranch_town.pory"
	special GiveEggFromDaycare
# 253 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_4
	return

RanchTown_EventScript_NiecesEgg_2:
# 240 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_1
	return

RanchTown_EventScript_NiecesEgg_5:
# 245 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_2
	return


RanchTown_EventScript_LeaveMon:
# 258 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CountPartyNonEggMons
# 259 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 1
	goto_if_eq RanchTown_EventScript_LeaveMon_2
# 263 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_1
# 264 "data/scripts/ranch_town.pory"
	chooseboxmon SELECT_PC_MON_DAYCARE
# 265 "data/scripts/ranch_town.pory"
	waitstate
# 266 "data/scripts/ranch_town.pory"
	compare VAR_0x8004, PARTY_NOTHING_CHOSEN
	goto_if_eq RanchTown_EventScript_LeaveMon_5
# 270 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
# 271 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_eq RanchTown_EventScript_LeaveMon_8
# 275 "data/scripts/ranch_town.pory"
	specialvar VAR_0x8005, GetSelectedMonNicknameAndSpecies
# 276 "data/scripts/ranch_town.pory"
	waitse
# 277 "data/scripts/ranch_town.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 278 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_4
# 279 "data/scripts/ranch_town.pory"
	waitmoncry
# 280 "data/scripts/ranch_town.pory"
	special StoreSelectedPokemonInDaycare
# 281 "data/scripts/ranch_town.pory"
	callnative UpdateFollowingPokemon
# 282 "data/scripts/ranch_town.pory"
	incrementgamestat GAME_STAT_USED_DAYCARE
	return

RanchTown_EventScript_LeaveMon_2:
# 260 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_0
	return

RanchTown_EventScript_LeaveMon_5:
# 267 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_2
	return

RanchTown_EventScript_LeaveMon_8:
# 272 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_3
	return


RanchTown_EventScript_TakeMon:
# 287 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CalculatePlayerPartyCount
# 288 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq RanchTown_EventScript_TakeMon_2
# 292 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 293 "data/scripts/ranch_town.pory"
	setvar VAR_0x8004, 0
# 294 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_TWO_MONS
	goto_if_eq RanchTown_EventScript_TakeMon_5
RanchTown_EventScript_TakeMon_4:
# 302 "data/scripts/ranch_town.pory"
	special GetDaycareCostAndPrepareString
# 303 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_1, MSGBOX_YESNO
# 304 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, NO
	goto_if_eq RanchTown_EventScript_TakeMon_8
# 308 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, IsEnoughForCostInVar0x8005
# 309 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq RanchTown_EventScript_TakeMon_13
# 313 "data/scripts/ranch_town.pory"
	closemessage
# 314 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, TakePokemonFromDaycare
# 315 "data/scripts/ranch_town.pory"
	special SubtractMoneyFromVar0x8005
# 316 "data/scripts/ranch_town.pory"
	playse SE_SHOP
# 317 "data/scripts/ranch_town.pory"
	waitse
# 318 "data/scripts/ranch_town.pory"
	playmoncry VAR_RESULT, CRY_MODE_NORMAL
# 319 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_3
# 320 "data/scripts/ranch_town.pory"
	waitmoncry
# 321 "data/scripts/ranch_town.pory"
	callnative UpdateFollowingPokemon
# 322 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_4
	return

RanchTown_EventScript_TakeMon_2:
# 289 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_0
	return

RanchTown_EventScript_TakeMon_5:
# 295 "data/scripts/ranch_town.pory"
	special ShowDaycareLevelMenu
# 296 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 297 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_EXITED_LEVEL_MENU
	goto_if_eq RanchTown_EventScript_TakeMon_10
	goto RanchTown_EventScript_TakeMon_4

RanchTown_EventScript_TakeMon_8:
# 305 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_6
	return

RanchTown_EventScript_TakeMon_10:
# 298 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_6
	return

RanchTown_EventScript_TakeMon_13:
# 310 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_2
	return


RanchTown_EventScript_CargoAgent::
# 329 "data/scripts/ranch_town.pory"
	lock
# 330 "data/scripts/ranch_town.pory"
	faceplayer
# 331 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetCargoHere
# 332 "data/scripts/ranch_town.pory"
	switch VAR_RESULT
# 333 "data/scripts/ranch_town.pory"
	case RANCH_CARGO_CLOSED, RanchTown_EventScript_CargoAgent_3
# 335 "data/scripts/ranch_town.pory"
	case RANCH_CARGO_FULL, RanchTown_EventScript_CargoAgent_4
# 338 "data/scripts/ranch_town.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_CARGO
# 339 "data/scripts/ranch_town.pory"
	callnative Allotment_CountGoodsToSell
# 340 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_eq RanchTown_EventScript_CargoAgent_6
# 343 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_CargoAgent_Text_3
# 344 "data/scripts/ranch_town.pory"
	waitmessage
# 345 "data/scripts/ranch_town.pory"
	call PinestampAllotments_EventScript_SellGoods
# 346 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_CargoAgent_Text_4
RanchTown_EventScript_CargoAgent_1:
# 349 "data/scripts/ranch_town.pory"
	release
	end

RanchTown_EventScript_CargoAgent_3:
# 334 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_CargoAgent_Text_0
	goto RanchTown_EventScript_CargoAgent_1

RanchTown_EventScript_CargoAgent_4:
# 336 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_CargoAgent_Text_1
	goto RanchTown_EventScript_CargoAgent_1

RanchTown_EventScript_CargoAgent_6:
# 341 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_CargoAgent_Text_2
	goto RanchTown_EventScript_CargoAgent_1


RanchTown_EventScript_Contract_Text_0:
# 35 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1} for {STR_VAR_2}, at\neach of the next four markets.\pThey'd pay ¥{STR_VAR_3} a time, into the\naccount. Shall I tell them yes?$"

RanchTown_EventScript_Contract_Text_1:
# 39 "data/scripts/ranch_town.pory"
	.string "Fair enough. It's on offer until the\n"
	.string "next market's over.$"

RanchTown_EventScript_Contract_Text_2:
# 46 "data/scripts/ranch_town.pory"
	.string "Done! I'll take them out of the farm's\n"
	.string "store myself, when the market shuts.\p"
	.string "If there aren't enough, they'll go\n"
	.string "without that day. Nobody will hold it\l"
	.string "against you.$"

RanchTown_EventScript_Project_Text_0:
# 57 "data/scripts/ranch_town.pory"
	.string "Lanterns, all round the green? The\n"
	.string "market could stay open until midnight,\l"
	.string "then.\p"
	.string "The town would need ¥{STR_VAR_2}.\n"
	.string "Will you pay for them?$"

RanchTown_EventScript_Project_Text_1:
# 59 "data/scripts/ranch_town.pory"
	.string "A garden for the school? The children\n"
	.string "keep asking if they can have a patch of\l"
	.string "their own.\p"
	.string "The school would need ¥{STR_VAR_2}.\n"
	.string "Will you pay for it?$"

RanchTown_EventScript_Project_Text_2:
# 61 "data/scripts/ranch_town.pory"
	.string "A day care, for anybody who's passing?\n"
	.string "My niece has wanted to run one since\l"
	.string "she was four.\p"
	.string "She'd need ¥{STR_VAR_2} to start it\n"
	.string "off. Will you pay for it?$"

RanchTown_EventScript_Project_Text_3:
# 67 "data/scripts/ranch_town.pory"
	.string "It's a lot of money. They'll manage until\n"
	.string "you've made up your mind.$"

RanchTown_EventScript_Project_Text_4:
# 74 "data/scripts/ranch_town.pory"
	.string "Ah. You're a bit short. It'll keep!$"

RanchTown_EventScript_Project_Text_5:
# 83 "data/scripts/ranch_town.pory"
	.string "{PLAYER} paid for Pinestamp's street\n"
	.string "lamps!$"

RanchTown_EventScript_Project_Text_6:
# 84 "data/scripts/ranch_town.pory"
	.string "{PLAYER} paid for the school's\n"
	.string "garden!$"

RanchTown_EventScript_Project_Text_7:
# 85 "data/scripts/ranch_town.pory"
	.string "{PLAYER} paid for Pinestamp's public\n"
	.string "day care!$"

RanchTown_EventScript_Project_Text_8:
# 90 "data/scripts/ranch_town.pory"
	.string "Half the town's been up a ladder by now,\n"
	.string "I should think. They'll want to thank\l"
	.string "you. Go and see it after dark!$"

RanchTown_EventScript_Project_Text_9:
# 91 "data/scripts/ranch_town.pory"
	.string "The whole class will have a spade in its\n"
	.string "hands by now. Go by the Pokémon Centre\l"
	.string "and have a look. They'll want to thank\l"
	.string "you!$"

RanchTown_EventScript_Project_Text_10:
# 92 "data/scripts/ranch_town.pory"
	.string "She's up by the north road already, with\n"
	.string "a fence and everything. She'll want to\l"
	.string "thank you!$"

RanchTown_EventScript_Ask_Text_0:
# 99 "data/scripts/ranch_town.pory"
	.string "Yes$"

RanchTown_EventScript_Ask_Text_1:
# 99 "data/scripts/ranch_town.pory"
	.string "No$"

RanchTown_EventScript_TellLevel_Text_0:
# 112 "data/scripts/ranch_town.pory"
	.string "Have you been through town? There are\n"
	.string "flowers round the green! People have\l"
	.string "got a bit of money in their pockets, and\l"
	.string "that's you, mostly.$"

RanchTown_EventScript_TellLevel_Text_1:
# 113 "data/scripts/ranch_town.pory"
	.string "Have you seen the green? There are\n"
	.string "vegetables growing in the middle of it!\l"
	.string "The stalls can't get enough. They'll pay\l"
	.string "the full price for 20 of everything now.$"

RanchTown_EventScript_TellLevel_Text_2:
# 114 "data/scripts/ranch_town.pory"
	.string "There are day trippers in town! They've\n"
	.string "come from all over Tosa for the market.\l"
	.string "They'll be at your pitch, and they'll\l"
	.string "want things made for them, too. Big\l"
	.string "orders!$"

RanchTown_EventScript_TellLevel_Text_3:
# 115 "data/scripts/ranch_town.pory"
	.string "They've changed the sign! It says\n"
	.string "“Harvest Town” now. They had a vote,\l"
	.string "and everybody put their hand up.\p"
	.string "The stalls will pay the full price for 30\n"
	.string "of everything. And it was you that did\l"
	.string "it.$"

RanchTown_EventScript_GardenChild_Text_0:
# 144 "data/scripts/ranch_town.pory"
	.string "{PLAYER}! This is our garden. You paid\n"
	.string "for it, so some of it's yours. Teacher\l"
	.string "says that's fair.$"

RanchTown_EventScript_GardenChild_Text_1:
# 146 "data/scripts/ranch_town.pory"
	.string "{PLAYER} received {STR_VAR_2}\n"
	.string "{STR_VAR_1}! They went into the\l"
	.string "farm's store.$"

RanchTown_EventScript_GardenChild_Text_2:
# 149 "data/scripts/ranch_town.pory"
	.string "I grew the biggest one. You can tell\n"
	.string "which one it is, because it's the\l"
	.string "biggest.$"

RanchTown_EventScript_GardenChild_Text_3:
# 151 "data/scripts/ranch_town.pory"
	.string "We've picked some {STR_VAR_1} for\n"
	.string "you, but Uncle Seng says your store's\l"
	.string "full of them! I'll keep them here. I won't\l"
	.string "eat them. Probably.$"

RanchTown_EventScript_GardenChild_Text_4:
# 153 "data/scripts/ranch_town.pory"
	.string "There'll be more tomorrow. You can't\n"
	.string "hurry them. I've tried shouting.$"

RanchTown_EventScript_GardenSign_Text_0:
# 162 "data/scripts/ranch_town.pory"
	.string "“PINESTAMP SCHOOL GARDEN\n"
	.string "With thanks to {PLAYER}. Please don't\l"
	.string "eat the carrots. We're counting them.”$"

RanchTown_EventScript_Tripper1_Text_0:
# 168 "data/scripts/ranch_town.pory"
	.string "We came on the first train this morning.\n"
	.string "Everybody in Tosa Port's talking about\l"
	.string "this market.$"

RanchTown_EventScript_Tripper2_Text_0:
# 172 "data/scripts/ranch_town.pory"
	.string "I've taken forty photos, and thirty of\n"
	.string "them are of cabbages. They're just so\l"
	.string "round!$"

RanchTown_EventScript_Tripper3_Text_0:
# 176 "data/scripts/ranch_town.pory"
	.string "I only came for a loaf of bread. That\n"
	.string "was three market days ago. I've been\l"
	.string "back every time since.$"

RanchTown_EventScript_Niece_Text_0:
# 191 "data/scripts/ranch_town.pory"
	.string "Hello! I'm Deng's niece. I've always\n"
	.string "wanted to do this, and now I can. Thank\l"
	.string "you, {PLAYER}!\p"
	.string "I can look after two Pokémon, and they\n"
	.string "grow a bit with every step you take.\l"
	.string "Would you like to leave somebody with\l"
	.string "me?$"

RanchTown_EventScript_Niece_Text_1:
# 195 "data/scripts/ranch_town.pory"
	.string "All right! I'm here every day.$"

RanchTown_EventScript_Niece_Text_2:
# 199 "data/scripts/ranch_town.pory"
	.string "Leave another$"

RanchTown_EventScript_Niece_Text_3:
# 200 "data/scripts/ranch_town.pory"
	.string "Take one home$"

RanchTown_EventScript_Niece_Text_4:
# 201 "data/scripts/ranch_town.pory"
	.string "Not today$"

RanchTown_EventScript_Niece_Text_5:
# 206 "data/scripts/ranch_town.pory"
	.string "I'd love to, but two's as many as I can\n"
	.string "watch at once!$"

RanchTown_EventScript_Niece_Text_6:
# 213 "data/scripts/ranch_town.pory"
	.string "They're fine where they are! See you\n"
	.string "soon.$"

RanchTown_EventScript_HowTheyAre_Text_0:
# 224 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1} and {STR_VAR_2} are\n"
	.string "both doing fine!$"

RanchTown_EventScript_HowTheyAre_Text_1:
# 230 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1}'s doing fine!$"

RanchTown_EventScript_HowTheyAre_Text_2:
# 232 "data/scripts/ranch_town.pory"
	.string "What would you like to do?$"

RanchTown_EventScript_NiecesEgg_Text_0:
# 238 "data/scripts/ranch_town.pory"
	.string "There you are! You'll never guess. Your\n"
	.string "two have had an egg! I didn't see a\l"
	.string "thing.\p"
	.string "Would you like it?$"

RanchTown_EventScript_NiecesEgg_Text_1:
# 240 "data/scripts/ranch_town.pory"
	.string "I'll keep it warm, then. It's yours\n"
	.string "whenever you want it.$"

RanchTown_EventScript_NiecesEgg_Text_2:
# 245 "data/scripts/ranch_town.pory"
	.string "You've six with you already! Make a bit\n"
	.string "of room, and come back for it.$"

RanchTown_EventScript_NiecesEgg_Text_3:
# 249 "data/scripts/ranch_town.pory"
	.string "{PLAYER} received the egg from Deng's\n"
	.string "niece!$"

RanchTown_EventScript_NiecesEgg_Text_4:
# 253 "data/scripts/ranch_town.pory"
	.string "Look after it! And tell me what it is,\n"
	.string "when you know.$"

RanchTown_EventScript_LeaveMon_Text_0:
# 260 "data/scripts/ranch_town.pory"
	.string "But that's the only one you've got with\n"
	.string "you! I couldn't.$"

RanchTown_EventScript_LeaveMon_Text_1:
# 263 "data/scripts/ranch_town.pory"
	.string "Who's staying with me?$"

RanchTown_EventScript_LeaveMon_Text_2:
# 267 "data/scripts/ranch_town.pory"
	.string "Changed your mind? That's all right!$"

RanchTown_EventScript_LeaveMon_Text_3:
# 272 "data/scripts/ranch_town.pory"
	.string "Then who'd look after you, on the way\n"
	.string "home? Keep that one with you.$"

RanchTown_EventScript_LeaveMon_Text_4:
# 278 "data/scripts/ranch_town.pory"
	.string "Hello, {STR_VAR_1}! We'll have a\n"
	.string "lovely time.$"

RanchTown_EventScript_TakeMon_Text_0:
# 289 "data/scripts/ranch_town.pory"
	.string "You've six with you already! Make a bit\n"
	.string "of room, and come back.$"

RanchTown_EventScript_TakeMon_Text_1:
# 303 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1}'s breakfasts come to\n¥{STR_VAR_2}. Is that all right?$"

RanchTown_EventScript_TakeMon_Text_2:
# 310 "data/scripts/ranch_town.pory"
	.string "You haven't quite got enough. It's all\n"
	.string "right, we'll be here.$"

RanchTown_EventScript_TakeMon_Text_3:
# 319 "data/scripts/ranch_town.pory"
	.string "{PLAYER} took {STR_VAR_1} back.$"

RanchTown_EventScript_TakeMon_Text_4:
# 322 "data/scripts/ranch_town.pory"
	.string "Bye-bye! Come and see me again!$"

RanchTown_EventScript_CargoAgent_Text_0:
# 334 "data/scripts/ranch_town.pory"
	.string "Freight only, I'm afraid. If you ever\n"
	.string "have forty crates of something, I'm the\l"
	.string "one to see.$"

RanchTown_EventScript_CargoAgent_Text_1:
# 336 "data/scripts/ranch_town.pory"
	.string "That's the plane full! There's another\n"
	.string "after the next market day in Pinestamp.\l"
	.string "Bring me something then.$"

RanchTown_EventScript_CargoAgent_Text_2:
# 341 "data/scripts/ranch_town.pory"
	.string "Pinestamp's grower? There are people\n"
	.string "overseas who'd pay a quarter more than\l"
	.string "your market does.\p"
	.string "I've room for forty crates from one\n"
	.string "market day to the next. Anything that\l"
	.string "isn't hay. Come back when there's\l"
	.string "something in your store!$"

RanchTown_EventScript_CargoAgent_Text_3:
# 343 "data/scripts/ranch_town.pory"
	.string "Pinestamp's grower! We pay a quarter\n"
	.string "over the market, and there's still room\l"
	.string "for {STR_VAR_1}. What have you got?$"

RanchTown_EventScript_CargoAgent_Text_4:
# 346 "data/scripts/ranch_town.pory"
	.string "It'll be on the other side of the sea by\n"
	.string "breakfast.$"

RanchTown_Text_Level2::
# 120 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}, it's Deng!\n"
	.string "Have you been through town\l"
	.string "lately? There are flowers round\l"
	.string "the green!\p"
	.string "People have got a bit of money\n"
	.string "in their pockets, and that's\l"
	.string "you, mostly.$"

RanchTown_Text_Level3::
# 124 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}, it's Deng!\n"
	.string "There are vegetables growing in\l"
	.string "the middle of the green!\p"
	.string "The stalls can't get enough.\n"
	.string "They'll pay the full price for 20\l"
	.string "of everything now.$"

RanchTown_Text_Level4::
# 128 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}, it's Deng!\n"
	.string "There are day trippers in town,\l"
	.string "from all over Tosa!\p"
	.string "They'll be at your pitch on\n"
	.string "market days. And look at the\l"
	.string "notice board. They want big\l"
	.string "orders!$"

RanchTown_Text_Level5::
# 132 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}! They've\n"
	.string "changed the sign! It says\l"
	.string "“Harvest Town” now. Everybody\l"
	.string "put their hand up for it.\p"
	.string "The stalls will pay the full\n"
	.string "price for 30 of everything. Come\l"
	.string "and see!$"
