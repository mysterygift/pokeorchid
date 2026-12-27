Route307_MapScripts::
# 2 "data/maps/Route307/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route307_MapScripts_MAP_SCRIPT_ON_LOAD
# 5 "data/maps/Route307/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route307_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route307_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/Route307/scripts.pory"
	callnative RanchTown_DrawEdge
	return

Route307_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/Route307/scripts.pory"
	setflag FLAG_FABER_RELAID_SEEN
	return


Route307_EventScript_Ong::
# 11 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_ONG_ROUTE307, Route307_Text_OngIntro, Route307_Text_OngDefeat
# 12 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Ong_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_Firdaus::
# 25 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_FIRDAUS_ROUTE307, Route307_Text_FirdausIntro, Route307_Text_FirdausDefeat
# 26 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Firdaus_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_ShuFen::
# 39 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_SHU_FEN_ROUTE307, Route307_Text_ShuFenIntro, Route307_Text_ShuFenDefeat
# 40 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_ShuFen_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_Aidil::
# 53 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_AIDIL_ROUTE307, Route307_Text_AidilIntro, Route307_Text_AidilDefeat
# 54 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Aidil_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_Kavitha::
# 67 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_KAVITHA_ROUTE307, Route307_Text_KavithaIntro, Route307_Text_KavithaDefeat
# 68 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Kavitha_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_MdmYap::
# 81 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_MDM_YAP_ROUTE307, Route307_Text_MdmYapIntro, Route307_Text_MdmYapDefeat
# 82 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_MdmYap_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_Rosalind::
# 95 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_ROSALIND_ROUTE307, Route307_Text_RosalindIntro, Route307_Text_RosalindDefeat
# 96 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Rosalind_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_XiuLing::
# 109 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_XIU_LING_ROUTE307, Route307_Text_XiuLingIntro, Route307_Text_XiuLingDefeat
# 110 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_XiuLing_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_HuiMin::
# 123 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_HUI_MIN_ROUTE307, Route307_Text_HuiMinIntro, Route307_Text_HuiMinDefeat
# 124 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_HuiMin_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_Jasmine::
# 137 "data/maps/Route307/scripts.pory"
	trainerbattle_single TRAINER_JASMINE_ROUTE307, Route307_Text_JasmineIntro, Route307_Text_JasmineDefeat
# 138 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Jasmine_Text_0, MSGBOX_AUTOCLOSE
	end


Route307_EventScript_Cottage::
# 151 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Cottage_Text_0, MSGBOX_NPC
	return


Route307_EventScript_Rancher::
# 155 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Rancher_Text_0, MSGBOX_NPC
	return


Route307_EventScript_FarmerWest::
# 159 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_FarmerWest_Text_0, MSGBOX_NPC
	return


Route307_EventScript_FarmerEast::
# 163 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_FarmerEast_Text_0, MSGBOX_NPC
	return


Route307_EventScript_Scarecrow::
# 167 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_Scarecrow_Text_0, MSGBOX_NPC
	return


Route307_EventScript_SniffingGirl::
# 171 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_SniffingGirl_Text_0, MSGBOX_NPC
	return


Route307_EventScript_SneezingBoy::
# 175 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_SneezingBoy_Text_0, MSGBOX_NPC
	return


Route307_EventScript_GardenVisitor::
# 179 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_GardenVisitor_Text_0, MSGBOX_NPC
	return


Route307_EventScript_RouteSign::
# 183 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route307_EventScript_FarmSign::
# 187 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_FarmSign_Text_0, MSGBOX_SIGN
	return


Route307_EventScript_CottageDoor::
# 191 "data/maps/Route307/scripts.pory"
	msgbox Route307_EventScript_CottageDoor_Text_0, MSGBOX_SIGN
	return


Route307_EventScript_Ong_Text_0:
# 12 "data/maps/Route307/scripts.pory"
	.string "Follow the road down, and it turns into\n"
	.string "farms before you know it.$"

Route307_EventScript_Firdaus_Text_0:
# 26 "data/maps/Route307/scripts.pory"
	.string "It gets tidier the further down you go.\n"
	.string "I like this end.$"

Route307_EventScript_ShuFen_Text_0:
# 40 "data/maps/Route307/scripts.pory"
	.string "The Deerling knows the way. I just have\n"
	.string "to ask it nicely.$"

Route307_EventScript_Aidil_Text_0:
# 54 "data/maps/Route307/scripts.pory"
	.string "Farmers don't like Bugs in their crops.\n"
	.string "Up here, nobody minds them.$"

Route307_EventScript_Kavitha_Text_0:
# 68 "data/maps/Route307/scripts.pory"
	.string "It's quiet out here. The Pokémon grow\n"
	.string "up calm, and so did I.$"

Route307_EventScript_MdmYap_Text_0:
# 82 "data/maps/Route307/scripts.pory"
	.string "Up at four, in bed by eight. I wouldn't\n"
	.string "swap it for all of Changu City.$"

Route307_EventScript_Rosalind_Text_0:
# 96 "data/maps/Route307/scripts.pory"
	.string "I pick the flowers before sunrise, when\n"
	.string "they smell strongest.$"

Route307_EventScript_XiuLing_Text_0:
# 110 "data/maps/Route307/scripts.pory"
	.string "You have to go in and out of all the\n"
	.string "gardens. That's how they get you to\l"
	.string "look at them.$"

Route307_EventScript_HuiMin_Text_0:
# 124 "data/maps/Route307/scripts.pory"
	.string "It's hay fever. I love flowers. They\n"
	.string "just don't love me back.$"

Route307_EventScript_Jasmine_Text_0:
# 138 "data/maps/Route307/scripts.pory"
	.string "The shop's in Changu City, but I'd much\n"
	.string "rather be out here.$"

