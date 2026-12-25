#ifndef GUARD_TAROT_H
#define GUARD_TAROT_H

// Cassia's table at the Juran City casino: battles under Pokémon tarot cards (docs/orchid/battle_garden_and_cassia.md).
// Before each battle Cassia deals three face down over the room and you turn one over; its rule holds, for both sides, until
// the next draw, every three turns. The cards and the dealing are src/tarot.c; what the rules do in battle is src/orchid_battle.c

enum TarotCard
{
    TAROT_FOOL,             // Wonder Room
    TAROT_MAGICIAN,         // Magic Room
    TAROT_HIGH_PRIESTESS,   // Psychic Terrain
    TAROT_EMPRESS,          // Grassy Terrain
    TAROT_EMPEROR,          // a sandstorm
    TAROT_HIEROPHANT,       // Gravity
    TAROT_LOVERS,           // everyone heals a little each turn
    TAROT_CHARIOT,          // sometimes a Pokémon moves first, out of turn
    TAROT_STRENGTH,         // critical hits come more often
    TAROT_HERMIT,           // nobody can switch out
    TAROT_WHEEL,            // the other two cards are turned too, and both hold
    TAROT_DEATH,            // a Perish Song on everyone out
    TAROT_TOWER,            // Trick Room
    TAROT_STAR,             // Misty Terrain
    TAROT_MOON,             // every move can miss
    TAROT_SUN,              // harsh sunlight
    TAROT_JUDGEMENT,        // stat changes wear off at the end of each turn
    TAROT_WORLD,            // Cassia's own: the other two are turned, and both hold
    TAROT_CARD_COUNT,
    TAROT_NONE = 0xFF,
};

#define TAROT_MAX_RULES  2
#define TAROT_DRAW_TURNS 3

// Is a battle now one at Cassia's table?
bool32 Tarot_IsActive(void);
bool32 Tarot_HasRule(enum TarotCard card);
bool32 Tarot_HasRules(void);

// Battle side (src/orchid_battle.c and the battle scripts)
void Tarot_BattleStart(void);       // the deal before the battle carries in; or else one is dealt on the first turn
bool32 Tarot_NeedsFirstDraw(void);
void Tarot_ClearFieldEffects(void); // what the old cards set up, before new ones are turned
void BS_TarotDraw(void);            // callnative: deal over the battle scene and wait for a pick
void BS_TarotNextRule(void);        // callnative + .4byte done: puts the next new rule in, and its message
const u8 *Tarot_GetName(enum TarotCard card);

#endif // GUARD_TAROT_H
