BattleResort_ContestHall_MapScripts::
# 4 "data/maps/BattleResort_ContestHall/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleResort_ContestHall_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleResort_ContestHall_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 5 "data/maps/BattleResort_ContestHall/scripts.pory"
	map_script_2 VAR_LILYCOVE_CONTEST_LOBBY_STATE, 1, BattleResort_ContestHall_EventScript_PortraitPainted
	.2byte 0


BattleResort_ContestHall_EventScript_Receptionist::
# 11 "data/maps/BattleResort_ContestHall/scripts.pory"
	special ClearLinkContestFlags
# 12 "data/maps/BattleResort_ContestHall/scripts.pory"
	call LilycoveCity_ContestLobby_EventScript_SpeakToContestReceptionist
# 13 "data/maps/BattleResort_ContestHall/scripts.pory"
	call BattleResort_ContestHall_EventScript_WalkToStage
# 14 "data/maps/BattleResort_ContestHall/scripts.pory"
	special SetContestTrainerGfxIds
# 15 "data/maps/BattleResort_ContestHall/scripts.pory"
	call LilycoveCity_ContestLobby_EventScript_SetPlayerGfx
# 16 "data/maps/BattleResort_ContestHall/scripts.pory"
	switch VAR_CONTEST_RANK
# 17 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_RANK_NORMAL, BattleResort_ContestHall_EventScript_Receptionist_3
# 18 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_RANK_SUPER, BattleResort_ContestHall_EventScript_Receptionist_4
# 19 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_RANK_HYPER, BattleResort_ContestHall_EventScript_Receptionist_5
# 20 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_RANK_MASTER, BattleResort_ContestHall_EventScript_Receptionist_6
BattleResort_ContestHall_EventScript_Receptionist_1:
# 22 "data/maps/BattleResort_ContestHall/scripts.pory"
	setflag FLAG_ENTERED_CONTEST
# 23 "data/maps/BattleResort_ContestHall/scripts.pory"
	switch VAR_CONTEST_CATEGORY
# 24 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_COOL, BattleResort_ContestHall_EventScript_Receptionist_9
# 25 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_BEAUTY, BattleResort_ContestHall_EventScript_Receptionist_10
# 26 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_CUTE, BattleResort_ContestHall_EventScript_Receptionist_11
# 27 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_SMART, BattleResort_ContestHall_EventScript_Receptionist_12
# 28 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_TOUGH, BattleResort_ContestHall_EventScript_Receptionist_13
BattleResort_ContestHall_EventScript_Receptionist_7:
# 30 "data/maps/BattleResort_ContestHall/scripts.pory"
	special DoContestHallWarp
# 31 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitstate
	end

BattleResort_ContestHall_EventScript_Receptionist_3:
# 17 "data/maps/BattleResort_ContestHall/scripts.pory"
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_NORMAL
	goto BattleResort_ContestHall_EventScript_Receptionist_1

BattleResort_ContestHall_EventScript_Receptionist_4:
# 18 "data/maps/BattleResort_ContestHall/scripts.pory"
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_SUPER
	goto BattleResort_ContestHall_EventScript_Receptionist_1

BattleResort_ContestHall_EventScript_Receptionist_5:
# 19 "data/maps/BattleResort_ContestHall/scripts.pory"
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_HYPER
	goto BattleResort_ContestHall_EventScript_Receptionist_1

BattleResort_ContestHall_EventScript_Receptionist_6:
# 20 "data/maps/BattleResort_ContestHall/scripts.pory"
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_MASTER
	goto BattleResort_ContestHall_EventScript_Receptionist_1

BattleResort_ContestHall_EventScript_Receptionist_9:
# 24 "data/maps/BattleResort_ContestHall/scripts.pory"
	setwarp MAP_CONTEST_HALL_COOL, 7, 5
	goto BattleResort_ContestHall_EventScript_Receptionist_7

BattleResort_ContestHall_EventScript_Receptionist_10:
# 25 "data/maps/BattleResort_ContestHall/scripts.pory"
	setwarp MAP_CONTEST_HALL_BEAUTY, 7, 5
	goto BattleResort_ContestHall_EventScript_Receptionist_7

