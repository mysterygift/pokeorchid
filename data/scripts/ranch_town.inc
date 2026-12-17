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
	lock
# 16 "data/scripts/ranch_town.pory"
	faceplayer
# 17 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 18 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, RANCH_SCREEN_CONTRACT
	goto_if_eq RanchTown_EventScript_OpenPage_6
# 21 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Project
# 22 "data/scripts/ranch_town.pory"
	subvar VAR_0x8009, RANCH_PROJECT_FIRST - RANCH_CONTRACT_COUNT
RanchTown_EventScript_OpenPage_5:
# 24 "data/scripts/ranch_town.pory"
	closemessage
# 25 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 26 "data/scripts/ranch_town.pory"
	fadescreen FADE_TO_BLACK
# 27 "data/scripts/ranch_town.pory"
	callnative Ranch_OpenTownScreen
# 28 "data/scripts/ranch_town.pory"
	waitstate
	goto RanchTown_EventScript_OpenPage_2

RanchTown_EventScript_OpenPage_6:
# 19 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Contract
	goto RanchTown_EventScript_OpenPage_5


RanchTown_EventScript_Contract:
# 35 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 36 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetOfferHere
# 37 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Contract_Text_0
# 38 "data/scripts/ranch_town.pory"
	waitmessage
# 39 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Ask
# 40 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_ne RanchTown_EventScript_Contract_2
# 44 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 45 "data/scripts/ranch_town.pory"
	callnative RanchTown_SignHere
# 46 "data/scripts/ranch_town.pory"
	playse SE_SUCCESS
# 47 "data/scripts/ranch_town.pory"
	waitse
# 48 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Contract_Text_2
	return

RanchTown_EventScript_Contract_2:
# 41 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Contract_Text_1
	return


RanchTown_EventScript_Project:
# 54 "data/scripts/ranch_town.pory"
	showmoneybox 17, 0
# 55 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 56 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetProjectHere
# 57 "data/scripts/ranch_town.pory"
	switch VAR_0x8009
# 58 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_LAMPS, RanchTown_EventScript_Project_3
# 60 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_GARDEN, RanchTown_EventScript_Project_4
# 63 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_2
RanchTown_EventScript_Project_1:
# 65 "data/scripts/ranch_town.pory"
	waitmessage
# 66 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Ask
# 67 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_ne RanchTown_EventScript_Project_7
# 72 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 73 "data/scripts/ranch_town.pory"
	callnative RanchTown_PayHere
# 74 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_ne RanchTown_EventScript_Project_10
# 79 "data/scripts/ranch_town.pory"
	playse SE_SHOP
# 80 "data/scripts/ranch_town.pory"
	updatemoneybox
# 81 "data/scripts/ranch_town.pory"
	waitse
# 82 "data/scripts/ranch_town.pory"
	hidemoneybox
# 83 "data/scripts/ranch_town.pory"
	playfanfare MUS_OBTAIN_ITEM
# 84 "data/scripts/ranch_town.pory"
	switch VAR_0x8009
# 85 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_LAMPS, RanchTown_EventScript_Project_14
# 86 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_GARDEN, RanchTown_EventScript_Project_15
# 87 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_7
RanchTown_EventScript_Project_12:
# 89 "data/scripts/ranch_town.pory"
	waitfanfare
# 90 "data/scripts/ranch_town.pory"
	waitmessage
# 91 "data/scripts/ranch_town.pory"
	switch VAR_0x8009
# 92 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_LAMPS, RanchTown_EventScript_Project_19
# 93 "data/scripts/ranch_town.pory"
	case RANCH_PROJECT_GARDEN, RanchTown_EventScript_Project_20
# 94 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_10
RanchTown_EventScript_Project_17:
	return

RanchTown_EventScript_Project_3:
# 59 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_0
	goto RanchTown_EventScript_Project_1

RanchTown_EventScript_Project_4:
# 61 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_1
	goto RanchTown_EventScript_Project_1

RanchTown_EventScript_Project_7:
# 68 "data/scripts/ranch_town.pory"
	hidemoneybox
# 69 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_3
	return

