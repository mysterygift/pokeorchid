// Orchid: Inka City Gym (Frea). Four halls of cranes, belts and platforms, each a map; you walk on four heights.
// The machines' rules are include/inka_yard.h, the same file the layout solver runs, so what the solver proves is what the game does.
// Halls, metatile ids and sprites are written by dev_scripts/inka_gym/install.py.
// Machine positions live in VAR_TEMP_0-D: saved with the game, kept through battles, cleared when you leave the map.
// VAR_INKA_GYM_HALL is the furthest hall reached (1-4), for the lift in the first hall's terminal.
// What the player stands on is worked out here, not from the map's collision and elevation: see the hooks InkaGym_Collision,
// InkaGym_Elevation, InkaGym_Behavior (src/event_object_movement.c) and InkaGym_TryRide (src/field_control_avatar.c).
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "main.h"
#include "palette.h"
#include "inka_gym.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "constants/songs.h"
#include "constants/vars.h"
#define YMX 21
#define YMY 21
#define YGRID_HERE(n) struct YGrid *const n = &gYardScratch   // a yard is far too big for the stack
struct YGrid;
extern struct YGrid gYardScratch;
#include "inka_yard.h"
#include "data/inka_gym.h"                                  // generated: sHalls, MT_*, YARD_OY

#define sYard (*sHall)
static EWRAM_DATA const struct YWorld *sHall = NULL;         // the hall you are in; set by InkaGym_Active
static EWRAM_DATA u8 sHallNum = 0;

static EWRAM_DATA struct YState sYardState = {0};
static EWRAM_DATA struct YGrid sGrid = {0};
EWRAM_DATA struct YGrid gYardScratch = {0};
static EWRAM_DATA bool8 sRiding = FALSE;
static EWRAM_DATA u8 sHideBox = 0;                          // container + 1 being drawn as a sprite
static EWRAM_DATA u8 sHidePlat = 0;
static EWRAM_DATA u8 sCraneSprites[YCR][3] = {0};

static struct YPos Box(const struct YState *s, int i) { return YBox(&sYard, s, i); }
static int Head(const struct YState *s, int c)               // which way crane c points
{
    struct YPos b = Box(s, c);
    return b.y < sYard.cr[c].y ? DN : b.y > sYard.cr[c].y ? DS : b.x > sYard.cr[c].x ? DE : DW;
}

static const u8 sElevOfHeight[] = {3, 4, 6, 8};

bool32 InkaGym_Active(void)
{
    u32 i, map = gSaveBlock1Ptr->location.mapGroup << 8 | gSaveBlock1Ptr->location.mapNum;
    for (i = 0; i < ARRAY_COUNT(sHalls); i++)
        if (sHalls[i].map == map)
        {
            sHall = &sHalls[i].yard;
            sHallNum = i;
            return TRUE;
        }
    return FALSE;
}

static void Load(void)
{
    InkaGym_Active();
    memcpy(&sYardState, &gSaveBlock1Ptr->vars[VAR_TEMP_0 - VARS_START], sizeof(sYardState));
    YBuild(&sYard, &sYardState, &sGrid);
}

static void Store(void)
{
    STATIC_ASSERT(sizeof(struct YState) <= 32, YardStateFitsTempVars);
    memcpy(&gSaveBlock1Ptr->vars[VAR_TEMP_0 - VARS_START], &sYardState, sizeof(sYardState));
    YBuild(&sYard, &sYardState, &sGrid);
}

void InkaGym_Init(void)                                     // ON_TRANSITION: every machine back to its first position
{
    if (!InkaGym_Active()) return;
    sYardState = sHalls[sHallNum].init;
    Store();
    sRiding = FALSE; sHideBox = sHidePlat = 0;
    FlagSet(FLAG_TEMP_HIDE_FOLLOWER);                       // no follower: it couldn't keep up over ice, belts and platforms
    if (VarGet(VAR_INKA_GYM_HALL) <= sHallNum) VarSet(VAR_INKA_GYM_HALL, sHallNum + 1);
}