BattleResort_ContestHall_EventScript_Receptionist_11:
# 26 "data/maps/BattleResort_ContestHall/scripts.pory"
	setwarp MAP_CONTEST_HALL_CUTE, 7, 5
	goto BattleResort_ContestHall_EventScript_Receptionist_7

BattleResort_ContestHall_EventScript_Receptionist_12:
# 27 "data/maps/BattleResort_ContestHall/scripts.pory"
	setwarp MAP_CONTEST_HALL_SMART, 7, 5
	goto BattleResort_ContestHall_EventScript_Receptionist_7

BattleResort_ContestHall_EventScript_Receptionist_13:
# 28 "data/maps/BattleResort_ContestHall/scripts.pory"
	setwarp MAP_CONTEST_HALL_TOUGH, 7, 5
	goto BattleResort_ContestHall_EventScript_Receptionist_7


BattleResort_ContestHall_EventScript_WalkToStage::
# 36 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 37 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, BattleResort_ContestHall_Movement_ToFlap
# 38 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 39 "data/maps/BattleResort_ContestHall/scripts.pory"
	playse SE_BRIDGE_WALK
# 40 "data/maps/BattleResort_ContestHall/scripts.pory"
	setmetatile 12, 2, METATILE_Contest_WallShadow, TRUE
# 41 "data/maps/BattleResort_ContestHall/scripts.pory"
	setmetatile 12, 3, METATILE_Contest_FloorShadow, TRUE
# 42 "data/maps/BattleResort_ContestHall/scripts.pory"
	special DrawWholeMapView
# 43 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, BattleResort_ContestHall_Movement_ThroughFlap
# 44 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 45 "data/maps/BattleResort_ContestHall/scripts.pory"
	playse SE_BRIDGE_WALK
# 46 "data/maps/BattleResort_ContestHall/scripts.pory"
	setmetatile 12, 2, METATILE_Contest_CounterFlap_Top, TRUE
# 47 "data/maps/BattleResort_ContestHall/scripts.pory"
	setmetatile 12, 3, METATILE_Contest_CounterFlap_Bottom, TRUE
# 48 "data/maps/BattleResort_ContestHall/scripts.pory"
	special DrawWholeMapView
# 49 "data/maps/BattleResort_ContestHall/scripts.pory"
	delay 20
# 50 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, BattleResort_ContestHall_Movement_FaceRight
# 51 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 52 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_PLAYER, BattleResort_ContestHall_Movement_PlayerStepUp
# 53 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 54 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox LilycoveCity_ContestLobby_Text_ComeThroughHere
# 55 "data/maps/BattleResort_ContestHall/scripts.pory"
	closemessage
# 56 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, BattleResort_ContestHall_Movement_LeadToStage
# 57 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_PLAYER, BattleResort_ContestHall_Movement_FollowToStage
# 58 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 59 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	return


# 63 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_ToFlap:
# 64 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 64 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 65 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_in_place_faster_down
	step_end

# 68 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_ThroughFlap:
# 69 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_down
# 69 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_down
# 70 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_in_place_faster_up
	step_end

# 73 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_FaceRight:
# 74 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_in_place_faster_right
	step_end

# 77 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_FaceLeft:
# 78 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_in_place_faster_left
	step_end

# 81 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_PlayerStepUp:
# 82 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_in_place_faster_left
# 83 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
	step_end

# 86 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_LeadToStage:
# 87 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 87 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 87 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 88 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 88 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 88 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 89 "data/maps/BattleResort_ContestHall/scripts.pory"
	delay_8
# 90 "data/maps/BattleResort_ContestHall/scripts.pory"
	set_invisible
	step_end

# 93 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_FollowToStage:
# 94 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 94 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 94 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 94 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 95 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 95 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 95 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 96 "data/maps/BattleResort_ContestHall/scripts.pory"
	delay_8
# 97 "data/maps/BattleResort_ContestHall/scripts.pory"
	set_invisible
	step_end

