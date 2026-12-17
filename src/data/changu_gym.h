// Written by dev_scripts/changu_gym/install.py: don't edit by hand.

static const struct ChanguFloor sFloors[] =
{
    {
        .map = MAP_CHANGU_CITY_GYM,
        .lift = {3, 1},
    },
    {
        .map = MAP_CHANGU_CITY_GYM_2F,
        .lift = {4, 1},
        .doors =
        {
            {5, 14, PASS_YELLOW},
            {12, 14, PASS_RED},
            {16, 7, PASS_RED},
            {25, 14, PASS_RED},
            {26, 7, PASS_YELLOW},
        },
    },
    {
        .map = MAP_CHANGU_CITY_GYM_3F,
        .lift = {7, 1},
        .doors =
        {
            {3, 7, PASS_RED},
            {7, 15, PASS_RED},
            {14, 15, PASS_GREEN},
            {15, 7, PASS_YELLOW},
            {26, 7, PASS_RED},
        },
    },
    {
        .map = MAP_CHANGU_CITY_GYM_4F,
        .lift = {12, 1},
        .doors =
        {
            {3, 7, PASS_BLUE},
            {5, 13, PASS_YELLOW},
            {11, 7, PASS_RED},
            {15, 13, PASS_YELLOW},
            {26, 13, PASS_YELLOW},
        },
    },
    {
        .map = MAP_CHANGU_CITY_GYM_5F,
        .lift = {5, 1},
        .doors =
        {
            {3, 8, PASS_YELLOW},
            {12, 15, PASS_GREEN},
            {26, 8, PASS_BLUE},
        },
    },
    {
        .map = MAP_CHANGU_CITY_GYM_6F,
        .lift = {11, 2},
    },
};

// The pass on it at the start, and where its tray is drawn (two metatiles)
static const struct ChanguDesk sDesks[DESK_COUNT] =
{
    {MAP_CHANGU_CITY_GYM_5F, 16, 18, PASS_YELLOW},
    {MAP_CHANGU_CITY_GYM_4F, 15, 3, PASS_RED},
    {MAP_CHANGU_CITY_GYM_3F, 1, 18, PASS_BLUE},
    {MAP_CHANGU_CITY_GYM_2F, 11, 3, PASS_GREEN},
    {MAP_CHANGU_CITY_GYM_2F, 21, 3, PASS_DIRECTOR},
};

// [colour][open][top, bottom]
static const u16 sDoorMetatiles[][2][2] =
{
    [PASS_BLUE] = {{0x094, 0x096}, {0x0E9, 0x0EA}},
    [PASS_YELLOW] = {{0x060, 0x065}, {0x0E3, 0x0E4}},
    [PASS_RED] = {{0x05D, 0x064}, {0x0E5, 0x0E6}},
    [PASS_GREEN] = {{0x08B, 0x08D}, {0x0E7, 0x0E8}},
};

static const u16 sTrayMetatiles[][2] =
{
    [PASS_VISITOR] = {0x0EB, 0x0EC},
    [PASS_BLUE] = {0x08E, 0x08F},
    [PASS_YELLOW] = {0x0AB, 0x0AC},
    [PASS_RED] = {0x090, 0x091},
    [PASS_GREEN] = {0x051, 0x052},
    [PASS_DIRECTOR] = {0x054, 0x055},
};

static const u16 sLiftOpenMetatiles[2][3] =
{
    {0x003, 0x0ED, 0x005},
    {0x012, 0x0EE, 0x014},
};