void InkaGym_ReadHall(void)                                 // VAR_0x8005 = the hall you are in, 1-4
{
    gSpecialVar_0x8005 = InkaGym_Active() ? sHallNum + 1 : 0;
}

// ---------------------------------------------------------------- painting: paint.py's cells(), in C
static u32 Solid(int x, int y, int l)
{
    u32 b;
    if (!YIn(&sYard, x, y) || l < 0 || l >= YLV) return 0;
    b = sGrid.v[l][y][x];
    return b == 2 || (sHideBox && b == 9 + sHideBox) ? 0 : b;
}

static char T(int x, int y) { return YIn(&sYard, x, y) ? sYard.t[y][x] : '#'; }
static bool32 IsDeck(int x, int y, int l) { return Solid(x, y, l) == 1 && T(x, y) != 'M' && T(x, y) != '#' && T(x, y) != '='; }
static bool32 IsDeckTop(int x, int y, int h) { return YBase(T(x, y)) == h && T(x, y) != 'M' && T(x, y) != '#'; }

static u32 BayMark(int x, int y)                            // yellow corners on the plain floor where a crane can set its load down
{
    int c, p, mark = 0;
    for (c = 0; c < sYard.nCr; c++)
        for (p = 0; p < sYard.cr[c].n; p++)
        {
            struct YPos q = sYard.cr[c].p[p];
            if (q.l == 0 && abs(x - q.x) == 1 && abs(y - q.y) == 1) mark = 1 + (x > q.x) + (y > q.y) * 2;
        }
    return mark;
}

static u32 FloorTile(int x, int y)
{
    char c = T(x, y);
    u32 n = Solid(x, y - 1, 0) != 0, w = Solid(x - 1, y, 0) != 0, i, k = 0;
    u32 sh = n && w ? 3 : w ? 2 : n;
    if (c == '_' || c == 'T')
    {
        bool32 back = T(x, y - 1) != '_' && T(x, y - 1) != 'T';
        if (c == 'T')
        {
            for (i = 0; i < 4; i++) if (T(x + YDX[i], y + YDY[i]) == 'T') k |= 1 << i;
            return MT_TRACK + back * 16 + k;
        }
        return MT_PIT + 2 * (back + 2 * (T(x - 1, y) != '_' && T(x - 1, y) != 'T'));
    }
    if ((c == 'v' && !(sGrid.frozen & 1)) || (c == 'w' && !(sGrid.frozen & 2)))
        return MT_POOL + 2 * ((T(x, y - 1) != c) + 2 * (T(x - 1, y) != c));
    if (c >= 'A' && c <= 'D')
        return MT_BELT + ((sYard.beltDir[c - 'A'] + (sYardState.belts >> (c - 'A') & 1) * 2) & 3) * 2;
    if (c == '.' && (Solid(x, y, 1) >= 10 || Solid(x, y, 2) >= 10)) return MT_FLOOR_UNDER;
    if (c == '~' || c == 'v' || c == 'w') return sh ? MT_ICE + sh : (x * 7 + y * 3) % 5 ? MT_ICE : MT_ICE_B;
    if (c == '.' && !sh && (i = BayMark(x, y))) return MT_BAY + i - 1;
    return MT_FLOOR + sh;
}

static int BoxPart(struct YPos b, int x, int y) { return b.o ? y - b.y : x - b.x; }

