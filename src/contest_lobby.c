// The judge in Battle Resort's contest hall (docs/orchid/battle_resort.md). The summary screen doesn't show contest data, so
// this reads a Pokémon's condition and its moves' categories out instead.
#include "global.h"
#include "contest.h"
#include "contest_lobby.h"
#include "event_data.h"
#include "move.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/characters.h"

#define SHEEN_FULL      255
#define SHEEN_NEARLY    200

static const struct { u8 data; const u8 *name; } sConditions[CONTEST_CATEGORIES_COUNT] =
{
    [CONTEST_CATEGORY_COOL]   = {MON_DATA_COOL,   COMPOUND_STRING("Cool")},
    [CONTEST_CATEGORY_BEAUTY] = {MON_DATA_BEAUTY, COMPOUND_STRING("Beauty")},
    [CONTEST_CATEGORY_CUTE]   = {MON_DATA_CUTE,   COMPOUND_STRING("Cute")},
    [CONTEST_CATEGORY_SMART]  = {MON_DATA_SMART,  COMPOUND_STRING("Smart")},
    [CONTEST_CATEGORY_TOUGH]  = {MON_DATA_TOUGH,  COMPOUND_STRING("Tough")},
};

// VAR_0x8004 = the party slot. VAR_RESULT = whether it can be judged, VAR_0x8005 = enum ContestAppetite, STR_VAR_1 = its
// nickname, STR_VAR_2 = its condition, STR_VAR_3 = its moves. Both fill two lines at most, then another two
void ContestLobby_JudgeMon(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 i, sheen, shown = 0;
    u8 *txt = gStringVar2;

    gSpecialVar_Result = !GetMonData(mon, MON_DATA_IS_EGG);
    if (!gSpecialVar_Result)
        return;
    GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
    StringGet_Nickname(gStringVar1);

    for (i = 0; i < CONTEST_CATEGORIES_COUNT; i++)
    {
        txt = StringCopy(txt, sConditions[i].name);
        *txt++ = CHAR_SPACE;
        txt = ConvertIntToDecimalStringN(txt, GetMonData(mon, sConditions[i].data), STR_CONV_MODE_LEFT_ALIGN, 3);
        if (i == CONTEST_CATEGORIES_COUNT - 1)
            break;
        *txt++ = CHAR_COMMA;
        *txt++ = (i == 2) ? CHAR_NEWLINE : CHAR_SPACE;
    }

    txt = gStringVar3;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);

        if (move == MOVE_NONE)
            continue;
        if (shown != 0)
            *txt++ = (shown == 2) ? CHAR_PROMPT_CLEAR : CHAR_NEWLINE;
        txt = StringCopy(txt, GetMoveName(move));
        *txt++ = CHAR_COLON;
        *txt++ = CHAR_SPACE;
        txt = StringCopy(txt, sConditions[GetMoveContestCategory(move)].name);
        shown++;
    }

    sheen = GetMonData(mon, MON_DATA_SHEEN);
    if (sheen >= SHEEN_FULL)
        gSpecialVar_0x8005 = CONTEST_APPETITE_NONE;
    else if (sheen >= SHEEN_NEARLY)
        gSpecialVar_0x8005 = CONTEST_APPETITE_SMALL;
    else
        gSpecialVar_0x8005 = CONTEST_APPETITE_LARGE;
}
