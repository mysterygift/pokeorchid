PokemonLeague_MapScripts::
	.byte 0


VictoryVillage_EventScript_Climber::
# 5 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_Climber_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_EliteFourFan::
# 9 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_EliteFourFan_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_SternFan::
# 13 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_SternFan_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_StockUp::
# 17 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_StockUp_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_AceWei::
# 23 "data/maps/PokemonLeague/scripts.pory"
	lock
# 24 "data/maps/PokemonLeague/scripts.pory"
	faceplayer
# 25 "data/maps/PokemonLeague/scripts.pory"
	checktrainerflag TRAINER_VICTORY_ACE_WEI
	goto_if 1, VictoryVillage_EventScript_AceWei_2
# 30 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceWei_Text_1, MSGBOX_YESNO
# 31 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq VictoryVillage_EventScript_AceWei_5
# 36 "data/maps/PokemonLeague/scripts.pory"
	closemessage
# 37 "data/maps/PokemonLeague/scripts.pory"
	trainerbattle_no_intro TRAINER_VICTORY_ACE_WEI, VictoryVillage_Text_AceWeiDefeat
# 38 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceWei_Text_3, MSGBOX_DEFAULT
# 39 "data/maps/PokemonLeague/scripts.pory"
	release
	end

VictoryVillage_EventScript_AceWei_2:
# 26 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceWei_Text_0, MSGBOX_DEFAULT
# 27 "data/maps/PokemonLeague/scripts.pory"
	release
	end

VictoryVillage_EventScript_AceWei_5:
# 32 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceWei_Text_2, MSGBOX_DEFAULT
# 33 "data/maps/PokemonLeague/scripts.pory"
	release
	end


VictoryVillage_EventScript_AcePriya::
# 48 "data/maps/PokemonLeague/scripts.pory"
	lock
# 49 "data/maps/PokemonLeague/scripts.pory"
	faceplayer
# 50 "data/maps/PokemonLeague/scripts.pory"
	checktrainerflag TRAINER_VICTORY_ACE_PRIYA
	goto_if 1, VictoryVillage_EventScript_AcePriya_2
# 55 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AcePriya_Text_1, MSGBOX_YESNO
# 56 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq VictoryVillage_EventScript_AcePriya_5
# 61 "data/maps/PokemonLeague/scripts.pory"
	closemessage
# 62 "data/maps/PokemonLeague/scripts.pory"
	trainerbattle_no_intro TRAINER_VICTORY_ACE_PRIYA, VictoryVillage_Text_AcePriyaDefeat
# 63 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AcePriya_Text_3, MSGBOX_DEFAULT
# 64 "data/maps/PokemonLeague/scripts.pory"
	release
	end

VictoryVillage_EventScript_AcePriya_2:
# 51 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AcePriya_Text_0, MSGBOX_DEFAULT
# 52 "data/maps/PokemonLeague/scripts.pory"
	release
	end

VictoryVillage_EventScript_AcePriya_5:
# 57 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AcePriya_Text_2, MSGBOX_DEFAULT
# 58 "data/maps/PokemonLeague/scripts.pory"
	release
	end


VictoryVillage_EventScript_AceIdris::
# 73 "data/maps/PokemonLeague/scripts.pory"
	lock
# 74 "data/maps/PokemonLeague/scripts.pory"
	faceplayer
# 75 "data/maps/PokemonLeague/scripts.pory"
	checktrainerflag TRAINER_VICTORY_ACE_IDRIS
	goto_if 1, VictoryVillage_EventScript_AceIdris_2
# 80 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceIdris_Text_1, MSGBOX_YESNO
# 81 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq VictoryVillage_EventScript_AceIdris_5
# 86 "data/maps/PokemonLeague/scripts.pory"
	closemessage
# 87 "data/maps/PokemonLeague/scripts.pory"
	trainerbattle_no_intro TRAINER_VICTORY_ACE_IDRIS, VictoryVillage_Text_AceIdrisDefeat
# 88 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceIdris_Text_3, MSGBOX_DEFAULT
# 89 "data/maps/PokemonLeague/scripts.pory"
	release
	end

VictoryVillage_EventScript_AceIdris_2:
# 76 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceIdris_Text_0, MSGBOX_DEFAULT
# 77 "data/maps/PokemonLeague/scripts.pory"
	release
	end