static u32 CellTile(int x, int my)                          // 0 = leave the map's own tile
{
    int l, y, i, k, p;
    for (p = 0; p < sYard.nCon; p++)
        if (sYard.con[p].x == x && sYard.con[p].y - sYard.con[p].h == my) return 0;
    if (sYard.npc[0].x == x && sYard.npc[0].y == my) return 0;                      // the terminal
    for (l = YLV; l >= 0; l--)
    {
        u32 b, u;
        y = my + l;
        if (y >= sYard.d || y < 0) continue;
        b = Solid(x, y, l); u = Solid(x, y, l - 1);
        if (T(x, y) == '=' && l && x && x < sYard.w - 1) continue;                  // the wall nearest the camera is cut away
        if (T(x, y) == '#' || T(x, y) == '=') { if (b || u) return 0; continue; }
        for (p = 0; p < sYard.nPl; p++)
            if (sYard.pl[p].h == l && sYardState.pl[p].x == x && sYardState.pl[p].y == y && !b && sHidePlat != p + 1) return MT_PLATFORM + sYardState.pl[p].dir * 2;
        if (b == 1 && T(x, y) == 'M') return l ? MT_MAST_SHAFT : MT_MAST_FOOT;
        if (b == 1)
        {
            u32 e = !IsDeck(x + 1, y, l), w = !IsDeck(x - 1, y, l), lad = 0;
            for (i = 0; i < sYard.nLad; i++) if (sYard.lad[i].x == x && sYard.lad[i].y == y && sYard.lad[i].h == l) lad = 1;
            return (l ? MT_SIDE_MID : MT_SIDE_FOOT) + (e | w << 1) * 2 + lad;
        }
        if (b >= 10 || u >= 10)
        {
            bool32 over;
            struct YPos q;
            i = (b >= 10 ? b : u) - 10; q = Box(&sYardState, i); k = BoxPart(q, x, y);
            if (b >= 10 && q.o && k < 1) continue;
            over = YStand(&sYard, &sYardState, &sGrid, x, my, 0) != 0;
            if (b >= 10) return MT_BOX + YKind(&sYard, i) * 20 + (q.o ? 18 : 6 + (k + 1) * 2) + over;
            return MT_BOX + YKind(&sYard, i) * 20 + (q.o ? 12 + (k + 1) * 2 : (k + 1) * 2) + over;
        }
        if (u == 1 && T(x, y) == 'M') return MT_MAST_TOP;
        if (u == 1)
        {
            for (i = 0, k = 0; i < 4; i++) if (!IsDeckTop(x + YDX[i], y + YDY[i], l)) k |= 1 << i;
            return MT_DECK + (l - 1) * 16 + k;
        }
        if (l == 0) return FloorTile(x, y);
    }
    return 0;
}

void InkaGym_Paint(void)
{
    int x, my;
    Load();
    for (my = -YARD_OY; my < sYard.d; my++)
        for (x = 0; x < sYard.w; x++)
        {
            u32 t = CellTile(x, my);
            if (!t) t = gMapHeader.mapLayout->map[x + (my + YARD_OY) * gMapHeader.mapLayout->width] & MAPGRID_METATILE_ID_MASK;   // a wall a load was hiding
            MapGridSetMetatileIdAt(x + MAP_OFFSET, my + YARD_OY + MAP_OFFSET, t);
        }
}

static void Repaint(void) { InkaGym_Paint(); DrawWholeMapView(); }

// ---------------------------------------------------------------- walking: the player follows yard.h, not the map's collision
static int LadderAt(int x, int r)                           // lower height of the ladder drawn on this map cell, or -1
{
    int a;
    for (a = 0; a < 3; a++)
        if (YIn(&sYard, x, r + a) && YLadder(&sYard, &sYardState, x, r + a, a) && YStand(&sYard, &sYardState, &sGrid, x, r + a, a + 1)) return a;
    return -1;
}

static int HeightOf(u32 elev) { return elev == 3 ? 0 : elev == 4 ? 1 : elev == 6 ? 2 : elev == 8 ? 3 : -1; }
static bool32 InYard(int x, int r) { return x >= 0 && x < sYard.w && r >= -YARD_OY && r < sYard.d; }

// the doorway in the back wall, at the height of the deck in front of it
static bool32 IsDoor(int x, int r) { return sHalls[sHallNum].door && x == sYard.gx && r == -sYard.gh; }

static bool32 Walker(struct ObjectEvent *obj) { return InkaGym_Active() && obj->localId != LOCALID_CAMERA; }

