NavelRock_Fork_MapScripts::
	.byte 0


NavelRock_Fork_EventScript_Bram::
# 4 "data/maps/NavelRock_Fork/scripts.pory"
	trainerbattle_single TRAINER_BRAM, NavelRock_Fork_Text_BramIntro, NavelRock_Fork_Text_BramDefeat
# 5 "data/maps/NavelRock_Fork/scripts.pory"
	msgbox NavelRock_Fork_EventScript_Bram_Text_0, MSGBOX_AUTOCLOSE
	end


NavelRock_Fork_EventScript_Varga::
# 18 "data/maps/NavelRock_Fork/scripts.pory"
	trainerbattle_single TRAINER_VARGA, NavelRock_Fork_Text_VargaIntro, NavelRock_Fork_Text_VargaDefeat
# 19 "data/maps/NavelRock_Fork/scripts.pory"
	msgbox NavelRock_Fork_EventScript_Varga_Text_0, MSGBOX_AUTOCLOSE
	end


NavelRock_Fork_EventScript_Bram_Text_0:
# 5 "data/maps/NavelRock_Fork/scripts.pory"
	.string "Up is the nest that was Ho-Oh's. Down is\n"
	.string "the nest that was Lugia's. I've done\l"
	.string "both twice. Neither one's improved.$"

NavelRock_Fork_EventScript_Varga_Text_0:
# 19 "data/maps/NavelRock_Fork/scripts.pory"
	.string "The readings get stronger towards the\n"
	.string "top. What's reading what? I'm not paid\l"
	.string "to know that. I'm paid to write it down.$"

NavelRock_Fork_Text_BramIntro::
# 9 "data/maps/NavelRock_Fork/scripts.pory"
	.string "Bought a ticket, did you? I climbed it\n"
	.string "before there were tickets!$"

NavelRock_Fork_Text_BramDefeat::
# 13 "data/maps/NavelRock_Fork/scripts.pory"
	.string "That's me back down the ladder, then.$"

NavelRock_Fork_Text_VargaIntro::
# 23 "data/maps/NavelRock_Fork/scripts.pory"
	.string "You're standing on my reading! Do you\n"
	.string "know how long this stone takes to\l"
	.string "settle?$"

NavelRock_Fork_Text_VargaDefeat::
# 27 "data/maps/NavelRock_Fork/scripts.pory"
	.string "Now the needle's all over the place.$"
