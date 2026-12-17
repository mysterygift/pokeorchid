BattleResort_FurnitureDealer_MapScripts::
	.byte 0


BattleResort_FurnitureDealer_EventScript_Dealer::
# 6 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	lock
# 7 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	faceplayer
# 8 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	message BattleResort_FurnitureDealer_EventScript_Dealer_Text_0
# 9 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	waitmessage
# 10 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	waitbuttonpress
# 11 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	message gText_HowMayIServeYou
# 12 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	waitmessage
# 13 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	pokemartdecoration BattleResort_FurnitureDealer_Pokemart
# 14 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	msgbox gText_PleaseComeAgain
# 15 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	release
	end


BattleResort_FurnitureDealer_EventScript_Customer::
# 20 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	msgbox BattleResort_FurnitureDealer_EventScript_Customer_Text_0, MSGBOX_NPC
	return


# 23 "data/maps/BattleResort_FurnitureDealer/scripts.pory"

# 24 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.align 2
# 25 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
BattleResort_FurnitureDealer_Pokemart:
# 26 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_COMFORT_CHAIR
# 27 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_PRETTY_CHAIR
# 28 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_HEAVY_CHAIR
# 29 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_BRICK_CHAIR
# 30 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_HARD_CHAIR
# 31 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_COMFORT_DESK
# 32 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_PRETTY_DESK
# 33 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_HEAVY_DESK
# 34 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_BRICK_DESK
# 35 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_HARD_DESK
# 36 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_TV
# 37 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_ROUND_TV
# 38 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_CUTE_TV
# 39 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_SAND_ORNAMENT
# 40 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_SOLID_BOARD
# 41 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_SURF_MAT
# 42 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_GLITTER_MAT
# 43 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_SPIN_MAT
# 44 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_BLUE_POSTER
# 45 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_ROUND_CUSHION
# 46 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_DIAMOND_CUSHION
# 47 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_BALL_CUSHION
# 48 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_WATER_CUSHION
# 49 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.2byte DECOR_GRASS_CUSHION
# 50 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	pokemartlistend

BattleResort_FurnitureDealer_EventScript_Dealer_Text_0:
# 8 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.string "I'd given this place up! Then somebody\n"
	.string "started furnishing the villa, and now\l"
	.string "people want a chair to sit and look at it\l"
	.string "from.$"

BattleResort_FurnitureDealer_EventScript_Customer_Text_0:
# 20 "data/maps/BattleResort_FurnitureDealer/scripts.pory"
	.string "I only came in for a cushion. Then I sat\n"
	.string "on that chair. I live here now.$"
