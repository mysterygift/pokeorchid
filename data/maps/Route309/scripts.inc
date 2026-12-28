Route309_MapScripts::
# 3 "data/maps/Route309/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route309_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route309_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/Route309/scripts.pory"
	call PalmQuests_EventScript_PlaceAbsol
	return


Route309_EventScript_Route1::
# 11 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route309_EventScript_Farid::
# 16 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_FARID_ROUTE309, Route309_Text_FaridIntro, Route309_Text_FaridDefeat
# 17 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_Farid_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_HuiWen::
# 30 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_HUI_WEN_ROUTE309, Route309_Text_HuiWenIntro, Route309_Text_HuiWenDefeat
# 31 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_HuiWen_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_Yasmin::
# 44 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_YASMIN_ROUTE309, Route309_Text_YasminIntro, Route309_Text_YasminDefeat
# 45 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_Yasmin_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_SengHuat::
# 58 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_SENG_HUAT_ROUTE309, Route309_Text_SengHuatIntro, Route309_Text_SengHuatDefeat
# 59 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_SengHuat_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_MdmLim::
# 72 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_MDM_LIM_ROUTE309, Route309_Text_MdmLimIntro, Route309_Text_MdmLimDefeat
# 73 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_MdmLim_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_Imran::
# 86 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_IMRAN_ROUTE309, Route309_Text_ImranIntro, Route309_Text_ImranDefeat
# 87 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_Imran_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_BeeHoon::
# 100 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_BEE_HOON_ROUTE309, Route309_Text_BeeHoonIntro, Route309_Text_BeeHoonDefeat
# 101 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_BeeHoon_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_Azlan::
# 114 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_AZLAN_ROUTE309, Route309_Text_AzlanIntro, Route309_Text_AzlanDefeat
# 115 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_Azlan_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_Rosnah::
# 128 "data/maps/Route309/scripts.pory"
	trainerbattle_single TRAINER_ROSNAH_ROUTE309, Route309_Text_RosnahIntro, Route309_Text_RosnahDefeat
# 129 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_Rosnah_Text_0, MSGBOX_AUTOCLOSE
	end


Route309_EventScript_CatBoy::
# 142 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_CatBoy_Text_0, MSGBOX_NPC
	return


Route309_EventScript_RouteSign::
# 146 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route309_EventScript_BedSign::
# 150 "data/maps/Route309/scripts.pory"
	msgbox Route309_EventScript_BedSign_Text_0, MSGBOX_SIGN
	return


Route309_EventScript_Route1_Text_0:
# 11 "data/maps/Route309/scripts.pory"
	.string "Such a long route! I keep stopping to\n"
	.string "look at the flowers.$"

Route309_EventScript_Farid_Text_0:
# 17 "data/maps/Route309/scripts.pory"
	.string "The Gym Leader's got cats as well. Lots\n"
	.string "of cats. More than you're thinking of.$"

Route309_EventScript_HuiWen_Text_0:
# 31 "data/maps/Route309/scripts.pory"
	.string "Hop down that ledge if you're in a hurry.\n"
	.string "I never am.$"

Route309_EventScript_Yasmin_Text_0:
# 45 "data/maps/Route309/scripts.pory"
	.string "The cats come here to roll in the\n"
	.string "flowers. I've stopped trying to grow\l"
	.string "anything tall.$"

Route309_EventScript_SengHuat_Text_0:
# 59 "data/maps/Route309/scripts.pory"
	.string "It sits behind that log and waits. I've\n"
	.string "started catching one extra.$"

Route309_EventScript_MdmLim_Text_0:
# 73 "data/maps/Route309/scripts.pory"
	.string "You don't choose a cat. It walks into\n"
	.string "your house and that's that.$"

Route309_EventScript_Imran_Text_0:
# 87 "data/maps/Route309/scripts.pory"
	.string "The flowers bring the Bug types, and\n"
	.string "the Bug types bring the birds. It's a\l"
	.string "busy place, a flower bed.$"

