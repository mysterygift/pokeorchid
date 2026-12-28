#ifndef GUARD_CONSTANTS_OPPONENTS_H
#define GUARD_CONSTANTS_OPPONENTS_H

#include "constants/battle_partner.h"
#include "constants/opponents_frlg.h"

// Orchid: FREE TRAINER SLOTS
// A slot marked "// FREE" is a vanilla trainer that nothing in the game uses any more. Nothing references it: no map
// script, no C code, no rematch or Match Call table, and no Common_EventScript_SetGymTrainers list. Its team in
// src/data/trainers.party is still vanilla. Repurpose these before adding new trainers (TRAINERS_COUNT is nearly at
// MAX_TRAINERS_COUNT, and each trainer costs a save flag).
// To use one: rename its define here, keeping a "(was TRAINER_OLD)" note like the other reused slots, replace its
// entry in trainers.party, and DELETE the "// FREE" mark. A slot that is still marked must be genuinely unused.
// dev_scripts/trainer_slots/check_free.py lists any slot still marked FREE that something now uses.
// "// FREE (Sevii)" is free as well, but it's kept for the Sevii League (docs/orchid/sevii.md): use the plain ones first.
// Unmarked vanilla slots are NOT free, even when no Tosa map uses them:
//   - gRematchTable (src/battle_setup.c) first teams (_1): beating one registers the old Hoenn trainer in Match Call.
//     The ordinary trainers' later teams (_2 to _5) were taken out of the table and marked FREE on 2026-12-17. The old
//     Gym Leaders' and Wally's later teams are still in it, so they aren't free.
//   - Common_EventScript_SetGymTrainers (data/scripts/set_gym_trainers.inc) slots: a Tosa Gym that calls it with
//     VAR_0x8008 = N marks gym N's whole list as beaten.
//   - Battle Frontier slots (src/frontier_util.c) are left alone for now.
// Found by comparing each slot with the upstream table at 97e83ebe6a and searching data/, src/ and include/ for its
// name or any alias of it (2026-12-15).

