ChallengersTrail_3F_MapScripts::
	.byte 0


ChallengersTrail_3F_EventScript_ZhiHao::
# 4 "data/maps/ChallengersTrail_3F/scripts.pory"
	trainerbattle_single TRAINER_ZHI_HAO_TRAIL, ChallengersTrail_3F_Text_ZhiHaoIntro, ChallengersTrail_3F_Text_ZhiHaoDefeat
# 5 "data/maps/ChallengersTrail_3F/scripts.pory"
	msgbox ChallengersTrail_3F_EventScript_ZhiHao_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_3F_EventScript_Rizal::
# 18 "data/maps/ChallengersTrail_3F/scripts.pory"
	trainerbattle_single TRAINER_RIZAL_TRAIL, ChallengersTrail_3F_Text_RizalIntro, ChallengersTrail_3F_Text_RizalDefeat
# 19 "data/maps/ChallengersTrail_3F/scripts.pory"
	msgbox ChallengersTrail_3F_EventScript_Rizal_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_3F_EventScript_Ghani::
# 32 "data/maps/ChallengersTrail_3F/scripts.pory"
	trainerbattle_single TRAINER_GHANI_TRAIL, ChallengersTrail_3F_Text_GhaniIntro, ChallengersTrail_3F_Text_GhaniDefeat
# 33 "data/maps/ChallengersTrail_3F/scripts.pory"
	msgbox ChallengersTrail_3F_EventScript_Ghani_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_3F_EventScript_Route1::
# 48 "data/maps/ChallengersTrail_3F/scripts.pory"
	msgbox ChallengersTrail_3F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


ChallengersTrail_3F_EventScript_ZhiHao_Text_0:
# 5 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "The high way goes round the pit. Don't\n"
	.string "fall in.$"

ChallengersTrail_3F_EventScript_Rizal_Text_0:
# 19 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "One more hall. Then it's Victory Village.$"

ChallengersTrail_3F_EventScript_Ghani_Text_0:
# 33 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "Go on. Victory Village is through there,\n"
	.string "and the League after it.$"

ChallengersTrail_3F_EventScript_Route1_Text_0:
# 48 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "The Pokémon League's just past this\n"
	.string "floor. Good luck!$"

ChallengersTrail_3F_Text_ZhiHaoIntro::
# 9 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "Dragons live at the top of this\n"
	.string "mountain. So do I.$"

ChallengersTrail_3F_Text_ZhiHaoDefeat::
# 13 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "My dragons bow to you.$"

ChallengersTrail_3F_Text_RizalIntro::
# 23 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "The League's close. Can you smell it?$"

ChallengersTrail_3F_Text_RizalDefeat::
# 27 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "You'll do well up there.$"

ChallengersTrail_3F_Text_GhaniIntro::
# 37 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "The last Trainer on the Trail. Nobody\n"
	.string "passes me without a fight.$"

ChallengersTrail_3F_Text_GhaniDefeat::
# 41 "data/maps/ChallengersTrail_3F/scripts.pory"
	.string "Nobody until now.$"
