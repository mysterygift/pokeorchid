Tiksi_EventScript_Handholds::
# 5 "data/scripts/tiksi.pory"
	lockall
# 6 "data/scripts/tiksi.pory"
	goto_if_unset FLAG_TIKSI_LENT_SNEASLER, Tiksi_EventScript_Handholds_2
# 11 "data/scripts/tiksi.pory"
	msgbox Tiksi_EventScript_Handholds_Text_1, MSGBOX_YESNO
# 12 "data/scripts/tiksi.pory"
	compare VAR_RESULT, NO
	goto_if_eq Tiksi_EventScript_Handholds_5
# 16 "data/scripts/tiksi.pory"
	closemessage
# 17 "data/scripts/tiksi.pory"
	setfieldeffectargument 0, ROCK_CLIMB_LENT_SNEASLER
# 18 "data/scripts/tiksi.pory"
	dofieldeffect FLDEFF_USE_ROCK_CLIMB
# 19 "data/scripts/tiksi.pory"
	waitstate
# 20 "data/scripts/tiksi.pory"
	releaseall
	return

Tiksi_EventScript_Handholds_2:
# 7 "data/scripts/tiksi.pory"
	msgbox Tiksi_EventScript_Handholds_Text_0
# 8 "data/scripts/tiksi.pory"
	releaseall
	end

Tiksi_EventScript_Handholds_5:
# 13 "data/scripts/tiksi.pory"
	releaseall
	end


Tiksi_EventScript_Handholds_Text_0:
# 7 "data/scripts/tiksi.pory"
	.string "Handholds are worn into the rock, too\n"
	.string "far apart for you. Something with long\l"
	.string "claws could climb them.$"

Tiksi_EventScript_Handholds_Text_1:
# 11 "data/scripts/tiksi.pory"
	.string "Handholds are worn into the rock. Call\n"
	.string "Bram's Sneasler and climb?$"
