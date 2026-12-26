// Written by dev_scripts/night_safari/install.py: don't edit by hand.
// The berry feeders: the post's cell, the tray's
// block empty and stocked, and the grass patch it draws to. Then each trail's rare patch (always stocked).

static const struct NightSafariFeeder sNightSafariFeeders[NIGHT_SAFARI_FEEDER_COUNT] =
{
    {MAP_NIGHT_SAFARI_RIVERBANK_TRAIL,  7, 15, 0x25C, 0x2AE, { 3, 13, 10, 16}}, // 25 cells of grass
    {MAP_NIGHT_SAFARI_RIVERBANK_TRAIL, 33, 25, 0x26F, 0x2AF, {29, 22, 37, 29}}, // 28 cells of grass
    {MAP_NIGHT_SAFARI_RAINFOREST_TRAIL,  9, 21, 0x289, 0x2B0, { 5, 21, 13, 24}}, // 24 cells of grass
    {MAP_NIGHT_SAFARI_RAINFOREST_TRAIL, 34, 21, 0x28A, 0x2B1, {34, 18, 37, 20}}, // 10 cells of grass
    {MAP_NIGHT_SAFARI_GRASSLAND_TRAIL,  8, 22, 0x25C, 0x2AE, { 4, 18, 12, 25}}, // 65 cells of grass
    {MAP_NIGHT_SAFARI_GRASSLAND_TRAIL, 40, 24, 0x25C, 0x2AE, {36, 20, 44, 27}}, // 56 cells of grass
    {MAP_NIGHT_SAFARI_RIDGE_TRAIL, 18, 30, 0x25C, 0x2AE, {14, 29, 22, 33}}, // 39 cells of grass
    {MAP_NIGHT_SAFARI_RIDGE_TRAIL, 38, 31, 0x25C, 0x2AE, {36, 28, 41, 32}}, // 23 cells of grass
};

static const struct NightSafariPatch sNightSafariRarePatches[] =
{
    {MAP_NIGHT_SAFARI_RIVERBANK_TRAIL, { 3, 10, 10, 12}}, // 20 cells of grass
    {MAP_NIGHT_SAFARI_RAINFOREST_TRAIL, {36,  7, 39,  8}}, // 8 cells of grass
    {MAP_NIGHT_SAFARI_GRASSLAND_TRAIL, {40,  6, 43,  7}}, // 8 cells of grass
    {MAP_NIGHT_SAFARI_RIDGE_TRAIL, {34,  7, 40, 11}}, // 23 cells of grass
};
