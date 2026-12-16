#ifndef GUARD_CONSTANTS_JURAN_CASINO_H
#define GUARD_CONSTANTS_JURAN_CASINO_H

// The casino's back rooms in Juran City (docs/orchid/pinestamp_tycoon.md)

// gSaveBlock3Ptr->allotment.casino. These are saved, and only go up
#define JURAN_CASINO_SHUT       0
#define JURAN_CASINO_OPENED     1 // the side door, with the key card
#define JURAN_CASINO_MACHINES   2 // the machine wired to the lock has been found
#define JURAN_CASINO_LEDGER     3 // and the ledger with the number for the stores' door
#define JURAN_CASINO_SHELLY     4 // she's read the plans and gone, with her people
#define JURAN_CASINO_GONE       5 // so has the tycoon, on a plane
#define JURAN_CASINO_REOPENED   6 // from the day after. The casino's honest, and the kitchen buys from Pinestamp

// The rigged machines. Two of them are switched off, and one of the rest is wired to the lock
#define CASINO_MACHINE_COUNT   16
#define CASINO_MACHINE_OFF_1   10
#define CASINO_MACHINE_OFF_2   14
#define CASINO_TELLTALE_SPINS   4 // in any run of this many, every other machine loses at least once

// The local ids of the Pokémon in MAP_JURAN_CASINO_STORES's cages, the first four people in the map
#define CASINO_CAGED_FIRST      1
#define CASINO_CAGED_LAST       4

#endif // GUARD_CONSTANTS_JURAN_CASINO_H