#define TRAINER_NONE                          0
#define TRAINER_SAWYER_1                      1
#define TRAINER_AH_HUAT                       2
#define TRAINER_DARREN                        3
#define TRAINER_MEI_LING                      4
#define TRAINER_RIZAL                         5
#define TRAINER_JUN_JIE                       6
#define TRAINER_PRIYA                         7
#define TRAINER_RAVI                          8
#define TRAINER_GABRIELLE_1                   9
#define TRAINER_AMIR_AND_NUR                 10
#define TRAINER_JUN_AND_HUI                  11
#define TRAINER_CHLOE                        12
#define TRAINER_IMRAN                        13
#define TRAINER_SITI                         14
#define TRAINER_HOCK_AND_LAN                 15
#define TRAINER_YUKI                         16
#define TRAINER_FAIZ                         17
#define TRAINER_GUARDIAN_REGOLIS             18
#define TRAINER_GUARDIAN_FRIGO               19
#define TRAINER_GUARDIAN_FERRUM              20
#define TRAINER_GUARDIAN_GAVANI              21
#define TRAINER_GUARDIAN_DRAKE               22
#define TRAINER_CYNTHIA_LAKE                 23
#define TRAINER_CYNTHIA_CAFE                 24
#define TRAINER_HOLON_IDO                    25
#define TRAINER_HOLON_CHRISTOPHE             26
#define TRAINER_HOLON_MATEO                  27
#define TRAINER_HOLON_HENRIK                 28
#define TRAINER_HOLON_TOBIAS                 29
#define TRAINER_HOLON_KENJI                  30
#define TRAINER_SEVII_MARIA                  31
#define TRAINER_SEVII_FINN                   32
#define TRAINER_SEVII_TOMMY                  33
#define TRAINER_SEVII_SHEA                   34
#define TRAINER_SEVII_BRYCE                  35
#define TRAINER_SEVII_CLAIRE                 36
#define TRAINER_ROSE_1                       37
#define TRAINER_SEVII_AMARA                  38
#define TRAINER_SEVII_NIKKI                  39
#define TRAINER_LEADER_CELIO_2              40  // Sevii: Celio's rematch and the Navel Cup (was TRAINER_ROSE_2)
#define TRAINER_LEADER_LOSTELLE_2           41  // Sevii: Lostelle's rematch and the Navel Cup (was TRAINER_ROSE_3)
#define TRAINER_LEADER_JANINE_2             42  // Sevii: Janine's rematch and the Navel Cup (was TRAINER_ROSE_4)
#define TRAINER_LEADER_LORELEI_2            43  // Sevii: Lorelei's rematch and the Navel Cup (was TRAINER_ROSE_5)
#define TRAINER_DUSTY_1                      44
#define TRAINER_SEVII_AMIRA                  45
#define TRAINER_SEVII_TISHA                  46
#define TRAINER_LEADER_MORTY_2              47  // Sevii: Morty's rematch and the Navel Cup (was TRAINER_DUSTY_2)
#define TRAINER_LEADER_LUCY_2               48  // Sevii: Lucy's rematch and the Navel Cup (was TRAINER_DUSTY_3)
#define TRAINER_LEADER_CRAG_2               49  // Sevii: Crag's rematch and the Navel Cup (was TRAINER_DUSTY_4)
#define TRAINER_LEADER_LANCE_2              50  // Sevii: Lance's rematch and the Navel Cup (was TRAINER_DUSTY_5)
#define TRAINER_GABBY_AND_TY_1               51
#define TRAINER_GABBY_AND_TY_2               52
#define TRAINER_GABBY_AND_TY_3               53
#define TRAINER_GABBY_AND_TY_4               54
#define TRAINER_GABBY_AND_TY_5               55
#define TRAINER_GABBY_AND_TY_6               56
#define TRAINER_LOLA_1                       57
#define TRAINER_SEVII_LOGAN                  58
#define TRAINER_SEVII_BETH                   59
#define TRAINER_CROUPIER_VINCE              60  // Orchid: Cassia's table (dev_scripts/cassia_table/install.py) (was TRAINER_LOLA_2)
#define TRAINER_CROUPIER_MAE                61  // Orchid: Cassia's table (dev_scripts/cassia_table/install.py) (was TRAINER_LOLA_3)
#define TRAINER_CROUPIER_IRIS               62  // Orchid: Cassia's table (dev_scripts/cassia_table/install.py) (was TRAINER_LOLA_4)
#define TRAINER_CASSIA                      63  // Orchid: Cassia's table (dev_scripts/cassia_table/install.py) (was TRAINER_LOLA_5)
#define TRAINER_RICKY_1                      64
#define TRAINER_SEVII_DYLAN                  65
#define TRAINER_SEVII_MILO                   66
#define TRAINER_SILPH_IMPOSTOR_UBE           67 // G9: the false President, Silph 3F (was TRAINER_RICKY_2)
#define TRAINER_SILPH_IMPOSTOR_LODGE         68 // G9: the false President again, Snowbound Lodge (was TRAINER_RICKY_3)
#define TRAINER_HOLON_ORIN                   69 // Orchid G15: Mirage Forest East, the hills (was TRAINER_RICKY_4)
#define TRAINER_HOLON_WREN                   70 // Orchid G15: Mirage Forest, by the coral coast (was TRAINER_RICKY_5)
#define TRAINER_RANDALL                      71
#define TRAINER_PARKER                       72
#define TRAINER_GEORGE                       73
#define TRAINER_BERKE                        74
#define TRAINER_SEVII_CHAZ                   75
#define TRAINER_SEVII_HAROLD                 76
#define TRAINER_SEVII_RORY                   77
#define TRAINER_WILTON_1                     78
#define TRAINER_SEVII_LANA                   79
#define TRAINER_SEVII_ROSE                   80
#define TRAINER_SEVII_SAMIR                  81
#define TRAINER_SEVII_DENISE                 82
#define TRAINER_SEVII_EARL                   83
#define TRAINER_HOLON_PIP                    84 // Orchid G15: Mirage Forest South, the south woods (was TRAINER_WILTON_2)
#define TRAINER_HOLON_TARO                   85 // Orchid G15: Mirage Forest North, the north trail (was TRAINER_WILTON_3)
#define TRAINER_ASHFALL_DAX                  86 // Orchid G15: Ashfall Cave 1F (was TRAINER_WILTON_4)
#define TRAINER_ASHFALL_TOBIN                87 // Orchid G15: Ashfall Cave 1F (was TRAINER_WILTON_5)
#define TRAINER_SEVII_STANLY                 88
#define TRAINER_MARY                         89
#define TRAINER_ALEXIA                       90
#define TRAINER_JODY                         91
#define TRAINER_SEVII_DARYL                  92
#define TRAINER_SEVII_HECTOR                 93
#define TRAINER_BROOKE_1                     94
#define TRAINER_SEVII_MIAH                   95
#define TRAINER_SEVII_NICOLAS                96
#define TRAINER_SEVII_MADELINE               97
#define TRAINER_SEVII_JACKSON                98
#define TRAINER_SEVII_LEROY                  99
#define TRAINER_SEVII_MICHELLE               100
#define TRAINER_ASHFALL_KADE                101 // Orchid G15: Ashfall Cave B2F (was TRAINER_BROOKE_2)
#define TRAINER_ASHFALL_GORRAN              102 // Orchid G15: Ashfall Cave B2F (was TRAINER_BROOKE_3)
#define TRAINER_ASHFALL_SELA                103 // Orchid G15: Ashfall Cave B2F (was TRAINER_BROOKE_4)
#define TRAINER_HOLON_IVO                  104 // Orchid G16: Holon Research Tower 2F, by machine B (was TRAINER_BROOKE_5)
#define TRAINER_SEVII_BRANDON                105
#define TRAINER_SEVII_CLIFFORD               106
#define TRAINER_HOLON_FABA                  107
#define TRAINER_VALERIE_1                   108
#define TRAINER_KUMAR                 109  // Railway Tunnels (was TRAINER_TASHA)
#define TRAINER_DARIUS_TRAIL                 110 // Challenger's Trail cliff (was TRAINER_VALERIE_2)
#define TRAINER_NUR_TRAIL                    111 // Challenger's Trail cliff (was TRAINER_VALERIE_3)
#define TRAINER_CELESTE_TRAIL                112 // Challenger's Trail cliff (was TRAINER_VALERIE_4)
#define TRAINER_GOPAL_TRAIL                  113 // Challenger's Trail 1F (was TRAINER_VALERIE_5)
#define TRAINER_CINDY_1                     114
#define TRAINER_DAPHNE                      115
#define TRAINER_DESMOND               116  // Railway Tunnels (was TRAINER_GRUNT_SPACE_CENTER_2)
#define TRAINER_HAFIZ                 117  // Railway Tunnels (was TRAINER_CINDY_2)
#define TRAINER_BRIANNA                     118
#define TRAINER_NAOMI                       119
#define TRAINER_MARCUS_TRAIL                 120 // Challenger's Trail 1F (was TRAINER_CINDY_3)
#define TRAINER_HAFIZ_TRAIL                  121 // Challenger's Trail 1F (was TRAINER_CINDY_4)
#define TRAINER_SHIRIN_TRAIL                 122 // Challenger's Trail 2F (was TRAINER_CINDY_5)
#define TRAINER_ONG_TRAIL                    123 // Challenger's Trail 2F (was TRAINER_CINDY_6)
#define TRAINER_MARCUS                124  // Railway Tunnels (was TRAINER_MELISSA)
#define TRAINER_WEI_JIE               125  // Railway Tunnels (was TRAINER_SHEILA)
#define TRAINER_ZUL                   126  // Railway Tunnels (was TRAINER_SHIRLEY)
#define TRAINER_JESSICA_1                   127
#define TRAINER_CONNIE                      128
#define TRAINER_BRIDGET                     129
#define TRAINER_OLIVIA                      130
#define TRAINER_TIFFANY                     131
#define TRAINER_ARJUN_TRAIL                  132 // Challenger's Trail 2F (was TRAINER_JESSICA_2)
#define TRAINER_ZHI_HAO_TRAIL                133 // Challenger's Trail 3F (was TRAINER_JESSICA_3)
#define TRAINER_RIZAL_TRAIL                  134 // Challenger's Trail 3F (was TRAINER_JESSICA_4)
#define TRAINER_GHANI_TRAIL                  135 // Challenger's Trail 3F (was TRAINER_JESSICA_5)
#define TRAINER_WINSTON_1                   136
#define TRAINER_RAILWAY_TUNNELS_GRUNT 137  // Railway Tunnels (was TRAINER_MOLLIE)
#define TRAINER_GARRET                      138
#define TRAINER_MEI_LAN_GALANGAL             139 // Galangal Forest (was TRAINER_WINSTON_2)
#define TRAINER_SITI_GALANGAL                140 // Galangal Forest (was TRAINER_WINSTON_3)
#define TRAINER_PRIYA_GALANGAL               141 // Galangal Forest (was TRAINER_WINSTON_4)
#define TRAINER_HANA_GALANGAL                142 // Galangal Forest (was TRAINER_WINSTON_5)
#define TRAINER_STEVE_1                     143
#define TRAINER_THALIA_1                    144
#define TRAINER_OFFICER_TAN           145  // Railway Tunnels (was TRAINER_MARK)
#define TRAINER_BOON_KIAT             146  // Railway Tunnels (was TRAINER_GRUNT_MT_CHIMNEY_1)
#define TRAINER_WEI_JIE_GALANGAL             147 // Galangal Forest (was TRAINER_STEVE_2)
#define TRAINER_HALIMAH_GALANGAL             148 // Galangal Forest (was TRAINER_STEVE_3)
#define TRAINER_BAKAR_TRAIL                  149 // Challenger's Trail cliff (was TRAINER_STEVE_4)
#define TRAINER_RAZAK_TRAIL                  150 // Challenger's Trail cliff (was TRAINER_STEVE_5)
#define TRAINER_NIGHT_SAFARI_LOOKOUTS       151
#define TRAINER_NIGHT_SAFARI_GRUNT_1        152
#define TRAINER_NIGHT_SAFARI_GRUNT_2        153
#define TRAINER_NIGHT_SAFARI_GRUNT_3        154
#define TRAINER_TONY_1                      155
#define TRAINER_NIGHT_SAFARI_GRUNT_4        156
#define TRAINER_NIGHT_SAFARI_SHELLY         157
#define TRAINER_KOK_LEONG                   158  // Inka Gym (was TRAINER_DAVID)
#define TRAINER_ANAND                       159  // Inka Gym (was TRAINER_SPENCER)
#define TRAINER_TERENCE                     160  // Inka Gym (was TRAINER_ROLAND)
#define TRAINER_ISKANDAR                    161  // Inka Gym (was TRAINER_NOLEN)
#define TRAINER_MUTHU                       162  // Inka Gym (was TRAINER_STAN)
#define TRAINER_YONG_SHENG                  163  // Inka Gym (was TRAINER_BARRY)
#define TRAINER_FARID                       164  // Inka Gym (was TRAINER_DEAN)
#define TRAINER_NIZAM                       165  // Senoko Gym (was TRAINER_RODNEY)
#define TRAINER_HUI_MIN                     166  // Senoko Gym (was TRAINER_RICHARD)
#define TRAINER_VELU                        167  // Senoko Gym (was TRAINER_HERMAN)
#define TRAINER_DANIAL                      168  // Senoko Gym (was TRAINER_SANTIAGO)
#define TRAINER_KOK_WAI                     169  // Senoko Gym (was TRAINER_GILBERT)
#define TRAINER_GRAND_TABLE                 170  // Pinestamp's tycoon (was TRAINER_FRANKLIN)
#define TRAINER_TYCOON_PAK                  171  // Juran casino, the counting room (was TRAINER_KEVIN)
#define TRAINER_TYCOON_CHOI                 172  // Orchid: only seen leaving the Juran casino so far. The team is a stand-in (was TRAINER_JACK)
#define TRAINER_JURAN_CASINO_FLOOR_GRUNT    173  // Juran casino, the secret floor (was TRAINER_DUDLEY)
#define TRAINER_JURAN_CASINO_FLOOR_SUIT     174  // Juran casino, the secret floor (was TRAINER_CHAD)
#define TRAINER_YUSOF_TRAIL                  175 // Challenger's Trail cliff (was TRAINER_TONY_2)
#define TRAINER_TEO_TRAIL                    176 // Challenger's Trail cliff (was TRAINER_TONY_3)
#define TRAINER_GOH_ROUTE303                        177  // Route 303 (was TRAINER_TONY_4)
#define TRAINER_HAKIM_ROUTE303                      178  // Route 303 (was TRAINER_TONY_5)
#define TRAINER_AH_SENG                     179
#define TRAINER_JURAN_CASINO_MACHINES_GRUNT_1 180  // Juran casino, the rigged machines (was TRAINER_HITOSHI)
#define TRAINER_JURAN_CASINO_MACHINES_SUIT  181  // Juran casino, the rigged machines (was TRAINER_KIYO)
#define TRAINER_JURAN_CASINO_MACHINES_GRUNT_2 182  // Juran casino, the rigged machines (was TRAINER_KOICHI)
#define TRAINER_NOB_1                       183
#define TRAINER_DANISH_ROUTE303                     184  // Route 303 (was TRAINER_NOB_2)
#define TRAINER_KAI_JIE_ROUTE303                    185  // Route 303 (was TRAINER_NOB_3)
#define TRAINER_NUR_AINI_ROUTE303                   186  // Route 303 (was TRAINER_NOB_4)
#define TRAINER_RIZWAN_ROUTE316                     187  // Route 316 (was TRAINER_NOB_5)
#define TRAINER_JURAN_CASINO_STORES_GRUNT_1 188  // Juran casino, the stores (was TRAINER_YUJI)
#define TRAINER_JURAN_CASINO_STORES_GRUNT_2 189  // Juran casino, the stores (was TRAINER_DAISUKE)
#define TRAINER_JURAN_CASINO_STORES_SUIT    190  // Juran casino, the stores (was TRAINER_ATSUSHI)
#define TRAINER_KIRK                        191
#define TRAINER_JURAN_CASINO_SHELLY         192  // Juran casino, the counting room (was TRAINER_GRUNT_AQUA_HIDEOUT_7)
#define TRAINER_JURAN_CASINO_LEE            193  // Juran casino, the office. The same man as TRAINER_GRAND_TABLE: keep the two names alike (was TRAINER_GRUNT_AQUA_HIDEOUT_8)
#define TRAINER_SHAWN                       194
#define TRAINER_FERNANDO_1                  195
#define TRAINER_DALTON_1                    196
#define TRAINER_UNCLE_BOK_ROUTE316                  197  // Route 316 (was TRAINER_DALTON_2)
#define TRAINER_JAYDEN_ROUTE316                     198  // Route 316 (was TRAINER_DALTON_3)
#define TRAINER_PRAKASH_ROUTE316                    199  // Route 316 (was TRAINER_DALTON_4)
#define TRAINER_MEI_FEN_ROUTE316                    200  // Route 316 (was TRAINER_DALTON_5)
#define TRAINER_AZIZ                        201
#define TRAINER_JEFF                        202
#define TRAINER_BOON_KENG                   203
#define TRAINER_JACE                        204
#define TRAINER_DAMINI                      205
#define TRAINER_BERNIE_1                    206
#define TRAINER_SUHAIMI_ROUTE316                    207  // Route 316 (was TRAINER_BERNIE_2)
#define TRAINER_SENSEI_KOH_ROUTE316                 208  // Route 316 (was TRAINER_BERNIE_3)
#define TRAINER_ONG_ROUTE307                        209  // Route 307 (was TRAINER_BERNIE_4)
#define TRAINER_FIRDAUS_ROUTE307                    210  // Route 307 (was TRAINER_BERNIE_5)
#define TRAINER_SAMAD                       211  // Pinestamp Terraces (was TRAINER_DREW)
#define TRAINER_KIM_HOCK                    212  // Pokétopia coast road (was TRAINER_BEAU)
#define TRAINER_SHALINI                     213  // Pokétopia coast road (was TRAINER_LARRY)
#define TRAINER_IRFAN                       214  // Pokétopia coast road (was TRAINER_SHANE)
#define TRAINER_MEI_QI                      215  // Pokétopia coast road (was TRAINER_JUSTIN)
#define TRAINER_ETHAN_1                     216
#define TRAINER_BEE_LIAN                    217  // Pinestamp Terraces (was TRAINER_AUTUMN)
#define TRAINER_BOGDAN                      218
#define TRAINER_SHU_FEN_ROUTE307                    219  // Route 307 (was TRAINER_ETHAN_2)
#define TRAINER_AIDIL_ROUTE307                      220  // Route 307 (was TRAINER_ETHAN_3)
#define TRAINER_KAVITHA_ROUTE307                    221  // Route 307 (was TRAINER_ETHAN_4)
#define TRAINER_MDM_YAP_ROUTE307                    222  // Route 307 (was TRAINER_ETHAN_5)
#define TRAINER_TAREK                       223
#define TRAINER_LEONID                      224
#define TRAINER_EVANDER                     225
#define TRAINER_JEFFREY_1                   226
#define TRAINER_ADELINE                     227  // Resort boardwalk (was TRAINER_DEREK)
#define TRAINER_ROSALIND_ROUTE307                   228  // Route 307 (was TRAINER_JEFFREY_2)
#define TRAINER_XIU_LING_ROUTE307                   229  // Route 307 (was TRAINER_JEFFREY_3)
#define TRAINER_HUI_MIN_ROUTE307                    230  // Route 307 (was TRAINER_JEFFREY_4)
#define TRAINER_JASMINE_ROUTE307                    231  // Route 307 (was TRAINER_JEFFREY_5)
#define TRAINER_MAARTEN                     232  // Resort boardwalk (was TRAINER_EDWARD)
#define TRAINER_PRESTON                     233
#define TRAINER_VIRGIL                      234
#define TRAINER_BLAKE                       235
#define TRAINER_CHERYL                      236  // Resort boardwalk (was TRAINER_WILLIAM)
#define TRAINER_HUI_XIN                     237  // Resort boardwalk (was TRAINER_JOSHUA)
#define TRAINER_CAMERON_1                   238
#define TRAINER_TORRENT_NORTH_1             239 // G10: Torrent guard at the North Face cave, beside Haru (was TRAINER_CAMERON_2)
#define TRAINER_TORRENT_NORTH_2             240 // G10: the other North Face guard (was TRAINER_CAMERON_3)
#define TRAINER_TORRENT_RIMBA               241 // G10: the grunt still loyal to Matt in Rimba Wood (was TRAINER_CAMERON_4)
#define TRAINER_KELVIN_MARSH                242
#define TRAINER_SULAIMAN                    243  // Resort boardwalk (was TRAINER_JACLYN)
#define TRAINER_HANNAH                      244
#define TRAINER_SAMANTHA                    245
#define TRAINER_MAURA                       246
#define TRAINER_TECK_WAH                    247  // Resort boardwalk (was TRAINER_KAYLA)
#define TRAINER_SWEE_KENG                   248  // Resort boardwalk (was TRAINER_ALEXIS)
#define TRAINER_JACKI_1                     249
#define TRAINER_HARU_KANTU_FALLS                    250  // Kantu Falls (was TRAINER_JACKI_2)
#define TRAINER_SURIA_MARSH                 251
#define TRAINER_BAKAR_MARSH                 252
#define TRAINER_UNCLE_SENG_ROUTE302                 253  // Route 302 (was TRAINER_JACKI_5)
#define TRAINER_WALTER_1                    254
#define TRAINER_CHOI_STORY_DINESH           255  // Orchid: Tycoon Choi, part one. the ship (was TRAINER_MICAH)
#define TRAINER_CHOI_STORY_OSMAN            256  // Orchid: Tycoon Choi, part one. the ship, on the stairs to the hold (was TRAINER_THOMAS)
#define TRAINER_PRIYA_ROUTE302                      257  // Route 302 (was TRAINER_WALTER_2)
#define TRAINER_TAN_ROUTE302                        258  // Route 302 (was TRAINER_WALTER_3)
#define TRAINER_ETHAN_ROUTE302                      259  // Route 302 (was TRAINER_WALTER_4)
#define TRAINER_MDM_GOH_ROUTE308                    260  // Route 308 (was TRAINER_WALTER_5)
#define TRAINER_SIYA                        261
#define TRAINER_FUE                         262
#define TRAINER_STERN                       263
#define TRAINER_MAWRAY                      264
#define TRAINER_LEADER_HANA                 265
#define TRAINER_LEADER_MERU                 266
#define TRAINER_LEADER_MO                   267
#define TRAINER_LEADER_MARIA                268
#define TRAINER_LEADER_LARRY                269
#define TRAINER_LEADER_MARINA               270
#define TRAINER_LEADER_TORK                 271
#define TRAINER_LEADER_FREA                 272
#define TRAINER_JERRY_1                     273
#define TRAINER_AISYAH                      274  // Corral Gym (was TRAINER_TED)
#define TRAINER_WEI_LUN                     275  // Corral Gym (was TRAINER_PAUL)
#define TRAINER_RAVI_ROUTE308                       276  // Route 308 (was TRAINER_JERRY_2)
#define TRAINER_RAHIM                       277 // Mt. Batok 1F (G19) (was TRAINER_JERRY_3)
#define TRAINER_DARREN_BATOK                278 // Mt. Batok 1F (G19) (was TRAINER_JERRY_4)
#define TRAINER_MEI_LING_BATOK              279 // Mt. Batok 1F (G19) (was TRAINER_JERRY_5)
#define TRAINER_KAREN_1                     280
#define TRAINER_KAVITHA                     281  // Corral Gym (was TRAINER_GEORGIA)
#define TRAINER_RAVI_BATOK                  282 // Mt. Batok 2F (G19) (was TRAINER_KAREN_2)
#define TRAINER_HOCK_SENG                   283 // Mt. Batok 2F (G19) (was TRAINER_KAREN_3)
#define TRAINER_EMRYS                       284  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_KAREN_4)
#define TRAINER_IOLO                        285  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_KAREN_5)
#define TRAINER_GERALDINE                   286  // Resort boardwalk (was TRAINER_KATE_AND_JOY)
#define TRAINER_ANNA_AND_MEG_1              287
#define TRAINER_IDRIS                       288  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_ANNA_AND_MEG_2)
#define TRAINER_BRENNAN                     289  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_ANNA_AND_MEG_3)
#define TRAINER_GETHIN                      290  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_ANNA_AND_MEG_4)
#define TRAINER_OLLIE                       291  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_ANNA_AND_MEG_5)
#define TRAINER_ZHI_HAO                     292  // Corral Gym (was TRAINER_VICTOR)
#define TRAINER_MIGUEL_1                    293
#define TRAINER_CHOI_STORY_BAKRI            294  // Orchid: Tycoon Choi, part one. Telok Town (was TRAINER_COLTON)
#define TRAINER_MORAG                       295  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_MIGUEL_2)
#define TRAINER_ANGUS                       296  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_MIGUEL_3)
#define TRAINER_HEATHER                     297  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_MIGUEL_4)
#define TRAINER_CALLUM                      298  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_MIGUEL_5)
#define TRAINER_NURIN                       299  // Corral Gym (was TRAINER_VICTORIA)
#define TRAINER_SIEW_LING                   300
#define TRAINER_BETHANY                     301
#define TRAINER_ISABEL_1                    302
#define TRAINER_ALFIE                       303  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_ISABEL_2)
#define TRAINER_EWAN                        304  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_ISABEL_3)
#define TRAINER_RHIAN                       305  // Sevii: the sea between Two and Three Island, the longer route (was TRAINER_ISABEL_4)
#define TRAINER_OWAIN                       306  // Sevii: the sea between Two and Three Island, the longer route (was TRAINER_ISABEL_5)
#define TRAINER_TIMOTHY_1                   307
#define TRAINER_GARETH                      308  // Sevii: the sea between Two and Three Island, the longer route (was TRAINER_TIMOTHY_2)
#define TRAINER_HAL                         309  // Sevii: the sea between One and Two Island, the longer route (was TRAINER_TIMOTHY_3)
#define TRAINER_TILLY                       310  // Sevii: the sea between One and Two Island, the longer route (was TRAINER_TIMOTHY_4)
#define TRAINER_ROWAN                       311  // Sevii: the sea between One and Two Island, the longer route (was TRAINER_TIMOTHY_5)
#define TRAINER_HAZIQ                       312  // Corral Gym (was TRAINER_VICKY)
#define TRAINER_SHELBY_1                    313
#define TRAINER_JUNE                        314  // Sevii: the sea between One and Two Island, the longer route (was TRAINER_SHELBY_2)
#define TRAINER_MARISA                      315  // Sevii: the sea between One and Two Island, the longer route (was TRAINER_SHELBY_3)
#define TRAINER_DORIAN                      316  // Sevii: the sea between One and Two Island, the longer route (was TRAINER_SHELBY_4)
#define TRAINER_BRYN                        317  // Sevii: the sea between Two and Three Island, the longer route (was TRAINER_SHELBY_5)
#define TRAINER_CALVIN_1                    318
#define TRAINER_JIA_WEI                     319  // Changu Gym (was TRAINER_BILLY)
#define TRAINER_SURIA                       320
#define TRAINER_WEI_MING                    321
#define TRAINER_RAJAN                       322  // Changu Gym (was TRAINER_JOEY)
#define TRAINER_BEN                         323
#define TRAINER_ZHEN_YU                     324  // Changu Gym (was TRAINER_QUINCY)
#define TRAINER_SYAFIQ                      325  // Changu Gym (was TRAINER_KATELYNN)
#define TRAINER_XIN_YI                      326  // Changu Gym (was TRAINER_JAYLEN)
#define TRAINER_SURESH                      327  // Changu Gym (was TRAINER_DILLON)
#define TRAINER_FFION                       328  // Sevii: the sea between Two and Three Island, the longer route (was TRAINER_CALVIN_2)
#define TRAINER_NIA                         329  // Sevii: the sea between Two and Three Island, the longer route (was TRAINER_CALVIN_3)
#define TRAINER_POPPY                       330  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_CALVIN_4)
#define TRAINER_ISLA                        331  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_CALVIN_5)
#define TRAINER_WEE_KIAT                    332  // Changu Gym (was TRAINER_EDDIE)
#define TRAINER_BOON_HUAT                   333  // Changu Gym (was TRAINER_ALLEN)
#define TRAINER_FAIZAL                      334  // Resort boardwalk (was TRAINER_TIMMY)
#define TRAINER_HARU_CHAMPION               335
#define TRAINER_HARPREET                    336  // Resort boardwalk (was TRAINER_ANDREW)
#define TRAINER_EUGENE                      337  // Resort boardwalk (was TRAINER_IVAN)
#define TRAINER_AH_HOCK                     338  // Resort boardwalk (was TRAINER_CLAUDE)
#define TRAINER_ELLIOT_1                    339
#define TRAINER_PERRIN                      340  // Route 401 (was TRAINER_NED)
#define TRAINER_DMITRI                      341  // Route 401 (was TRAINER_DALE)
#define TRAINER_JOOST                       342  // Resort boardwalk (was TRAINER_NOLAN)
#define TRAINER_TIMO                        343  // Route 401 (was TRAINER_BARNY)
#define TRAINER_ANSEL                       344  // Route 401 (was TRAINER_WADE)
#define TRAINER_MARIT                       345  // Route 401 (was TRAINER_CARTER)
#define TRAINER_HAMISH                      346  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_ELLIOT_2)
#define TRAINER_BONNIE                      347  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_ELLIOT_3)
#define TRAINER_FERGUS                      348  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_ELLIOT_4)
#define TRAINER_LACHLAN                     349  // Sevii: the sea between Four and Five Island, the longer route (was TRAINER_ELLIOT_5)
#define TRAINER_ALDOUS                      350  // Route 401 (was TRAINER_RONALD)
#define TRAINER_AZRI                        351  // Resort boardwalk (was TRAINER_JACOB)
#define TRAINER_MADAM_ONG                   352  // Battle Resort café (was TRAINER_ANTHONY)
#define TRAINER_BENJAMIN_1                  353
#define TRAINER_WREN                        354  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_BENJAMIN_2)
#define TRAINER_BRYONY                      355  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_BENJAMIN_3)
#define TRAINER_RONAN                       356  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_BENJAMIN_4)
#define TRAINER_CORWEN                      357  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_BENJAMIN_5)
#define TRAINER_ABIGAIL_1                   358
#define TRAINER_FLORIAN                     359  // Silph Co., Ube City (was TRAINER_JASMINE)
#define TRAINER_ELIN                        360  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_ABIGAIL_2)
#define TRAINER_SEREN                       361  // Sevii: the sea between Six and Seven Island, the longer route (was TRAINER_ABIGAIL_3)
#define TRAINER_AZMAN                       362 // Mt. Batok 2F (G19) (was TRAINER_ABIGAIL_4)
#define TRAINER_PRIYA_BATOK                 363 // Mt. Batok 2F (G19) (was TRAINER_ABIGAIL_5)
#define TRAINER_DYLAN_1                     364
#define TRAINER_GOPAL                       365 // Mt. Batok 3F (G19) (was TRAINER_DYLAN_2)
#define TRAINER_JUN_HAO_BATOK               366 // Mt. Batok 3F (G19) (was TRAINER_DYLAN_3)
#define TRAINER_FAIZAL_BATOK                367 // Mt. Batok 3F (G19) (was TRAINER_DYLAN_4)
#define TRAINER_ARIF                        368 // Mt. Batok East_1F (G19) (was TRAINER_DYLAN_5)
#define TRAINER_MARIA_1                     369
#define TRAINER_LIM_BATOK                   370 // Mt. Batok East_1F (G19) (was TRAINER_MARIA_2)
#define TRAINER_SITI_BATOK                  371 // Mt. Batok East_1F (G19) (was TRAINER_MARIA_3)
#define TRAINER_MUTHU_BATOK                 372 // Mt. Batok East_1F (G19) (was TRAINER_MARIA_4)
#define TRAINER_TEO                         373 // Mt. Batok East_2F (G19) (was TRAINER_MARIA_5)
#define TRAINER_LESTER                      374  // Battle Resort café (was TRAINER_CAMDEN)
#define TRAINER_INGRID                      375  // Silph Co., Ube City (was TRAINER_DEMETRIUS)
#define TRAINER_ISAIAH_1                    376
#define TRAINER_PABLO_1                     377
#define TRAINER_RUKMINI                     378  // Battle Resort café (was TRAINER_CHASE)
#define TRAINER_EIGHT_SWIMMER_M             379 // Eight Island (was TRAINER_ISAIAH_2)
#define TRAINER_EIGHT_SWIMMER_F             380 // Eight Island (was TRAINER_ISAIAH_3)
#define TRAINER_EIGHT_RUIN_MANIAC           381 // Eight Island (was TRAINER_ISAIAH_4)
#define TRAINER_EIGHT_FISHERMAN             382 // Eight Island (was TRAINER_ISAIAH_5)
#define TRAINER_AMIR                        383  // Battle Resort café (was TRAINER_ISOBEL)
#define TRAINER_HALIM                       384  // Resort boardwalk (was TRAINER_DONNY)
#define TRAINER_XIU_WEN                     385  // Resort boardwalk (was TRAINER_TALIA)
#define TRAINER_KATELYN_1                   386
#define TRAINER_JUNAID                      387  // Resort boardwalk (was TRAINER_ALLISON)
#define TRAINER_ISMAIL                      388 // Mt. Batok East_2F (G19) (was TRAINER_KATELYN_2)
#define TRAINER_VIJAY                       389 // Mt. Batok East_2F (G19) (was TRAINER_KATELYN_3)
#define TRAINER_BALA_BATOK                  390 // Mt. Batok East_3F (G19) (was TRAINER_KATELYN_4)
#define TRAINER_WEI_MING_BATOK              391 // Mt. Batok East_3F (G19) (was TRAINER_KATELYN_5)
#define TRAINER_NICOLAS_1                   392
#define TRAINER_TAN_BATOK                   393 // Mt. Batok East_3F (G19) (was TRAINER_NICOLAS_2)
#define TRAINER_NADIA                       394 // Mt. Batok East_3F (G19) (was TRAINER_NICOLAS_3)
#define TRAINER_ROSNAH                      395 // Mt. Batok East_3F (G19) (was TRAINER_NICOLAS_4)
#define TRAINER_SAMY                        396 // Mt. Batok LowerFace (G19) (was TRAINER_NICOLAS_5)
#define TRAINER_WINSTON                     397  // Resort boardwalk (was TRAINER_AARON)
#define TRAINER_OLD_SAILOR                  398  // Orchid: at the Pinestamp ranch, once it's finished and the player's Champion (was TRAINER_PERRY)
#define TRAINER_BOON_KEE                    399  // Route 315 (was TRAINER_HUGH)
#define TRAINER_NISHA                       400  // Route 315 (was TRAINER_PHIL)
#define TRAINER_JARED                       401
#define TRAINER_HUMBERTO                    402
#define TRAINER_DARWISY                     403  // Route 315 (was TRAINER_PRESLEY)
#define TRAINER_EDWARDO                     404
#define TRAINER_RIZWAN                      405  // Route 315 (was TRAINER_COLIN)
#define TRAINER_ROBERT_1                    406
#define TRAINER_ANNELIES                    407  // Route 315 (was TRAINER_BENNY)
#define TRAINER_JEROEN                      408  // Route 315 (was TRAINER_CHESTER)
#define TRAINER_IRFAN_BATOK                 409 // Mt. Batok LowerFace (G19) (was TRAINER_ROBERT_2)
#define TRAINER_JOANNE                      410 // Mt. Batok LowerFace (G19) (was TRAINER_ROBERT_3)
#define TRAINER_DANIEL                      411 // Mt. Batok LowerFace (G19) (was TRAINER_ROBERT_4)
#define TRAINER_SURESH_BATOK                412 // Mt. Batok East_4F (G19) (was TRAINER_ROBERT_5)
#define TRAINER_SELVAM                      413  // Route 315 (was TRAINER_ALEX)
#define TRAINER_ZI_YANG                     414  // Route 315 (was TRAINER_BECK)
#define TRAINER_GRUNT_ROUTE_315_1          415  // Route 315 (was TRAINER_YASU)
#define TRAINER_GRUNT_ROUTE_315_2          416  // Route 315 (was TRAINER_TAKASHI)
#define TRAINER_GRUNT_DESALINATION_1       417  // Desalination Plant (was TRAINER_DIANNE)
#define TRAINER_GRUNT_DESALINATION_2       418  // Desalination Plant (was TRAINER_JANI)
#define TRAINER_LAO_1                       419
#define TRAINER_GRUNT_DESALINATION_3       420  // Desalination Plant (was TRAINER_LUNG)
#define TRAINER_AH_KOW                      421 // Mt. Batok East_4F (G19) (was TRAINER_LAO_2)
#define TRAINER_RAJAN_BATOK                 422 // Mt. Batok UpperFace (G19) (was TRAINER_LAO_3)
#define TRAINER_ZAINAL                      423 // Mt. Batok UpperFace (G19) (was TRAINER_LAO_4)
#define TRAINER_GOH_BATOK                   424 // Mt. Batok UpperFace (G19) (was TRAINER_LAO_5)
#define TRAINER_NURUL                       425
#define TRAINER_KITTISAK                    426
#define TRAINER_CYNDY_1                     427
#define TRAINER_GRUNT_DESALINATION_4       428  // Desalination Plant (was TRAINER_CORA)
#define TRAINER_GRUNT_DESALINATION_5       429  // Desalination Plant (was TRAINER_PAULA)
#define TRAINER_SIYA_2                      430 // G6 League rematch (was TRAINER_CYNDY_2)
#define TRAINER_FUE_2                       431 // G6 League rematch (was TRAINER_CYNDY_3)
#define TRAINER_STERN_2                     432 // G6 League rematch (was TRAINER_CYNDY_4)
#define TRAINER_MAWRAY_2                    433 // G6 League rematch (was TRAINER_CYNDY_5)
#define TRAINER_MADELINE_1                  434
#define TRAINER_GRUNT_DESALINATION_6       435  // Desalination Plant (was TRAINER_CLARISSA)
#define TRAINER_GRUNT_DESALINATION_7       436  // Desalination Plant (was TRAINER_ANGELICA)
#define TRAINER_HARU_CHAMPION_2             437 // G6 League rematch (was TRAINER_MADELINE_2)
#define TRAINER_SHANTI                      438 // Mt. Batok UpperFace (G19) (was TRAINER_MADELINE_3)
#define TRAINER_FARIDAH                     439 // Mt. Batok UpperFace (G19) (was TRAINER_MADELINE_4)
#define TRAINER_MERU_SUMMIT                 440 // Mt. Batok Summit (G19) (was TRAINER_MADELINE_5)
#define TRAINER_GRUNT_DESALINATION_8       441  // Desalination Plant (was TRAINER_BEVERLY)
#define TRAINER_GRUNT_DESALINATION_9       442  // Desalination Plant (was TRAINER_IMANI)
#define TRAINER_MATT_DESALINATION          443  // Desalination Plant (was TRAINER_KYLA)
#define TRAINER_COURTNEY_DESALINATION      444  // Desalination Plant (was TRAINER_DENISE)
#define TRAINER_RAJU                        445  // Senoko Power Plant (was TRAINER_BETH)
#define TRAINER_MERVYN                      446  // Senoko Power Plant (was TRAINER_TARA)
#define TRAINER_BALA                        447  // Senoko Power Plant (was TRAINER_MISSY)
#define TRAINER_ZACK                        448  // Senoko Power Plant (was TRAINER_ALICE)
#define TRAINER_JENNY_1                     449
#define TRAINER_ALOYSIUS                    450  // Senoko Power Plant (was TRAINER_GRACE)
#define TRAINER_SABRI                       451  // Senoko Power Plant (was TRAINER_TANYA)
#define TRAINER_GOH                         452  // Senoko Power Plant (was TRAINER_SHARON)
#define TRAINER_MURALI                      453  // Senoko Power Plant (was TRAINER_NIKKI)
#define TRAINER_HAKIM                       454  // Senoko Power Plant (was TRAINER_BRENDA)
#define TRAINER_CUTHBERT                    455  // Senoko Power Plant (was TRAINER_KATIE)
#define TRAINER_PRAKASH                     456  // Power Plant (was TRAINER_SUSIE)
#define TRAINER_JOHARI                      457  // Power Plant (was TRAINER_KARA)
#define TRAINER_DEX                         458  // Power Plant (was TRAINER_DANA)
#define TRAINER_OSMAN                       459  // Power Plant (was TRAINER_SIENNA)
#define TRAINER_LIM                         460  // Power Plant (was TRAINER_DEBRA)
#define TRAINER_PERCY                       461  // Power Plant (was TRAINER_LINDA)
#define TRAINER_CHUA                        462  // Power Plant (was TRAINER_KAYLEE)
#define TRAINER_JAX                         463  // Power Plant (was TRAINER_LAUREL)
#define TRAINER_NADIR                       464  // Power Plant (was TRAINER_CARLEE)
#define TRAINER_ROSLI_KANTU                         465  // Kantu Falls (was TRAINER_JENNY_2)
#define TRAINER_DARREN_KANTU                        466  // Kantu Falls (was TRAINER_JENNY_3)
#define TRAINER_AISHAH_KANTU                        467  // Kantu Falls (was TRAINER_JENNY_4)
#define TRAINER_JUN_WEI_KANTU                       468  // Kantu Falls (was TRAINER_JENNY_5)
#define TRAINER_TAN                         469  // Power Plant (was TRAINER_HEIDI)
#define TRAINER_GRUNT_POWER_PLANT_1         470  // Power Plant (was TRAINER_BECKY)
#define TRAINER_GRUNTS_POWER_PLANT          471  // Power Plant (was TRAINER_CAROL)
#define TRAINER_GRUNT_POWER_PLANT_2         472  // Power Plant (was TRAINER_NANCY)
#define TRAINER_GRUNT_POWER_PLANT_3         473  // Power Plant (was TRAINER_MARTHA)
#define TRAINER_DIANA_1                     474
#define TRAINER_GRUNT_POWER_PLANT_4         475  // Power Plant (was TRAINER_CEDRIC)
#define TRAINER_GRUNT_POWER_PLANT_5         476  // Power Plant (was TRAINER_IRENE)
#define TRAINER_FAIZAL_ROUTE304                     477  // Route 304 (was TRAINER_DIANA_2)
#define TRAINER_RYAN_ROUTE304                       478  // Route 304 (was TRAINER_DIANA_3)
#define TRAINER_BALA_ROUTE304                       479  // Route 304 (was TRAINER_DIANA_4)
#define TRAINER_ASHWIN_ROUTE304                     480  // Route 304 (was TRAINER_DIANA_5)
#define TRAINER_AMY_AND_LIV_1               481
#define TRAINER_WAYNE_ROUTE308                      482  // Route 308 (was TRAINER_AMY_AND_LIV_2)
#define TRAINER_GRUNT_POWER_PLANT_6         483  // Power Plant (was TRAINER_GINA_AND_MIA_1)
#define TRAINER_GRUNT_POWER_PLANT_7         484  // Power Plant (was TRAINER_MIU_AND_YUKI)
#define TRAINER_GRUNT_POWER_PLANT_8         485  // Power Plant (was TRAINER_AMY_AND_LIV_3)
#define TRAINER_GRUNT_POWER_PLANT_9         486  // Power Plant (was TRAINER_GINA_AND_MIA_2)
#define TRAINER_AMIRAH_ROUTE308                     487  // Route 308 (was TRAINER_AMY_AND_LIV_4)
#define TRAINER_BOON_KIAT_ROUTE308                  488  // Route 308 (was TRAINER_AMY_AND_LIV_5)
#define TRAINER_DINESH_ROUTE308                     489  // Route 308 (was TRAINER_AMY_AND_LIV_6)
#define TRAINER_GRUNT_POWER_PLANT_10        490  // Power Plant (was TRAINER_HUEY)
#define TRAINER_GRUNT_POWER_PLANT_11        491  // Power Plant (was TRAINER_EDMOND)
#define TRAINER_ERNEST_1                    492
#define TRAINER_POWER_PLANT_SHELLY          493  // Power Plant (was TRAINER_DWAYNE)
#define TRAINER_PHILLIP                     494
#define TRAINER_LEONARD                     495
#define TRAINER_KENJI_ROUTE308                      496  // Route 308 (was TRAINER_DUNCAN)
#define TRAINER_XIN_YI_ROUTE304                     497  // Route 304 (was TRAINER_ERNEST_2)
#define TRAINER_MR_LIM_ROUTE304                     498  // Route 304 (was TRAINER_ERNEST_3)
#define TRAINER_AH_BENG_ROUTE308                    499  // Route 308 (was TRAINER_ERNEST_4)
#define TRAINER_SARAH_ROUTE308                      500  // Route 308 (was TRAINER_ERNEST_5)
#define TRAINER_ELI                         501
#define TRAINER_ANNIKA                      502
#define TRAINER_LEADER_CELIO                503  // Sevii: One Island Gym (was TRAINER_JAZMYN)
#define TRAINER_DIRK                        504  // Sevii: One Island Gym (was TRAINER_JONAS)
#define TRAINER_ORRIN                       505  // Sevii: One Island Gym (was TRAINER_KAYLEY)
#define TRAINER_WES                         506  // Sevii: One Island Gym (was TRAINER_AURON)
#define TRAINER_LEADER_LOSTELLE             507  // Sevii: Two Island Gym (was TRAINER_KELVIN)
#define TRAINER_ELIO                        508  // Sevii: Two Island Gym (was TRAINER_MARLEY)
#define TRAINER_MARLA                       509  // Sevii: Two Island Gym (was TRAINER_REYNA)
#define TRAINER_ISOLDE                      510  // Sevii: Two Island Gym (was TRAINER_HUDSON)
#define TRAINER_LEADER_JANINE               511  // Sevii: Three Island Gym (was TRAINER_CONOR)
#define TRAINER_EDWIN_1                     512
#define TRAINER_TILDA                       513  // Sevii: Three Island Gym (was TRAINER_HECTOR)
#define TRAINER_BARNEY                      514  // Sevii: Three Island Gym (was TRAINER_TABITHA_MOSSDEEP) (its party has "Multi Party: Half": drop that line)
#define TRAINER_FARID_ROUTE309                      515  // Route 309 (was TRAINER_EDWIN_2)
#define TRAINER_HUI_WEN_ROUTE309                    516  // Route 309 (was TRAINER_EDWIN_3)
#define TRAINER_YASMIN_ROUTE309                     517  // Route 309 (was TRAINER_EDWIN_4)
#define TRAINER_SENG_HUAT_ROUTE309                  518  // Route 309 (was TRAINER_EDWIN_5)
#define TRAINER_SHONA                       519  // Sevii: Three Island Gym (was TRAINER_WALLY_VR_1)
#define TRAINER_JIRO                        520  // Sevii: Three Island Gym (was TRAINER_BRENDAN_ROUTE_103_MUDKIP)
#define TRAINER_DINO                        521  // Sevii: the road on Three Island (was TRAINER_BRENDAN_ROUTE_110_MUDKIP)
#define TRAINER_DENZ                        522  // Sevii: the road on Three Island (was TRAINER_BRENDAN_ROUTE_119_MUDKIP)
#define TRAINER_LEADER_LORELEI              523  // Sevii: Four Island Gym (was TRAINER_BRENDAN_ROUTE_103_TREECKO)
#define TRAINER_SIGNE                       524  // Sevii: Four Island Gym (was TRAINER_BRENDAN_ROUTE_110_TREECKO)
#define TRAINER_BRAM                        525  // Sevii: Four Island Gym (was TRAINER_BRENDAN_ROUTE_119_TREECKO)
#define TRAINER_MAREN                       526  // Sevii: Four Island Gym (was TRAINER_BRENDAN_ROUTE_103_TORCHIC)
#define TRAINER_STIG                        527  // Sevii: Icefall Cave (was TRAINER_BRENDAN_ROUTE_110_TORCHIC)
#define TRAINER_BARLOW                      528  // Sevii: Icefall Cave (was TRAINER_BRENDAN_ROUTE_119_TORCHIC)
#define TRAINER_LEADER_MORTY                529  // Sevii: Five Island Gym (was TRAINER_MAY_ROUTE_103_MUDKIP)
#define TRAINER_PERPETUA                    530  // Sevii: Five Island Gym (was TRAINER_MAY_ROUTE_110_MUDKIP)
#define TRAINER_EAMON                       531  // Sevii: Five Island Gym (was TRAINER_MAY_ROUTE_119_MUDKIP)
#define TRAINER_NETTLE                      532  // Sevii: Five Island Gym (was TRAINER_MAY_ROUTE_103_TREECKO)
#define TRAINER_VOSS                        533  // Sevii: the cellars under Resort Gorgeous (was TRAINER_MAY_ROUTE_110_TREECKO)
#define TRAINER_LINDT                       534  // Sevii: the cellars under Resort Gorgeous (was TRAINER_MAY_ROUTE_119_TREECKO)
#define TRAINER_GILLIAN                     535  // Sevii: Resort Gorgeous (was TRAINER_MAY_ROUTE_103_TORCHIC)
#define TRAINER_TOBIN                       536  // Sevii: Resort Gorgeous (was TRAINER_MAY_ROUTE_110_TORCHIC)
#define TRAINER_LAWSON                      537  // Sevii: Lost Cave (was TRAINER_MAY_ROUTE_119_TORCHIC)
#define TRAINER_ISAAC_1                     538
#define TRAINER_MAVIS                       539  // Sevii: Lost Cave (was TRAINER_DAVIS)
#define TRAINER_DOYLE                       540  // Sevii: the punks in the Rocket Warehouse (was TRAINER_MITCHELL)
#define TRAINER_MDM_LIM_ROUTE309                    541  // Route 309 (was TRAINER_ISAAC_2)
#define TRAINER_IMRAN_ROUTE309                      542  // Route 309 (was TRAINER_ISAAC_3)
#define TRAINER_BEE_HOON_ROUTE309                   543  // Route 309 (was TRAINER_ISAAC_4)
#define TRAINER_AZLAN_ROUTE309                      544  // Route 309 (was TRAINER_ISAAC_5)
#define TRAINER_LYDIA_1                     545
#define TRAINER_KAZ                         546  // Sevii: the punks in the Rocket Warehouse (was TRAINER_HALLE)
#define TRAINER_MOSS                        547  // Sevii: the punks in the Rocket Warehouse (was TRAINER_GARRISON)
#define TRAINER_ROSNAH_ROUTE309                     548  // Route 309 (was TRAINER_LYDIA_2)
#define TRAINER_SIEW_LAN_ROUTE310                   549  // Route 310 (was TRAINER_LYDIA_3)
#define TRAINER_HASSAN_ROUTE310                     550  // Route 310 (was TRAINER_LYDIA_4)
#define TRAINER_WEI_MING_ROUTE310                   551  // Route 310 (was TRAINER_LYDIA_5)
#define TRAINER_JACKSON_1                   552
#define TRAINER_RUDI                        553  // Sevii: the punks in the Rocket Warehouse (was TRAINER_LORENZO)
#define TRAINER_ZED                         554  // Sevii: the punks in the Rocket Warehouse (was TRAINER_SEBASTIAN)
#define TRAINER_UNCLE_BALA_ROUTE310                 555  // Route 310 (was TRAINER_JACKSON_2)
#define TRAINER_JUNAID_ROUTE310                     556  // Route 310 (was TRAINER_JACKSON_3)
#define TRAINER_MEI_FONG_ROUTE310                   557  // Route 310 (was TRAINER_JACKSON_4)
#define TRAINER_VINCENT_ROUTE310                    558  // Route 310 (was TRAINER_JACKSON_5)
#define TRAINER_CATHERINE_1                 559
#define TRAINER_BERTRAM                     560  // Sevii: Ember Vents (was TRAINER_JENNA)
#define TRAINER_SORA                        561  // Sevii: Ember Vents (was TRAINER_SOPHIA)
#define TRAINER_GRACE_ROUTE310                      562  // Route 310 (was TRAINER_CATHERINE_2)
#define TRAINER_ISKANDAR_ROUTE305                   563  // Route 305 (was TRAINER_CATHERINE_3)
#define TRAINER_ROHAN_ROUTE305                      564  // Route 305 (was TRAINER_CATHERINE_4)
#define TRAINER_DUNSTAN                     565  // Sevii: Ember Vents (was TRAINER_CATHERINE_5)
#define TRAINER_JORY                        566  // Route 407 (was TRAINER_JULIO)
#define TRAINER_MORWENNA                    567  // Sevii: the sea between Six and Seven Island, in the lagoon (was TRAINER_GRUNT_SEAFLOOR_CAVERN_5)
#define TRAINER_BRAN                        568  // Sevii: the sea between Four and Five Island, in the lagoon (was TRAINER_GRUNT_UNUSED)
#define TRAINER_NERISSA                     569  // Sevii: the sea between Two and Three Island, in the lagoon (was TRAINER_GRUNT_MT_PYRE_4)
#define TRAINER_MIREL                       570  // Sevii: the laboratory under the strait (was TRAINER_GRUNT_JAGGED_PASS)
#define TRAINER_KAMALA                      571
#define TRAINER_BRENDEN                     572
#define TRAINER_LILITH                      573
#define TRAINER_CRISTIAN                    574
#define TRAINER_SYLVIA                      575
#define TRAINER_ELKE                        576  // Route 407 (was TRAINER_LEONARDO)
#define TRAINER_OSRIC                       577  // Route 407 (was TRAINER_ATHENA)
#define TRAINER_CASIMIR                     578  // Route 407 (was TRAINER_HARRISON)
#define TRAINER_TOVE                        579  // Sevii: the laboratory under the strait (was TRAINER_GRUNT_MT_CHIMNEY_2)
#define TRAINER_ARKEN                       580  // Sevii: the laboratory under the strait (was TRAINER_CLARENCE)
#define TRAINER_RADEK                       581  // Route 407 (was TRAINER_TERRY)
#define TRAINER_NATE                        582
#define TRAINER_KATHLEEN                    583
#define TRAINER_CLIFFORD                    584
#define TRAINER_NICHOLAS                    585
#define TRAINER_LAB_FABA                    586  // Sevii: the laboratory under the strait (was TRAINER_GRUNT_SPACE_CENTER_3)
#define TRAINER_TYCOON_LEE                  587  // Sevii: Resort Gorgeous, his last battle (was TRAINER_GRUNT_SPACE_CENTER_4)
#define TRAINER_QUIST                       588  // Sevii: Navel Rock, the top (was TRAINER_GRUNT_SPACE_CENTER_5)
#define TRAINER_PELL                        589  // Sevii: Navel Rock, the top (was TRAINER_GRUNT_SPACE_CENTER_6)
#define TRAINER_VARGA                       590  // Sevii: Navel Rock (was TRAINER_GRUNT_SPACE_CENTER_7)
#define TRAINER_MACEY                       591
#define TRAINER_PAK_GUARD_BRIDGE            592  // Orchid: Tycoon Pak, part two. The little bridge (was TRAINER_BRENDAN_RUSTBORO_TREECKO)
#define TRAINER_PAK_GUARD_STEPS             593  // Orchid: Tycoon Pak, part two. The villa's steps (was TRAINER_BRENDAN_RUSTBORO_MUDKIP)
#define TRAINER_PAK_GUARD_GARDEN            594  // Orchid: Tycoon Pak, part two. The gravel garden (was TRAINER_PAXTON)
#define TRAINER_PAK_GUARD_POOL              595  // Orchid: Tycoon Pak, part two. The poolside (was TRAINER_ISABELLA)
#define TRAINER_PAK_GUARD_HALL_1            596  // Orchid: Tycoon Pak, part two. The hall, with the next one (was TRAINER_GRUNT_WEATHER_INST_5)
#define TRAINER_PAK_GUARD_HALL_2            597  // Orchid: Tycoon Pak, part two. The hall (was TRAINER_TABITHA_MT_CHIMNEY)
#define TRAINER_PAK_GUARD_LOUNGE            598  // Orchid: Tycoon Pak, part two. The lounge, under a dust sheet (was TRAINER_JONATHAN)
#define TRAINER_PAK_GUARD_BEDROOM           599  // Orchid: Tycoon Pak, part two. The bedroom (was TRAINER_BRENDAN_RUSTBORO_TORCHIC)
#define TRAINER_PAK_LAST                    600  // Orchid: Tycoon Pak, part two. Pak himself, the last battle of the story (was TRAINER_MAY_RUSTBORO_MUDKIP)
#define TRAINER_WYN                         601  // Sevii: Nine Island Gym (was TRAINER_MAXIE_MAGMA_HIDEOUT)
#define TRAINER_GARRICK                     602  // Sevii: Nine Island Gym (was TRAINER_MAXIE_MT_CHIMNEY)
#define TRAINER_ROHANI                      603
#define TRAINER_HALEY_1                     604
#define TRAINER_DEVI                        605
#define TRAINER_LEADER_LANCE                606  // Sevii: Nine Island Gym (was TRAINER_VIVI)
#define TRAINER_GRUNT_KANTU_PEAK_1          607  // Kantu Peak, by the cave (was TRAINER_HALEY_2)
#define TRAINER_GRUNT_KANTU_PEAK_2          608  // Kantu Peak, by the cave (was TRAINER_HALEY_3)
#define TRAINER_GRUNT_KANTU_CAVE_1          609 // Orchid: Kantu Cave, W5 (was TRAINER_HALEY_4)
#define TRAINER_GRUNT_KANTU_CAVE_2          610 // Orchid: Kantu Cave, W5 (was TRAINER_HALEY_5)
#define TRAINER_GEOK_LAN                    611
#define TRAINER_FARAH                       612
#define TRAINER_ANDREA                      613
#define TRAINER_CRISSY                      614
#define TRAINER_THALASSA                    615  // Sevii: the sea between Six and Seven Island (was TRAINER_RICK)
#define TRAINER_CADOC                       616  // Sevii: the sea between Six and Seven Island (was TRAINER_LYLE)
#define TRAINER_MIRELA                      617  // Sevii: the sea between Two and Three Island (was TRAINER_JOSE)
#define TRAINER_KIP                         618  // Sevii: the sea between One and Two Island (was TRAINER_DOUG)
#define TRAINER_POSY                        619  // Sevii: the sea between One and Two Island (was TRAINER_GREG)
#define TRAINER_OSWIN                       620  // Sevii: the Green Path (was TRAINER_KENT)
#define TRAINER_JAMES_1                     621
#define TRAINER_GRUNT_KANTU_CAVE_3          622 // Orchid: Kantu Cave, W5 (was TRAINER_JAMES_2)
#define TRAINER_GRUNT_KANTU_CAVE_4          623 // Orchid: Kantu Cave, W5 (was TRAINER_JAMES_3)
#define TRAINER_COURTNEY_KANTU             624 // Orchid: Courtney in Kantu Cave's Spring, W6 (was TRAINER_JAMES_4)
#define TRAINER_GRUNT_MARLIN_1             625 // Orchid: Unit 2, by the bay, W7 (was TRAINER_JAMES_5)
#define TRAINER_NERYS                       626  // Sevii: Outcast Island (was TRAINER_BRICE)
#define TRAINER_TRENT_1                     627
#define TRAINER_CASPIAN                     628  // Sevii: Outcast Island (was TRAINER_LENNY)
#define TRAINER_SELWYN                      629  // Sevii: Outcast Island (was TRAINER_LUCAS_1)
#define TRAINER_CORIN                       630  // Sevii: Pattern Bush (was TRAINER_ALAN)
#define TRAINER_DEWEY                       631  // Sevii: Pattern Bush (was TRAINER_CLARK)
#define TRAINER_OSBERT                      632  // Sevii: Pattern Bush (was TRAINER_ERIC)
#define TRAINER_TANSY                       633  // Sevii: Pattern Bush (was TRAINER_LUCAS_2)
#define TRAINER_WILF                        634  // Sevii: Pattern Bush (was TRAINER_MIKE_1)
#define TRAINER_MERLE                       635  // Sevii: Pattern Bush (was TRAINER_MIKE_2)
#define TRAINER_GRUNT_MARLIN_2             636 // Orchid: Unit 2, the dispatch office, W7 (was TRAINER_TRENT_2)
#define TRAINER_GRUNT_MARLIN_3             637 // Orchid: Unit 4, by the belts, W7 (was TRAINER_TRENT_3)
#define TRAINER_GRUNT_MARLIN_4             638 // Orchid: Unit 4, the sorting floor, W7 (was TRAINER_TRENT_4)
#define TRAINER_GRUNT_MARLIN_5             639 // Orchid: Unit 3, in the dark, W7 (was TRAINER_TRENT_5)
#define TRAINER_UNA_AND_KIT                 640  // Sevii: Six Island Gym (was TRAINER_DEZ_AND_LUKE)
#define TRAINER_LEA_AND_JED                 641
#define TRAINER_KIRA_AND_DAN_1              642
#define TRAINER_GRUNT_MARLIN_6             643 // Orchid: Unit 3, the mezzanine, W7 (was TRAINER_KIRA_AND_DAN_2)
#define TRAINER_GRUNT_MARLIN_7             644 // Orchid: Unit 1, by the crane, W7 (was TRAINER_KIRA_AND_DAN_3)
#define TRAINER_GRUNT_MARLIN_8             645 // Orchid: Unit 1, the loading dock, W7 (was TRAINER_KIRA_AND_DAN_4)
#define TRAINER_MARLIN_FOREMAN             646 // Orchid: Unit 1, the office: the last Trainer in the warehouses, W7 (was TRAINER_KIRA_AND_DAN_5)
#define TRAINER_THADDEUS                    647  // Sevii: Six Island Gym (was TRAINER_JOHANNA)
#define TRAINER_JUN_HAO                     648
#define TRAINER_VIVIAN                      649
#define TRAINER_DANIELLE                    650
#define TRAINER_CICELY                      651  // Sevii: Six Island Gym (was TRAINER_HIDEO)
#define TRAINER_HOLLIS                      652  // Sevii: Six Island Gym (was TRAINER_KEIGO)
#define TRAINER_LEADER_LUCY                 653  // Sevii: Six Island Gym (was TRAINER_RILEY)
#define TRAINER_FLINT                       654
#define TRAINER_ASHLEY                      655
#define TRAINER_WHITLOCK                    656  // Sevii: Sevault Canyon (was TRAINER_WALLY_MAUVILLE)
#define TRAINER_WALLY_VR_2                  657
#define TRAINER_WALLY_VR_3                  658
#define TRAINER_WALLY_VR_4                  659
#define TRAINER_WALLY_VR_5                  660
#define TRAINER_BASTIAN                     661  // Sevii: Sevault Canyon (was TRAINER_BRENDAN_LILYCOVE_MUDKIP)
#define TRAINER_DIGBY                       662  // Sevii: Seven Island Gym (was TRAINER_BRENDAN_LILYCOVE_TREECKO)
#define TRAINER_OSSIAN                      663  // Sevii: Seven Island Gym (was TRAINER_BRENDAN_LILYCOVE_TORCHIC)
#define TRAINER_BRANNOC                     664  // Sevii: Seven Island Gym (was TRAINER_MAY_LILYCOVE_MUDKIP)
#define TRAINER_LEADER_CRAG                 665  // Sevii: Seven Island Gym (was TRAINER_MAY_LILYCOVE_TREECKO)
#define TRAINER_PAK_STORY_DESMOND           666  // Orchid: Tycoon Pak, part one. Juran City (was TRAINER_MAY_LILYCOVE_TORCHIC)
#define TRAINER_PAK_STORY_PRISCILLA         667  // Orchid: Tycoon Pak, part one. Tosa Port (was TRAINER_JONAH)
#define TRAINER_PAK_STORY_LIM               668  // Orchid: Tycoon Pak, part one. Changu City (was TRAINER_HENRY)
#define TRAINER_PAK_STORY_SOREN             669  // Orchid: Tycoon Pak, part one. Changu Airport, the cargo hall (was TRAINER_ROGER)
#define TRAINER_TYCOON_CHOI_TIKSI           670
#define TRAINER_TORRENT_COVE_3              671
#define TRAINER_KOJI_1                      672
#define TRAINER_TORRENT_COVE_2              673
#define TRAINER_TORRENT_COVE_1              674
#define TRAINER_AMBROSE                     675
#define TRAINER_TULLY                       676
#define TRAINER_CORWIN                      677
#define TRAINER_GUARDIAN_DRAKE_AGAIN        678
#define TRAINER_GUARDIAN_FRIGO_AGAIN        679
#define TRAINER_GUARDIAN_REGOLIS_AGAIN      680
#define TRAINER_JOHN_AND_JAY_1              681
#define TRAINER_GRUNT_MATT_SHIP_1          682 // Orchid: Matt's ship, the pump room, by the board, W7 (was TRAINER_JOHN_AND_JAY_2)
#define TRAINER_GRUNT_MATT_SHIP_2          683 // Orchid: Matt's ship, the pump room, by the racking, W7 (was TRAINER_JOHN_AND_JAY_3)
#define TRAINER_GRUNT_MATT_SHIP_3          684 // Orchid: Matt's ship, the engine room, W7 (was TRAINER_JOHN_AND_JAY_4)
#define TRAINER_GRUNT_MATT_SHIP_4          685 // Orchid: Matt's ship, the passage, W7 (was TRAINER_JOHN_AND_JAY_5)
#define TRAINER_GUARDIAN_FERRUM_AGAIN       686
#define TRAINER_LILA_AND_ROY_1              687
#define TRAINER_GRUNT_MATT_SHIP_5          688 // Orchid: Matt's ship, the passage, by the cabins, W7 (was TRAINER_LILA_AND_ROY_2)
#define TRAINER_GRUNT_MATT_SHIP_6          689 // Orchid: Matt's ship, the canteen, W7 (was TRAINER_LILA_AND_ROY_3)
#define TRAINER_GRUNT_MATT_SHIP_7          690 // Orchid: Matt's ship, the canteen, W7 (was TRAINER_LILA_AND_ROY_4)
#define TRAINER_MATT_SHIP_FIRST_MATE       691 // Orchid: Matt's ship, the bridge: the first mate, the last Trainer before Matt, W7 (was TRAINER_LILA_AND_ROY_5)
#define TRAINER_GUARDIAN_GAVANI_AGAIN       692
#define TRAINER_ODDNY                       693
#define TRAINER_YRSA                        694
#define TRAINER_MEENA                       695
#define TRAINER_HALVAR                      696
#define TRAINER_GORM                        697
#define TRAINER_SIGRUN                      698
#define TRAINER_HROAR                       699
#define TRAINER_EMBLA                       700
#define TRAINER_IDUNN                       701
#define TRAINER_MATT_TEMPLE                 702
#define TRAINER_BRINE                       703
#define TRAINER_TORRENT_DRAKE_10            704
#define TRAINER_TORRENT_DRAKE_9             705
#define TRAINER_TORRENT_DRAKE_8             706
#define TRAINER_TORRENT_DRAKE_7             707
#define TRAINER_TORRENT_DRAKE_6             708
#define TRAINER_TORRENT_DRAKE_5             709
#define TRAINER_TORRENT_DRAKE_4             710
#define TRAINER_TORRENT_DRAKE_3             711
#define TRAINER_INGVAR                      712
#define TRAINER_ROLF                        713
#define TRAINER_SIV                         714
#define TRAINER_VIDAR                       715
#define TRAINER_CHANGU_TOWER_MATT        716  // Changu Airport control room (was TRAINER_GRUNT_MAGMA_HIDEOUT_1)
#define TRAINER_CHANGU_CARGO_GRUNT         717  // Changu Airport cargo terminal (was TRAINER_GRUNT_MAGMA_HIDEOUT_2)
#define TRAINER_CHANGU_BASE_GRUNT          718  // Changu Airport hidden base (was TRAINER_GRUNT_MAGMA_HIDEOUT_3)
#define TRAINER_GERD                        719
#define TRAINER_LINNEA                      720
#define TRAINER_FRIDA                       721
#define TRAINER_ARVID                       722
#define TRAINER_JORUN                       723
#define TRAINER_ASTRID                      724
#define TRAINER_STEN                        725
#define TRAINER_BRITTA                      726
#define TRAINER_NILS                        727
#define TRAINER_JOREN                       728
#define TRAINER_ELKA                        729
#define TRAINER_THORA                       730
#define TRAINER_EBBE                        731
#define TRAINER_SUNNIVA                     732
#define TRAINER_SOLVEIG                     733
#define TRAINER_HAKON                       734
#define TRAINER_ASLAUG                      735
#define TRAINER_YLVA                        736
#define TRAINER_ANDRES_1                    737
#define TRAINER_SVERRE                      738
#define TRAINER_RAGNA                       739
#define TRAINER_CORY_1                      740
#define TRAINER_KARSTEN                     741
#define TRAINER_SINDRE                      742
#define TRAINER_LIV                         743
#define TRAINER_ODD                         744
#define TRAINER_IVOR                        745
#define TRAINER_MAGDA                       746
#define TRAINER_ESKIL                       747
#define TRAINER_RUNA                        748
#define TRAINER_HEDDA                       749
#define TRAINER_VADIM                       750
#define TRAINER_BODIL                       751
#define TRAINER_ISIDOR                      752
#define TRAINER_TORSTEN                     753
#define TRAINER_DOV                         754
#define TRAINER_PETRA                       755
#define TRAINER_BARNABAS                    756
#define TRAINER_LENKA                       757  // Tiksi phase 5 (was TRAINER_AISHA)
#define TRAINER_ODRAN                       758  // Tiksi phase 5 (was TRAINER_MAKAYLA)
#define TRAINER_SORIN                       759  // Tiksi phase 5 (was TRAINER_FABIAN)
#define TRAINER_VESNA                       760  // Tiksi phase 5 (was TRAINER_DAYTON)
#define TRAINER_GORRAN                      761  // Tiksi phase 5 (was TRAINER_RACHEL)
#define TRAINER_YORICK                      762  // Tiksi phase 5 (was TRAINER_LEONEL)
#define TRAINER_ANTON                       763  // Tiksi phase 5 (was TRAINER_CALLIE)
#define TRAINER_MORWEN                      764  // Tiksi phase 5 (was TRAINER_CALE)
#define TRAINER_TORRENT_DRAKE_1             765  // Tiksi phase 5 (was TRAINER_MYLES)
#define TRAINER_TORRENT_DRAKE_2             766  // Tiksi phase 5 (was TRAINER_PAT)
#define TRAINER_CRISTIN_1                   767
#define TRAINER_ILSE                        768  // Tiksi phase 5 (was TRAINER_MAY_RUSTBORO_TREECKO)
#define TRAINER_HALVARD                     769  // Tiksi phase 5 (was TRAINER_MAY_RUSTBORO_TORCHIC)
#define TRAINER_LEADER_HANA_2               770 // G6 rematch (was TRAINER_ROXANNE_2)
#define TRAINER_ROXANNE_3                   771
#define TRAINER_ROXANNE_4                   772
#define TRAINER_ROXANNE_5                   773
#define TRAINER_LEADER_MERU_2               774 // G6 rematch (was TRAINER_BRAWLY_2)
#define TRAINER_BRAWLY_3                    775
#define TRAINER_BRAWLY_4                    776
#define TRAINER_BRAWLY_5                    777
#define TRAINER_LEADER_MO_2                 778 // G6 rematch (was TRAINER_WATTSON_2)
#define TRAINER_WATTSON_3                   779
#define TRAINER_WATTSON_4                   780
#define TRAINER_WATTSON_5                   781
#define TRAINER_LEADER_MARIA_2              782 // G6 rematch (was TRAINER_FLANNERY_2)
#define TRAINER_FLANNERY_3                  783
#define TRAINER_FLANNERY_4                  784
#define TRAINER_FLANNERY_5                  785
#define TRAINER_LEADER_LARRY_2              786 // G6 rematch (was TRAINER_NORMAN_2)
#define TRAINER_NORMAN_3                    787
#define TRAINER_NORMAN_4                    788
#define TRAINER_NORMAN_5                    789
#define TRAINER_LEADER_MARINA_2             790 // G6 rematch (was TRAINER_WINONA_2)
#define TRAINER_WINONA_3                    791
#define TRAINER_WINONA_4                    792
#define TRAINER_WINONA_5                    793
#define TRAINER_LEADER_TORK_2               794 // G6 rematch (was TRAINER_TATE_AND_LIZA_2)
#define TRAINER_TATE_AND_LIZA_3             795
#define TRAINER_TATE_AND_LIZA_4             796
#define TRAINER_TATE_AND_LIZA_5             797
#define TRAINER_LEADER_FREA_2               798 // G6 rematch (was TRAINER_JUAN_2)
#define TRAINER_JUAN_3                      799
#define TRAINER_JUAN_4                      800
#define TRAINER_JUAN_5                      801
#define TRAINER_ANGELO                      802
#define TRAINER_DARIUS                      803
#define TRAINER_GRIGOR                      804  // Tiksi phase 5 (was TRAINER_STEVEN)
#define TRAINER_ANABEL                      805
#define TRAINER_TUCKER                      806
#define TRAINER_SPENSER                     807
#define TRAINER_GRETA                       808
#define TRAINER_NOLAND                      809
#define TRAINER_LINDEN                      810 // Orchid: was TRAINER_LUCY, then Cassia. The Battle Garden's Head Gardener; Lucy is Six Island's Leader
#define TRAINER_BRANDON                     811
#define TRAINER_MATT_SHIP                  812 // Orchid: Matt's ship, the bridge: Matt, the last Tosa battle with him (water_plant.md), W7 (was TRAINER_ANDRES_2)
#define TRAINER_GRUNT_MATT_SHIP_8          813 // Orchid: Matt's ship, the deck, on watch by the ship's ladder, W7 (was TRAINER_ANDRES_3)
#define TRAINER_GRUNT_MATT_SHIP_9          814 // Orchid: Matt's ship, the deck, up on the containers, W7 (was TRAINER_ANDRES_4)
#define TRAINER_MARIAM_ROUTE305                     815  // Route 305 (was TRAINER_ANDRES_5)
#define TRAINER_BRYAN_ROUTE305                      816  // Route 305 (was TRAINER_CORY_2)
#define TRAINER_DEEPA_ROUTE305                      817  // Route 305 (was TRAINER_CORY_3)
#define TRAINER_JEREMY_ROUTE305                     818  // Route 305 (was TRAINER_CORY_4)
#define TRAINER_OLD_TEO_ROUTE305                    819  // Route 305 (was TRAINER_CORY_5)
#define TRAINER_FARAH_ROUTE305                      820  // Route 305 (was TRAINER_PABLO_2)
#define TRAINER_KELVIN_ROUTE305                     821  // Route 305 (was TRAINER_PABLO_3)
#define TRAINER_SHU_MIN_ROUTE305                    822  // Route 305 (was TRAINER_PABLO_4)
#define TRAINER_JOANNE_ROUTE306                     823  // Route 306 (was TRAINER_PABLO_5)
#define TRAINER_ADRIAN_ROUTE306                     824  // Route 306 (was TRAINER_KOJI_2)
#define TRAINER_ZARA_ROUTE306                       825  // Route 306 (was TRAINER_KOJI_3)
#define TRAINER_KUMAR_DAMP_PATH                     826  // DampPath (was TRAINER_KOJI_4)
#define TRAINER_JAMAL_DAMP_PATH                     827  // DampPath (was TRAINER_KOJI_5)
#define TRAINER_DESMOND_DAMP_PATH                   828  // DampPath (was TRAINER_CRISTIN_2)
#define TRAINER_BIG_TAN_DAMP_PATH                   829  // DampPath (was TRAINER_CRISTIN_3)
#define TRAINER_MARCUS_DAMP_PATH                    830  // DampPath (was TRAINER_CRISTIN_4)
#define TRAINER_RICKY_DAMP_PATH                     831  // DampPath (was TRAINER_CRISTIN_5)
#define TRAINER_HAFIZ_DAMP_PATH                     832  // DampPath (was TRAINER_FERNANDO_2)
#define TRAINER_ZUL_DAMP_PATH                       833  // DampPath (was TRAINER_FERNANDO_3)
#define TRAINER_BENEDICT_BATOK_TUNNEL               834  // Mt. Batok, the tunnel (was TRAINER_FERNANDO_4)
#define TRAINER_LAILA_BATOK_TUNNEL                  835  // Mt. Batok, the tunnel (was TRAINER_FERNANDO_5)
#define TRAINER_HAZIQ_ROUTE302                      836  // Route 302 (was TRAINER_SAWYER_2)
#define TRAINER_ZHI_HAO_ROUTE302                    837  // Route 302 (was TRAINER_SAWYER_3)
#define TRAINER_NADIA_ROUTE302                      838  // Route 302 (was TRAINER_SAWYER_4)
#define TRAINER_RAFAEL_ROUTE311_WEST                839  // Route 311_West (was TRAINER_SAWYER_5)
#define TRAINER_PEI_SHAN_ROUTE311_EAST              840  // Route 311_East (was TRAINER_GABRIELLE_2)
#define TRAINER_BENG_HUAT_ROUTE312                  841  // Route 312 (was TRAINER_GABRIELLE_3)
#define TRAINER_ISAAC_ROUTE312                      842  // Route 312 (was TRAINER_GABRIELLE_4)
#define TRAINER_DR_WEE_ROUTE313                     843  // Route 313 (was TRAINER_GABRIELLE_5)
#define TRAINER_NADIA_ROUTE313                      844  // Route 313 (was TRAINER_THALIA_2)
#define TRAINER_HOCK_LAM_ROUTE314                   845  // Route 314 (was TRAINER_THALIA_3)
#define TRAINER_XIN_YI_ROUTE314                     846  // Route 314 (was TRAINER_THALIA_4)
#define TRAINER_THALIA_5                    847 // FREE
#define TRAINER_VICTORY_ACE_WEI             848
#define TRAINER_VICTORY_ACE_PRIYA           849
#define TRAINER_VICTORY_ACE_IDRIS           850
#define TRAINER_TORVALD                     851  // Tiksi phase 5 (was TRAINER_RED)
#define TRAINER_AMBRUS                      852  // Tiksi phase 5 (was TRAINER_LEAF)
#define TRAINER_ODA                         853  // Tiksi phase 5 (was TRAINER_BRENDAN_PLACEHOLDER)
#define TRAINER_VARG                        854  // Tiksi phase 5 (was TRAINER_MAY_PLACEHOLDER)
#define TRAINER_HARU_GATEWAY                855
#define TRAINER_COLD_STORAGE_GRUNT_1        856
#define TRAINER_COLD_STORAGE_GRUNT_2        857
#define TRAINER_COLD_STORAGE_GRUNT_3        858
#define TRAINER_COLD_STORAGE_GRUNT_4        859
#define TRAINER_COLD_STORAGE_ADMIN          860
#define TRAINER_COLD_STORAGE_LEADER         861