RanchTown_EventScript_Project_10:
# 75 "data/scripts/ranch_town.pory"
	hidemoneybox
# 76 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_4
	return

RanchTown_EventScript_Project_14:
# 85 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_5
	goto RanchTown_EventScript_Project_12

RanchTown_EventScript_Project_15:
# 86 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_Project_Text_6
	goto RanchTown_EventScript_Project_12

RanchTown_EventScript_Project_19:
# 92 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_8
	goto RanchTown_EventScript_Project_17

RanchTown_EventScript_Project_20:
# 93 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Project_Text_9
	goto RanchTown_EventScript_Project_17


RanchTown_EventScript_Ask:
# 101 "data/scripts/ranch_town.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, RanchTown_EventScript_Ask_Text_0, RanchTown_EventScript_Ask_Text_1
	return


RanchTown_EventScript_TellLevel::
# 109 "data/scripts/ranch_town.pory"
	callnative RanchTown_TellLevelHere
# 110 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq RanchTown_EventScript_TellLevel_2
# 113 "data/scripts/ranch_town.pory"
	switch VAR_0x8005
# 114 "data/scripts/ranch_town.pory"
	case 2, RanchTown_EventScript_TellLevel_6
# 115 "data/scripts/ranch_town.pory"
	case 3, RanchTown_EventScript_TellLevel_7
# 116 "data/scripts/ranch_town.pory"
	case 4, RanchTown_EventScript_TellLevel_8
# 117 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_3
RanchTown_EventScript_TellLevel_4:
	return

RanchTown_EventScript_TellLevel_2:
	return

RanchTown_EventScript_TellLevel_6:
# 114 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_0
	goto RanchTown_EventScript_TellLevel_4

RanchTown_EventScript_TellLevel_7:
# 115 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_1
	goto RanchTown_EventScript_TellLevel_4

RanchTown_EventScript_TellLevel_8:
# 116 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TellLevel_Text_2
	goto RanchTown_EventScript_TellLevel_4


RanchTown_EventScript_GardenChild::
# 141 "data/scripts/ranch_town.pory"
	lock
# 142 "data/scripts/ranch_town.pory"
	faceplayer
# 143 "data/scripts/ranch_town.pory"
	callnative RanchTown_TakeCropsHere
# 144 "data/scripts/ranch_town.pory"
	switch VAR_RESULT
# 145 "data/scripts/ranch_town.pory"
	case RANCH_GARDEN_CROPS, RanchTown_EventScript_GardenChild_3
# 152 "data/scripts/ranch_town.pory"
	case RANCH_GARDEN_STORE_FULL, RanchTown_EventScript_GardenChild_4
# 155 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_4
RanchTown_EventScript_GardenChild_1:
# 157 "data/scripts/ranch_town.pory"
	release
	end

RanchTown_EventScript_GardenChild_3:
# 146 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_0
# 147 "data/scripts/ranch_town.pory"
	playfanfare MUS_OBTAIN_ITEM
# 148 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_GardenChild_Text_1
# 149 "data/scripts/ranch_town.pory"
	waitfanfare
# 150 "data/scripts/ranch_town.pory"
	waitmessage
# 151 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_2
	goto RanchTown_EventScript_GardenChild_1

RanchTown_EventScript_GardenChild_4:
# 153 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenChild_Text_3
	goto RanchTown_EventScript_GardenChild_1


RanchTown_EventScript_GardenSign::
# 162 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetState
# 163 "data/scripts/ranch_town.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq RanchTown_EventScript_GardenSign_2
RanchTown_EventScript_GardenSign_1:
	end

RanchTown_EventScript_GardenSign_2:
# 164 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_GardenSign_Text_0, MSGBOX_SIGN
	goto RanchTown_EventScript_GardenSign_1


RanchTown_EventScript_Tripper1::
# 170 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Tripper1_Text_0, MSGBOX_NPC
	return


RanchTown_EventScript_Tripper2::
# 174 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Tripper2_Text_0, MSGBOX_NPC
	return


RanchTown_EventScript_Tripper3::
# 178 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Tripper3_Text_0, MSGBOX_NPC
	return


RanchTown_EventScript_Niece::
# 186 "data/scripts/ranch_town.pory"
	lock
