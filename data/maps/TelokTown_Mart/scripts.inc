# 1 "data/maps/TelokTown_Mart/scripts.pory"

# 2 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_MapScripts::
# 3 "data/maps/TelokTown_Mart/scripts.pory"
	.byte 0
# 4 "data/maps/TelokTown_Mart/scripts.pory"

# 5 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_EventScript_Clerk::
# 6 "data/maps/TelokTown_Mart/scripts.pory"
	lock
# 7 "data/maps/TelokTown_Mart/scripts.pory"
	faceplayer
# 8 "data/maps/TelokTown_Mart/scripts.pory"
	message gText_HowMayIServeYou
# 9 "data/maps/TelokTown_Mart/scripts.pory"
	waitmessage
# 10 "data/maps/TelokTown_Mart/scripts.pory"
	goto_if_set FLAG_SYS_POKEDEX_GET, TelokTown_Mart_ExpandedItems
# 11 "data/maps/TelokTown_Mart/scripts.pory"
	pokemart TelokTown_Mart_Pokemart_Basic
# 12 "data/maps/TelokTown_Mart/scripts.pory"
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
# 13 "data/maps/TelokTown_Mart/scripts.pory"
	release
# 14 "data/maps/TelokTown_Mart/scripts.pory"
	end
# 15 "data/maps/TelokTown_Mart/scripts.pory"

# 16 "data/maps/TelokTown_Mart/scripts.pory"
	.align 2
# 17 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_Pokemart_Basic:
# 18 "data/maps/TelokTown_Mart/scripts.pory"
	.2byte ITEM_POTION
# 19 "data/maps/TelokTown_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 20 "data/maps/TelokTown_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 21 "data/maps/TelokTown_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 22 "data/maps/TelokTown_Mart/scripts.pory"
	pokemartlistend
# 23 "data/maps/TelokTown_Mart/scripts.pory"

# 24 "data/maps/TelokTown_Mart/scripts.pory"
@ Orchid: once Professor Palm has given the player the Pokédex, the stock goes by Badges (data/scripts/mart_clerk.inc). Tosa's other Marts use this clerk
# 25 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_ExpandedItems::
# 26 "data/maps/TelokTown_Mart/scripts.pory"
	call Common_EventScript_PokemartByBadges
# 27 "data/maps/TelokTown_Mart/scripts.pory"
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
# 28 "data/maps/TelokTown_Mart/scripts.pory"
	release
# 29 "data/maps/TelokTown_Mart/scripts.pory"
	end
# 30 "data/maps/TelokTown_Mart/scripts.pory"

# 31 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_EventScript_Woman::
# 32 "data/maps/TelokTown_Mart/scripts.pory"
	lock
# 33 "data/maps/TelokTown_Mart/scripts.pory"
	faceplayer
# 34 "data/maps/TelokTown_Mart/scripts.pory"
	goto_if_set FLAG_SYS_POKEDEX_GET, TelokTown_Mart_EventScript_PokeBallsInStock
# 35 "data/maps/TelokTown_Mart/scripts.pory"
	msgbox TelokTown_Mart_Text_PokeBallsAreSoldOut, MSGBOX_DEFAULT
# 36 "data/maps/TelokTown_Mart/scripts.pory"
	release
# 37 "data/maps/TelokTown_Mart/scripts.pory"
	end
# 38 "data/maps/TelokTown_Mart/scripts.pory"

# 39 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_EventScript_PokeBallsInStock::
# 40 "data/maps/TelokTown_Mart/scripts.pory"
	msgbox TelokTown_Mart_Text_ImGoingToBuyPokeBalls, MSGBOX_DEFAULT
# 41 "data/maps/TelokTown_Mart/scripts.pory"
	release
# 42 "data/maps/TelokTown_Mart/scripts.pory"
	end
# 43 "data/maps/TelokTown_Mart/scripts.pory"

# 44 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_EventScript_Boy::
# 45 "data/maps/TelokTown_Mart/scripts.pory"
	msgbox TelokTown_Mart_Text_RestoreHPWithPotion, MSGBOX_NPC
# 46 "data/maps/TelokTown_Mart/scripts.pory"
	end
# 47 "data/maps/TelokTown_Mart/scripts.pory"

# 48 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_Text_PokeBallsAreSoldOut:
# 49 "data/maps/TelokTown_Mart/scripts.pory"
	.string "The clerk says they're all sold out.\n"
# 50 "data/maps/TelokTown_Mart/scripts.pory"
	.string "I can't buy any POKé BALLS.$"
# 51 "data/maps/TelokTown_Mart/scripts.pory"

# 52 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_Text_ImGoingToBuyPokeBalls:
# 53 "data/maps/TelokTown_Mart/scripts.pory"
	.string "I'm going to buy a bunch of POKé BALLS\n"
# 54 "data/maps/TelokTown_Mart/scripts.pory"
	.string "and catch a bunch of POKéMON!$"
# 55 "data/maps/TelokTown_Mart/scripts.pory"

# 56 "data/maps/TelokTown_Mart/scripts.pory"
TelokTown_Mart_Text_RestoreHPWithPotion:
# 57 "data/maps/TelokTown_Mart/scripts.pory"
	.string "If a POKéMON gets hurt and loses its HP\n"
# 58 "data/maps/TelokTown_Mart/scripts.pory"
	.string "and faints, it won't be able to battle.\p"
# 59 "data/maps/TelokTown_Mart/scripts.pory"
	.string "To prevent your POKéMON from fainting,\n"
# 60 "data/maps/TelokTown_Mart/scripts.pory"
	.string "restore its HP with a POTION.$"