Route309_EventScript_BeeHoon_Text_0:
# 101 "data/maps/Route309/scripts.pory"
	.string "I'd got to four hundred and six. Or five\n"
	.string "hundred and six.$"

Route309_EventScript_Azlan_Text_0:
# 115 "data/maps/Route309/scripts.pory"
	.string "It was white, and it went up that hill\n"
	.string "over there. I didn't follow it.$"

Route309_EventScript_Rosnah_Text_0:
# 129 "data/maps/Route309/scripts.pory"
	.string "Brush your Pokémon before you see\n"
	.string "Maria. She notices.$"

Route309_EventScript_CatBoy_Text_0:
# 142 "data/maps/Route309/scripts.pory"
	.string "I followed a Skitty from Bura City and\n"
	.string "now I don't know which of us is lost.$"

Route309_EventScript_RouteSign_Text_0:
# 146 "data/maps/Route309/scripts.pory"
	.string "Route 309\n"
	.string "West: Route 308\l"
	.string "East: Bura City$"

Route309_EventScript_BedSign_Text_0:
# 150 "data/maps/Route309/scripts.pory"
	.string "Please walk between the flowers.\n"
	.string "Pokémon may walk wherever they like.$"

Route309_Text_FaridIntro::
# 21 "data/maps/Route309/scripts.pory"
	.string "Bura City's full of cats, so I've brought\n"
	.string "two big ones!$"

Route309_Text_FaridDefeat::
# 25 "data/maps/Route309/scripts.pory"
	.string "They only wanted a nap.$"

Route309_Text_HuiWenIntro::
# 35 "data/maps/Route309/scripts.pory"
	.string "You took the long way as well! It's much\n"
	.string "nicer up here.$"

Route309_Text_HuiWenDefeat::
# 39 "data/maps/Route309/scripts.pory"
	.string "Still worth the walk.$"

Route309_Text_YasminIntro::
# 49 "data/maps/Route309/scripts.pory"
	.string "These beds are all in bloom at once.\n"
	.string "Smell that!$"

Route309_Text_YasminDefeat::
# 53 "data/maps/Route309/scripts.pory"
	.string "I'll go back to my watering.$"

Route309_Text_SengHuatIntro::
# 63 "data/maps/Route309/scripts.pory"
	.string "A Meowth's had every fish I've caught\n"
	.string "today. You'll have to do.$"

Route309_Text_SengHuatDefeat::
# 67 "data/maps/Route309/scripts.pory"
	.string "It's looking at you now.$"

Route309_Text_MdmLimIntro::
# 77 "data/maps/Route309/scripts.pory"
	.string "One of them wants to battle, and the\n"
	.string "other two want lunch.$"

Route309_Text_MdmLimDefeat::
# 81 "data/maps/Route309/scripts.pory"
	.string "Lunch it is.$"

Route309_Text_ImranIntro::
# 91 "data/maps/Route309/scripts.pory"
	.string "Don't scare them! They've only just\n"
	.string "landed on the flowers!$"

Route309_Text_ImranDefeat::
# 95 "data/maps/Route309/scripts.pory"
	.string "And off they go.$"

Route309_Text_BeeHoonIntro::
# 105 "data/maps/Route309/scripts.pory"
	.string "I'm meant to be counting flowers for\n"
	.string "homework. Quick, battle me!$"

Route309_Text_BeeHoonDefeat::
# 109 "data/maps/Route309/scripts.pory"
	.string "I've lost count.$"

Route309_Text_AzlanIntro::
# 119 "data/maps/Route309/scripts.pory"
	.string "I sleep out here to hear the Pokémon.\n"
	.string "Last night something walked past my\l"
	.string "head!$"

Route309_Text_AzlanDefeat::
# 123 "data/maps/Route309/scripts.pory"
	.string "It wasn't that strong.$"

Route309_Text_RosnahIntro::
# 133 "data/maps/Route309/scripts.pory"
	.string "Nobody goes into Bura City looking like\n"
	.string "that. Let me see your Pokémon!$"

Route309_Text_RosnahDefeat::
# 137 "data/maps/Route309/scripts.pory"
	.string "Fine. You'll do very well.$"