# 187 "data/scripts/ranch_town.pory"
	faceplayer
# 188 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 189 "data/scripts/ranch_town.pory"
	switch VAR_RESULT
# 190 "data/scripts/ranch_town.pory"
	case DAYCARE_EGG_WAITING, RanchTown_EventScript_Niece_3
# 192 "data/scripts/ranch_town.pory"
	case DAYCARE_NO_MONS, RanchTown_EventScript_Niece_4
# 200 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_HowTheyAre
# 201 "data/scripts/ranch_town.pory"
	dynmultipush RanchTown_EventScript_Niece_Text_2, 0
# 202 "data/scripts/ranch_town.pory"
	dynmultipush RanchTown_EventScript_Niece_Text_3, 1
# 203 "data/scripts/ranch_town.pory"
	dynmultipush RanchTown_EventScript_Niece_Text_4, MULTI_B_PRESSED
# 204 "data/scripts/ranch_town.pory"
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 205 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_eq RanchTown_EventScript_Niece_9
# 212 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 1
	goto_if_eq RanchTown_EventScript_Niece_10
# 215 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_6
RanchTown_EventScript_Niece_1:
# 218 "data/scripts/ranch_town.pory"
	release
	end

RanchTown_EventScript_Niece_3:
# 191 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_NiecesEgg
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_4:
# 193 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_0, MSGBOX_YESNO
# 194 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, YES
	goto_if_eq RanchTown_EventScript_Niece_6
# 197 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_1
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_6:
# 195 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_LeaveMon
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_9:
# 206 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 207 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_TWO_MONS
	goto_if_eq RanchTown_EventScript_Niece_14
# 210 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_LeaveMon
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_10:
# 213 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_TakeMon
	goto RanchTown_EventScript_Niece_1

RanchTown_EventScript_Niece_14:
# 208 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_5
	goto RanchTown_EventScript_Niece_1


RanchTown_EventScript_HowTheyAre:
# 223 "data/scripts/ranch_town.pory"
	special GetDaycareMonNicknames
# 224 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 225 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_TWO_MONS
	goto_if_eq RanchTown_EventScript_HowTheyAre_2
# 232 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_HowTheyAre_Text_1
RanchTown_EventScript_HowTheyAre_1:
# 234 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_HowTheyAre_Text_2
# 235 "data/scripts/ranch_town.pory"
	waitmessage
	return

RanchTown_EventScript_HowTheyAre_2:
# 226 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_HowTheyAre_Text_0
# 227 "data/scripts/ranch_town.pory"
	special SetDaycareCompatibilityString
# 228 "data/scripts/ranch_town.pory"
	special ShowFieldMessageStringVar4
# 229 "data/scripts/ranch_town.pory"
	waitmessage
# 230 "data/scripts/ranch_town.pory"
	waitbuttonpress
	goto RanchTown_EventScript_HowTheyAre_1


RanchTown_EventScript_NiecesEgg:
# 240 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_0, MSGBOX_YESNO
# 241 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, NO
	goto_if_eq RanchTown_EventScript_NiecesEgg_2
# 245 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CalculatePlayerPartyCount
# 246 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq RanchTown_EventScript_NiecesEgg_5
# 250 "data/scripts/ranch_town.pory"
	playfanfare MUS_LEVEL_UP
# 251 "data/scripts/ranch_town.pory"
	message RanchTown_EventScript_NiecesEgg_Text_3
# 252 "data/scripts/ranch_town.pory"
	waitfanfare
# 253 "data/scripts/ranch_town.pory"
	waitbuttonpress
# 254 "data/scripts/ranch_town.pory"
	special GiveEggFromDaycare
# 255 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_4
	return

RanchTown_EventScript_NiecesEgg_2:
# 242 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_1
	return

RanchTown_EventScript_NiecesEgg_5:
# 247 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_NiecesEgg_Text_2
	return


RanchTown_EventScript_LeaveMon:
# 260 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CountPartyNonEggMons
# 261 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 1
	goto_if_eq RanchTown_EventScript_LeaveMon_2