// Orchid: vanilla slots 2-8 were reused for South Tosa Reserve trainers. These aliases keep
// the unused Hoenn maps that still reference the old names building.
#define TRAINER_GRUNT_AQUA_HIDEOUT_1          TRAINER_AH_HUAT
#define TRAINER_GRUNT_AQUA_HIDEOUT_2          TRAINER_DARREN
#define TRAINER_GRUNT_AQUA_HIDEOUT_3          TRAINER_MEI_LING
#define TRAINER_GRUNT_AQUA_HIDEOUT_4          TRAINER_RIZAL
#define TRAINER_GRUNT_SEAFLOOR_CAVERN_1       TRAINER_JUN_JIE
#define TRAINER_GRUNT_SEAFLOOR_CAVERN_2       TRAINER_PRIYA
#define TRAINER_GRUNT_SEAFLOOR_CAVERN_3       TRAINER_RAVI

// Orchid: the vanilla gym-leader slots were reused for the Tosa Gym Leaders (placeholder teams).
#define TRAINER_ROXANNE_1                     TRAINER_LEADER_HANA
#define TRAINER_WINONA_1                      TRAINER_LEADER_MARINA
#define TRAINER_NORMAN_1                      TRAINER_LEADER_LARRY
#define TRAINER_BRAWLY_1                      TRAINER_LEADER_MERU
#define TRAINER_TATE_AND_LIZA_1               TRAINER_LEADER_TORK
#define TRAINER_JUAN_1                        TRAINER_LEADER_FREA
#define TRAINER_FLANNERY_1                    TRAINER_LEADER_MARIA
#define TRAINER_WATTSON_1                     TRAINER_LEADER_MO

