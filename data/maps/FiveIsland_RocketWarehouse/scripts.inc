FiveIsland_RocketWarehouse_MapScripts::
	.byte 0


FiveIsland_RocketWarehouse_EventScript_Doyle::
# 6 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	trainerbattle_single TRAINER_DOYLE, FiveIsland_RocketWarehouse_Text_DoyleIntro, FiveIsland_RocketWarehouse_Text_DoyleDefeat
# 7 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Doyle_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_RocketWarehouse_EventScript_Kaz::
# 20 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	trainerbattle_single TRAINER_KAZ, FiveIsland_RocketWarehouse_Text_KazIntro, FiveIsland_RocketWarehouse_Text_KazDefeat
# 21 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Kaz_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_RocketWarehouse_EventScript_Moss::
# 34 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	trainerbattle_single TRAINER_MOSS, FiveIsland_RocketWarehouse_Text_MossIntro, FiveIsland_RocketWarehouse_Text_MossDefeat
# 35 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Moss_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_RocketWarehouse_EventScript_Rudi::
# 48 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	trainerbattle_single TRAINER_RUDI, FiveIsland_RocketWarehouse_Text_RudiIntro, FiveIsland_RocketWarehouse_Text_RudiDefeat
# 49 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_RocketWarehouse_EventScript_Rudi_2
# 52 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Rudi_Text_1, MSGBOX_AUTOCLOSE
FiveIsland_RocketWarehouse_EventScript_Rudi_1:
	end

FiveIsland_RocketWarehouse_EventScript_Rudi_2:
# 50 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Rudi_Text_0, MSGBOX_AUTOCLOSE
	goto FiveIsland_RocketWarehouse_EventScript_Rudi_1


FiveIsland_RocketWarehouse_EventScript_HolonCrate::
# 66 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	lockall
# 67 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_HolonCrate_Text_0
# 68 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	setflag FLAG_SEVII_HOLON_CRATE
# 69 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	releaseall
	end


FiveIsland_RocketWarehouse_EventScript_Zed::
# 74 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	lock
# 75 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	faceplayer
# 76 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	checktrainerflag TRAINER_ZED
	goto_if 0, FiveIsland_RocketWarehouse_EventScript_Zed_2
FiveIsland_RocketWarehouse_EventScript_Zed_1:
# 87 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Zed_Text_3
# 88 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	release
# 89 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	applymovement LOCALID_WAREHOUSE_ZED, Common_Movement_FaceUp
	end

FiveIsland_RocketWarehouse_EventScript_Zed_2:
# 77 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Zed_Text_0, MSGBOX_YESNO
# 78 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FiveIsland_RocketWarehouse_EventScript_Zed_5
# 81 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Zed_Text_2
FiveIsland_RocketWarehouse_EventScript_Zed_4:
# 83 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	closemessage
# 84 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	trainerbattle_no_intro TRAINER_ZED, FiveIsland_RocketWarehouse_Text_ZedDefeat
# 85 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	settrainerflag TRAINER_ZED
	goto FiveIsland_RocketWarehouse_EventScript_Zed_1

FiveIsland_RocketWarehouse_EventScript_Zed_5:
# 79 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Zed_Text_1
	goto FiveIsland_RocketWarehouse_EventScript_Zed_4


FiveIsland_RocketWarehouse_EventScript_Osk::
# 98 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	lockall
# 99 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Osk_Text_0
# 100 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	releaseall
	end


FiveIsland_RocketWarehouse_EventScript_Nev::
# 105 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Nev_Text_0, MSGBOX_NPC
	return


FiveIsland_RocketWarehouse_EventScript_Crate::
# 109 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Crate_Text_0, MSGBOX_SIGN
	return


FiveIsland_RocketWarehouse_EventScript_Graffiti::
# 113 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Graffiti_Text_0, MSGBOX_SIGN
	return


FiveIsland_RocketWarehouse_EventScript_OldSign::
# 117 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_OldSign_Text_0, MSGBOX_SIGN
	return


FiveIsland_RocketWarehouse_EventScript_Stereo::
# 121 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Stereo_Text_0, MSGBOX_SIGN
	return


FiveIsland_RocketWarehouse_EventScript_Computer::
# 125 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	msgbox FiveIsland_RocketWarehouse_EventScript_Computer_Text_0, MSGBOX_SIGN
	return


FiveIsland_RocketWarehouse_EventScript_Doyle_Text_0:
# 7 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Bikes by the wall, boots off the sofa.\n"
	.string "Them's the rules. We had a third one, but\l"
	.string "somebody painted over it.$"

FiveIsland_RocketWarehouse_EventScript_Kaz_Text_0:
# 21 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Team Rocket? They're ancient! My gran\n"
	.string "used to sell them sandwiches.\p"
	.string "She said they never once said please.$"

