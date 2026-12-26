# 1 "data/maps/SouthTosaReserve/scripts.pory"

# 2 "data/maps/SouthTosaReserve/scripts.pory"
SouthTosaReserve_MapScripts::
# 3 "data/maps/SouthTosaReserve/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PalmQuests_EventScript_PlaceMeadowRanger
# 4 "data/maps/SouthTosaReserve/scripts.pory"
	.byte 0
# 5 "data/maps/SouthTosaReserve/scripts.pory"

# 6 "data/maps/SouthTosaReserve/scripts.pory"
SouthTosaReserve_EventScript_RouteSign::
# 7 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_RouteSign, MSGBOX_SIGN
# 8 "data/maps/SouthTosaReserve/scripts.pory"
	end
# 9 "data/maps/SouthTosaReserve/scripts.pory"

# 10 "data/maps/SouthTosaReserve/scripts.pory"
SouthTosaReserve_EventScript_BirchsBag::
# 11 "data/maps/SouthTosaReserve/scripts.pory"
	@ lock
# 12 "data/maps/SouthTosaReserve/scripts.pory"
	@ faceplayer
# 13 "data/maps/SouthTosaReserve/scripts.pory"
	@ setflag FLAG_SYS_POKEMON_GET
# 14 "data/maps/SouthTosaReserve/scripts.pory"
	@ setflag FLAG_RESCUED_BIRCH
# 15 "data/maps/SouthTosaReserve/scripts.pory"
	@ fadescreen FADE_TO_BLACK
# 16 "data/maps/SouthTosaReserve/scripts.pory"
	@ removeobject LOCALID_SOUTHTOSARESERVE_ZIGZAGOON
# 17 "data/maps/SouthTosaReserve/scripts.pory"
	@ setobjectxy LOCALID_PLAYER, 6, 13
# 18 "data/maps/SouthTosaReserve/scripts.pory"
	@ applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
# 19 "data/maps/SouthTosaReserve/scripts.pory"
	@ waitmovement 0
# 20 "data/maps/SouthTosaReserve/scripts.pory"
	@ special ChooseStarter
# 21 "data/maps/SouthTosaReserve/scripts.pory"
	@ waitstate
# 22 "data/maps/SouthTosaReserve/scripts.pory"
	@ applymovement LOCALID_SOUTHTOSARESERVE_BIRCH, SouthTosaReserve_Movement_BirchApproachPlayer
# 23 "data/maps/SouthTosaReserve/scripts.pory"
	@ waitmovement 0
# 24 "data/maps/SouthTosaReserve/scripts.pory"
	@ msgbox SouthTosaReserve_Text_YouSavedMe, MSGBOX_DEFAULT
# 25 "data/maps/SouthTosaReserve/scripts.pory"
	@ special HealPlayerParty
# 26 "data/maps/SouthTosaReserve/scripts.pory"
	@ setflag FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_ZIGZAGOON_BATTLE
# 27 "data/maps/SouthTosaReserve/scripts.pory"
	@ clearflag FLAG_HIDE_TOSA_PORT_BIRCHS_LAB_BIRCH
# 28 "data/maps/SouthTosaReserve/scripts.pory"
	@ setflag FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG
# 29 "data/maps/SouthTosaReserve/scripts.pory"
	@ setvar VAR_BIRCH_LAB_STATE, 2
# 30 "data/maps/SouthTosaReserve/scripts.pory"
	@ setvar VAR_SOUTHTOSARESERVE_STATE, 3
# 31 "data/maps/SouthTosaReserve/scripts.pory"
	@ clearflag FLAG_HIDE_MAP_NAME_POPUP
# 32 "data/maps/SouthTosaReserve/scripts.pory"
	@ checkplayergender
# 33 "data/maps/SouthTosaReserve/scripts.pory"
	@ call_if_eq VAR_RESULT, MALE, SouthTosaReserve_EventScript_HideMayInBedroom
# 34 "data/maps/SouthTosaReserve/scripts.pory"
	@ call_if_eq VAR_RESULT, FEMALE, SouthTosaReserve_EventScript_HideBrendanInBedroom
# 35 "data/maps/SouthTosaReserve/scripts.pory"
	@ warp MAP_TELOK_TOWN_PALM_LABS, 6, 5
# 36 "data/maps/SouthTosaReserve/scripts.pory"
	@ waitstate