BattleResort_ContestHall_EventScript_PortraitPainted::
# 103 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 104 "data/maps/BattleResort_ContestHall/scripts.pory"
	setvar VAR_LILYCOVE_CONTEST_LOBBY_STATE, 0
# 105 "data/maps/BattleResort_ContestHall/scripts.pory"
	addobject LOCALID_CONTEST_LOBBY_ARTIST
# 106 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_CONTEST_LOBBY_ARTIST, BattleResort_ContestHall_Movement_ArtistToPlayer
# 107 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 108 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_PLAYER, BattleResort_ContestHall_Movement_FaceLeft
# 109 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 110 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitPainted_Text_0
# 111 "data/maps/BattleResort_ContestHall/scripts.pory"
	closemessage
# 112 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 113 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_ARTIST
# 114 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 115 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitPainted_Text_1, MSGBOX_YESNO
# 116 "data/maps/BattleResort_ContestHall/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_ContestHall_EventScript_PortraitPainted_2
# 119 "data/maps/BattleResort_ContestHall/scripts.pory"
	special SaveMuseumContestPainting
# 120 "data/maps/BattleResort_ContestHall/scripts.pory"
	switch VAR_CONTEST_CATEGORY
# 121 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_COOL, BattleResort_ContestHall_EventScript_PortraitPainted_7
# 122 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_BEAUTY, BattleResort_ContestHall_EventScript_PortraitPainted_8
# 123 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_CUTE, BattleResort_ContestHall_EventScript_PortraitPainted_9
# 124 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_SMART, BattleResort_ContestHall_EventScript_PortraitPainted_10
# 125 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_CATEGORY_TOUGH, BattleResort_ContestHall_EventScript_PortraitPainted_11
BattleResort_ContestHall_EventScript_PortraitPainted_5:
# 127 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitPainted_Text_3
# 128 "data/maps/BattleResort_ContestHall/scripts.pory"
	specialvar VAR_RESULT, GiveMonArtistRibbon
# 129 "data/maps/BattleResort_ContestHall/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_ContestHall_EventScript_PortraitPainted_12
BattleResort_ContestHall_EventScript_PortraitPainted_1:
# 138 "data/maps/BattleResort_ContestHall/scripts.pory"
	closemessage
# 139 "data/maps/BattleResort_ContestHall/scripts.pory"
	applymovement LOCALID_CONTEST_LOBBY_ARTIST, BattleResort_ContestHall_Movement_ArtistLeaves
# 140 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmovement 0
# 141 "data/maps/BattleResort_ContestHall/scripts.pory"
	removeobject LOCALID_CONTEST_LOBBY_ARTIST
# 142 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end

BattleResort_ContestHall_EventScript_PortraitPainted_2:
# 117 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitPainted_Text_2
	goto BattleResort_ContestHall_EventScript_PortraitPainted_1

BattleResort_ContestHall_EventScript_PortraitPainted_7:
# 121 "data/maps/BattleResort_ContestHall/scripts.pory"
	setflag FLAG_COOL_PAINTING_MADE
	goto BattleResort_ContestHall_EventScript_PortraitPainted_5

BattleResort_ContestHall_EventScript_PortraitPainted_8:
# 122 "data/maps/BattleResort_ContestHall/scripts.pory"
	setflag FLAG_BEAUTY_PAINTING_MADE
	goto BattleResort_ContestHall_EventScript_PortraitPainted_5

BattleResort_ContestHall_EventScript_PortraitPainted_9:
# 123 "data/maps/BattleResort_ContestHall/scripts.pory"
	setflag FLAG_CUTE_PAINTING_MADE
	goto BattleResort_ContestHall_EventScript_PortraitPainted_5

BattleResort_ContestHall_EventScript_PortraitPainted_10:
# 124 "data/maps/BattleResort_ContestHall/scripts.pory"
	setflag FLAG_SMART_PAINTING_MADE
	goto BattleResort_ContestHall_EventScript_PortraitPainted_5

BattleResort_ContestHall_EventScript_PortraitPainted_11:
# 125 "data/maps/BattleResort_ContestHall/scripts.pory"
	setflag FLAG_TOUGH_PAINTING_MADE
	goto BattleResort_ContestHall_EventScript_PortraitPainted_5

