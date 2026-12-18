MtEmber_Exterior_MapScripts::
# 3 "data/maps/MtEmber_Exterior/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MtEmber_Exterior_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MtEmber_Exterior_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/MtEmber_Exterior/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, MtEmber_Exterior_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

MtEmber_Exterior_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/MtEmber_Exterior/scripts.pory"
	setmetatile 48, 18, 0x256, TRUE
# 6 "data/maps/MtEmber_Exterior/scripts.pory"
	setmetatile 48, 19, 0x25E, FALSE
	return


MtEmber_Exterior_EventScript_ExplosionTutor::
# 12 "data/maps/MtEmber_Exterior/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, MtEmber_Exterior_EventScript_ExplosionTutor_1
# 15 "data/maps/MtEmber_Exterior/scripts.pory"
	msgbox MtEmber_Exterior_EventScript_ExplosionTutor_Text_1, MSGBOX_NPC
	return

MtEmber_Exterior_EventScript_ExplosionTutor_1:
# 13 "data/maps/MtEmber_Exterior/scripts.pory"
	msgbox MtEmber_Exterior_EventScript_ExplosionTutor_Text_0, MSGBOX_NPC
	return


MtEmber_Exterior_EventScript_Grunt1::
# 20 "data/maps/MtEmber_Exterior/scripts.pory"
	msgbox MtEmber_Exterior_EventScript_Grunt1_Text_0, MSGBOX_NPC
	return


MtEmber_Exterior_EventScript_Grunt2::
# 24 "data/maps/MtEmber_Exterior/scripts.pory"
	msgbox MtEmber_Exterior_EventScript_Grunt2_Text_0, MSGBOX_NPC
	return


MtEmber_Exterior_EventScript_Jocelyn::
# 28 "data/maps/MtEmber_Exterior/scripts.pory"
	msgbox MtEmber_Exterior_EventScript_Grunt2_Text_0, MSGBOX_NPC
	return


MtEmber_Exterior_EventScript_Logan::
# 32 "data/maps/MtEmber_Exterior/scripts.pory"
	trainerbattle_single TRAINER_SEVII_LOGAN, MtEmber_Exterior_Text_LoganIntro, MtEmber_Exterior_Text_LoganDefeat
# 33 "data/maps/MtEmber_Exterior/scripts.pory"
	msgbox MtEmber_Exterior_Text_LoganPost, MSGBOX_AUTOCLOSE
	return


MtEmber_Exterior_EventScript_Beth::
# 49 "data/maps/MtEmber_Exterior/scripts.pory"
	trainerbattle_single TRAINER_SEVII_BETH, MtEmber_Exterior_Text_BethIntro, MtEmber_Exterior_Text_BethDefeat
# 50 "data/maps/MtEmber_Exterior/scripts.pory"
	msgbox MtEmber_Exterior_Text_BethPost, MSGBOX_AUTOCLOSE
	return


# 65 "data/maps/MtEmber_Exterior/scripts.pory"

# 66 "data/maps/MtEmber_Exterior/scripts.pory"
MtEmber_Exterior_EventScript_EdgeWarp_28_48::
# 67 "data/maps/MtEmber_Exterior/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 68 "data/maps/MtEmber_Exterior/scripts.pory"
	goto_if_ne VAR_RESULT, DIR_SOUTH, Sevii_EventScript_End
# 69 "data/maps/MtEmber_Exterior/scripts.pory"
	warp MAP_ONE_ISLAND_KINDLE_ROAD, 0
# 70 "data/maps/MtEmber_Exterior/scripts.pory"
	waitstate
# 71 "data/maps/MtEmber_Exterior/scripts.pory"
	end
# 72 "data/maps/MtEmber_Exterior/scripts.pory"

# 73 "data/maps/MtEmber_Exterior/scripts.pory"
MtEmber_Exterior_EventScript_EdgeWarp_29_48::
# 74 "data/maps/MtEmber_Exterior/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 75 "data/maps/MtEmber_Exterior/scripts.pory"
	goto_if_ne VAR_RESULT, DIR_SOUTH, Sevii_EventScript_End
# 76 "data/maps/MtEmber_Exterior/scripts.pory"
	warp MAP_ONE_ISLAND_KINDLE_ROAD, 1
# 77 "data/maps/MtEmber_Exterior/scripts.pory"
	waitstate
# 78 "data/maps/MtEmber_Exterior/scripts.pory"
	end
# 79 "data/maps/MtEmber_Exterior/scripts.pory"

# 80 "data/maps/MtEmber_Exterior/scripts.pory"
MtEmber_Exterior_EventScript_EdgeWarp_29_7::
# 81 "data/maps/MtEmber_Exterior/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 82 "data/maps/MtEmber_Exterior/scripts.pory"
	goto_if_ne VAR_RESULT, DIR_NORTH, Sevii_EventScript_End
# 83 "data/maps/MtEmber_Exterior/scripts.pory"
	warp MAP_MT_EMBER_SUMMIT, 0
# 84 "data/maps/MtEmber_Exterior/scripts.pory"
	waitstate
# 85 "data/maps/MtEmber_Exterior/scripts.pory"
	end

MtEmber_Exterior_EventScript_ExplosionTutor_Text_0:
# 13 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "Since all that strange weather, a\n"
	.string "crack's opened up at the end of the\l"
	.string "east path. Steam's been pouring out of\l"
	.string "it day and night.$"

MtEmber_Exterior_EventScript_ExplosionTutor_Text_1:
# 15 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "The ground here rumbles sometimes. Mt.\n"
	.string "Ember isn't fully asleep.$"

MtEmber_Exterior_EventScript_Grunt1_Text_0:
# 20 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "Mt. Ember is still smoking. Something\n"
	.string "lives at the very top...$"

MtEmber_Exterior_EventScript_Grunt2_Text_0:
# 24 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "It's so hot on this mountain! My\n"
	.string "Pokémon love it.$"

MtEmber_Exterior_Text_LoganIntro::
# 36 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "Rangers keep Mt. Ember safe. Show me\n"
	.string "your skill!$"

MtEmber_Exterior_Text_LoganDefeat::
# 40 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "You're the real deal.$"

MtEmber_Exterior_Text_LoganPost::
# 44 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "It's so hot on this mountain! My\n"
	.string "Pokémon love it.$"

MtEmber_Exterior_Text_BethIntro::
# 53 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "The mountain path is dangerous. Let me\n"
	.string "test you!$"

MtEmber_Exterior_Text_BethDefeat::
# 57 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "You can handle Mt. Ember.$"

MtEmber_Exterior_Text_BethPost::
# 61 "data/maps/MtEmber_Exterior/scripts.pory"
	.string "I came to the islands to camp under the\n"
	.string "stars.$"