// Orchid: vanilla slots 320, 321 and 571 (Rustboro Gym) were reused for the Timah City Gym trainers.
#define TRAINER_JOSH                          TRAINER_SURIA
#define TRAINER_TOMMY                         TRAINER_WEI_MING
#define TRAINER_MARC                          TRAINER_KAMALA

// Orchid: vanilla slots 179, 425 and 426 (Dewford Gym) were reused for the Faber Town Gym's three fighters.
#define TRAINER_TAKAO                         TRAINER_AH_SENG
#define TRAINER_JOCELYN                       TRAINER_NURUL
#define TRAINER_LAURA                         TRAINER_KITTISAK

// Orchid: vanilla slots 201, 203, 205 and 648 (Lavaridge Gym) were reused for the Moongrove City Gym trainers.
#define TRAINER_COLE                          TRAINER_AZIZ
#define TRAINER_AXLE                          TRAINER_BOON_KENG
#define TRAINER_KEEGAN                        TRAINER_DAMINI
#define TRAINER_GERALD                        TRAINER_JUN_HAO

// Orchid Night Safari: vanilla slots 151-154, 156-157 were reused for the Team Torrent bust.
#define TRAINER_LUIS                           TRAINER_NIGHT_SAFARI_LOOKOUTS
#define TRAINER_DOMINIK                        TRAINER_NIGHT_SAFARI_GRUNT_1
#define TRAINER_DOUGLAS                        TRAINER_NIGHT_SAFARI_GRUNT_2
#define TRAINER_DARRIN                         TRAINER_NIGHT_SAFARI_GRUNT_3
#define TRAINER_JEROME                         TRAINER_NIGHT_SAFARI_GRUNT_4
#define TRAINER_MATTHEW                        TRAINER_NIGHT_SAFARI_SHELLY

