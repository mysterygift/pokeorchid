MtBatok_East_4F_MapScripts::
	.byte 0


MtBatok_East_4F_EventScript_Suresh::
# 7 "data/maps/MtBatok_East_4F/scripts.pory"
	trainerbattle_single TRAINER_SURESH_BATOK, MtBatok_East_4F_Text_SureshIntro, MtBatok_East_4F_Text_SureshDefeat
# 8 "data/maps/MtBatok_East_4F/scripts.pory"
	msgbox MtBatok_East_4F_EventScript_Suresh_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_4F_EventScript_AhKow::
# 21 "data/maps/MtBatok_East_4F/scripts.pory"
	trainerbattle_single TRAINER_AH_KOW, MtBatok_East_4F_Text_AhKowIntro, MtBatok_East_4F_Text_AhKowDefeat
# 22 "data/maps/MtBatok_East_4F/scripts.pory"
	msgbox MtBatok_East_4F_EventScript_AhKow_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_4F_EventScript_Suresh_Text_0:
# 8 "data/maps/MtBatok_East_4F/scripts.pory"
	.string "Almost back outside. Cold up there.$"

MtBatok_East_4F_EventScript_AhKow_Text_0:
# 22 "data/maps/MtBatok_East_4F/scripts.pory"
	.string "Not far to the top now. Not far at all.$"

MtBatok_East_4F_Text_SureshIntro::
# 12 "data/maps/MtBatok_East_4F/scripts.pory"
	.string "Warm stone, warm heart, hot battle!$"

MtBatok_East_4F_Text_SureshDefeat::
# 16 "data/maps/MtBatok_East_4F/scripts.pory"
	.string "Burnt out.$"

MtBatok_East_4F_Text_AhKowIntro::
# 26 "data/maps/MtBatok_East_4F/scripts.pory"
	.string "My Steelix dug half these tunnels. Ha!$"

MtBatok_East_4F_Text_AhKowDefeat::
# 30 "data/maps/MtBatok_East_4F/scripts.pory"
	.string "The other half, you can have.$"