# 265 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_1
# 266 "data/scripts/ranch_town.pory"
	chooseboxmon SELECT_PC_MON_DAYCARE
# 267 "data/scripts/ranch_town.pory"
	waitstate
# 268 "data/scripts/ranch_town.pory"
	compare VAR_0x8004, PARTY_NOTHING_CHOSEN
	goto_if_eq RanchTown_EventScript_LeaveMon_5
# 272 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
# 273 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_eq RanchTown_EventScript_LeaveMon_8
# 277 "data/scripts/ranch_town.pory"
	specialvar VAR_0x8005, GetSelectedMonNicknameAndSpecies
# 278 "data/scripts/ranch_town.pory"
	waitse
# 279 "data/scripts/ranch_town.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 280 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_4
# 281 "data/scripts/ranch_town.pory"
	waitmoncry
# 282 "data/scripts/ranch_town.pory"
	special StoreSelectedPokemonInDaycare
# 283 "data/scripts/ranch_town.pory"
	callnative UpdateFollowingPokemon
# 284 "data/scripts/ranch_town.pory"
	incrementgamestat GAME_STAT_USED_DAYCARE
	return

RanchTown_EventScript_LeaveMon_2:
# 262 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_0
	return

RanchTown_EventScript_LeaveMon_5:
# 269 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_2
	return

RanchTown_EventScript_LeaveMon_8:
# 274 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_LeaveMon_Text_3
	return


RanchTown_EventScript_TakeMon:
# 289 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, CalculatePlayerPartyCount
# 290 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq RanchTown_EventScript_TakeMon_2
# 294 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, GetDaycareState
# 295 "data/scripts/ranch_town.pory"
	setvar VAR_0x8004, 0
# 296 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_TWO_MONS
	goto_if_eq RanchTown_EventScript_TakeMon_5
RanchTown_EventScript_TakeMon_4:
# 304 "data/scripts/ranch_town.pory"
	special GetDaycareCostAndPrepareString
# 305 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_1, MSGBOX_NO_FIRST
# 306 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, NO
	goto_if_eq RanchTown_EventScript_TakeMon_8
# 310 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, IsEnoughForCostInVar0x8005
# 311 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq RanchTown_EventScript_TakeMon_13
# 315 "data/scripts/ranch_town.pory"
	closemessage
# 316 "data/scripts/ranch_town.pory"
	specialvar VAR_RESULT, TakePokemonFromDaycare
# 317 "data/scripts/ranch_town.pory"
	special SubtractMoneyFromVar0x8005
# 318 "data/scripts/ranch_town.pory"
	playse SE_SHOP
# 319 "data/scripts/ranch_town.pory"
	waitse
# 320 "data/scripts/ranch_town.pory"
	playmoncry VAR_RESULT, CRY_MODE_NORMAL
# 321 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_3
# 322 "data/scripts/ranch_town.pory"
	waitmoncry
# 323 "data/scripts/ranch_town.pory"
	callnative UpdateFollowingPokemon
# 324 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_4
	return

RanchTown_EventScript_TakeMon_2:
# 291 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_0
	return

RanchTown_EventScript_TakeMon_5:
# 297 "data/scripts/ranch_town.pory"
	special ShowDaycareLevelMenu
# 298 "data/scripts/ranch_town.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 299 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, DAYCARE_EXITED_LEVEL_MENU
	goto_if_eq RanchTown_EventScript_TakeMon_10
	goto RanchTown_EventScript_TakeMon_4

RanchTown_EventScript_TakeMon_8:
# 307 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_6
	return

RanchTown_EventScript_TakeMon_10:
# 300 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Niece_Text_6
	return

RanchTown_EventScript_TakeMon_13:
# 312 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_TakeMon_Text_2
	return


RanchTown_EventScript_CargoAgent::
# 331 "data/scripts/ranch_town.pory"
	lock
# 332 "data/scripts/ranch_town.pory"
	faceplayer
# 333 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Cargo
# 334 "data/scripts/ranch_town.pory"
	release
	end


RanchTown_EventScript_CargoDesk::
# 340 "data/scripts/ranch_town.pory"
	lockall
# 341 "data/scripts/ranch_town.pory"
	setvar VAR_LAST_TALKED, LOCALID_CHANGU_CARGO_AGENT