# 37 "data/maps/SouthTosaReserve/scripts.pory"
	@ release
# 38 "data/maps/SouthTosaReserve/scripts.pory"
	@ end
# 39 "data/maps/SouthTosaReserve/scripts.pory"
	end
# 40 "data/maps/SouthTosaReserve/scripts.pory"

# 41 "data/maps/SouthTosaReserve/scripts.pory"
SouthTosaReserve_Text_RouteSign:
# 42 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Tosa Reserve South\n"
# 43 "data/maps/SouthTosaReserve/scripts.pory"
	.string "{DOWN_ARROW} Tosa Port$"

SouthTosaReserve_EventScript_Ranger::
# 53 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_Ranger_Text_0, MSGBOX_NPC
	end


SouthTosaReserve_EventScript_FieldNurse::
# 58 "data/maps/SouthTosaReserve/scripts.pory"
	lock
# 59 "data/maps/SouthTosaReserve/scripts.pory"
	faceplayer
# 60 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_FieldNurse_Text_0, MSGBOX_YESNO
# 61 "data/maps/SouthTosaReserve/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq SouthTosaReserve_EventScript_FieldNurse_2
# 66 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_FieldNurse_Text_2
# 67 "data/maps/SouthTosaReserve/scripts.pory"
	closemessage
# 68 "data/maps/SouthTosaReserve/scripts.pory"
	call Common_EventScript_OutOfCenterPartyHeal
# 69 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_FieldNurse_Text_3
# 70 "data/maps/SouthTosaReserve/scripts.pory"
	release
	end

SouthTosaReserve_EventScript_FieldNurse_2:
# 62 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_FieldNurse_Text_1
# 63 "data/maps/SouthTosaReserve/scripts.pory"
	release
	end


SouthTosaReserve_EventScript_GirlByTent::
# 75 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_GirlByTent_Text_0, MSGBOX_NPC
	end


SouthTosaReserve_EventScript_FishermanRiver::
# 80 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_FishermanRiver_Text_0, MSGBOX_NPC
	end


SouthTosaReserve_EventScript_WomanByFlowers::
# 85 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_WomanByFlowers_Text_0, MSGBOX_NPC
	end


SouthTosaReserve_EventScript_AhHuat::
# 90 "data/maps/SouthTosaReserve/scripts.pory"
	trainerbattle_single TRAINER_AH_HUAT, SouthTosaReserve_Text_AhHuatIntro, SouthTosaReserve_Text_AhHuatDefeat
# 91 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_AhHuatPostBattle, MSGBOX_AUTOCLOSE
	end


SouthTosaReserve_EventScript_Darren::
# 96 "data/maps/SouthTosaReserve/scripts.pory"
	trainerbattle_single TRAINER_DARREN, SouthTosaReserve_Text_DarrenIntro, SouthTosaReserve_Text_DarrenDefeat
# 97 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_DarrenPostBattle, MSGBOX_AUTOCLOSE
	end


SouthTosaReserve_EventScript_HikerLookout::
# 131 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_HikerLookout_Text_0, MSGBOX_NPC
	end


SouthTosaReserve_EventScript_MeiLing::
# 136 "data/maps/SouthTosaReserve/scripts.pory"
	trainerbattle_single TRAINER_MEI_LING, SouthTosaReserve_Text_MeiLingIntro, SouthTosaReserve_Text_MeiLingDefeat
# 137 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_MeiLingPostBattle, MSGBOX_AUTOCLOSE
	end


SouthTosaReserve_EventScript_Rizal::
# 142 "data/maps/SouthTosaReserve/scripts.pory"
	trainerbattle_single TRAINER_RIZAL, SouthTosaReserve_Text_RizalIntro, SouthTosaReserve_Text_RizalDefeat
# 143 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_RizalPostBattle, MSGBOX_AUTOCLOSE
	end


SouthTosaReserve_EventScript_JunJie::
# 148 "data/maps/SouthTosaReserve/scripts.pory"
	trainerbattle_single TRAINER_JUN_JIE, SouthTosaReserve_Text_JunJieIntro, SouthTosaReserve_Text_JunJieDefeat
# 149 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_JunJiePostBattle, MSGBOX_AUTOCLOSE
	end