BattleResort_ContestHall_EventScript_PortraitPainted_12:
# 130 "data/maps/BattleResort_ContestHall/scripts.pory"
	incrementgamestat GAME_STAT_RECEIVED_RIBBONS
# 131 "data/maps/BattleResort_ContestHall/scripts.pory"
	special BufferContestWinnerMonName
# 132 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitPainted_Text_4
# 133 "data/maps/BattleResort_ContestHall/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 134 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitPainted_Text_5
# 135 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitfanfare
	goto BattleResort_ContestHall_EventScript_PortraitPainted_1


# 146 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_ArtistToPlayer:
# 147 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_down
# 147 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_down
# 147 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_down
# 148 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_right
# 148 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_right
# 148 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_right
# 148 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_right
	step_end

# 151 "data/maps/BattleResort_ContestHall/scripts.pory"
BattleResort_ContestHall_Movement_ArtistLeaves:
# 152 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 152 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 152 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 152 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_left
# 153 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 153 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 153 "data/maps/BattleResort_ContestHall/scripts.pory"
	walk_up
# 154 "data/maps/BattleResort_ContestHall/scripts.pory"
	set_invisible
	step_end

BattleResort_ContestHall_EventScript_PortraitCool::
# 158 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 159 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto_if_set FLAG_COOL_PAINTING_MADE, BattleResort_ContestHall_EventScript_PortraitCool_2
# 163 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitCool_Text_0
BattleResort_ContestHall_EventScript_PortraitCool_1:
# 165 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end

BattleResort_ContestHall_EventScript_PortraitCool_2:
# 160 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 161 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_MUSEUM_COOL
	goto BattleResort_ContestHall_EventScript_PortraitCool_1


BattleResort_ContestHall_EventScript_PortraitBeauty::
# 170 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 171 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto_if_set FLAG_BEAUTY_PAINTING_MADE, BattleResort_ContestHall_EventScript_PortraitBeauty_2
# 175 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitBeauty_Text_0
BattleResort_ContestHall_EventScript_PortraitBeauty_1:
# 177 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end

BattleResort_ContestHall_EventScript_PortraitBeauty_2:
# 172 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 173 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_MUSEUM_BEAUTY
	goto BattleResort_ContestHall_EventScript_PortraitBeauty_1


BattleResort_ContestHall_EventScript_PortraitCute::
# 182 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 183 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto_if_set FLAG_CUTE_PAINTING_MADE, BattleResort_ContestHall_EventScript_PortraitCute_2
# 187 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitCute_Text_0
BattleResort_ContestHall_EventScript_PortraitCute_1:
# 189 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end

BattleResort_ContestHall_EventScript_PortraitCute_2:
# 184 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 185 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_MUSEUM_CUTE
	goto BattleResort_ContestHall_EventScript_PortraitCute_1


BattleResort_ContestHall_EventScript_PortraitSmart::
# 194 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 195 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto_if_set FLAG_SMART_PAINTING_MADE, BattleResort_ContestHall_EventScript_PortraitSmart_2
# 199 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitSmart_Text_0
BattleResort_ContestHall_EventScript_PortraitSmart_1:
# 201 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end

BattleResort_ContestHall_EventScript_PortraitSmart_2:
# 196 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 197 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_MUSEUM_SMART
	goto BattleResort_ContestHall_EventScript_PortraitSmart_1


BattleResort_ContestHall_EventScript_PortraitTough::
# 206 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 207 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto_if_set FLAG_TOUGH_PAINTING_MADE, BattleResort_ContestHall_EventScript_PortraitTough_2
# 211 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_PortraitTough_Text_0
BattleResort_ContestHall_EventScript_PortraitTough_1:
# 213 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end

BattleResort_ContestHall_EventScript_PortraitTough_2:
# 208 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 209 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_MUSEUM_TOUGH
	goto BattleResort_ContestHall_EventScript_PortraitTough_1


BattleResort_ContestHall_EventScript_Winner1::
# 220 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 221 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 222 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_HALL_1
# 223 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end


