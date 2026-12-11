TosaPort_StationPlatform_MapScripts::
	.byte 0


TosaPortStation_Attendant::
# 11 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lock
# 12 "data/maps/TosaPort_StationPlatform/scripts.pory"
	faceplayer
# 13 "data/maps/TosaPort_StationPlatform/scripts.pory"
	call TosaRail_EventScript_OpenAllStations
# 14 "data/maps/TosaPort_StationPlatform/scripts.pory"
	giveitem ITEM_RAIL_CARD
# 15 "data/maps/TosaPort_StationPlatform/scripts.pory"
	usetrain
# 16 "data/maps/TosaPort_StationPlatform/scripts.pory"
	release
	end