Route307_EventScript_Cottage_Text_0:
# 151 "data/maps/Route307/scripts.pory"
	.string "The last house before the mountain,\n"
	.string "that's mine. The Teddiursa come to the\l"
	.string "window at night.$"

Route307_EventScript_Rancher_Text_0:
# 155 "data/maps/Route307/scripts.pory"
	.string "Everything here was wild once. We only\n"
	.string "put the fences up so they'd know where\l"
	.string "dinner is.$"

Route307_EventScript_FarmerWest_Text_0:
# 159 "data/maps/Route307/scripts.pory"
	.string "Rain, sun, rain, sun. That's all the news\n"
	.string "we get out here, and it's all I want.$"

Route307_EventScript_FarmerEast_Text_0:
# 163 "data/maps/Route307/scripts.pory"
	.string "My grandmother planted the first row,\n"
	.string "and I'll plant the next. There's no\l"
	.string "hurry.$"

Route307_EventScript_Scarecrow_Text_0:
# 167 "data/maps/Route307/scripts.pory"
	.string "That scarecrow does a terrible job. The\n"
	.string "Murkrow perch on it while they pick out\l"
	.string "which of my crops to eat!$"

Route307_EventScript_SniffingGirl_Text_0:
# 171 "data/maps/Route307/scripts.pory"
	.string "Sniff, sniff. This one smells like soap!\n"
	.string "Sniff. This one smells like Mum!$"

Route307_EventScript_SneezingBoy_Text_0:
# 175 "data/maps/Route307/scripts.pory"
	.string "Ah… ah… ah-CHOO! …I did that on\n"
	.string "purpose. The petals go everywhere!$"

Route307_EventScript_GardenVisitor_Text_0:
# 179 "data/maps/Route307/scripts.pory"
	.string "Pinestamp Town's just down the road.\n"
	.string "I've been saying I'll go for an hour now.$"

Route307_EventScript_RouteSign_Text_0:
# 183 "data/maps/Route307/scripts.pory"
	.string "Route 307\n"
	.string "North: Mt. Batok\l"
	.string "South: Pinestamp Town$"

Route307_EventScript_FarmSign_Text_0:
# 187 "data/maps/Route307/scripts.pory"
	.string "Please shut the gate behind you.\n"
	.string "If there is no gate, please think about\l"
	.string "shutting it.$"

Route307_EventScript_CottageDoor_Text_0:
# 191 "data/maps/Route307/scripts.pory"
	.string "Nobody's in. There's a smell of baking.$"

Route307_Text_OngIntro::
# 16 "data/maps/Route307/scripts.pory"
	.string "The mountain comes out just here. Took\n"
	.string "me all day!$"

Route307_Text_OngDefeat::
# 20 "data/maps/Route307/scripts.pory"
	.string "I should have sat down first.$"

Route307_Text_FirdausIntro::
# 30 "data/maps/Route307/scripts.pory"
	.string "No road, no signs, no people. Perfect!\n"
	.string "…Oh. Hello.$"

Route307_Text_FirdausDefeat::
# 34 "data/maps/Route307/scripts.pory"
	.string "It's still nearly perfect.$"

Route307_Text_ShuFenIntro::
# 44 "data/maps/Route307/scripts.pory"
	.string "I followed a Deerling here, and now I\n"
	.string "don't know where I am.$"

Route307_Text_ShuFenDefeat::
# 48 "data/maps/Route307/scripts.pory"
	.string "At least I've got company.$"

Route307_Text_AidilIntro::
# 58 "data/maps/Route307/scripts.pory"
	.string "Look under that log! No, not now, I'm\n"
	.string "busy. Battle!$"

Route307_Text_AidilDefeat::
# 62 "data/maps/Route307/scripts.pory"
	.string "The log was better.$"

Route307_Text_KavithaIntro::
# 72 "data/maps/Route307/scripts.pory"
	.string "These Pokémon have never been in a\n"
	.string "hurry in their lives. Watch!$"

Route307_Text_KavithaDefeat::
# 76 "data/maps/Route307/scripts.pory"
	.string "They're still not in a hurry.$"

Route307_Text_MdmYapIntro::
# 86 "data/maps/Route307/scripts.pory"
	.string "You're not standing on my seedlings, are\n"
	.string "you?$"

Route307_Text_MdmYapDefeat::
# 90 "data/maps/Route307/scripts.pory"
	.string "Mind the rows on your way out.$"

Route307_Text_RosalindIntro::
# 100 "data/maps/Route307/scripts.pory"
	.string "Breathe in. That's jasmine. Breathe out.\n"
	.string "That's a battle.$"

Route307_Text_RosalindDefeat::
# 104 "data/maps/Route307/scripts.pory"
	.string "Such a fresh scent of defeat.$"

Route307_Text_XiuLingIntro::
# 114 "data/maps/Route307/scripts.pory"
	.string "I'm making a flower crown. You can have\n"
	.string "it if you win!$"

Route307_Text_XiuLingDefeat::
# 118 "data/maps/Route307/scripts.pory"
	.string "I ran out of daisies anyway.$"

Route307_Text_HuiMinIntro::
# 128 "data/maps/Route307/scripts.pory"
	.string "Our teacher said to draw a flower. I've\n"
	.string "got… ah… ah-CHOO!$"

Route307_Text_HuiMinDefeat::
# 132 "data/maps/Route307/scripts.pory"
	.string "By dose is all blocked.$"

Route307_Text_JasmineIntro::
# 142 "data/maps/Route307/scripts.pory"
	.string "Every flower in my shop comes from this\n"
	.string "field. Come and see!$"

Route307_Text_JasmineDefeat::
# 146 "data/maps/Route307/scripts.pory"
	.string "I'll put you together a bunch.$"