BattleResort_ContestHall_EventScript_Winner2::
# 228 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 229 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 230 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_HALL_2
# 231 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end


BattleResort_ContestHall_EventScript_Winner3::
# 236 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 237 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 238 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_HALL_3
# 239 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end


BattleResort_ContestHall_EventScript_Winner4::
# 244 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 245 "data/maps/BattleResort_ContestHall/scripts.pory"
	fadescreen FADE_TO_BLACK
# 246 "data/maps/BattleResort_ContestHall/scripts.pory"
	showcontestpainting CONTEST_WINNER_HALL_4
# 247 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end


BattleResort_ContestHall_EventScript_Judge::
# 255 "data/maps/BattleResort_ContestHall/scripts.pory"
	lock
# 256 "data/maps/BattleResort_ContestHall/scripts.pory"
	faceplayer
# 257 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_0, MSGBOX_YESNO
# 258 "data/maps/BattleResort_ContestHall/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_ContestHall_EventScript_Judge_2
BattleResort_ContestHall_EventScript_Judge_1:
# 261 "data/maps/BattleResort_ContestHall/scripts.pory"
	closemessage
# 262 "data/maps/BattleResort_ContestHall/scripts.pory"
	special ChoosePartyMon
# 263 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitstate
# 264 "data/maps/BattleResort_ContestHall/scripts.pory"
	compare VAR_0x8004, PARTY_SIZE
	goto_if_ge BattleResort_ContestHall_EventScript_Judge_5
BattleResort_ContestHall_EventScript_Judge_4:
# 267 "data/maps/BattleResort_ContestHall/scripts.pory"
	callnative ContestLobby_JudgeMon
# 268 "data/maps/BattleResort_ContestHall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_ContestHall_EventScript_Judge_8
# 273 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_2
# 274 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_3
# 275 "data/maps/BattleResort_ContestHall/scripts.pory"
	switch VAR_0x8005
# 276 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_APPETITE_LARGE, BattleResort_ContestHall_EventScript_Judge_12
# 277 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_APPETITE_SMALL, BattleResort_ContestHall_EventScript_Judge_13
# 278 "data/maps/BattleResort_ContestHall/scripts.pory"
	case CONTEST_APPETITE_NONE, BattleResort_ContestHall_EventScript_Judge_14
BattleResort_ContestHall_EventScript_Judge_10:
# 280 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_7
# 281 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_8
# 282 "data/maps/BattleResort_ContestHall/scripts.pory"
	release
	end

BattleResort_ContestHall_EventScript_Judge_2:
# 259 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto BattleResort_ContestHall_EventScript_JudgeBye
	goto BattleResort_ContestHall_EventScript_Judge_1

BattleResort_ContestHall_EventScript_Judge_5:
# 265 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto BattleResort_ContestHall_EventScript_JudgeBye
	goto BattleResort_ContestHall_EventScript_Judge_4

BattleResort_ContestHall_EventScript_Judge_8:
# 269 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_1
# 270 "data/maps/BattleResort_ContestHall/scripts.pory"
	release
	end

BattleResort_ContestHall_EventScript_Judge_12:
# 276 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_4
	goto BattleResort_ContestHall_EventScript_Judge_10

BattleResort_ContestHall_EventScript_Judge_13:
# 277 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_5
	goto BattleResort_ContestHall_EventScript_Judge_10

BattleResort_ContestHall_EventScript_Judge_14:
# 278 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Judge_Text_6
	goto BattleResort_ContestHall_EventScript_Judge_10


BattleResort_ContestHall_EventScript_JudgeBye::
# 287 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_JudgeBye_Text_0
# 288 "data/maps/BattleResort_ContestHall/scripts.pory"
	release
	end


BattleResort_ContestHall_EventScript_Doorway::
# 293 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Doorway_Text_0, MSGBOX_SIGN
	return


BattleResort_ContestHall_EventScript_Leaflet::
# 297 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Leaflet_Text_0, MSGBOX_SIGN
	return