VictoryVillage_EventScript_AceIdris_5:
# 82 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceIdris_Text_2, MSGBOX_DEFAULT
# 83 "data/maps/PokemonLeague/scripts.pory"
	release
	end


VictoryVillage_EventScript_AceNadia::
# 98 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceNadia_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_AceTomas::
# 102 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_AceTomas_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_ScoutFactory::
# 109 "data/maps/PokemonLeague/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, VictoryVillage_EventScript_ScoutFactory_1
# 112 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutFactory_Text_1, MSGBOX_NPC
	return

VictoryVillage_EventScript_ScoutFactory_1:
# 110 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutFactory_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_ScoutDungeon::
# 117 "data/maps/PokemonLeague/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, VictoryVillage_EventScript_ScoutDungeon_1
# 120 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutDungeon_Text_1, MSGBOX_NPC
	return

VictoryVillage_EventScript_ScoutDungeon_1:
# 118 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutDungeon_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_ScoutSpire::
# 125 "data/maps/PokemonLeague/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, VictoryVillage_EventScript_ScoutSpire_1
# 128 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutSpire_Text_1, MSGBOX_NPC
	return

VictoryVillage_EventScript_ScoutSpire_1:
# 126 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutSpire_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_ScoutClub::
# 133 "data/maps/PokemonLeague/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, VictoryVillage_EventScript_ScoutClub_1
# 136 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutClub_Text_1, MSGBOX_NPC
	return

VictoryVillage_EventScript_ScoutClub_1:
# 134 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutClub_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_ScoutPaldea::
# 141 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutPaldea_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_ScoutGalar::
# 145 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutGalar_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_ScoutUnova::
# 149 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_ScoutUnova_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_TouristGarden::
# 155 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq VictoryVillage_EventScript_TouristGarden_1
# 157 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq VictoryVillage_EventScript_TouristGarden_2
# 159 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge VictoryVillage_EventScript_TouristGarden_3
# 162 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristGarden_Text_3, MSGBOX_NPC
	return

VictoryVillage_EventScript_TouristGarden_1:
# 156 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristGarden_Text_0, MSGBOX_NPC
	return

VictoryVillage_EventScript_TouristGarden_2:
# 158 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristGarden_Text_1, MSGBOX_NPC
	return

VictoryVillage_EventScript_TouristGarden_3:
# 160 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristGarden_Text_2, MSGBOX_NPC
	return


VictoryVillage_EventScript_TouristLost::
# 167 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristLost_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_TouristInn::
# 171 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq VictoryVillage_EventScript_TouristInn_1
# 171 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq VictoryVillage_EventScript_TouristInn_1
# 173 "data/maps/PokemonLeague/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge VictoryVillage_EventScript_TouristInn_2
# 176 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristInn_Text_2, MSGBOX_NPC
	return

VictoryVillage_EventScript_TouristInn_1:
# 172 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristInn_Text_0, MSGBOX_NPC
	return

VictoryVillage_EventScript_TouristInn_2:
# 174 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_TouristInn_Text_1, MSGBOX_NPC
	return


VictoryVillage_EventScript_Cameraman::
# 181 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_Cameraman_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_PokeFanF::
# 185 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_PokeFanF_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_PokeFanM::
# 189 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_PokeFanM_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_PokeFanChild::
# 193 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_PokeFanChild_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_PokeFanCourt::
# 197 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_PokeFanCourt_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_SageSpirits::
# 201 "data/maps/PokemonLeague/scripts.pory"
	msgbox VictoryVillage_EventScript_SageSpirits_Text_0, MSGBOX_NPC
	return


VictoryVillage_EventScript_Climber_Text_0:
# 5 "data/maps/PokemonLeague/scripts.pory"
	.string "You came all the way up Challenger's\n"
	.string "Trail on foot? Then you must be ready\l"
	.string "to face the Elite Four.$"

VictoryVillage_EventScript_EliteFourFan_Text_0:
# 9 "data/maps/PokemonLeague/scripts.pory"
	.string "Siya, Fue, Stern and Mawray are four of\n"
	.string "the strongest Trainers in Tosa. You\l"
	.string "have to beat them one after the other,\l"
	.string "without a rest at the Pokémon Centre.$"