# 342 "data/scripts/ranch_town.pory"
	call RanchTown_EventScript_Cargo
# 343 "data/scripts/ranch_town.pory"
	releaseall
	end


RanchTown_EventScript_Cargo:
# 348 "data/scripts/ranch_town.pory"
	callnative RanchTown_GetCargoHere
# 349 "data/scripts/ranch_town.pory"
	switch VAR_RESULT
# 350 "data/scripts/ranch_town.pory"
	case RANCH_CARGO_CLOSED, RanchTown_EventScript_Cargo_3
# 352 "data/scripts/ranch_town.pory"
	case RANCH_CARGO_FULL, RanchTown_EventScript_Cargo_4
# 355 "data/scripts/ranch_town.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_CARGO
# 356 "data/scripts/ranch_town.pory"
	callnative Allotment_CountGoodsToSell
# 357 "data/scripts/ranch_town.pory"
	compare VAR_RESULT, 0
	goto_if_eq RanchTown_EventScript_Cargo_6
# 360 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Cargo_Text_3
# 361 "data/scripts/ranch_town.pory"
	call PinestampAllotments_EventScript_SellGoods
# 362 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Cargo_Text_4
RanchTown_EventScript_Cargo_1:
	return

RanchTown_EventScript_Cargo_3:
# 351 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Cargo_Text_0
	goto RanchTown_EventScript_Cargo_1

RanchTown_EventScript_Cargo_4:
# 353 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Cargo_Text_1
	goto RanchTown_EventScript_Cargo_1

RanchTown_EventScript_Cargo_6:
# 358 "data/scripts/ranch_town.pory"
	msgbox RanchTown_EventScript_Cargo_Text_2
	goto RanchTown_EventScript_Cargo_1


RanchTown_EventScript_Contract_Text_0:
# 37 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1} for {STR_VAR_2}, at\neach of the next four markets.\pThey'd pay ¥{STR_VAR_3} a time, into the\naccount. Shall I tell them yes?$"

RanchTown_EventScript_Contract_Text_1:
# 41 "data/scripts/ranch_town.pory"
	.string "Fair enough. It's on offer until the\n"
	.string "next market's over.$"

RanchTown_EventScript_Contract_Text_2:
# 48 "data/scripts/ranch_town.pory"
	.string "Done! I'll take them out of the farm's\n"
	.string "store myself, when the market shuts.\p"
	.string "If there aren't enough, they'll go\n"
	.string "without that day. Nobody will hold it\l"
	.string "against you.$"

RanchTown_EventScript_Project_Text_0:
# 59 "data/scripts/ranch_town.pory"
	.string "Lanterns, all round the green? The\n"
	.string "market could stay open until midnight,\l"
	.string "then.\p"
	.string "The town would need ¥{STR_VAR_2}.\n"
	.string "Will you pay for them?$"

RanchTown_EventScript_Project_Text_1:
# 61 "data/scripts/ranch_town.pory"
	.string "A garden for the school? The children\n"
	.string "keep asking if they can have a patch of\l"
	.string "their own.\p"
	.string "The school would need ¥{STR_VAR_2}.\n"
	.string "Will you pay for it?$"

RanchTown_EventScript_Project_Text_2:
# 63 "data/scripts/ranch_town.pory"
	.string "A day care, for anybody who's passing?\n"
	.string "My niece has wanted to run one since\l"
	.string "she was four.\p"
	.string "She'd need ¥{STR_VAR_2} to start it\n"
	.string "off. Will you pay for it?$"

RanchTown_EventScript_Project_Text_3:
# 69 "data/scripts/ranch_town.pory"
	.string "It's a lot of money. They'll manage until\n"
	.string "you've made up your mind.$"

RanchTown_EventScript_Project_Text_4:
# 76 "data/scripts/ranch_town.pory"
	.string "Ah. You're a bit short. It'll keep!$"

RanchTown_EventScript_Project_Text_5:
# 85 "data/scripts/ranch_town.pory"
	.string "{PLAYER} paid for Pinestamp's street\n"
	.string "lamps!$"

