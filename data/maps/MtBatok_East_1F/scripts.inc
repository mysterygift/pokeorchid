MtBatok_East_1F_MapScripts::
# 5 "data/maps/MtBatok_East_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_East_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_East_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/MtBatok_East_1F/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
# 7 "data/maps/MtBatok_East_1F/scripts.pory"
	setvar VAR_0x8004, 33
# 8 "data/maps/MtBatok_East_1F/scripts.pory"
	setvar VAR_0x8005, 30
# 9 "data/maps/MtBatok_East_1F/scripts.pory"
	call MtBatok_East_EventScript_PlaceRockPokemon
	return


MtBatok_East_EventScript_PlaceRockPokemon::
# 15 "data/maps/MtBatok_East_1F/scripts.pory"
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
# 16 "data/maps/MtBatok_East_1F/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, MtBatok_East_EventScript_PlaceRockPokemon_2
# 16 "data/maps/MtBatok_East_1F/scripts.pory"
	compare VAR_TEMP_2, VAR_0x8004
	goto_if_ne MtBatok_East_EventScript_PlaceRockPokemon_2
# 16 "data/maps/MtBatok_East_1F/scripts.pory"
	compare VAR_TEMP_3, VAR_0x8005
	goto_if_ne MtBatok_East_EventScript_PlaceRockPokemon_2
MtBatok_East_EventScript_PlaceRockPokemon_1:
	return

MtBatok_East_EventScript_PlaceRockPokemon_2:
# 17 "data/maps/MtBatok_East_1F/scripts.pory"
	setflag FLAG_TEMP_1
	goto MtBatok_East_EventScript_PlaceRockPokemon_1


MtBatok_East_EventScript_RockPokemon::
# 23 "data/maps/MtBatok_East_1F/scripts.pory"
	lock
# 24 "data/maps/MtBatok_East_1F/scripts.pory"
	playmoncry SPECIES_GIGALITH, CRY_MODE_NORMAL
# 25 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_EventScript_RockPokemon_Text_0
# 26 "data/maps/MtBatok_East_1F/scripts.pory"
	waitmoncry
# 27 "data/maps/MtBatok_East_1F/scripts.pory"
	release
	return


MtBatok_East_1F_EventScript_StrengthHiker::
# 31 "data/maps/MtBatok_East_1F/scripts.pory"
	lock
# 32 "data/maps/MtBatok_East_1F/scripts.pory"
	faceplayer
# 33 "data/maps/MtBatok_East_1F/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_STRENGTH, MtBatok_East_1F_EventScript_StrengthHiker_2
MtBatok_East_1F_EventScript_StrengthHiker_1:
# 43 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_StrengthHiker_Text_2
# 44 "data/maps/MtBatok_East_1F/scripts.pory"
	release
	return

MtBatok_East_1F_EventScript_StrengthHiker_2:
# 34 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_StrengthHiker_Text_0
# 35 "data/maps/MtBatok_East_1F/scripts.pory"
	giveitem ITEM_HM_STRENGTH
# 36 "data/maps/MtBatok_East_1F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq MtBatok_East_1F_EventScript_StrengthHiker_5
# 41 "data/maps/MtBatok_East_1F/scripts.pory"
	setflag FLAG_RECEIVED_HM_STRENGTH
	goto MtBatok_East_1F_EventScript_StrengthHiker_1

MtBatok_East_1F_EventScript_StrengthHiker_5:
# 37 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_StrengthHiker_Text_1
# 38 "data/maps/MtBatok_East_1F/scripts.pory"
	release
	end


MtBatok_East_1F_EventScript_Route1::
# 51 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_East_1F_EventScript_Arif::
# 58 "data/maps/MtBatok_East_1F/scripts.pory"
	trainerbattle_single TRAINER_ARIF, MtBatok_East_1F_Text_ArifIntro, MtBatok_East_1F_Text_ArifDefeat
# 59 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_Arif_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_1F_EventScript_Lim::
# 72 "data/maps/MtBatok_East_1F/scripts.pory"
	trainerbattle_single TRAINER_LIM_BATOK, MtBatok_East_1F_Text_LimIntro, MtBatok_East_1F_Text_LimDefeat
# 73 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_Lim_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_1F_EventScript_Siti::
# 86 "data/maps/MtBatok_East_1F/scripts.pory"
	trainerbattle_single TRAINER_SITI_BATOK, MtBatok_East_1F_Text_SitiIntro, MtBatok_East_1F_Text_SitiDefeat
# 87 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_Siti_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_1F_EventScript_Muthu::
# 100 "data/maps/MtBatok_East_1F/scripts.pory"
	trainerbattle_single TRAINER_MUTHU_BATOK, MtBatok_East_1F_Text_MuthuIntro, MtBatok_East_1F_Text_MuthuDefeat
# 101 "data/maps/MtBatok_East_1F/scripts.pory"
	msgbox MtBatok_East_1F_EventScript_Muthu_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_EventScript_RockPokemon_Text_0:
# 25 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Roggenrola, Boldore and a Gigalith are\n"
	.string "dozing in the tunnel. They won't budge.\p"
	.string "Maybe they'd make way for a Trainer\n"
	.string "with more Badges.$"

MtBatok_East_1F_EventScript_StrengthHiker_Text_0:
# 34 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "You got past the rock Pokémon? Then\n"
	.string "you can have this. I've moved enough\l"
	.string "boulders for one lifetime.$"

MtBatok_East_1F_EventScript_StrengthHiker_Text_1:
# 37 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "No room in your Bag? I'll wait. I'm good\n"
	.string "at waiting.$"

MtBatok_East_1F_EventScript_StrengthHiker_Text_2:
# 43 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Strength shifts boulders out of the\n"
	.string "way. Out on the islands, you'll want it.$"

MtBatok_East_1F_EventScript_Route1_Text_0:
# 51 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "This side of Mt. Batok comes out on\n"
	.string "Route 307.$"

MtBatok_East_1F_EventScript_Arif_Text_0:
# 59 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "The hiker by the river taught me to\n"
	.string "push rocks.$"

MtBatok_East_1F_EventScript_Lim_Text_0:
# 73 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "The way up is long. Rest when you need\n"
	.string "to.$"

MtBatok_East_1F_EventScript_Siti_Text_0:
# 87 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Surf the river and you'll find more of\n"
	.string "the cave.$"

MtBatok_East_1F_EventScript_Muthu_Text_0:
# 101 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Past here the mountain only goes up.$"

MtBatok_East_1F_Text_ArifIntro::
# 63 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "You moved those boulders? Then you're\n"
	.string "worth a fight!$"

MtBatok_East_1F_Text_ArifDefeat::
# 67 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Strong arms AND strong Pokémon.$"

MtBatok_East_1F_Text_LimIntro::
# 77 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "I've walked this mountain fifty years.\n"
	.string "Show me your stride.$"

MtBatok_East_1F_Text_LimDefeat::
# 81 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Your stride is longer than mine now.$"

MtBatok_East_1F_Text_SitiIntro::
# 91 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "The river down here is my favourite\n"
	.string "spot. Battle?$"

MtBatok_East_1F_Text_SitiDefeat::
# 95 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Well fought. The river agrees.$"

MtBatok_East_1F_Text_MuthuIntro::
# 105 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "Rock Pokémon sleep by the door. Did you\n"
	.string "wake them?$"

MtBatok_East_1F_Text_MuthuDefeat::
# 109 "data/maps/MtBatok_East_1F/scripts.pory"
	.string "You're tougher than a Gigalith!$"