BattleResort_ContestHall_EventScript_BlenderRecords::
# 301 "data/maps/BattleResort_ContestHall/scripts.pory"
	lockall
# 302 "data/maps/BattleResort_ContestHall/scripts.pory"
	special ShowBerryBlenderRecordWindow
# 303 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitbuttonpress
# 304 "data/maps/BattleResort_ContestHall/scripts.pory"
	special RemoveRecordsWindow
# 305 "data/maps/BattleResort_ContestHall/scripts.pory"
	releaseall
	end


BattleResort_ContestHall_EventScript_BlenderBoy::
# 310 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BerryBlender_Text_LetsGetBlendingAlready, MSGBOX_NPC
	return


BattleResort_ContestHall_EventScript_BlenderGirl::
# 314 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BerryBlender_Text_WhatKindOfPokeblockWillIGet, MSGBOX_NPC
	return


BattleResort_ContestHall_EventScript_LittleGirl::
# 318 "data/maps/BattleResort_ContestHall/scripts.pory"
	goto_if_set FLAG_RECEIVED_POKEBLOCK_CASE, BattleResort_ContestHall_EventScript_LittleGirl_1
# 321 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_LittleGirl_Text_1, MSGBOX_NPC
	return

BattleResort_ContestHall_EventScript_LittleGirl_1:
# 319 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_LittleGirl_Text_0, MSGBOX_NPC
	return


BattleResort_ContestHall_EventScript_Fisherman::
# 326 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Fisherman_Text_0, MSGBOX_NPC
	return


BattleResort_ContestHall_EventScript_Beauty::
# 330 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Beauty_Text_0, MSGBOX_NPC
	return


BattleResort_ContestHall_EventScript_Roselia::
# 334 "data/maps/BattleResort_ContestHall/scripts.pory"
	lock
# 335 "data/maps/BattleResort_ContestHall/scripts.pory"
	faceplayer
# 336 "data/maps/BattleResort_ContestHall/scripts.pory"
	playmoncry SPECIES_ROSELIA, CRY_MODE_NORMAL
# 337 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_Roselia_Text_0
# 338 "data/maps/BattleResort_ContestHall/scripts.pory"
	waitmoncry
# 339 "data/maps/BattleResort_ContestHall/scripts.pory"
	release
	end


BattleResort_ContestHall_EventScript_BlackBelt::
# 344 "data/maps/BattleResort_ContestHall/scripts.pory"
	msgbox BattleResort_ContestHall_EventScript_BlackBelt_Text_0, MSGBOX_NPC
	return


BattleResort_ContestHall_EventScript_PortraitPainted_Text_0:
# 110 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "Don't move! No, you can move, I've\n"
	.string "finished. I painted your Pokémon while\l"
	.string "it was up there. Look!$"

BattleResort_ContestHall_EventScript_PortraitPainted_Text_1:
# 115 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "It ought to hang here, where everybody\n"
	.string "can see it. May I?\p"
	.string "It'd take the place of any portrait\n"
	.string "you've already got for the same\l"
	.string "contest.$"

BattleResort_ContestHall_EventScript_PortraitPainted_Text_2:
# 117 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "Oh. Well, I'll keep it at home, then. I like\n"
	.string "it.$"

BattleResort_ContestHall_EventScript_PortraitPainted_Text_3:
# 127 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "Wonderful! Look for it on the right,\n"
	.string "past the judge.$"

BattleResort_ContestHall_EventScript_PortraitPainted_Text_4:
# 132 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "And this is for sitting so beautifully. I\n"
	.string "only make these for the ones I've\l"
	.string "painted.$"

BattleResort_ContestHall_EventScript_PortraitPainted_Text_5:
# 134 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "{STR_VAR_1} received the Artist\n"
	.string "Ribbon!$"

BattleResort_ContestHall_EventScript_PortraitCool_Text_0:
# 163 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "An empty frame. The plate under it says\n"
	.string "“Cool”.$"

BattleResort_ContestHall_EventScript_PortraitBeauty_Text_0:
# 175 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "An empty frame. The plate under it says\n"
	.string "“Beauty”.$"