// Orchid: vanilla slots 10-17 were reused for the Inka Seawall trainers.
#define TRAINER_GRUNT_PETALBURG_WOODS         TRAINER_AMIR_AND_NUR
#define TRAINER_MARCEL                        TRAINER_JUN_AND_HUI
#define TRAINER_ALBERTO                       TRAINER_CHLOE
#define TRAINER_ED                            TRAINER_IMRAN
#define TRAINER_GRUNT_SEAFLOOR_CAVERN_4       TRAINER_SITI
#define TRAINER_DECLAN                        TRAINER_HOCK_AND_LAN
#define TRAINER_GRUNT_RUSTURF_TUNNEL          TRAINER_YUKI
#define TRAINER_GRUNT_WEATHER_INST_1          TRAINER_FAIZ

// Orchid: vanilla slots 18-22 were reused for the Tiksi Regi Guardians.
#define TRAINER_GRUNT_WEATHER_INST_2           TRAINER_GUARDIAN_REGOLIS
#define TRAINER_GRUNT_WEATHER_INST_3           TRAINER_GUARDIAN_FRIGO
#define TRAINER_GRUNT_MUSEUM_1                 TRAINER_GUARDIAN_FERRUM
#define TRAINER_GRUNT_MUSEUM_2                 TRAINER_GUARDIAN_GAVANI
#define TRAINER_GRUNT_SPACE_CENTER_1           TRAINER_GUARDIAN_DRAKE