VictoryVillage_EventScript_SternFan_Text_0:
# 13 "data/maps/PokemonLeague/scripts.pory"
	.string "Captain Stern sailed the seas for\n"
	.string "thirty years before joining the Elite\l"
	.string "Four. The captain's Steel-type Pokémon\l"
	.string "are as tough as an anchor.$"

VictoryVillage_EventScript_StockUp_Text_0:
# 17 "data/maps/PokemonLeague/scripts.pory"
	.string "You should stock up at the Mart and\n"
	.string "rest at the Pokémon Centre before you\l"
	.string "climb the hill. Once the challenge\l"
	.string "begins, there is no turning back.$"

VictoryVillage_EventScript_AceWei_Text_0:
# 26 "data/maps/PokemonLeague/scripts.pory"
	.string "I've stopped shaking now. I only hope\n"
	.string "that my Pokémon have as well.$"

VictoryVillage_EventScript_AceWei_Text_1:
# 30 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm going up the hill to challenge the\n"
	.string "League this afternoon, and my hands\l"
	.string "won't stop shaking.\p"
	.string "Would you fancy warming me up for my\n"
	.string "attempt?$"

VictoryVillage_EventScript_AceWei_Text_2:
# 32 "data/maps/PokemonLeague/scripts.pory"
	.string "That's all right. I'll run through my\n"
	.string "battle plan once more.$"

VictoryVillage_EventScript_AceWei_Text_3:
# 38 "data/maps/PokemonLeague/scripts.pory"
	.string "Thank you, I needed that. It's better\n"
	.string "to make my mistakes down here than up\l"
	.string "there.$"

VictoryVillage_EventScript_AcePriya_Text_0:
# 51 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm going to rest my team at the\n"
	.string "Pokémon Centre, and then I'm going up.$"

VictoryVillage_EventScript_AcePriya_Text_1:
# 55 "data/maps/PokemonLeague/scripts.pory"
	.string "I've lost to the Elite Four twice, and\n"
	.string "this will be my third attempt at the\l"
	.string "League.\p"
	.string "Do you fancy warming my team up before\n"
	.string "I go?$"

VictoryVillage_EventScript_AcePriya_Text_2:
# 57 "data/maps/PokemonLeague/scripts.pory"
	.string "I understand. You should save your\n"
	.string "strength if you're going up as well.$"

VictoryVillage_EventScript_AcePriya_Text_3:
# 63 "data/maps/PokemonLeague/scripts.pory"
	.string "That was exactly the sort of battle I\n"
	.string "was hoping for. I know what I need to\l"
	.string "change now.$"

VictoryVillage_EventScript_AceIdris_Text_0:
# 76 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm going through the gate in a minute.\n"
	.string "I just want to enjoy the view first.$"

VictoryVillage_EventScript_AceIdris_Text_1:
# 80 "data/maps/PokemonLeague/scripts.pory"
	.string "The gate is right there, and I've been\n"
	.string "looking at it for an hour.\p"
	.string "I think I'd feel braver after a good\n"
	.string "battle. Would you fancy warming me up\l"
	.string "for the League?$"

VictoryVillage_EventScript_AceIdris_Text_2:
# 82 "data/maps/PokemonLeague/scripts.pory"
	.string "I don't blame you. I'll look at the gate\n"
	.string "for a little while longer.$"

VictoryVillage_EventScript_AceIdris_Text_3:
# 88 "data/maps/PokemonLeague/scripts.pory"
	.string "If I can stay on my feet against you,\n"
	.string "then I can walk through that gate.$"

VictoryVillage_EventScript_AceNadia_Text_0:
# 98 "data/maps/PokemonLeague/scripts.pory"
	.string "I made it as far as Captain Stern\n"
	.string "before I ran out of Full Restores. I'm\l"
	.string "buying twice as many this time.$"

VictoryVillage_EventScript_AceTomas_Text_0:
# 102 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm not battling anybody today. I want\n"
	.string "my Pokémon to be fresh when we walk\l"
	.string "through the palace doors.$"