RanchTown_EventScript_Project_Text_6:
# 86 "data/scripts/ranch_town.pory"
	.string "{PLAYER} paid for the school's\n"
	.string "garden!$"

RanchTown_EventScript_Project_Text_7:
# 87 "data/scripts/ranch_town.pory"
	.string "{PLAYER} paid for Pinestamp's public\n"
	.string "day care!$"

RanchTown_EventScript_Project_Text_8:
# 92 "data/scripts/ranch_town.pory"
	.string "Half the town's been up a ladder by now,\n"
	.string "I should think. They'll want to thank\l"
	.string "you. Go and see it after dark!$"

RanchTown_EventScript_Project_Text_9:
# 93 "data/scripts/ranch_town.pory"
	.string "The whole class will have a spade in its\n"
	.string "hands by now. Go by the Pokémon Centre\l"
	.string "and have a look. They'll want to thank\l"
	.string "you!$"

RanchTown_EventScript_Project_Text_10:
# 94 "data/scripts/ranch_town.pory"
	.string "She's up by the north road already, with\n"
	.string "a fence and everything. She'll want to\l"
	.string "thank you!$"

RanchTown_EventScript_Ask_Text_0:
# 101 "data/scripts/ranch_town.pory"
	.string "Yes$"

RanchTown_EventScript_Ask_Text_1:
# 101 "data/scripts/ranch_town.pory"
	.string "No$"

RanchTown_EventScript_TellLevel_Text_0:
# 114 "data/scripts/ranch_town.pory"
	.string "Have you been through town? There are\n"
	.string "flowers round the green! People have\l"
	.string "got a bit of money in their pockets, and\l"
	.string "that's you, mostly.$"

RanchTown_EventScript_TellLevel_Text_1:
# 115 "data/scripts/ranch_town.pory"
	.string "Have you seen the green? There are\n"
	.string "vegetables growing in the middle of it!\l"
	.string "The stalls can't get enough. They'll pay\l"
	.string "the full price for 20 of everything now.$"

RanchTown_EventScript_TellLevel_Text_2:
# 116 "data/scripts/ranch_town.pory"
	.string "There are day trippers in town! They've\n"
	.string "come from all over Tosa for the market.\l"
	.string "They'll be at your pitch, and they'll\l"
	.string "want things made for them, too. Big\l"
	.string "orders!$"

RanchTown_EventScript_TellLevel_Text_3:
# 117 "data/scripts/ranch_town.pory"
	.string "They've changed the sign! It says\n"
	.string "“Harvest Town” now. They had a vote,\l"
	.string "and everybody put their hand up.\p"
	.string "The stalls will pay the full price for 30\n"
	.string "of everything. And it was you that did\l"
	.string "it.$"

RanchTown_EventScript_GardenChild_Text_0:
# 146 "data/scripts/ranch_town.pory"
	.string "{PLAYER}! This is our garden. You paid\n"
	.string "for it, so some of it's yours. Teacher\l"
	.string "says that's fair.$"

RanchTown_EventScript_GardenChild_Text_1:
# 148 "data/scripts/ranch_town.pory"
	.string "{PLAYER} received {STR_VAR_2} {STR_VAR_1}!\nThey went into the farm's store.$"

RanchTown_EventScript_GardenChild_Text_2:
# 151 "data/scripts/ranch_town.pory"
	.string "I grew the biggest one. You can tell\n"
	.string "which one it is, because it's the\l"
	.string "biggest.$"

RanchTown_EventScript_GardenChild_Text_3:
# 153 "data/scripts/ranch_town.pory"
	.string "We've picked some {STR_VAR_1} for\n"
	.string "you, but Uncle Seng says your store's\l"
	.string "full of them! I'll keep them here. I won't\l"
	.string "eat them. Probably.$"

RanchTown_EventScript_GardenChild_Text_4:
# 155 "data/scripts/ranch_town.pory"
	.string "There'll be more tomorrow. You can't\n"
	.string "hurry them. I've tried shouting.$"

RanchTown_EventScript_GardenSign_Text_0:
# 164 "data/scripts/ranch_town.pory"
	.string "“PINESTAMP SCHOOL GARDEN\n"
	.string "With thanks to {PLAYER}. Please don't\l"
	.string "eat the carrots. We're counting them.”$"