// Wavebreak Voyages: vanilla slots 23-30 were reused for Cynthia (Holon Lake + Battle Cafe rematch)
// and the six Holon Researchers.
#define TRAINER_GRUNT_MT_PYRE_1                TRAINER_CYNTHIA_LAKE
#define TRAINER_GRUNT_MT_PYRE_2                TRAINER_CYNTHIA_CAFE
#define TRAINER_GRUNT_MT_PYRE_3                TRAINER_HOLON_IDO
#define TRAINER_GRUNT_WEATHER_INST_4           TRAINER_HOLON_CHRISTOPHE
#define TRAINER_GRUNT_AQUA_HIDEOUT_5           TRAINER_HOLON_MATEO
#define TRAINER_GRUNT_AQUA_HIDEOUT_6           TRAINER_HOLON_HENRIK
#define TRAINER_FREDRICK                       TRAINER_HOLON_TOBIAS
#define TRAINER_MATT                           TRAINER_HOLON_KENJI

// Wavebreak Voyages polish: vanilla slots reused for the post-game Sevii trainers (dev_scripts/voyages/polish_content).
#define TRAINER_ZANDER                         TRAINER_SEVII_MARIA
#define TRAINER_SHELLY_WEATHER_INSTITUTE       TRAINER_SEVII_FINN
#define TRAINER_SHELLY_SEAFLOOR_CAVERN         TRAINER_SEVII_TOMMY
#define TRAINER_ARCHIE                         TRAINER_SEVII_SHEA
#define TRAINER_LEAH                           TRAINER_SEVII_BRYCE
#define TRAINER_DAISY                          TRAINER_SEVII_CLAIRE
#define TRAINER_FELIX                          TRAINER_SEVII_AMARA
#define TRAINER_VIOLET                         TRAINER_SEVII_NIKKI
#define TRAINER_CHIP                           TRAINER_SEVII_AMIRA
#define TRAINER_FOSTER                         TRAINER_SEVII_TISHA
#define TRAINER_AUSTINA                        TRAINER_SEVII_LOGAN
#define TRAINER_GWEN                           TRAINER_SEVII_BETH
#define TRAINER_SIMON                          TRAINER_SEVII_DYLAN
#define TRAINER_CHARLIE                        TRAINER_SEVII_MILO
#define TRAINER_BRAXTON                        TRAINER_SEVII_CHAZ
#define TRAINER_VINCENT                        TRAINER_SEVII_HAROLD
#define TRAINER_LEROY                          TRAINER_SEVII_RORY
#define TRAINER_EDGAR                          TRAINER_SEVII_LANA
#define TRAINER_ALBERT                         TRAINER_SEVII_ROSE
#define TRAINER_SAMUEL                         TRAINER_SEVII_SAMIR
#define TRAINER_VITO                           TRAINER_SEVII_DENISE
#define TRAINER_OWEN                           TRAINER_SEVII_EARL
#define TRAINER_WARREN                         TRAINER_SEVII_STANLY
#define TRAINER_WENDY                          TRAINER_SEVII_DARYL
#define TRAINER_KEIRA                          TRAINER_SEVII_HECTOR
#define TRAINER_JENNIFER                       TRAINER_SEVII_MIAH
#define TRAINER_HOPE                           TRAINER_SEVII_NICOLAS
#define TRAINER_SHANNON                        TRAINER_SEVII_MADELINE
#define TRAINER_MICHELLE                       TRAINER_SEVII_JACKSON
#define TRAINER_CAROLINE                       TRAINER_SEVII_LEROY
#define TRAINER_JULIE                          TRAINER_SEVII_MICHELLE
#define TRAINER_PATRICIA                       TRAINER_SEVII_BRANDON
#define TRAINER_KINDRA                         TRAINER_SEVII_CLIFFORD

