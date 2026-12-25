// Made by dev_scripts/water_plant/w7_install.py from w7_units.py: don't edit. Unit 1's puzzle states, each the squares it repaints
// {x, y, block | collision}: each state's squares, then the same squares as the map has them (_Undo). Heights stay the map's.
static const struct MarlinSquare sUnit1_P[] = {
    {13, 1, 0x262},
    {14, 1, 0x263},
    {13, 2, 0x664},
    {14, 2, 0x665},
    {13, 3, 0x62D},
    {14, 3, 0x62E},
    {13, 4, 0x225},
    {14, 4, 0x226},
    {13, 5, 0x22F},
    {14, 5, 0x230},
};
static const struct MarlinSquare sUnit1_P_Undo[] = {
    {13, 1, 0x20A},
    {14, 1, 0x20B},
    {13, 2, 0x214},
    {14, 2, 0x215},
    {13, 3, 0x21D},
    {14, 3, 0x21E},
    {13, 4, 0x623},
    {14, 4, 0x624},
    {13, 5, 0x62D},
    {14, 5, 0x62E},
};
static const struct MarlinSquare sUnit1_Q[] = {
    {13, 3, 0x22F},
    {14, 3, 0x230},
    {15, 3, 0x666},
    {16, 3, 0x667},
    {13, 4, 0x225},
    {14, 4, 0x226},
    {15, 4, 0x623},
    {16, 4, 0x624},
    {13, 5, 0x22F},
    {14, 5, 0x230},
    {15, 5, 0x62D},
    {16, 5, 0x62E},
};
static const struct MarlinSquare sUnit1_Q_Undo[] = {
    {13, 3, 0x21D},
    {14, 3, 0x21E},
    {15, 3, 0x61F},
    {16, 3, 0x620},
    {13, 4, 0x623},
    {14, 4, 0x624},
    {15, 4, 0x225},
    {16, 4, 0x226},
    {13, 5, 0x62D},
    {14, 5, 0x62E},
    {15, 5, 0x22F},
    {16, 5, 0x230},
};