// 0 = the map decides, 1 = free unless somebody stands there, 2 = blocked
u32 InkaGym_Collision(struct ObjectEvent *obj, s16 mx, s16 my)
{
    int x = mx - MAP_OFFSET, r = my - MAP_OFFSET - YARD_OY, cx = obj->currentCoords.x - MAP_OFFSET, cr = obj->currentCoords.y - MAP_OFFSET - YARD_OY;
    int h = HeightOf(obj->currentElevation), a;
    if (!Walker(obj)) return 0;
    if (!InYard(x, r) || !InYard(cx, cr)) return 0;
    if (IsDoor(x, r)) return obj->isPlayer && x == cx && h == sYard.gh ? 1 : 2;
    if (h < 0)
    {
        a = LadderAt(cx, cr);
        if (a < 0) return 0;
        if (r < cr) return YStand(&sYard, &sYardState, &sGrid, cx, cr + a, a + 1) ? 1 : 2;
        if (r > cr) return YStand(&sYard, &sYardState, &sGrid, cx, cr + a + 1, a) ? 1 : 2;
        return 2;
    }
    if (YIn(&sYard, x, r + h) && YStand(&sYard, &sYardState, &sGrid, x, r + h, h)) return 1;
    a = LadderAt(x, r);
    if (r < cr && a == h) return 1;
    if (r > cr && a >= 0 && a == h - 1) return 1;
    return MapGridGetMetatileBehaviorAt(mx, my) == MB_SOUTH_ARROW_WARP ? 0 : 2;      // the exit mat is the one gap in the front wall
}

// TRUE if the player's height was settled here
bool32 InkaGym_Elevation(struct ObjectEvent *obj)
{
    int x = obj->currentCoords.x - MAP_OFFSET, r = obj->currentCoords.y - MAP_OFFSET - YARD_OY, pr = obj->previousCoords.y - MAP_OFFSET - YARD_OY;
    int h = HeightOf(obj->currentElevation), a;
    if (!Walker(obj) || !InYard(x, r)) return FALSE;
    if (sRiding && obj->isPlayer) return TRUE;
    if (IsDoor(x, r)) { obj->currentElevation = obj->previousElevation = sElevOfHeight[sYard.gh]; return TRUE; }
    if (h >= 0 && YIn(&sYard, x, r + h) && YSurface(&sYard, &sYardState, &sGrid, x, r + h, h) && !sGrid.v[h][r + h][x]) return TRUE;
    if (LadderAt(x, r) >= 0) { obj->currentElevation = 0; return TRUE; }
    if (h < 0 && (a = LadderAt(x, pr)) >= 0)
    {
        obj->currentElevation = obj->previousElevation = sElevOfHeight[r < pr ? a + 1 : a];
        return TRUE;
    }
    return FALSE;
}

// what the player's own surface does, which is not always what the picture on this cell shows
u32 InkaGym_Behavior(struct ObjectEvent *obj, s16 mx, s16 my, u32 behavior)
{
    int x = mx - MAP_OFFSET, r = my - MAP_OFFSET - YARD_OY, h = HeightOf(obj->currentElevation), t;
    if (!obj->isPlayer || !InkaGym_Active() || !InYard(x, r) || sRiding) return behavior;
    if (h < 0 || !YIn(&sYard, x, r + h)) return behavior == MB_SOUTH_ARROW_WARP ? behavior : MB_NORMAL;
    t = YSurface(&sYard, &sYardState, &sGrid, x, r + h, h);
    if (t == 2) return MB_ICE;
    if (t == 3)
    {
        static const u8 dirs[] = {MB_WALK_NORTH, MB_WALK_EAST, MB_WALK_SOUTH, MB_WALK_WEST};
        u32 b = sYard.t[r + h][x] - 'A';
        return dirs[(sYard.beltDir[b] + (sYardState.belts >> b & 1) * 2) & 3];
    }
    return behavior == MB_SOUTH_ARROW_WARP ? behavior : MB_NORMAL;
}