VictoryVillage_EventScript_ScoutFactory_Text_0:
# 110 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm a talent scout for the Battle\n"
	.string "Factory on Pokétopia. We lend you the\l"
	.string "Pokémon, so I'm only interested in how\l"
	.string "you think.\p"
	.string "The Trainer on the left thinks very\n"
	.string "quickly indeed.$"

VictoryVillage_EventScript_ScoutFactory_Text_1:
# 112 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm a talent scout for the Battle\n"
	.string "Factory, which opens soon on Pokétopia.\l"
	.string "We'll lend you the Pokémon, so I'm only\l"
	.string "interested in how you think.\p"
	.string "The Trainer on the left thinks very\n"
	.string "quickly indeed.$"

VictoryVillage_EventScript_ScoutDungeon_Text_0:
# 118 "data/maps/PokemonLeague/scripts.pory"
	.string "I scout for the Battle Dungeon. It goes\n"
	.string "down thirty floors, and you can't see\l"
	.string "what's waiting for you on any of them.\p"
	.string "I'm looking for somebody who stays calm\n"
	.string "in the dark.$"

VictoryVillage_EventScript_ScoutDungeon_Text_1:
# 120 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm scouting for the Battle Dungeon,\n"
	.string "which is still being built. It will go\l"
	.string "down thirty floors, and you won't be\l"
	.string "able to see what's waiting for you on\l"
	.string "any of them.\p"
	.string "I'm looking for somebody who stays calm\n"
	.string "in the dark.$"

VictoryVillage_EventScript_ScoutSpire_Text_0:
# 126 "data/maps/PokemonLeague/scripts.pory"
	.string "Good day to you. I represent the Battle\n"
	.string "Spire at the Battle Park on Pokétopia.\p"
	.string "It has a hundred floors, and the Spire\n"
	.string "Tycoon waits at the top. If you do well\l"
	.string "at the League, I do hope that you will\l"
	.string "think of us.$"

VictoryVillage_EventScript_ScoutSpire_Text_1:
# 128 "data/maps/PokemonLeague/scripts.pory"
	.string "Good day to you. I represent the Battle\n"
	.string "Spire, part of the Battle Park that will\l"
	.string "soon open on Pokétopia.\p"
	.string "It will have a hundred floors, with the\n"
	.string "Spire Tycoon waiting at the top. If you\l"
	.string "do well at the League, I do hope that\l"
	.string "you will think of us when we open.$"

VictoryVillage_EventScript_ScoutClub_Text_0:
# 134 "data/maps/PokemonLeague/scripts.pory"
	.string "The Battle Club pays me to find\n"
	.string "Trainers with style. Winning helps, of\l"
	.string "course, but a crowd wants a show.\p"
	.string "You have a certain something. I'll be\n"
	.string "watching how you get on.$"

VictoryVillage_EventScript_ScoutClub_Text_1:
# 136 "data/maps/PokemonLeague/scripts.pory"
	.string "The Battle Club is paying me to find\n"
	.string "Trainers with style before its doors\l"
	.string "open. Winning helps, of course, but a\l"
	.string "crowd wants a show.\p"
	.string "You have a certain something. I'll be\n"
	.string "watching how you get on.$"

VictoryVillage_EventScript_ScoutPaldea_Text_0:
# 141 "data/maps/PokemonLeague/scripts.pory"
	.string "I've flown in from the Paldea League.\n"
	.string "Our Champions are ranked by how they\l"
	.string "battle, not by how many battles they\l"
	.string "win.\p"
	.string "Tosa's Trainers are tougher than I was\n"
	.string "told, so I'm writing everything down.$"

VictoryVillage_EventScript_ScoutGalar_Text_0:
# 145 "data/maps/PokemonLeague/scripts.pory"
	.string "I scout for the Galar League, where we\n"
	.string "battle in stadiums with fifty thousand\l"
	.string "people watching.\p"
	.string "This court has two benches' worth of\n"
	.string "people and a hedge, and the battles are\l"
	.string "every bit as good.$"

VictoryVillage_EventScript_ScoutUnova_Text_0:
# 149 "data/maps/PokemonLeague/scripts.pory"
	.string "The Unova League sent me to look for\n"
	.string "new talent. I was only meant to stay for\l"
	.string "a week, and that was two months ago.\p"
	.string "The breakfast at the inn is remarkable.$"

