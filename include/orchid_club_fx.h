#ifndef GUARD_ORCHID_CLUB_FX_H
#define GUARD_ORCHID_CLUB_FX_H

// Battle Club in-battle lighting (src/orchid_club_fx.c)
bool32 OrchidClubFx_UseBackdrop(void);
void OrchidClubFx_LoadPalette(void);
void OrchidClubFx_Init(bool32 club);
void OrchidClubFx_TurnStart(void);
void OrchidClubFx_Update(void);
void OrchidClubFx_Suspend(void);
void OrchidClubFx_RequestFlash(void);
void OrchidClubFx_Cheer(void);

#endif // GUARD_ORCHID_CLUB_FX_H
