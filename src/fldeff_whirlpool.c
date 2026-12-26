// Orchid: HM05 Whirlpool, given by Marina at Resort Gorgeous once the Sevii arc is over. A whirlpool is a patch of
// MB_WHIRLPOOL squares the player can't swim into, after Heart Gold's. Facing one while surfing (or choosing Whirlpool
// in the party menu) calms it: its squares become open sea until the map loads again, as Crystal's did.
#include "global.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "overworld.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "metatile_behavior.h"
#include "party_menu.h"
#include "script.h"
#include "constants/metatile_labels.h"

#define CALM_SEA       0x170 // General's open sea
#define WHIRL_FIRST    (NUM_METATILES_IN_PRIMARY + 0) // gTileset_SeviiWhirl
#define WHIRL_W        3
#define WHIRL_H        2

static void FieldCallback_Whirlpool(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_UseWhirlpoolFromMenu);
}

bool32 SetUpFieldMove_Whirlpool(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (!TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING) || !MetatileBehavior_IsWhirlpool(MapGridGetMetatileBehaviorAt(x, y)))
        return FALSE;
    gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
    gPostMenuFieldCallback = FieldCallback_Whirlpool;
    return TRUE;
}

// the whirlpool in front of the player becomes open sea. Its six squares are gTileset_SeviiWhirl's first, three across and
// two down (dev_scripts/sevii/whirlpool.py), so the square faced says where the whirlpool starts
void Whirlpool_Calm(void)
{
    s16 x, y;
    u32 i, j, k;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (!MetatileBehavior_IsWhirlpool(MapGridGetMetatileBehaviorAt(x, y)))
        return;
    k = MapGridGetMetatileIdAt(x, y) - WHIRL_FIRST;
    if (k >= WHIRL_W * WHIRL_H)
        return;
    x -= k % WHIRL_W;
    y -= k / WHIRL_W;
    for (j = 0; j < WHIRL_H; j++)
        for (i = 0; i < WHIRL_W; i++)
            MapGridSetMetatileEntryAt(x + i, y + j, CALM_SEA | PACK_ELEVATION(1));
    DrawWholeMapView();
}