VictoryVillage_EventScript_TouristGarden_Text_0:
# 156 "data/maps/PokemonLeague/scripts.pory"
	.string "The sages have gone back to only\n"
	.string "raking. They seem relieved.$"

VictoryVillage_EventScript_TouristGarden_Text_1:
# 158 "data/maps/PokemonLeague/scripts.pory"
	.string "The sages sent a jar of water to the\n"
	.string "rally. They carried it down by hand.$"

VictoryVillage_EventScript_TouristGarden_Text_2:
# 160 "data/maps/PokemonLeague/scripts.pory"
	.string "The jars by the palace have been full\n"
	.string "all along. The sages share.$"

VictoryVillage_EventScript_TouristGarden_Text_3:
# 162 "data/maps/PokemonLeague/scripts.pory"
	.string "The sages rake this garden every\n"
	.string "morning, and the whole summit as well.\l"
	.string "I've been watching the stones for so\l"
	.string "long that my tour left without me.$"

VictoryVillage_EventScript_TouristLost_Text_0:
# 167 "data/maps/PokemonLeague/scripts.pory"
	.string "I only wanted to photograph the palace\n"
	.string "roof. Nobody told me that I would have\l"
	.string "to climb a mountain to reach it!$"

VictoryVillage_EventScript_TouristInn_Text_0:
# 172 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm staying at the inn. You can hear the\n"
	.string "Trainers practising their victory\l"
	.string "speeches through the walls.$"

VictoryVillage_EventScript_TouristInn_Text_1:
# 174 "data/maps/PokemonLeague/scripts.pory"
	.string "The inn gives you a bucket for your\n"
	.string "bath, and asks for it back afterwards.$"

VictoryVillage_EventScript_TouristInn_Text_2:
# 176 "data/maps/PokemonLeague/scripts.pory"
	.string "A bath at the inn is one bucket. You\n"
	.string "have to choose which half to wash.$"

VictoryVillage_EventScript_Cameraman_Text_0:
# 181 "data/maps/PokemonLeague/scripts.pory"
	.string "I film every challenger who walks\n"
	.string "through that gate. Most of them wave\l"
	.string "on the way up, and very few of them\l"
	.string "wave on the way down.$"

VictoryVillage_EventScript_PokeFanF_Text_0:
# 185 "data/maps/PokemonLeague/scripts.pory"
	.string "We took the first train this morning to\n"
	.string "get a good place by the court. My little\l"
	.string "one has been shouting for both sides at\l"
	.string "once.$"

VictoryVillage_EventScript_PokeFanM_Text_0:
# 189 "data/maps/PokemonLeague/scripts.pory"
	.string "I've got Fue's autograph on this fan,\n"
	.string "and I've got Mawray's on this cap. I only\l"
	.string "need Siya's and the captain's, and then\l"
	.string "I'll have them all!$"

VictoryVillage_EventScript_PokeFanChild_Text_0:
# 193 "data/maps/PokemonLeague/scripts.pory"
	.string "I'm going to be in the Elite Four when\n"
	.string "I'm bigger. I'm going to use only\l"
	.string "Pikachu, and nobody can stop me.$"

VictoryVillage_EventScript_PokeFanCourt_Text_0:
# 197 "data/maps/PokemonLeague/scripts.pory"
	.string "I come to the practice court every\n"
	.string "weekend. You can see tomorrow's\l"
	.string "Champion here today, and you don't even\l"
	.string "need a ticket.$"

VictoryVillage_EventScript_SageSpirits_Text_0:
# 201 "data/maps/PokemonLeague/scripts.pory"
	.string "This little house is for the spirits who\n"
	.string "lived on the hill before the League was\l"
	.string "built. We keep the flame burning inside\l"
	.string "it day and night, and they let us stay.$"

VictoryVillage_Text_AceWeiDefeat::
# 43 "data/maps/PokemonLeague/scripts.pory"
	.string "That certainly woke me up!$"

VictoryVillage_Text_AcePriyaDefeat::
# 68 "data/maps/PokemonLeague/scripts.pory"
	.string "You would have beaten Siya with that!$"

VictoryVillage_Text_AceIdrisDefeat::
# 93 "data/maps/PokemonLeague/scripts.pory"
	.string "I feel braver already, and I even lost!$"