// ---------------------------------------------------------------- sprites: cranes, loads and the platform under way
#define TAG_CRANE 0x6000
static const u32 sGfx_JibE[] = INCGFX_U32("graphics/inka_gym/jib_e.png", ".4bpp");
static const u32 sGfx_JibN[] = INCGFX_U32("graphics/inka_gym/jib_n.png", ".4bpp");
static const u32 sGfx_JibS[] = INCGFX_U32("graphics/inka_gym/jib_s.png", ".4bpp");
static const u32 sGfx_Cab[] = INCGFX_U32("graphics/inka_gym/cab.png", ".4bpp");
static const u32 sGfx_Hook[] = INCGFX_U32("graphics/inka_gym/hook.png", ".4bpp");
static const u32 sGfx_Box0H[] = INCGFX_U32("graphics/inka_gym/box0_h.png", ".4bpp");
static const u32 sGfx_Box1H[] = INCGFX_U32("graphics/inka_gym/box1_h.png", ".4bpp");
static const u32 sGfx_Box2H[] = INCGFX_U32("graphics/inka_gym/box2_h.png", ".4bpp");
static const u32 sGfx_Box0V[] = INCGFX_U32("graphics/inka_gym/box0_v.png", ".4bpp");
static const u32 sGfx_Box1V[] = INCGFX_U32("graphics/inka_gym/box1_v.png", ".4bpp");
static const u32 sGfx_Box2V[] = INCGFX_U32("graphics/inka_gym/box2_v.png", ".4bpp");
static const u32 *const sGfx_BoxH[] = {sGfx_Box0H, sGfx_Box1H, sGfx_Box2H};
static const u32 *const sGfx_BoxV[] = {sGfx_Box0V, sGfx_Box1V, sGfx_Box2V};
static const u32 sGfx_Plat[] = INCGFX_U32("graphics/inka_gym/platform.png", ".4bpp");
static const u16 sPal_Crane[] = INCGFX_U16("graphics/inka_gym/cab.png", ".gbapal");
static const u16 sPal_Box0[] = INCGFX_U16("graphics/inka_gym/box0_h.png", ".gbapal");
static const u16 sPal_Box1[] = INCGFX_U16("graphics/inka_gym/box1_h.png", ".gbapal");
static const u16 sPal_Box2[] = INCGFX_U16("graphics/inka_gym/box2_h.png", ".gbapal");
static const u16 *const sPal_Box[] = {sPal_Box0, sPal_Box1, sPal_Box2};
static const u16 sPal_Plat[] = INCGFX_U16("graphics/inka_gym/platform.png", ".gbapal");

// priority 1: over the whole map and everybody on it (their subpriority is lower), but behind text boxes and menus
static const struct OamData sOam64x32 = {.shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32), .priority = 1};
static const struct OamData sOam32x64 = {.shape = SPRITE_SHAPE(32x64), .size = SPRITE_SIZE(32x64), .priority = 1};
static const struct OamData sOam32x32 = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 1};
static const struct OamData sOam16x16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 2};
static const struct OamData sOam16x32 = {.shape = SPRITE_SHAPE(16x32), .size = SPRITE_SIZE(16x32), .priority = 1};

static void SpriteCB_Cull(struct Sprite *s)                 // off screen: hide, or the hardware wraps it round
{
    s16 x = s->x + s->x2 + gSpriteCoordOffsetX, y = s->y + s->y2 + gSpriteCoordOffsetY;
    s->invisible = x < -40 || x > DISPLAY_WIDTH + 40 || y < -40 || y > DISPLAY_HEIGHT + 40;
}

static EWRAM_DATA struct SpriteFrameImage sImages[MAX_SPRITES] = {0};      // sprites keep pointing at these
static u32 Spawn(const u32 *gfx, u32 size, const struct OamData *oam, const u16 *pal, u32 tag, int px, int py, u32 subpri)
{
    struct SpriteTemplate t = {.tileTag = TAG_NONE, .paletteTag = tag, .oam = oam, .anims = gDummySpriteAnimTable, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCB_Cull};
    struct SpriteFrameImage im = {gfx, size};
    s16 sx, sy;
    u32 id;
    t.images = &im;
    LoadSpritePaletteWithTag(pal, tag);
    id = CreateSpriteAtEnd(&t, 0, 0, subpri);
    if (id == MAX_SPRITES) return id;
    sImages[id] = im; gSprites[id].images = &sImages[id];
    CpuCopy32(gfx, (void *)(OBJ_VRAM0 + gSprites[id].oam.tileNum * 32), size);
    SetSpritePosToMapCoords(MAP_OFFSET, YARD_OY + MAP_OFFSET, &sx, &sy);       // screen position of the yard's corner
    gSprites[id].x = sx + px; gSprites[id].y = sy + py;
    gSprites[id].coordOffsetEnabled = TRUE;
    SpriteCB_Cull(&gSprites[id]);
    return id;
}