SouthTosaReserve_EventScript_Priya::
# 154 "data/maps/SouthTosaReserve/scripts.pory"
	trainerbattle_single TRAINER_PRIYA, SouthTosaReserve_Text_PriyaIntro, SouthTosaReserve_Text_PriyaDefeat
# 155 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_PriyaPostBattle, MSGBOX_AUTOCLOSE
	end


SouthTosaReserve_EventScript_Ravi::
# 160 "data/maps/SouthTosaReserve/scripts.pory"
	trainerbattle_single TRAINER_RAVI, SouthTosaReserve_Text_RaviIntro, SouthTosaReserve_Text_RaviDefeat
# 161 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_Text_RaviPostBattle, MSGBOX_AUTOCLOSE
	end


SouthTosaReserve_EventScript_Linden::
# 227 "data/maps/SouthTosaReserve/scripts.pory"
	lock
# 228 "data/maps/SouthTosaReserve/scripts.pory"
	faceplayer
# 229 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_Linden_Text_0
# 230 "data/maps/SouthTosaReserve/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, SouthTosaReserve_EventScript_Linden_2
# 233 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_Linden_Text_2
SouthTosaReserve_EventScript_Linden_1:
# 235 "data/maps/SouthTosaReserve/scripts.pory"
	release
	return

SouthTosaReserve_EventScript_Linden_2:
# 231 "data/maps/SouthTosaReserve/scripts.pory"
	msgbox SouthTosaReserve_EventScript_Linden_Text_1
	goto SouthTosaReserve_EventScript_Linden_1


SouthTosaReserve_EventScript_Ranger_Text_0:
# 53 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Welcome to the Tosa Reserve! I'm one of\n"
	.string "the Pokémon Rangers who look after it.\p"
	.string "We've had all sorts of Pokémon turning\n"
	.string "up lately that don't belong here, so\l"
	.string "keep your eyes peeled.\p"
	.string "If your Pokémon get worn out, our Field\n"
	.string "Nurse has a tent just up the path.\p"
	.string "Us rangers are here if you need any\n"
	.string "help.$"

SouthTosaReserve_EventScript_FieldNurse_Text_0:
# 60 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Hello there! I'm the Field Nurse for this\n"
	.string "part of the reserve.\p"
	.string "Would you like me to look after your\n"
	.string "Pokémon?$"

SouthTosaReserve_EventScript_FieldNurse_Text_1:
# 62 "data/maps/SouthTosaReserve/scripts.pory"
	.string "All right. Take care out there!$"

SouthTosaReserve_EventScript_FieldNurse_Text_2:
# 66 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Leave it to me!$"

SouthTosaReserve_EventScript_FieldNurse_Text_3:
# 69 "data/maps/SouthTosaReserve/scripts.pory"
	.string "There we go, all patched up! Come back\n"
	.string "any time you need me.$"

SouthTosaReserve_EventScript_GirlByTent_Text_0:
# 75 "data/maps/SouthTosaReserve/scripts.pory"
	.string "I came all the way to Tosa to see wild\n"
	.string "Pokémon. The Starly here are so cute!$"

SouthTosaReserve_EventScript_FishermanRiver_Text_0:
# 80 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Used to be you'd only reel in Magikarp\n"
	.string "on this river.\p"
	.string "Now it's Corphish this, Corphish that.\n"
	.string "Somebody must have let them loose.$"

SouthTosaReserve_EventScript_WomanByFlowers_Text_0:
# 85 "data/maps/SouthTosaReserve/scripts.pory"
	.string "A wild Mareep jumped out of the grass\n"
	.string "and paralysed my Pokémon!\p"
	.string "I'm so thankful there's a Field Nurse\n"
	.string "close by. She had them back on their\l"
	.string "feet in no time.$"

SouthTosaReserve_EventScript_HikerLookout_Text_0:
# 131 "data/maps/SouthTosaReserve/scripts.pory"
	.string "I've hiked these hills for thirty years.\n"
	.string "There are Pokémon around now that I\l"
	.string "never used to see.$"

SouthTosaReserve_EventScript_Linden_Text_0:
# 229 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Linden: Hello! I'm Linden. I run the Tosa\n"
	.string "Reserve, and the Rangers who look after\l"
	.string "it.\p"
	.string "I was a Ranger in Almia for years. My old\n"
	.string "colleague, Professor Hastings, sent me\l"
	.string "over to get things going here.$"

