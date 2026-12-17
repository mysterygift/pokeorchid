SevenIsland_SevaultCanyon_Entrance_MapScripts::
	.byte 0


SevenIsland_SevaultCanyon_Entrance_EventScript_Miah::
# 4 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	trainerbattle_single TRAINER_SEVII_MIAH, SevenIsland_SevaultCanyon_Entrance_Text_MiahIntro, SevenIsland_SevaultCanyon_Entrance_Text_MiahDefeat
# 5 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_Text_MiahPost, MSGBOX_AUTOCLOSE
	return


SevenIsland_SevaultCanyon_Entrance_EventScript_Eve::
# 21 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_EventScript_Eve_Text_0, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_Entrance_EventScript_Jon::
# 25 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_EventScript_Jon_Text_0, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_Entrance_EventScript_Nicolas::
# 29 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	trainerbattle_single TRAINER_SEVII_NICOLAS, SevenIsland_SevaultCanyon_Entrance_Text_NicolasIntro, SevenIsland_SevaultCanyon_Entrance_Text_NicolasDefeat
# 30 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_Text_NicolasPost, MSGBOX_AUTOCLOSE
	return


SevenIsland_SevaultCanyon_Entrance_EventScript_Madeline::
# 46 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	trainerbattle_single TRAINER_SEVII_MADELINE, SevenIsland_SevaultCanyon_Entrance_Text_MadelineIntro, SevenIsland_SevaultCanyon_Entrance_Text_MadelineDefeat
# 47 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_Text_MadelinePost, MSGBOX_AUTOCLOSE
	return


SevenIsland_SevaultCanyon_Entrance_EventScript_Mason::
# 63 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_3
SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_2:
# 66 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_EventScript_Eve_Text_0, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_1:
# 64 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_Text_0, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_3:
# 63 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	goto_if_lt SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_1
	goto SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_2


SevenIsland_SevaultCanyon_Entrance_EventScript_RouteSign::
# 71 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Entrance_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


SevenIsland_SevaultCanyon_Entrance_EventScript_Eve_Text_0:
# 21 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "The canyon ahead is steep. Get ready\n"
	.string "for a climb!$"

SevenIsland_SevaultCanyon_Entrance_EventScript_Jon_Text_0:
# 25 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "The Sevii Islands are so peaceful. I\n"
	.string "could stay here forever.$"

SevenIsland_SevaultCanyon_Entrance_EventScript_Mason_Text_0:
# 64 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "If it's Crag you're after, go into the\n"
	.string "canyon on the right and up the first\l"
	.string "steps. You can't miss it. It's the only\l"
	.string "cliff with somebody in front of it.$"

SevenIsland_SevaultCanyon_Entrance_EventScript_RouteSign_Text_0:
# 71 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "SEVAULT CANYON ENTRANCE\n"
	.string "Tanoby Ruins lie beyond the canyon.$"

SevenIsland_SevaultCanyon_Entrance_Text_MiahIntro::
# 8 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "A sweet scent drifts through the\n"
	.string "canyon...$"

SevenIsland_SevaultCanyon_Entrance_Text_MiahDefeat::
# 12 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "How bitter...$"

SevenIsland_SevaultCanyon_Entrance_Text_MiahPost::
# 16 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "The sunsets out here are something\n"
	.string "special.$"

SevenIsland_SevaultCanyon_Entrance_Text_NicolasIntro::
# 33 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "Sevault Canyon is tough. Prove you're\n"
	.string "ready!$"

SevenIsland_SevaultCanyon_Entrance_Text_NicolasDefeat::
# 37 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "You'll do fine in there.$"

SevenIsland_SevaultCanyon_Entrance_Text_NicolasPost::
# 41 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "The canyon ahead is steep. Get ready\n"
	.string "for a climb!$"

SevenIsland_SevaultCanyon_Entrance_Text_MadelineIntro::
# 50 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "Rangers patrol here. Let's see your\n"
	.string "skill!$"

SevenIsland_SevaultCanyon_Entrance_Text_MadelineDefeat::
# 54 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "Impressive work.$"

SevenIsland_SevaultCanyon_Entrance_Text_MadelinePost::
# 58 "data/maps/SevenIsland_SevaultCanyon_Entrance/scripts.pory"
	.string "Hiking all day is tiring, but the views\n"
	.string "make it worth it.$"
