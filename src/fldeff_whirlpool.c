// Orchid: HM05 Whirlpool, given by Marina at Resort Gorgeous once the Sevii arc is over. A whirlpool is a patch of
// MB_WHIRLPOOL squares the player can't swim into. Facing one while surfing (or choosing Whirlpool in the party menu)
// calms the whole patch: its squares become open sea until the map loads again, as Crystal's did.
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
#define MAX_PATCH      64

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

// every whirlpool square joined to the one in front of the player becomes open sea
void Whirlpool_Calm(void)
{
    s16 qx[MAX_PATCH], qy[MAX_PATCH];
    s16 x, y;
    u32 head = 0, tail = 0, i;
    static const s8 sSteps[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (!MetatileBehavior_IsWhirlpool(MapGridGetMetatileBehaviorAt(x, y)))
        return;
    MapGridSetMetatileEntryAt(x, y, CALM_SEA | PACK_ELEVATION(1));
    qx[tail] = x; qy[tail++] = y;
    while (head < tail)
    {
        x = qx[head]; y = qy[head++];
        for (i = 0; i < 4; i++)
        {
            s16 nx = x + sSteps[i][0], ny = y + sSteps[i][1];
            if (tail < MAX_PATCH && MetatileBehavior_IsWhirlpool(MapGridGetMetatileBehaviorAt(nx, ny)))
            {
                MapGridSetMetatileEntryAt(nx, ny, CALM_SEA | PACK_ELEVATION(1));
                qx[tail] = nx; qy[tail++] = ny;
            }
        }
    }
    DrawWholeMapView();
}