SouthTosaReserve_EventScript_Linden_Text_1:
# 231 "data/maps/SouthTosaReserve/scripts.pory"
	.string "My Rangers planted the Battle Garden\n"
	.string "at the Battle Park, too. Make it through\l"
	.string "the gardens and I'll be waiting in the\l"
	.string "glasshouse.$"

SouthTosaReserve_EventScript_Linden_Text_2:
# 233 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Pokémon from all over keep turning up\n"
	.string "here. We don't chase them off. We just\l"
	.string "make sure they and the visitors get\l"
	.string "along.$"

SouthTosaReserve_Text_AhHuatIntro::
# 101 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Nothing's biting today... Except this\n"
	.string "Corphish! Let's see how it does against\l"
	.string "you!$"

SouthTosaReserve_Text_AhHuatDefeat::
# 105 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Aiyo, wiped out!$"

SouthTosaReserve_Text_AhHuatPostBattle::
# 109 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Corphish never used to live in this\n"
	.string "river. Now I catch more of them than\l"
	.string "anything else.$"

SouthTosaReserve_Text_DarrenIntro::
# 113 "data/maps/SouthTosaReserve/scripts.pory"
	.string "I've been camping out here all week! My\n"
	.string "Pokémon are raring to go!$"

SouthTosaReserve_Text_DarrenDefeat::
# 117 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Guess we need more training...$"

SouthTosaReserve_Text_DarrenPostBattle::
# 121 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Telok Town is just up north. Watch out\n"
	.string "for the long grass on the way!$"

SouthTosaReserve_Text_MeiLingIntro::
# 165 "data/maps/SouthTosaReserve/scripts.pory"
	.string "I raised my Pokémon right here on the\n"
	.string "reserve. They've grown up so strong!$"

SouthTosaReserve_Text_MeiLingDefeat::
# 169 "data/maps/SouthTosaReserve/scripts.pory"
	.string "We'll have to try harder next picnic!$"

SouthTosaReserve_Text_MeiLingPostBattle::
# 173 "data/maps/SouthTosaReserve/scripts.pory"
	.string "My Flaaffy was just a little Mareep\n"
	.string "when I caught it. It zapped my whole\l"
	.string "team the first time we met!$"

SouthTosaReserve_Text_RizalIntro::
# 177 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Climbing these rocks every day builds\n"
	.string "strength! Same goes for my Pokémon!$"

SouthTosaReserve_Text_RizalDefeat::
# 181 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Ha! You're as tough as a boulder!$"

SouthTosaReserve_Text_RizalPostBattle::
# 185 "data/maps/SouthTosaReserve/scripts.pory"
	.string "The rangers keep telling me to stay off\n"
	.string "the cliffs. Where's the fun in that?$"

SouthTosaReserve_Text_JunJieIntro::
# 189 "data/maps/SouthTosaReserve/scripts.pory"
	.string "I cycle this loop every morning. Think\n"
	.string "you can keep pace?$"

SouthTosaReserve_Text_JunJieDefeat::
# 193 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Outpaced and out-battled...$"

SouthTosaReserve_Text_JunJiePostBattle::
# 197 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Lap twelve... Wait, or was it thirteen?$"

SouthTosaReserve_Text_PriyaIntro::
# 201 "data/maps/SouthTosaReserve/scripts.pory"
	.string "The river Pokémon are my favourite. Let\n"
	.string "me show you why!$"

SouthTosaReserve_Text_PriyaDefeat::
# 205 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Oh no, my picnic's ruined!$"

SouthTosaReserve_Text_PriyaPostBattle::
# 209 "data/maps/SouthTosaReserve/scripts.pory"
	.string "The Lotad in the river grow into Lombre\n"
	.string "if you train them. Mine loves the shade\l"
	.string "up here.$"

SouthTosaReserve_Text_RaviIntro::
# 213 "data/maps/SouthTosaReserve/scripts.pory"
	.string "You made it all the way up here? Then\n"
	.string "you're ready for a real battle!$"

SouthTosaReserve_Text_RaviDefeat::
# 217 "data/maps/SouthTosaReserve/scripts.pory"
	.string "Crumbled like gravel...$"

SouthTosaReserve_Text_RaviPostBattle::
# 221 "data/maps/SouthTosaReserve/scripts.pory"
	.string "From the top of the plateau you can see\n"
	.string "the whole reserve. It's worth the climb.$"