FiveIsland_RocketWarehouse_EventScript_Moss_Text_0:
# 35 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "I rode for that lot on Three Island for\n"
	.string "a bit. Then Janine gave everybody\l"
	.string "proper jobs, with hats.\p"
	.string "I can't wear a hat. Look at my hair!$"

FiveIsland_RocketWarehouse_EventScript_Rudi_Text_0:
# 50 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "That bloke from the resort never came\n"
	.string "back for his box. Suits me. It's a good\l"
	.string "table.$"

FiveIsland_RocketWarehouse_EventScript_Rudi_Text_1:
# 52 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "All right, all right. A bloke from the\n"
	.string "resort paid us to carry his crates over\l"
	.string "there, at night, and forget about it.\p"
	.string "So we forgot one. It weighed a ton! You\n"
	.string "try it.$"

FiveIsland_RocketWarehouse_EventScript_HolonCrate_Text_0:
# 67 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "It's the only crate here that nobody\n"
	.string "has opened. It's warm, and it hums.\p"
	.string "Somebody has painted half a Koffing\n"
	.string "over the label. “HOLON. Spa parts. This\l"
	.string "way up.”$"

FiveIsland_RocketWarehouse_EventScript_Zed_Text_0:
# 77 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Don't lean on that! It's wet.\p"
	.string "That's mine, that is. The big pink one.\n"
	.string "Took me all week. What do you think? Be\l"
	.string "honest.$"

FiveIsland_RocketWarehouse_EventScript_Zed_Text_1:
# 79 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "You like it? You really like it? Nobody's\n"
	.string "ever… I mean, yeah. Obviously.\p"
	.string "I've got to battle you now, or they'll all\n"
	.string "think I've gone soft.$"

FiveIsland_RocketWarehouse_EventScript_Zed_Text_2:
# 81 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Oh.\p"
	.string "…\p"
	.string "Well, I said be honest, didn't I? Right.\n"
	.string "Outside! No, in here. It's got better\l"
	.string "light.$"

FiveIsland_RocketWarehouse_EventScript_Zed_Text_3:
# 87 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "I'd do the resort next, only they'd just\n"
	.string "paint over it. Nobody paints over\l"
	.string "anything here. That's why I like it.$"

FiveIsland_RocketWarehouse_EventScript_Osk_Text_0:
# 99 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Shove off. I'm on the good sofa, and I'm\n"
	.string "not getting up.\p"
	.string "There's a spring in it. I'm the only one\n"
	.string "who knows where.$"

FiveIsland_RocketWarehouse_EventScript_Nev_Text_0:
# 105 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "It wants a password. I've tried\n"
	.string "“Rocket”, “rocket”, and “Rocket1”.\p"
	.string "Who locks a computer and leaves the\n"
	.string "door open?$"

FiveIsland_RocketWarehouse_EventScript_Crate_Text_0:
# 109 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "It's an old crate with nothing in it but\n"
	.string "crisp packets.$"

FiveIsland_RocketWarehouse_EventScript_Graffiti_Text_0:
# 113 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "It's paint, on top of paint, on top of\n"
	.string "paint. You can't read a word of it, and\l"
	.string "you feel that you aren't meant to.$"

FiveIsland_RocketWarehouse_EventScript_OldSign_Text_0:
# 117 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "There's a big red R under all this.\n"
	.string "Somebody has given it a smile.$"

FiveIsland_RocketWarehouse_EventScript_Stereo_Text_0:
# 121 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "It's as big as a Snorlax, and the plug's\n"
	.string "been chewed through.$"

FiveIsland_RocketWarehouse_EventScript_Computer_Text_0:
# 125 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "“Password incorrect. 4,012 attempts.”$"

FiveIsland_RocketWarehouse_Text_DoyleIntro::
# 11 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Oi! Who said you could come in? It\n"
	.string "wasn't me, and I'm the door!$"

FiveIsland_RocketWarehouse_Text_DoyleDefeat::
# 15 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Fine. Come in. You were in anyway.$"

FiveIsland_RocketWarehouse_Text_KazIntro::
# 25 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Turn the music down? You turn the music\n"
	.string "down!$"

FiveIsland_RocketWarehouse_Text_KazDefeat::
# 29 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "It isn't even on.$"

FiveIsland_RocketWarehouse_Text_MossIntro::
# 39 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "I've ridden round this room two hundred\n"
	.string "times today. Finally, something in the\l"
	.string "way!$"

FiveIsland_RocketWarehouse_Text_MossDefeat::
# 43 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Two hundred and one.$"

FiveIsland_RocketWarehouse_Text_RudiIntro::
# 57 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "Hands off the box! It isn't ours! I\n"
	.string "mean, it is! I mean, what box?$"

FiveIsland_RocketWarehouse_Text_RudiDefeat::
# 61 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "You never saw a box.$"

FiveIsland_RocketWarehouse_Text_ZedDefeat::
# 93 "data/maps/FiveIsland_RocketWarehouse/scripts.pory"
	.string "I'm better with a can.$"
