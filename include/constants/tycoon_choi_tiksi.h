#ifndef GUARD_CONSTANTS_TYCOON_CHOI_TIKSI_H
#define GUARD_CONSTANTS_TYCOON_CHOI_TIKSI_H

#include "constants/tycoon_choi.h"

// VAR_CHOI_TIKSI: how far the player has got with Tycoon Choi in Tiksi (docs/orchid/tycoon_choi_part_two.md). It starts once VAR_CHOI_STORY is
// CHOI_STORY_EON and FLAG_TEAM_TORRENT_FINISHED is set
#define CHOI_TIKSI_NONE     0
#define CHOI_TIKSI_COVE     1 // Old Fen has owned up, and the way to the cove is open
#define CHOI_TIKSI_LOG      2 // Choi's beaten and arrested, and the player has Team Torrent's log: the word for Newmoon Island
#define CHOI_TIKSI_AWAKE    3 // Lian's awake, and has told the player the word for Fullmoon Island. That's the end of it

#endif // GUARD_CONSTANTS_TYCOON_CHOI_TIKSI_H
