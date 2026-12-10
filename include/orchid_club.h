#ifndef GUARD_ORCHID_CLUB_H
#define GUARD_ORCHID_CLUB_H

#define ORCHID_CLUB_BATTLES_PER_NIGHT  7
#define ORCHID_CLUB_SILVER_BATTLE      21 // the Headliner plays the last battle of night 3...
#define ORCHID_CLUB_GOLD_BATTLE        49 // ...and of night 7

// Vibe tiers: warm-up (battles 1-2), peak (3-5), last call (6-7). Later nights start higher.
enum OrchidClubTier
{
    ORCHID_CLUB_WARM_UP,
    ORCHID_CLUB_PEAK,
    ORCHID_CLUB_LAST_CALL,
    ORCHID_CLUB_TIER_COUNT_
};

// In-battle lighting per vibe (src/orchid_club_fx.c, palettes from club_backdrop.py)
enum OrchidClubLights
{
    ORCHID_LIGHTS_DEFAULT,
    ORCHID_LIGHTS_ELECTRIC,
    ORCHID_LIGHTS_MISTY,
    ORCHID_LIGHTS_PSYCHIC,
    ORCHID_LIGHTS_GRASSY,
    ORCHID_LIGHTS_TRICK_ROOM,
    ORCHID_LIGHTS_ROOMS,
    ORCHID_LIGHTS_LIGHTS_OUT,
    ORCHID_LIGHTS_COUNT,
};

// Results of OrchidClub_WinBattle (VAR_RESULT)
#define ORCHID_CLUB_NEXT_BATTLE   0
#define ORCHID_CLUB_NIGHT_OVER    1
#define ORCHID_CLUB_GIVE_SYMBOL   2

bool32 OrchidClub_IsActive(void);
bool32 OrchidClub_IsSpeciesAllowed(u32 species);
u32 OrchidClub_GetTier(u32 battle);
u32 OrchidClub_GetVibe(u32 battle);
u32 OrchidClub_GetVibeCount(void);
u32 OrchidClub_GetVibeTier(u32 vibe);
u32 OrchidClub_GetLights(u32 battle);
u16 OrchidClub_GetOpponent(u32 battle);
void OrchidClub_FillOpponentParty(u32 monCount);
bool32 OrchidClub_ApplyVibe(u32 vibe);

// callnatives
void OrchidClub_StartRun(void);
void OrchidClub_PrepareBattle(void);
void OrchidClub_SpinVibe(void);
void OrchidClub_BufferTrack(void);
void OrchidClub_WinBattle(void);
void OrchidClub_GetStreak(void);
void OrchidClub_EndRun(void);

void OrchidClub_DebugSetupBrain(bool32 gold);

#endif // GUARD_ORCHID_CLUB_H