static void Kill(u8 *id) { if (*id < MAX_SPRITES) DestroySprite(&gSprites[*id]); *id = MAX_SPRITES; }

static void DrawCrane(int c)
{
    int cx = sYard.cr[c].x * 16 + 8, top = sYard.cr[c].y * 16 - 50, head = Head(&sYardState, c);   // cab centre, jib line
    u8 *id = sCraneSprites[c];
    int hx = cx + YDX[head] * 64, low = (Box(&sYardState, c).y - Box(&sYardState, c).l - 1) * 16 + 8;
    if (head == DE) id[0] = Spawn(sGfx_JibE, 1024, &sOam64x32, sPal_Crane, TAG_CRANE, cx + 40, top, 2);
    if (head == DW) { id[0] = Spawn(sGfx_JibE, 1024, &sOam64x32, sPal_Crane, TAG_CRANE, cx - 40, top, 2); gSprites[id[0]].oam.matrixNum = ST_OAM_HFLIP; gSprites[id[0]].hFlip = TRUE; }
    if (head == DN) id[0] = Spawn(sGfx_JibN, 1024, &sOam32x64, sPal_Crane, TAG_CRANE, cx, top - 40, 2);
    if (head == DS) id[0] = Spawn(sGfx_JibS, 1024, &sOam32x64, sPal_Crane, TAG_CRANE, cx, top + 40, 0);
    id[1] = Spawn(sGfx_Cab, 512, &sOam32x32, sPal_Crane, TAG_CRANE, cx, top, 1);
    id[2] = Spawn(sGfx_Hook, 256, &sOam16x32, sPal_Crane, TAG_CRANE, hx, low - 12, 1);
}

// Crane sprites are made from the end of the list: this runs before the player's sprite exists, and while a save loads
// the game writes the player's picture to sprite 0, whoever has it.
void InkaGym_SpawnCranes(void)                              // ON_RESUME: sprites are gone after a battle or a menu
{
    int i;
    Load();
    for (i = 0; i < sYard.nCr; i++) DrawCrane(i);
}

static void RedrawCrane(int c) { int i; for (i = 0; i < 3; i++) Kill(&sCraneSprites[c][i]); DrawCrane(c); }

static void BoxSpritePos(int x, int y, int l, int o, int *px, int *py)
{
    *px = x * 16 + 8;
    *py = o ? (y - l) * 16 : (y - l) * 16;                  // both pictures are 64 px in the long direction
}

// data: 0 crane, 1 box, 2 frame, 3 sprite; sAnimFrom is where it was
static EWRAM_DATA struct YState sAnimFrom = {0};
static EWRAM_DATA u8 sAnimSprite = 0;

static u32 SpawnBox(int i, const struct YState *s)
{
    int px, py; u32 k = YKind(&sYard, i);
    struct YPos b = Box(s, i);
    BoxSpritePos(b.x, b.y, b.l, b.o, &px, &py);
    return Spawn(b.o ? sGfx_BoxV[k] : sGfx_BoxH[k], 1024, b.o ? &sOam32x64 : &sOam64x32, sPal_Box[k], TAG_CRANE + 1 + k, px, py, 3);
}

