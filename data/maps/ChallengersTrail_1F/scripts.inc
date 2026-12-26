ChallengersTrail_1F_MapScripts::
	.byte 0


ChallengersTrail_1F_EventScript_Gopal::
# 4 "data/maps/ChallengersTrail_1F/scripts.pory"
	trainerbattle_single TRAINER_GOPAL_TRAIL, ChallengersTrail_1F_Text_GopalIntro, ChallengersTrail_1F_Text_GopalDefeat
# 5 "data/maps/ChallengersTrail_1F/scripts.pory"
	msgbox ChallengersTrail_1F_EventScript_Gopal_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_1F_EventScript_Marcus::
# 18 "data/maps/ChallengersTrail_1F/scripts.pory"
	trainerbattle_single TRAINER_MARCUS_TRAIL, ChallengersTrail_1F_Text_MarcusIntro, ChallengersTrail_1F_Text_MarcusDefeat
# 19 "data/maps/ChallengersTrail_1F/scripts.pory"
	msgbox ChallengersTrail_1F_EventScript_Marcus_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_1F_EventScript_Hafiz::
# 32 "data/maps/ChallengersTrail_1F/scripts.pory"
	trainerbattle_single TRAINER_HAFIZ_TRAIL, ChallengersTrail_1F_Text_HafizIntro, ChallengersTrail_1F_Text_HafizDefeat
# 33 "data/maps/ChallengersTrail_1F/scripts.pory"
	msgbox ChallengersTrail_1F_EventScript_Hafiz_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_1F_EventScript_Route1::
# 48 "data/maps/ChallengersTrail_1F/scripts.pory"
	msgbox ChallengersTrail_1F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


ChallengersTrail_1F_EventScript_Gopal_Text_0:
# 5 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "Up on that bridge you can see the whole\n"
	.string "cave. Down here you just walk.$"

ChallengersTrail_1F_EventScript_Marcus_Text_0:
# 19 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "This is just the start. The cliff\n"
	.string "outside is worse.$"

ChallengersTrail_1F_EventScript_Hafiz_Text_0:
# 33 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "That boulder at the end of the hall\n"
	.string "wasn't always there. Something's behind\l"
	.string "it.$"

ChallengersTrail_1F_EventScript_Route1_Text_0:
# 48 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "Challenger's Trail. Only the best\n"
	.string "Trainers make it to the top.$"

ChallengersTrail_1F_Text_GopalIntro::
# 9 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "Every Badge in Tosa, eh? The Trail\n"
	.string "doesn't care!$"

ChallengersTrail_1F_Text_GopalDefeat::
# 13 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "Ha! Maybe it does.$"

ChallengersTrail_1F_Text_MarcusIntro::
# 23 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "Only the best get to the top. Prove it.$"

ChallengersTrail_1F_Text_MarcusDefeat::
# 27 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "All right, you've proved it.$"

ChallengersTrail_1F_Text_HafizIntro::
# 37 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "Hup! My Pokémon could move boulders!$"

ChallengersTrail_1F_Text_HafizDefeat::
# 41 "data/maps/ChallengersTrail_1F/scripts.pory"
	.string "Hup... no...$"
