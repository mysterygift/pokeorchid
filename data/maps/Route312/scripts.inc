Route312_MapScripts::
	.byte 0


Route312_EventScript_Route1::
# 6 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route312_EventScript_Laps::
# 11 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_Laps_Text_0, MSGBOX_NPC
	return


Route312_EventScript_Beauty::
# 15 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_Beauty_Text_0, MSGBOX_NPC
	return


Route312_EventScript_Influencer::
# 19 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_Influencer_Text_0, MSGBOX_NPC
	return


Route312_EventScript_Ducking::
# 23 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_Ducking_Text_0, MSGBOX_NPC
	return


Route312_EventScript_BigSister::
# 27 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_BigSister_Text_0, MSGBOX_NPC
	return


Route312_EventScript_Artist::
# 31 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_Artist_Text_0, MSGBOX_NPC
	return


Route312_EventScript_QuietSwimmer::
# 35 "data/maps/Route312/scripts.pory"
	lock
# 36 "data/maps/Route312/scripts.pory"
	faceplayer
# 37 "data/maps/Route312/scripts.pory"
	goto_if_set FLAG_RECEIVED_MYSTIC_WATER_ROUTE_312, Route312_EventScript_QuietSwimmer_2
# 42 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_QuietSwimmer_Text_1, MSGBOX_DEFAULT
# 43 "data/maps/Route312/scripts.pory"
	giveitem ITEM_MYSTIC_WATER
# 44 "data/maps/Route312/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route312_EventScript_QuietSwimmer_5
# 49 "data/maps/Route312/scripts.pory"
	setflag FLAG_RECEIVED_MYSTIC_WATER_ROUTE_312
# 50 "data/maps/Route312/scripts.pory"
	release
	return

Route312_EventScript_QuietSwimmer_2:
# 38 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_QuietSwimmer_Text_0, MSGBOX_DEFAULT
# 39 "data/maps/Route312/scripts.pory"
	release
	end

Route312_EventScript_QuietSwimmer_5:
# 45 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_QuietSwimmer_Text_2, MSGBOX_DEFAULT
# 46 "data/maps/Route312/scripts.pory"
	release
	end


Route312_EventScript_BengHuat::
# 54 "data/maps/Route312/scripts.pory"
	trainerbattle_single TRAINER_BENG_HUAT_ROUTE312, Route312_Text_BengHuatIntro, Route312_Text_BengHuatDefeat
# 55 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_BengHuat_Text_0, MSGBOX_AUTOCLOSE
	end


Route312_EventScript_Isaac::
# 68 "data/maps/Route312/scripts.pory"
	trainerbattle_single TRAINER_ISAAC_ROUTE312, Route312_Text_IsaacIntro, Route312_Text_IsaacDefeat
# 69 "data/maps/Route312/scripts.pory"
	msgbox Route312_EventScript_Isaac_Text_0, MSGBOX_AUTOCLOSE
	end


Route312_EventScript_Route1_Text_0:
# 6 "data/maps/Route312/scripts.pory"
	.string "The current's strong out here. Keep\n"
	.string "swimming!$"

Route312_EventScript_Laps_Text_0:
# 11 "data/maps/Route312/scripts.pory"
	.string "Forty-one! Forty-two!\p"
	.string "I'm running round this sandbar until the\n"
	.string "tide comes in. Then I'm going to swim\l"
	.string "round it.$"

Route312_EventScript_Beauty_Text_0:
# 15 "data/maps/Route312/scripts.pory"
	.string "He said it'd be quiet out here, just the\n"
	.string "two of us and the sea.\p"
	.string "He's been on his phone since we arrived.$"

Route312_EventScript_Influencer_Text_0:
# 19 "data/maps/Route312/scripts.pory"
	.string "Hold on, the light's perfect. One more.\n"
	.string "One more!\p"
	.string "Isn't it lovely, getting away from\n"
	.string "everything?$"

Route312_EventScript_Ducking_Text_0:
# 23 "data/maps/Route312/scripts.pory"
	.string "I can swim! Look! I'm swimming!\p"
	.string "Don't let go!$"

Route312_EventScript_BigSister_Text_0:
# 27 "data/maps/Route312/scripts.pory"
	.string "I let go ages ago. Don't tell him.$"

Route312_EventScript_Artist_Text_0:
# 31 "data/maps/Route312/scripts.pory"
	.string "I've painted this same bit of sea every\n"
	.string "day for a month. It's never once been\l"
	.string "the same colour.$"

Route312_EventScript_QuietSwimmer_Text_0:
# 38 "data/maps/Route312/scripts.pory"
	.string "Listen to that. Nothing at all.$"

Route312_EventScript_QuietSwimmer_Text_1:
# 42 "data/maps/Route312/scripts.pory"
	.string "Oh! Nobody ever finds me in here, behind\n"
	.string "the rocks.\p"
	.string "I picked this up off the bottom. You\n"
	.string "look as if you're out on the water a lot,\l"
	.string "so you have it.$"

Route312_EventScript_QuietSwimmer_Text_2:
# 45 "data/maps/Route312/scripts.pory"
	.string "Your Bag's full. I'll be here. I'm always\n"
	.string "here.$"

Route312_EventScript_BengHuat_Text_0:
# 55 "data/maps/Route312/scripts.pory"
	.string "This is the best spot south of\n"
	.string "Wavebreak. Don't tell the lot on the\l"
	.string "pier.$"

Route312_EventScript_Isaac_Text_0:
# 69 "data/maps/Route312/scripts.pory"
	.string "There's a mountain out there, under the\n"
	.string "water. You can swim right into the\l"
	.string "middle of it.$"

Route312_Text_BengHuatIntro::
# 59 "data/maps/Route312/scripts.pory"
	.string "Shh. They can hear you coming from miles\n"
	.string "off.$"

Route312_Text_BengHuatDefeat::
# 63 "data/maps/Route312/scripts.pory"
	.string "Well, they've all gone now.$"

Route312_Text_IsaacIntro::
# 73 "data/maps/Route312/scripts.pory"
	.string "I've been out here since breakfast.\n"
	.string "Race me, or battle me!$"

Route312_Text_IsaacDefeat::
# 77 "data/maps/Route312/scripts.pory"
	.string "I should have had more breakfast.$"
