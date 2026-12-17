TanobyDelta_OriginChamber_MapScripts::
	.byte 0


TanobyDelta_OriginChamber_EventScript_Arceus::
# 4 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	lock
# 5 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	faceplayer
# 6 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	playmoncry SPECIES_ARCEUS, CRY_MODE_ENCOUNTER
# 7 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	delay 40
# 8 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	waitmoncry
# 9 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	setwildbattle SPECIES_ARCEUS, 80
# 10 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 11 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	waitstate
# 12 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 13 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq TanobyDelta_OriginChamber_EventScript_Arceus_2
# 18 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	msgbox TanobyDelta_OriginChamber_EventScript_Arceus_Text_0
TanobyDelta_OriginChamber_EventScript_Arceus_1:
# 20 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	release
	return

TanobyDelta_OriginChamber_EventScript_Arceus_2:
# 14 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 15 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	removeobject LOCALID_TANOBY_ARCEUS
# 16 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	goto TanobyDelta_OriginChamber_EventScript_Arceus_1


TanobyDelta_OriginChamber_EventScript_Arceus_Text_0:
# 18 "data/maps/TanobyDelta_OriginChamber/scripts.pory"
	.string "It hasn't gone anywhere. It looks as if\n"
	.string "it never has.$"