// Wavebreak Voyages: vanilla slot 107 (Hex Maniac Tammy, Route 121) reused for Holon Leader Faba (Research Tower 2F).
#define TRAINER_TAMMY                          TRAINER_HOLON_FABA

// NOTE: Because each Trainer uses a flag to determine when they are defeated, there is only space for 2 additional trainers before trainer flag space overflows
//       (Orchid: reuse a slot marked "// FREE" above instead, see the note at the top of this file)
//       More space can be made by shifting flags around in constants/flags.h or changing how trainer flags are handled
//       MAX_TRAINERS_COUNT can be increased but will take up additional saveblock space

#define TRAINERS_COUNT_EMERALD     862
#define MAX_TRAINERS_COUNT_EMERALD 864

#if IS_FRLG
#define TRAINERS_COUNT                      TRAINERS_COUNT_FRLG
#define MAX_TRAINERS_COUNT                  MAX_TRAINERS_COUNT_FRLG
#else
#define TRAINERS_COUNT                      TRAINERS_COUNT_EMERALD
#define MAX_TRAINERS_COUNT                  MAX_TRAINERS_COUNT_EMERALD
#endif
#define TRAINER_PARTNER(partner)           (MAX_TRAINERS_COUNT + partner)

#endif  // GUARD_CONSTANTS_OPPONENTS_H
