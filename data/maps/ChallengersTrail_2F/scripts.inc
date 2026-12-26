ChallengersTrail_2F_MapScripts::
	.byte 0


ChallengersTrail_2F_EventScript_Shirin::
# 4 "data/maps/ChallengersTrail_2F/scripts.pory"
	trainerbattle_single TRAINER_SHIRIN_TRAIL, ChallengersTrail_2F_Text_ShirinIntro, ChallengersTrail_2F_Text_ShirinDefeat
# 5 "data/maps/ChallengersTrail_2F/scripts.pory"
	msgbox ChallengersTrail_2F_EventScript_Shirin_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_2F_EventScript_Ong::
# 18 "data/maps/ChallengersTrail_2F/scripts.pory"
	trainerbattle_single TRAINER_ONG_TRAIL, ChallengersTrail_2F_Text_OngIntro, ChallengersTrail_2F_Text_OngDefeat
# 19 "data/maps/ChallengersTrail_2F/scripts.pory"
	msgbox ChallengersTrail_2F_EventScript_Ong_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_2F_EventScript_Arjun::
# 32 "data/maps/ChallengersTrail_2F/scripts.pory"
	trainerbattle_single TRAINER_ARJUN_TRAIL, ChallengersTrail_2F_Text_ArjunIntro, ChallengersTrail_2F_Text_ArjunDefeat
# 33 "data/maps/ChallengersTrail_2F/scripts.pory"
	msgbox ChallengersTrail_2F_EventScript_Arjun_Text_0, MSGBOX_AUTOCLOSE
	end


ChallengersTrail_2F_EventScript_Route1::
# 48 "data/maps/ChallengersTrail_2F/scripts.pory"
	msgbox ChallengersTrail_2F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


ChallengersTrail_2F_EventScript_Shirin_Text_0:
# 5 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "The way out is right at the top. Keep\n"
	.string "climbing.$"

ChallengersTrail_2F_EventScript_Ong_Text_0:
# 19 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "Some of these walls crumble. A Pokémon\n"
	.string "could smash right through.$"

ChallengersTrail_2F_EventScript_Arjun_Text_0:
# 33 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "My visions aren't always right. Clearly.$"

ChallengersTrail_2F_EventScript_Route1_Text_0:
# 48 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "My Pokémon are exhausted, but we're not\n"
	.string "giving up now!$"

ChallengersTrail_2F_Text_ShirinIntro::
# 9 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "Inside the mountain now. No turning\n"
	.string "back.$"

ChallengersTrail_2F_Text_ShirinDefeat::
# 13 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "You're tougher than you look.$"

ChallengersTrail_2F_Text_OngIntro::
# 23 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "I've walked this mountain for forty\n"
	.string "years. Have you a minute?$"

ChallengersTrail_2F_Text_OngDefeat::
# 27 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "Forty years, and still learning.$"

ChallengersTrail_2F_Text_ArjunIntro::
# 37 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "I saw you coming. I saw you losing, too.$"

ChallengersTrail_2F_Text_ArjunDefeat::
# 41 "data/maps/ChallengersTrail_2F/scripts.pory"
	.string "I didn't see that.$"