static void Task_Crane(u8 t)
{
    s16 *d = gTasks[t].data;
    int i = d[1], ax, ay, bx, by, n = 32;
    const struct YPos from = Box(&sAnimFrom, i), to = Box(&sYardState, i), *a = &from, *b = &to;
    if (++d[2] <= n)
    {
        BoxSpritePos(a->x, a->y, a->l, a->o, &ax, &ay); BoxSpritePos(b->x, b->y, b->l, b->o, &bx, &by);
        if (d[2] == n / 2 && (a->o != b->o || Head(&sAnimFrom, d[0]) != Head(&sYardState, d[0])))                  // half way round it shows its other side
        {
            DestroySprite(&gSprites[sAnimSprite]);
            sAnimSprite = SpawnBox(i, &sYardState);
            d[3] = 1;
            RedrawCrane(d[0]);
        }
        if (d[3]) { gSprites[sAnimSprite].x2 = (ax - bx) * (n - d[2]) / n; gSprites[sAnimSprite].y2 = (ay - by) * (n - d[2]) / n; }
        else { gSprites[sAnimSprite].x2 = (bx - ax) * d[2] / n; gSprites[sAnimSprite].y2 = (by - ay) * d[2] / n; }
        return;
    }
    DestroySprite(&gSprites[sAnimSprite]);
    sHideBox = 0;
    Repaint();
    RedrawCrane(d[0]);
    DestroyTask(t);
    ScriptContext_Enable();
}

static void Task_Finish(u8 t) { DestroyTask(t); ScriptContext_Enable(); }   // a frame later, once the script is waiting

// ---------------------------------------------------------------- the press: decide, show the load if it's out of sight, then move
EWRAM_DATA u8 gInkaGymPanThere[64] = {0};                   // movement scripts for the camera
EWRAM_DATA u8 gInkaGymPanBack[64] = {0};

// how far the camera must go along one axis for both ends of the move to be in view
static int PanBy(int a, int b, int me, int see)
{
    int lo = min(a, b) - me, hi = max(a, b) - me;
    if (lo >= -see && hi <= see) return 0;
    if (hi - lo > 2 * see) return (lo + hi) / 2;
    return hi > see ? hi - see : lo + see;
}

static void AimCamera(int i, const struct ObjectEvent *p)
{
    struct YPos from = Box(&sAnimFrom, i), to = Box(&sYardState, i);
    int dx = PanBy(from.x, to.x, p->currentCoords.x - MAP_OFFSET, 5), dy = PanBy(from.y - from.l, to.y - to.l, p->currentCoords.y - MAP_OFFSET - YARD_OY, 3), n = 0, k;
    for (k = 0; k < abs(dx); k++, n++)
    {
        gInkaGymPanThere[n] = dx > 0 ? MOVEMENT_ACTION_WALK_FASTER_RIGHT : MOVEMENT_ACTION_WALK_FASTER_LEFT;
        gInkaGymPanBack[n] = dx > 0 ? MOVEMENT_ACTION_WALK_FASTER_LEFT : MOVEMENT_ACTION_WALK_FASTER_RIGHT;
    }
    for (k = 0; k < abs(dy); k++, n++)
    {
        gInkaGymPanThere[n] = dy > 0 ? MOVEMENT_ACTION_WALK_FASTER_DOWN : MOVEMENT_ACTION_WALK_FASTER_UP;
        gInkaGymPanBack[n] = dy > 0 ? MOVEMENT_ACTION_WALK_FASTER_UP : MOVEMENT_ACTION_WALK_FASTER_DOWN;
    }
    gInkaGymPanThere[n] = gInkaGymPanBack[n] = MOVEMENT_ACTION_STEP_END;
    gSpecialVar_0x8005 = n != 0;
}

// VAR_0x8004 = panel. VAR_RESULT = whether the machine moves, VAR_0x8005 = whether the camera has to go and look.
void InkaGym_Press(void)
{
    struct ObjectEvent *p = &gObjectEvents[gPlayerAvatar.objectEventId];
    int c = gSpecialVar_0x8004;
    struct YNode me;
    Load();
    me.h = HeightOf(p->currentElevation); me.x = p->currentCoords.x - MAP_OFFSET; me.y = p->currentCoords.y - MAP_OFFSET - YARD_OY + me.h;
    sAnimFrom = sYardState;
    gSpecialVar_0x8005 = 0;
    gSpecialVar_Result = YPress(&sYard, &sYardState, c, me);
    PlaySE(SE_SWITCH);
    if (!gSpecialVar_Result) { sYardState = sAnimFrom; PlaySE(SE_FAILURE); return; }
    Store();
    if (sYard.con[c].kind == CON_CRANE) AimCamera(sYard.con[c].arg, p);
}