BattleResort_ContestHall_EventScript_PortraitCute_Text_0:
# 187 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "An empty frame. The plate under it says\n"
	.string "“Cute”.$"

BattleResort_ContestHall_EventScript_PortraitSmart_Text_0:
# 199 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "An empty frame. The plate under it says\n"
	.string "“Smart”.$"

BattleResort_ContestHall_EventScript_PortraitTough_Text_0:
# 211 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "An empty frame. The plate under it says\n"
	.string "“Tough”.$"

BattleResort_ContestHall_EventScript_Judge_Text_0:
# 257 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "I'm a judge, and I'm on my break. I can't\n"
	.string "stop, though. I judge everything.\p"
	.string "Shall I look at one of your Pokémon?$"

BattleResort_ContestHall_EventScript_Judge_Text_1:
# 269 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "Smooth. Round. But I can't judge an Egg.$"

BattleResort_ContestHall_EventScript_Judge_Text_2:
# 273 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "{STR_VAR_1}! Out of 255, I'd say…$"

BattleResort_ContestHall_EventScript_Judge_Text_3:
# 274 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "{STR_VAR_2}.$"

BattleResort_ContestHall_EventScript_Judge_Text_4:
# 276 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "It still has plenty of room for\n"
	.string "Pokéblocks.$"

BattleResort_ContestHall_EventScript_Judge_Text_5:
# 277 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "It's had a lot of Pokéblocks. It'll only\n"
	.string "manage a few more, so make them good\l"
	.string "ones.$"

BattleResort_ContestHall_EventScript_Judge_Text_6:
# 278 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "It couldn't eat another Pokéblock.\n"
	.string "That's as good as it gets.$"

BattleResort_ContestHall_EventScript_Judge_Text_7:
# 280 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "Now, its moves. They should match the\n"
	.string "contest, or the crowd won't like it.$"

BattleResort_ContestHall_EventScript_Judge_Text_8:
# 281 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "{STR_VAR_3}$"

BattleResort_ContestHall_EventScript_JudgeBye_Text_0:
# 287 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "No? I'd have been kind.$"

BattleResort_ContestHall_EventScript_Doorway_Text_0:
# 293 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "The stage is through there.\n"
	.string "Contestants go in with the\l"
	.string "receptionist.$"

BattleResort_ContestHall_EventScript_Leaflet_Text_0:
# 297 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "“Your First Contest”\p"
	.string "1. Blend Berries into Pokéblocks, and\n"
	.string "feed them to your Pokémon from the\l"
	.string "case.\p"
	.string "2. Spicy makes it Cool, dry is Beauty,\n"
	.string "sweet is Cute, bitter is Smart and sour\l"
	.string "is Tough.\p"
	.string "3. Show a judge how it's coming along.\p"
	.string "4. Enter!$"

BattleResort_ContestHall_EventScript_LittleGirl_Text_0:
# 319 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "Everybody round the blender has to put\n"
	.string "in a different Berry. My brother always\l"
	.string "brings the same one as me.$"

BattleResort_ContestHall_EventScript_LittleGirl_Text_1:
# 321 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "The lady at the desk gave me a\n"
	.string "Pokéblock Case! She's got loads. Ask\l"
	.string "her!$"

BattleResort_ContestHall_EventScript_Fisherman_Text_0:
# 326 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "I've brushed this Pokémon every single\n"
	.string "day. It's never been in better\l"
	.string "condition. I haven't slept since Sunday.$"

BattleResort_ContestHall_EventScript_Beauty_Text_0:
# 330 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "We've won at Normal Rank, so it's Super\n"
	.string "Rank next. One rank at a time, isn't it,\l"
	.string "darling?$"

BattleResort_ContestHall_EventScript_Roselia_Text_0:
# 337 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "Roselia strikes a pose. It holds it for\n"
	.string "much longer than it needs to.$"

BattleResort_ContestHall_EventScript_BlackBelt_Text_0:
# 344 "data/maps/BattleResort_ContestHall/scripts.pory"
	.string "They told me to enter the Tough\n"
	.string "contest. I've entered Cute. My Pokémon\l"
	.string "IS cute.$"