RanchTown_EventScript_Tripper1_Text_0:
# 170 "data/scripts/ranch_town.pory"
	.string "We came on the first train this morning.\n"
	.string "Everybody in Tosa Port's talking about\l"
	.string "this market.$"

RanchTown_EventScript_Tripper2_Text_0:
# 174 "data/scripts/ranch_town.pory"
	.string "I've taken forty photos, and thirty of\n"
	.string "them are of cabbages. They're just so\l"
	.string "round!$"

RanchTown_EventScript_Tripper3_Text_0:
# 178 "data/scripts/ranch_town.pory"
	.string "I only came for a loaf of bread. That\n"
	.string "was three market days ago. I've been\l"
	.string "back every time since.$"

RanchTown_EventScript_Niece_Text_0:
# 193 "data/scripts/ranch_town.pory"
	.string "Hello! I'm Deng's niece. I've always\n"
	.string "wanted to do this, and now I can. Thank\l"
	.string "you, {PLAYER}!\p"
	.string "I can look after two Pokémon, and they\n"
	.string "grow a bit with every step you take.\l"
	.string "Would you like to leave somebody with\l"
	.string "me?$"

RanchTown_EventScript_Niece_Text_1:
# 197 "data/scripts/ranch_town.pory"
	.string "All right! I'm here every day.$"

RanchTown_EventScript_Niece_Text_2:
# 201 "data/scripts/ranch_town.pory"
	.string "Leave another$"

RanchTown_EventScript_Niece_Text_3:
# 202 "data/scripts/ranch_town.pory"
	.string "Take one home$"

RanchTown_EventScript_Niece_Text_4:
# 203 "data/scripts/ranch_town.pory"
	.string "Not today$"

RanchTown_EventScript_Niece_Text_5:
# 208 "data/scripts/ranch_town.pory"
	.string "I'd love to, but two's as many as I can\n"
	.string "watch at once!$"

RanchTown_EventScript_Niece_Text_6:
# 215 "data/scripts/ranch_town.pory"
	.string "They're fine where they are! See you\n"
	.string "soon.$"

RanchTown_EventScript_HowTheyAre_Text_0:
# 226 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1} and {STR_VAR_2} are\n"
	.string "both doing fine!$"

RanchTown_EventScript_HowTheyAre_Text_1:
# 232 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1}'s doing fine!$"

RanchTown_EventScript_HowTheyAre_Text_2:
# 234 "data/scripts/ranch_town.pory"
	.string "What would you like to do?$"

RanchTown_EventScript_NiecesEgg_Text_0:
# 240 "data/scripts/ranch_town.pory"
	.string "There you are! You'll never guess. Your\n"
	.string "two have had an egg! I didn't see a\l"
	.string "thing.\p"
	.string "Would you like it?$"

RanchTown_EventScript_NiecesEgg_Text_1:
# 242 "data/scripts/ranch_town.pory"
	.string "I'll keep it warm, then. It's yours\n"
	.string "whenever you want it.$"

RanchTown_EventScript_NiecesEgg_Text_2:
# 247 "data/scripts/ranch_town.pory"
	.string "You've six with you already! Make a bit\n"
	.string "of room, and come back for it.$"

RanchTown_EventScript_NiecesEgg_Text_3:
# 251 "data/scripts/ranch_town.pory"
	.string "{PLAYER} received the egg from Deng's\n"
	.string "niece!$"

RanchTown_EventScript_NiecesEgg_Text_4:
# 255 "data/scripts/ranch_town.pory"
	.string "Look after it! And tell me what it is,\n"
	.string "when you know.$"

RanchTown_EventScript_LeaveMon_Text_0:
# 262 "data/scripts/ranch_town.pory"
	.string "But that's the only one you've got with\n"
	.string "you! I couldn't.$"

RanchTown_EventScript_LeaveMon_Text_1:
# 265 "data/scripts/ranch_town.pory"
	.string "Who's staying with me?$"