void InkaGym_Animate(void)                                  // used with waitstate
{
    int c = gSpecialVar_0x8004, i = sYard.con[c].arg, t;
    PlaySE(SE_M_STRENGTH);
    if (sYard.con[c].kind == CON_CRANE)
    {
        sHideBox = i + 1;
        Repaint();
        sAnimSprite = SpawnBox(i, &sAnimFrom);
        t = CreateTask(Task_Crane, 80);
        gTasks[t].data[0] = i; gTasks[t].data[1] = i;
        return;
    }
    Repaint();
    CreateTask(Task_Finish, 80);
}

// ---------------------------------------------------------------- riding a platform
static void SpriteCB_Plat(struct Sprite *s)
{
    struct Sprite *p = &gSprites[gPlayerAvatar.spriteId];
    s->x = p->x; s->y = p->y + 8; s->x2 = p->x2; s->y2 = p->y2;
}

static void Task_Ride(u8 t)
{
    s16 *d = gTasks[t].data;
    struct ObjectEvent *p = &gObjectEvents[gPlayerAvatar.objectEventId];
    static const u8 act[] = {MOVEMENT_ACTION_WALK_NORMAL_UP, MOVEMENT_ACTION_WALK_NORMAL_RIGHT, MOVEMENT_ACTION_WALK_NORMAL_DOWN, MOVEMENT_ACTION_WALK_NORMAL_LEFT};
    if (ObjectEventIsMovementOverridden(p) && !ObjectEventClearHeldMovementIfFinished(p)) return;
    if (d[1])
    {
        d[1]--;
        p->disableAnim = TRUE;
        ObjectEventSetHeldMovement(p, act[d[0]]);
        return;
    }
    p->disableAnim = FALSE; p->enableAnim = TRUE;
    sRiding = FALSE; sHidePlat = 0;
    DestroySprite(&gSprites[d[2]]);
    Repaint();
    DestroyTask(t);
    ScriptContext_Enable();
}

void InkaGym_Ride(void)                                     // used with waitstate
{
    int p = gSpecialVar_0x8004, t, n;
    struct YState from;
    u32 id;
    Load();
    from = sYardState;
    YPlatRun(&sYard, &sYardState, p);
    n = abs(sYardState.pl[p].x - from.pl[p].x) + abs(sYardState.pl[p].y - from.pl[p].y);
    sHidePlat = p + 1;
    Store();
    Repaint();
    sRiding = TRUE;
    id = Spawn(sGfx_Plat + sYardState.pl[p].dir * 32, 128, &sOam16x16, sPal_Plat, TAG_CRANE + 5, 0, 0, 150);
    gSprites[id].oam.priority = gSprites[gPlayerAvatar.spriteId].oam.priority;
    gSprites[id].callback = SpriteCB_Plat;
    SpriteCB_Plat(&gSprites[id]);
    PlaySE(SE_M_STRENGTH);
    t = CreateTask(Task_Ride, 80);
    gTasks[t].data[0] = sYardState.pl[p].dir; gTasks[t].data[1] = n; gTasks[t].data[2] = id;
}

extern const u8 InkaCity_Gym_EventScript_Ride[];
bool32 InkaGym_TryRide(void)                                // after every step
{
    struct ObjectEvent *p = &gObjectEvents[gPlayerAvatar.objectEventId];
    struct YState s;
    int h = HeightOf(p->currentElevation), x = p->currentCoords.x - MAP_OFFSET, y, t;
    if (!InkaGym_Active() || h < 0) return FALSE;
    y = p->currentCoords.y - MAP_OFFSET - YARD_OY + h;
    if (!YIn(&sYard, x, y) || (t = YSurface(&sYard, &sYardState, &sGrid, x, y, h)) < 4) return FALSE;
    s = sYardState;
    YPlatRun(&sYard, &s, t - 4);
    if (!memcmp(&s, &sYardState, sizeof(s))) return FALSE;
    gSpecialVar_0x8004 = t - 4;
    ScriptContext_SetupScript(InkaCity_Gym_EventScript_Ride);
    return TRUE;
}
