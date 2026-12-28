gText_HowMayIServeYou::
	.string "Welcome!\p"
	.string "How may I serve you?$"

gText_PleaseComeAgain::
	.string "Please come again!$"

gText_PlayerWhatCanIDoForYou::
	.string "{PLAYER}{KUN}, welcome!\p"
	.string "What can I do for you?$"

Pokemart_DefaultItemList::
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	pokemartlistend

@ Orchid: the stock of every Mart in Tosa grows with the number of Badges the player holds, in whatever order they were won.
@ Clerks "call" this after their greeting. One list for each Badge count; each has everything in the one before it.
@   0: Poke Ball, Potion, Antidote, Paralyze Heal, Awakening, Burn Heal, Repel
@   1: Super Potion, Ice Heal     2: Great Ball      3: Revive, Super Repel   4: Hyper Potion
@   5: Ultra Ball, Full Heal      6: Max Repel       7: Max Potion            8: Full Restore
Common_EventScript_PokemartByBadges::
	setvar VAR_0x8004, 0
	call_if_set FLAG_BADGE01_GET, PokemartByBadges_EventScript_CountBadge
	call_if_set FLAG_BADGE02_GET, PokemartByBadges_EventScript_CountBadge
	call_if_set FLAG_BADGE03_GET, PokemartByBadges_EventScript_CountBadge
	call_if_set FLAG_BADGE04_GET, PokemartByBadges_EventScript_CountBadge
	call_if_set FLAG_BADGE05_GET, PokemartByBadges_EventScript_CountBadge
	call_if_set FLAG_BADGE06_GET, PokemartByBadges_EventScript_CountBadge
	call_if_set FLAG_BADGE07_GET, PokemartByBadges_EventScript_CountBadge
	call_if_set FLAG_BADGE08_GET, PokemartByBadges_EventScript_CountBadge
	goto_if_eq VAR_0x8004, 1, PokemartByBadges_EventScript_Badges1
	goto_if_eq VAR_0x8004, 2, PokemartByBadges_EventScript_Badges2
	goto_if_eq VAR_0x8004, 3, PokemartByBadges_EventScript_Badges3
	goto_if_eq VAR_0x8004, 4, PokemartByBadges_EventScript_Badges4
	goto_if_eq VAR_0x8004, 5, PokemartByBadges_EventScript_Badges5
	goto_if_eq VAR_0x8004, 6, PokemartByBadges_EventScript_Badges6
	goto_if_eq VAR_0x8004, 7, PokemartByBadges_EventScript_Badges7
	goto_if_eq VAR_0x8004, 8, PokemartByBadges_EventScript_Badges8
	pokemart Pokemart_Badges0
	return

PokemartByBadges_EventScript_CountBadge:
	addvar VAR_0x8004, 1
	return

PokemartByBadges_EventScript_Badges1:
	pokemart Pokemart_Badges1
	return

PokemartByBadges_EventScript_Badges2:
	pokemart Pokemart_Badges2
	return

PokemartByBadges_EventScript_Badges3:
	pokemart Pokemart_Badges3
	return

PokemartByBadges_EventScript_Badges4:
	pokemart Pokemart_Badges4
	return

PokemartByBadges_EventScript_Badges5:
	pokemart Pokemart_Badges5
	return

PokemartByBadges_EventScript_Badges6:
	pokemart Pokemart_Badges6
	return

PokemartByBadges_EventScript_Badges7:
	pokemart Pokemart_Badges7
	return

PokemartByBadges_EventScript_Badges8:
	pokemart Pokemart_Badges8
	return

	.align 2
Pokemart_Badges0:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges1:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges2:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges3:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges4:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges5:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges6:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges7:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	pokemartlistend

	.align 2
Pokemart_Badges8:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_MAX_REPEL
	pokemartlistend