RanchTown_EventScript_LeaveMon_Text_2:
# 269 "data/scripts/ranch_town.pory"
	.string "Changed your mind? That's all right!$"

RanchTown_EventScript_LeaveMon_Text_3:
# 274 "data/scripts/ranch_town.pory"
	.string "Then who'd look after you, on the way\n"
	.string "home? Keep that one with you.$"

RanchTown_EventScript_LeaveMon_Text_4:
# 280 "data/scripts/ranch_town.pory"
	.string "Hello, {STR_VAR_1}! We'll have a\n"
	.string "lovely time.$"

RanchTown_EventScript_TakeMon_Text_0:
# 291 "data/scripts/ranch_town.pory"
	.string "You've six with you already! Make a bit\n"
	.string "of room, and come back.$"

RanchTown_EventScript_TakeMon_Text_1:
# 305 "data/scripts/ranch_town.pory"
	.string "{STR_VAR_1}'s breakfasts come to\n¥{STR_VAR_2}. Is that all right?$"

RanchTown_EventScript_TakeMon_Text_2:
# 312 "data/scripts/ranch_town.pory"
	.string "You haven't quite got enough. It's all\n"
	.string "right, we'll be here.$"

RanchTown_EventScript_TakeMon_Text_3:
# 321 "data/scripts/ranch_town.pory"
	.string "{PLAYER} took {STR_VAR_1} back.$"

RanchTown_EventScript_TakeMon_Text_4:
# 324 "data/scripts/ranch_town.pory"
	.string "Bye-bye! Come and see me again!$"

RanchTown_EventScript_Cargo_Text_0:
# 351 "data/scripts/ranch_town.pory"
	.string "Freight only, I'm afraid. If you ever\n"
	.string "have forty crates of something, I'm the\l"
	.string "one to see.$"

RanchTown_EventScript_Cargo_Text_1:
# 353 "data/scripts/ranch_town.pory"
	.string "That's the plane full! There's another\n"
	.string "after the next market day in Pinestamp.\l"
	.string "Bring me something then.$"

RanchTown_EventScript_Cargo_Text_2:
# 358 "data/scripts/ranch_town.pory"
	.string "Pinestamp's grower? There are people\n"
	.string "overseas who'd pay a quarter more than\l"
	.string "your market does.\p"
	.string "I've room for forty crates from one\n"
	.string "market day to the next. Anything that\l"
	.string "isn't hay. Come back when there's\l"
	.string "something in your store!$"

RanchTown_EventScript_Cargo_Text_3:
# 360 "data/scripts/ranch_town.pory"
	.string "Pinestamp's grower! We pay a quarter\n"
	.string "over the market, and there's still room\l"
	.string "for {STR_VAR_1}. What have you got?$"

RanchTown_EventScript_Cargo_Text_4:
# 362 "data/scripts/ranch_town.pory"
	.string "It'll be on the other side of the sea by\n"
	.string "breakfast.$"

RanchTown_Text_Level2::
# 122 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}, it's Deng!\n"
	.string "Have you been through town\l"
	.string "lately? There are flowers round\l"
	.string "the green!\p"
	.string "People have got a bit of money\n"
	.string "in their pockets, and that's\l"
	.string "you, mostly.$"

RanchTown_Text_Level3::
# 126 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}, it's Deng!\n"
	.string "There are vegetables growing in\l"
	.string "the middle of the green!\p"
	.string "The stalls can't get enough.\n"
	.string "They'll pay the full price for 20\l"
	.string "of everything now.$"

RanchTown_Text_Level4::
# 130 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}, it's Deng!\n"
	.string "There are day trippers in town,\l"
	.string "from all over Tosa!\p"
	.string "They'll be at your pitch on\n"
	.string "market days. And look at the\l"
	.string "notice board. They want big\l"
	.string "orders!$"

RanchTown_Text_Level5::
# 134 "data/scripts/ranch_town.pory"
	.string "DENG: {PLAYER}! They've\n"
	.string "changed the sign! It says\l"
	.string "“Harvest Town” now. Everybody\l"
	.string "put their hand up for it.\p"
	.string "The stalls will pay the full\n"
	.string "price for 30 of everything. Come\l"
	.string "and see!$"
