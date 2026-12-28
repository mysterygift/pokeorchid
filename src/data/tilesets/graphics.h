// gTileset_General's tiles and palettes. Kept here, not in src/graphics.c, so Porymap can find them: it reads
// tileset graphics only from this file, and gTileset_General_Holon borrows gTilesetTiles_General.
const u16 ALIGNED(4) gTilesetPalettes_General[][16] =
{
    INCGFX_U16("data/tilesets/primary/general/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_General[] = INCGFX_U32("data/tilesets/primary/general/tiles.png", ".4bpp.smol");

const u32 gTilesetTiles_SecretBase[] = INCGFX_U32("data/tilesets/primary/secret_base/tiles.png", ".4bpp");

const u16 gTilesetPalettes_SecretBase[][16] =
{
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/secret_base/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SecretBaseRedCave[] = INCGFX_U32("data/tilesets/secondary/secret_base/red_cave/tiles.png", ".4bpp", "-num_tiles 83 -Wnum_tiles");
const u16 gTilesetPalettes_SecretBaseRedCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/red_cave/palettes/15.pal", ".gbapal"),
};


#if !IS_FRLG

const u32 gTilesetTiles_Petalburg[] = INCGFX_U32("data/tilesets/secondary/petalburg/tiles.png", ".4bpp.fastSmol", "-num_tiles 379 -Wnum_tiles");

const u16 gTilesetPalettes_Petalburg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Rustboro[] = INCGFX_U32("data/tilesets/secondary/rustboro/tiles.png", ".4bpp.fastSmol", "-num_tiles 498 -Wnum_tiles");

const u16 gTilesetPalettes_Rustboro[][16] =
{
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Dewford[] = INCGFX_U32("data/tilesets/secondary/dewford/tiles.png", ".4bpp.fastSmol", "-num_tiles 503 -Wnum_tiles");

const u16 gTilesetPalettes_Dewford[][16] =
{
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Slateport[] = INCGFX_U32("data/tilesets/secondary/slateport/tiles.png", ".4bpp.fastSmol", "-num_tiles 504 -Wnum_tiles");

const u16 gTilesetPalettes_Slateport[][16] =
{
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/slateport/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Mauville[] = INCGFX_U32("data/tilesets/secondary/mauville/tiles.png", ".4bpp.fastSmol", "-num_tiles 503 -Wnum_tiles");

const u16 gTilesetPalettes_Mauville[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Lavaridge[] = INCGFX_U32("data/tilesets/secondary/lavaridge/tiles.png", ".4bpp.fastSmol", "-num_tiles 450 -Wnum_tiles");

const u16 gTilesetPalettes_Lavaridge[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Fallarbor[] = INCGFX_U32("data/tilesets/secondary/fallarbor/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Fallarbor[][16] =
{
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fallarbor/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Fortree[] = INCGFX_U32("data/tilesets/secondary/fortree/tiles.png", ".4bpp.fastSmol", "-num_tiles 493 -Wnum_tiles");

const u16 gTilesetPalettes_Fortree[][16] =
{
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree/palettes/15.pal", ".gbapal"),
};

// Orchid Holon: Holon-only Fortree copy (+ blue-grey rock, rail kit, carved stones, lake pillars, plinth,
// sealed dome door, drained-ring copies; desaturated foliage). 512 tiles (new art in Fortree's blank tail).
const u32 gTilesetTiles_Holon[] = INCGFX_U32("data/tilesets/secondary/holon/tiles.png", ".4bpp.fastSmol", "-num_tiles 512 -Wnum_tiles");

const u16 gTilesetPalettes_Holon[][16] =
{
    INCGFX_U16("data/tilesets/secondary/holon/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon/palettes/15.pal", ".gbapal"),
};

// Orchid Holon: gTileset_General_Holon = General's tiles with these palettes (greens desaturated in 00-05).
const u16 gTilesetPalettes_GeneralHolon[][16] =
{
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_holon/palettes/15.pal", ".gbapal"),
};

// Tiksi: General's tiles with dry palettes, and the towns' tilesets with their grass to match; see dev_scripts/tiksi/tileset.py
const u16 gTilesetPalettes_GeneralTiksi[][16] =
{
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_tiksi/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_DewfordTiksi[][16] =
{
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_tiksi/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_LavaridgeTiksi[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_tiksi/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_LilycoveTiksi[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_tiksi/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_UbeCityTiksi[][16] =
{
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city_tiksi/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_TanobyDeltaTiksi[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta_tiksi/palettes/15.pal", ".gbapal"),
};

// Tiksi's routes: carved stones, and General's terrain again with pale sand for grass
const u32 gTilesetTiles_Tiksi[] = INCGFX_U32("data/tilesets/secondary/tiksi/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Tiksi[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi/palettes/15.pal", ".gbapal"),
};

// Orchid snow: gTileset_General_Snow = General's metatiles over its own snowed tiles and palettes
// (dev_scripts/snow_tileset/general_snow.py).
const u32 gTilesetTiles_GeneralSnow[] = INCGFX_U32("data/tilesets/primary/general_snow/tiles.png", ".4bpp.smol");

const u16 gTilesetPalettes_GeneralSnow[][16] =
{
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_snow/palettes/15.pal", ".gbapal"),
};

// Orchid snow: deep snow at three depths (dev_scripts/snow_tileset/snow_route.py)
const u32 gTilesetTiles_SnowRoute[] = INCGFX_U32("data/tilesets/secondary/snow_route/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SnowRoute[][16] =
{
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/snow_route/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Lilycove[] = INCGFX_U32("data/tilesets/secondary/lilycove/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Lilycove[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Mossdeep[] = INCGFX_U32("data/tilesets/secondary/mossdeep/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Mossdeep[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_EverGrande[] = INCGFX_U32("data/tilesets/secondary/ever_grande/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_EverGrande[][16] =
{
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ever_grande/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Pacifidlog[] = INCGFX_U32("data/tilesets/secondary/pacifidlog/tiles.png", ".4bpp.fastSmol", "-num_tiles 504 -Wnum_tiles");

const u16 gTilesetPalettes_Pacifidlog[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pacifidlog/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Sootopolis[] = INCGFX_U32("data/tilesets/secondary/sootopolis/tiles.png", ".4bpp.fastSmol", "-num_tiles 328 -Wnum_tiles");

const u16 gTilesetPalettes_Sootopolis[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleFrontierOutsideWest[] = INCGFX_U32("data/tilesets/secondary/battle_frontier_outside_west/tiles.png", ".4bpp.fastSmol", "-num_tiles 508 -Wnum_tiles");

const u16 gTilesetPalettes_BattleFrontierOutsideWest[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_west/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleFrontierOutsideEast[] = INCGFX_U32("data/tilesets/secondary/battle_frontier_outside_east/tiles.png", ".4bpp.fastSmol", "-num_tiles 508 -Wnum_tiles");

const u16 gTilesetPalettes_BattleFrontierOutsideEast[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_outside_east/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_InsideBuilding[] = INCGFX_U32("data/tilesets/primary/building/tiles.png", ".4bpp.smol", "-num_tiles 502 -Wnum_tiles");

const u16 gTilesetPalettes_InsideBuilding[][16] =
{
    INCGFX_U16("data/tilesets/primary/building/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Shop[] = INCGFX_U32("data/tilesets/secondary/shop/tiles.png", ".4bpp.fastSmol", "-num_tiles 502 -Wnum_tiles");

const u16 gTilesetPalettes_Shop[][16] =
{
    INCGFX_U16("data/tilesets/secondary/shop/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/shop/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonCenter[] = INCGFX_U32("data/tilesets/secondary/pokemon_center/tiles.png", ".4bpp.fastSmol", "-num_tiles 478 -Wnum_tiles");

const u16 gTilesetPalettes_PokemonCenter[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Cave[] = INCGFX_U32("data/tilesets/secondary/cave/tiles.png", ".4bpp.fastSmol", "-num_tiles 450 -Wnum_tiles");

const u16 gTilesetPalettes_Cave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cave/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonSchool[] = INCGFX_U32("data/tilesets/secondary/pokemon_school/tiles.png", ".4bpp.fastSmol", "-num_tiles 278 -Wnum_tiles");

const u16 gTilesetPalettes_PokemonSchool[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_school/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UrbanInterior[] = INCGFX_U32("data/tilesets/secondary/urban_interior/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_UrbanInterior[][16] =
{
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_interior/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UrbanPlatform[] = INCGFX_U32("data/tilesets/secondary/urban_platform/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_UrbanPlatform[][16] =
{
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/urban_platform/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_HawkerCentre[] = INCGFX_U32("data/tilesets/secondary/hawker_centre/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_HawkerCentre[][16] =
{
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hawker_centre/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_OrchardAvenue[] = INCGFX_U32("data/tilesets/secondary/orchard_avenue/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_OrchardAvenue[][16] =
{
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchard_avenue/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_AbandonedHouse[] = INCGFX_U32("data/tilesets/secondary/abandoned_house/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_AbandonedHouse[][16] =
{
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_AbandonedHouseInside[] = INCGFX_U32("data/tilesets/secondary/abandoned_house_inside/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_AbandonedHouseInside[][16] =
{
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_house_inside/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_AbandonedManor[] = INCGFX_U32("data/tilesets/secondary/abandoned_manor/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_AbandonedManor[][16] =
{
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/abandoned_manor/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ColdStorage[] = INCGFX_U32("data/tilesets/secondary/cold_storage/tiles.png", ".4bpp.fastSmol");

const u32 gTilesetTiles_TanobyDelta[] = INCGFX_U32("data/tilesets/secondary/tanoby_delta/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TanobyDelta[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_delta/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UbeCity[] = INCGFX_U32("data/tilesets/secondary/ube_city/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_UbeCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ube_city/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TosaPort[] = INCGFX_U32("data/tilesets/secondary/tosa_port/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TosaPort[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_port/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PoketopiaCoast[] = INCGFX_U32("data/tilesets/secondary/poketopia_coast/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PoketopiaCoast[][16] =
{
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/poketopia_coast/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleParkPrimary[] = INCGFX_U32("data/tilesets/primary/battle_park/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattleParkPrimary[][16] =
{
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/battle_park/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattlePark[] = INCGFX_U32("data/tilesets/secondary/battle_park/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattlePark[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_park/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleResort[] = INCGFX_U32("data/tilesets/secondary/battle_resort/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattleResort[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_resort/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ResortBoardwalk[] = INCGFX_U32("data/tilesets/secondary/resort_boardwalk/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ResortBoardwalk[][16] =
{
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/resort_boardwalk/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_JuranCity[] = INCGFX_U32("data/tilesets/secondary/juran_city/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_JuranCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_city/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_LeagueSummit[] = INCGFX_U32("data/tilesets/secondary/league_summit/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_LeagueSummit[][16] =
{
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/league_summit/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_VictoryVillage[] = INCGFX_U32("data/tilesets/secondary/victory_village/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_VictoryVillage[][16] =
{
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/victory_village/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TosaReserve[] = INCGFX_U32("data/tilesets/secondary/tosa_reserve/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TosaReserve[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TimahGym[] = INCGFX_U32("data/tilesets/secondary/timah_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TimahGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/timah_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BuraGymPrimary[] = INCGFX_U32("data/tilesets/primary/bura_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BuraGymPrimary[][16] =
{
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/bura_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BuraGym[] = INCGFX_U32("data/tilesets/secondary/bura_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BuraGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChanguGymPrimary[] = INCGFX_U32("data/tilesets/primary/changu_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguGymPrimary[][16] =
{
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/changu_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChanguGym[] = INCGFX_U32("data/tilesets/secondary/changu_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CorralGym[] = INCGFX_U32("data/tilesets/secondary/corral_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CorralGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/corral_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_FaberGym[] = INCGFX_U32("data/tilesets/secondary/faber_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_FaberGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/faber_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MoongroveGym[] = INCGFX_U32("data/tilesets/secondary/moongrove_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 504 -Wnum_tiles");

const u16 gTilesetPalettes_MoongroveGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MoongroveMarsh[] = INCGFX_U32("data/tilesets/secondary/moongrove_marsh/tiles.png", ".4bpp.fastSmol", "-num_tiles 504 -Wnum_tiles");

const u16 gTilesetPalettes_MoongroveMarsh[][16] =
{
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/moongrove_marsh/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TosaReserveShrines[] = INCGFX_U32("data/tilesets/secondary/tosa_reserve_shrines/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TosaReserveShrines[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_shrines/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Desert[] = INCGFX_U32("data/tilesets/secondary/desert/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Desert[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desert/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desert/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Pinestamp[] = INCGFX_U32("data/tilesets/secondary/pinestamp/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Pinestamp[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PinestampFestival[] = INCGFX_U32("data/tilesets/secondary/pinestamp_festival/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PinestampFestival[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_festival/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PinestampCottage[] = INCGFX_U32("data/tilesets/secondary/pinestamp_cottage/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PinestampCottage[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_VillaDePula[] = INCGFX_U32("data/tilesets/secondary/villa_de_pula/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_VillaDePula[][16] =
{
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/villa_de_pula/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PinestampAllotments[] = INCGFX_U32("data/tilesets/secondary/pinestamp_allotments/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PinestampAllotments[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_allotments/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PinestampTerraces[] = INCGFX_U32("data/tilesets/secondary/pinestamp_terraces/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PinestampTerraces[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_terraces/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PinestampRanch[] = INCGFX_U32("data/tilesets/secondary/pinestamp_ranch/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PinestampRanch[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pinestamp_ranch/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChanguAirport[] = INCGFX_U32("data/tilesets/secondary/changu_airport/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguAirport[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_airport/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChanguCargo[] = INCGFX_U32("data/tilesets/secondary/changu_cargo/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguCargo[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cargo/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChanguTower[] = INCGFX_U32("data/tilesets/secondary/changu_tower/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguTower[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_tower/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChanguBase[] = INCGFX_U32("data/tilesets/secondary/changu_base/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguBase[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_base/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_ColdStorage[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_storage/palettes/15.pal", ".gbapal"),
};

// Inka City Gym: dev_scripts/inka_gym/install.py
const u32 gTilesetTiles_InkaGym[] = INCGFX_U32("data/tilesets/secondary/inka_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_InkaGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inka_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonFanClub[] = INCGFX_U32("data/tilesets/secondary/pokemon_fan_club/tiles.png", ".4bpp.fastSmol", "-num_tiles 319 -Wnum_tiles");

const u16 gTilesetPalettes_PokemonFanClub[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_fan_club/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Unused1[] = INCGFX_U32("data/tilesets/secondary/unused_1/tiles.png", ".4bpp.fastSmol", "-num_tiles 17 -Wnum_tiles");

const u16 gTilesetPalettes_Unused1[][16] =
{
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_1/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MeteorFalls[] = INCGFX_U32("data/tilesets/secondary/meteor_falls/tiles.png", ".4bpp.fastSmol", "-num_tiles 460 -Wnum_tiles");

const u16 gTilesetPalettes_MeteorFalls[][16] =
{
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_falls/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_OceanicMuseum[] = INCGFX_U32("data/tilesets/secondary/oceanic_museum/tiles.png", ".4bpp.fastSmol", "-num_tiles 319 -Wnum_tiles");

const u16 gTilesetPalettes_OceanicMuseum[][16] =
{
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/oceanic_museum/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CableClub[] = INCGFX_U32("data/tilesets/secondary/cable_club/tiles.png", ".4bpp");
const u32 gTilesetTiles_UnknownCableClub[] = INCGFX_U32("data/tilesets/secondary/cable_club/unknown_tiles.png", ".4bpp", "-num_tiles 120 -Wnum_tiles");

const u16 gTilesetPalettes_CableClub[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SeashoreHouse[] = INCGFX_U32("data/tilesets/secondary/seashore_house/tiles.png", ".4bpp.fastSmol", "-num_tiles 312 -Wnum_tiles");

const u16 gTilesetPalettes_SeashoreHouse[][16] =
{
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seashore_house/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PrettyPetalFlowerShop[] = INCGFX_U32("data/tilesets/secondary/pretty_petal_flower_shop/tiles.png", ".4bpp.fastSmol", "-num_tiles 345 -Wnum_tiles");

const u16 gTilesetPalettes_PrettyPetalFlowerShop[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pretty_petal_flower_shop/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonDayCare[] = INCGFX_U32("data/tilesets/secondary/pokemon_day_care/tiles.png", ".4bpp.fastSmol", "-num_tiles 355 -Wnum_tiles");

const u16 gTilesetPalettes_PokemonDayCare[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_day_care/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Facility[] = INCGFX_U32("data/tilesets/secondary/facility/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Facility[][16] =
{
    INCGFX_U16("data/tilesets/secondary/facility/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/facility/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BikeShop[] = INCGFX_U32("data/tilesets/secondary/bike_shop/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BikeShop[][16] =
{
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_RusturfTunnel[] = INCGFX_U32("data/tilesets/secondary/rusturf_tunnel/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_RusturfTunnel[][16] =
{
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rusturf_tunnel/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_SecretBaseBrownCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/brown_cave/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_SecretBaseTree[][16] =
{
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/tree/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_SecretBaseShrub[][16] =
{
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/shrub/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_SecretBaseBlueCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/blue_cave/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_SecretBaseYellowCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/secret_base/yellow_cave/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SecretBaseBrownCave[] = INCGFX_U32("data/tilesets/secondary/secret_base/brown_cave/tiles.png", ".4bpp", "-num_tiles 83 -Wnum_tiles");
const u32 gTilesetTiles_SecretBaseTree[] = INCGFX_U32("data/tilesets/secondary/secret_base/tree/tiles.png", ".4bpp", "-num_tiles 83 -Wnum_tiles");
const u32 gTilesetTiles_SecretBaseShrub[] = INCGFX_U32("data/tilesets/secondary/secret_base/shrub/tiles.png", ".4bpp", "-num_tiles 83 -Wnum_tiles");
const u32 gTilesetTiles_SecretBaseBlueCave[] = INCGFX_U32("data/tilesets/secondary/secret_base/blue_cave/tiles.png", ".4bpp", "-num_tiles 83 -Wnum_tiles");
const u32 gTilesetTiles_SecretBaseYellowCave[] = INCGFX_U32("data/tilesets/secondary/secret_base/yellow_cave/tiles.png", ".4bpp", "-num_tiles 83 -Wnum_tiles");

const u32 gTilesetTiles_InsideOfTruck[] = INCGFX_U32("data/tilesets/secondary/inside_of_truck/tiles.png", ".4bpp.fastSmol", "-num_tiles 62 -Wnum_tiles");

const u16 gTilesetPalettes_InsideOfTruck[][16] =
{
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_of_truck/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Contest[] = INCGFX_U32("data/tilesets/secondary/contest/tiles.png", ".4bpp.fastSmol", "-num_tiles 430 -Wnum_tiles");

const u16 gTilesetPalettes_Contest[][16] =
{
    INCGFX_U16("data/tilesets/secondary/contest/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/contest/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_LilycoveMuseum[] = INCGFX_U32("data/tilesets/secondary/lilycove_museum/tiles.png", ".4bpp.fastSmol", "-num_tiles 431 -Wnum_tiles");

const u16 gTilesetPalettes_LilycoveMuseum[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lilycove_museum/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BrendansMaysHouse[] = INCGFX_U32("data/tilesets/secondary/brendans_mays_house/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BrendansMaysHouse[][16] =
{
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/brendans_mays_house/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Lab[] = INCGFX_U32("data/tilesets/secondary/lab/tiles.png", ".4bpp.fastSmol", "-num_tiles 500 -Wnum_tiles");

const u16 gTilesetPalettes_Lab[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lab/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Underwater[] = INCGFX_U32("data/tilesets/secondary/underwater/tiles.png", ".4bpp.fastSmol", "-num_tiles 500 -Wnum_tiles");

const u16 gTilesetPalettes_Underwater[][16] =
{
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underwater/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_GenericBuilding[] = INCGFX_U32("data/tilesets/secondary/generic_building/tiles.png", ".4bpp.fastSmol", "-num_tiles 509 -Wnum_tiles");

const u16 gTilesetPalettes_GenericBuilding[][16] =
{
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_JuranCasino[] = INCGFX_U32("data/tilesets/secondary/juran_casino/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_JuranCasino[][16] =
{
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_JuranCasinoBack[] = INCGFX_U32("data/tilesets/secondary/juran_casino_back/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_JuranCasinoBack[][16] =
{
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/juran_casino_back/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MauvilleGameCorner[] = INCGFX_U32("data/tilesets/secondary/mauville_game_corner/tiles.png", ".4bpp.fastSmol", "-num_tiles 469 -Wnum_tiles");

const u16 gTilesetPalettes_MauvilleGameCorner[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_game_corner/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Unused2[] = INCGFX_U32("data/tilesets/secondary/unused_2/tiles.png", ".4bpp.fastSmol", "-num_tiles 150 -Wnum_tiles");

const u16 gTilesetPalettes_Unused2[][16] =
{
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_2/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_RustboroGym[] = INCGFX_U32("data/tilesets/secondary/rustboro_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 60 -Wnum_tiles");

const u16 gTilesetPalettes_RustboroGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rustboro_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DewfordGym[] = INCGFX_U32("data/tilesets/secondary/dewford_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 61 -Wnum_tiles");

const u16 gTilesetPalettes_DewfordGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/dewford_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MauvilleGym[] = INCGFX_U32("data/tilesets/secondary/mauville_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MauvilleGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mauville_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_LavaridgeGym[] = INCGFX_U32("data/tilesets/secondary/lavaridge_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 54 -Wnum_tiles");

const u16 gTilesetPalettes_LavaridgeGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavaridge_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PetalburgGym[] = INCGFX_U32("data/tilesets/secondary/petalburg_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 148 -Wnum_tiles");

const u16 gTilesetPalettes_PetalburgGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/petalburg_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_FortreeGym[] = INCGFX_U32("data/tilesets/secondary/fortree_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 61 -Wnum_tiles");

const u16 gTilesetPalettes_FortreeGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fortree_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MossdeepGym[] = INCGFX_U32("data/tilesets/secondary/mossdeep_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 82 -Wnum_tiles");

const u16 gTilesetPalettes_MossdeepGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SootopolisGym[] = INCGFX_U32("data/tilesets/secondary/sootopolis_gym/tiles.png", ".4bpp.fastSmol", "-num_tiles 484 -Wnum_tiles");

const u16 gTilesetPalettes_SootopolisGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sootopolis_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TrickHousePuzzle[] = INCGFX_U32("data/tilesets/secondary/trick_house_puzzle/tiles.png", ".4bpp.fastSmol", "-num_tiles 294 -Wnum_tiles");

const u16 gTilesetPalettes_TrickHousePuzzle[][16] =
{
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trick_house_puzzle/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_InsideShip[] = INCGFX_U32("data/tilesets/secondary/inside_ship/tiles.png", ".4bpp.fastSmol", "-num_tiles 342 -Wnum_tiles");

const u16 gTilesetPalettes_InsideShip[][16] =
{
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/inside_ship/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_EliteFour[] = INCGFX_U32("data/tilesets/secondary/elite_four/tiles.png", ".4bpp.fastSmol", "-num_tiles 505 -Wnum_tiles");

const u16 gTilesetPalettes_EliteFour[][16] =
{
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/elite_four/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleFrontier[] = INCGFX_U32("data/tilesets/secondary/battle_frontier/tiles.png", ".4bpp.fastSmol", "-num_tiles 310 -Wnum_tiles");

const u16 gTilesetPalettes_BattleFrontier[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattlePalace[] = INCGFX_U32("data/tilesets/secondary/battle_palace/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattlePalace[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_palace/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleDome[] = INCGFX_U32("data/tilesets/secondary/battle_dome/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattleDome[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_dome/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleFactory[] = INCGFX_U32("data/tilesets/secondary/battle_factory/tiles.png", ".4bpp.fastSmol", "-num_tiles 424 -Wnum_tiles");

const u16 gTilesetPalettes_BattleFactory[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_factory/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattlePike[] = INCGFX_U32("data/tilesets/secondary/battle_pike/tiles.png", ".4bpp.fastSmol", "-num_tiles 382 -Wnum_tiles");

const u16 gTilesetPalettes_BattlePike[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pike/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleArena[] = INCGFX_U32("data/tilesets/secondary/battle_arena/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattleArena[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_arena/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattlePyramid[] = INCGFX_U32("data/tilesets/secondary/battle_pyramid/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattlePyramid[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_pyramid/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MirageTower[] = INCGFX_U32("data/tilesets/secondary/mirage_tower/tiles.png", ".4bpp.fastSmol", "-num_tiles 420 -Wnum_tiles");

const u16 gTilesetPalettes_MirageTower[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirage_tower/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MossdeepGameCorner[] = INCGFX_U32("data/tilesets/secondary/mossdeep_game_corner/tiles.png", ".4bpp.fastSmol", "-num_tiles 95 -Wnum_tiles");

const u16 gTilesetPalettes_MossdeepGameCorner[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mossdeep_game_corner/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IslandHarbor[] = INCGFX_U32("data/tilesets/secondary/island_harbor/tiles.png", ".4bpp.fastSmol", "-num_tiles 503 -Wnum_tiles");

const u16 gTilesetPalettes_IslandHarbor[][16] =
{
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TrainerHill[] = INCGFX_U32("data/tilesets/secondary/trainer_hill/tiles.png", ".4bpp.fastSmol", "-num_tiles 374 -Wnum_tiles");

const u16 gTilesetPalettes_TrainerHill[][16] =
{
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_hill/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_NavelRock[] = INCGFX_U32("data/tilesets/secondary/navel_rock/tiles.png", ".4bpp.fastSmol", "-num_tiles 420 -Wnum_tiles");

const u16 gTilesetPalettes_NavelRock[][16] =
{
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleFrontierRankingHall[] = INCGFX_U32("data/tilesets/secondary/battle_frontier_ranking_hall/tiles.png", ".4bpp.fastSmol", "-num_tiles 136 -Wnum_tiles");

const u16 gTilesetPalettes_BattleFrontierRankingHall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_frontier_ranking_hall/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BattleTent[] = INCGFX_U32("data/tilesets/secondary/battle_tent/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattleTent[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_tent/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MysteryEventsHouse[] = INCGFX_U32("data/tilesets/secondary/mystery_events_house/tiles.png", ".4bpp.fastSmol", "-num_tiles 509 -Wnum_tiles");

const u16 gTilesetPalettes_MysteryEventsHouse[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mystery_events_house/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_UnionRoom[][16] =
{
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/union_room/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UnionRoom[] = INCGFX_U32("data/tilesets/secondary/union_room/tiles.png", ".4bpp.fastSmol");

#else

const u32 gTilesetTiles_Building_Frlg[] = INCGFX_U32("data/tilesets/primary/building_frlg/tiles.png", ".4bpp.smol");

const u16 gTilesetPalettes_Building_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building_frlg/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_GenericBuilding1[][16] =
{
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_1_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_GenericBuilding1[] = INCGFX_U32("data/tilesets/secondary/generic_building_1_frlg/tiles.png", ".4bpp.fastSmol");

const u32 gTilesetTiles_PalletTown[] = INCGFX_U32("data/tilesets/secondary/pallet_town_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PalletTown[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pallet_town_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ViridianCity[] = INCGFX_U32("data/tilesets/secondary/viridian_city_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ViridianCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_city_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PewterCity[] = INCGFX_U32("data/tilesets/secondary/pewter_city_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PewterCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_city_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CeruleanCity[] = INCGFX_U32("data/tilesets/secondary/cerulean_city_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CeruleanCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_city_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_LavenderTown[] = INCGFX_U32("data/tilesets/secondary/lavender_town_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_LavenderTown[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lavender_town_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_VermilionCity[] = INCGFX_U32("data/tilesets/secondary/vermilion_city_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_VermilionCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_city_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CeladonCity[] = INCGFX_U32("data/tilesets/secondary/celadon_city_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CeladonCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_city_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_FuchsiaCity[] = INCGFX_U32("data/tilesets/secondary/fuchsia_city_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_FuchsiaCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_city_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CinnabarIsland[] = INCGFX_U32("data/tilesets/secondary/cinnabar_island_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CinnabarIsland[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_island_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IndigoPlateau[] = INCGFX_U32("data/tilesets/secondary/indigo_plateau_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_IndigoPlateau[][16] =
{
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/indigo_plateau_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SaffronCity[] = INCGFX_U32("data/tilesets/secondary/saffron_city_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SaffronCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_city_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Building[] = INCGFX_U32("data/tilesets/primary/building/tiles.png", ".4bpp.smol", "-num_tiles 502 -Wnum_tiles");

const u16 gTilesetPalettes_Building[][16] =
{
    INCGFX_U16("data/tilesets/primary/building/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/building/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Mart[] = INCGFX_U32("data/tilesets/secondary/mart_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Mart[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mart_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonCenter_Frlg[] = INCGFX_U32("data/tilesets/secondary/pokemon_center_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PokemonCenter_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_center_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Cave_Frlg[] = INCGFX_U32("data/tilesets/secondary/cave_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Cave_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cave_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Museum[] = INCGFX_U32("data/tilesets/secondary/museum_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Museum[][16] =
{
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/museum_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CableClub_Frlg[] = INCGFX_U32("data/tilesets/secondary/cable_club_frlg/tiles.png", ".4bpp");

const u16 gTilesetPalettes_CableClub_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cable_club_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BikeShop_Frlg[] = INCGFX_U32("data/tilesets/secondary/bike_shop_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BikeShop_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bike_shop_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Lab_Frlg[] = INCGFX_U32("data/tilesets/secondary/lab_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Lab_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/lab_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_HoennBuilding[] = INCGFX_U32("data/tilesets/secondary/hoenn_building_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_HoennBuilding[][16] =
{
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hoenn_building_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_GameCorner[] = INCGFX_U32("data/tilesets/secondary/game_corner_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_GameCorner[][16] =
{
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/game_corner_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PewterGym[] = INCGFX_U32("data/tilesets/secondary/pewter_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PewterGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pewter_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CeruleanGym[] = INCGFX_U32("data/tilesets/secondary/cerulean_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CeruleanGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_VermilionGym[] = INCGFX_U32("data/tilesets/secondary/vermilion_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_VermilionGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vermilion_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CeladonGym[] = INCGFX_U32("data/tilesets/secondary/celadon_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CeladonGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/celadon_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_FuchsiaGym[] = INCGFX_U32("data/tilesets/secondary/fuchsia_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_FuchsiaGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fuchsia_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SaffronGym[] = INCGFX_U32("data/tilesets/secondary/saffron_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SaffronGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/saffron_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CinnabarGym[] = INCGFX_U32("data/tilesets/secondary/cinnabar_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CinnabarGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cinnabar_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ViridianGym[] = INCGFX_U32("data/tilesets/secondary/viridian_gym_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ViridianGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_gym_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SSAnne[] = INCGFX_U32("data/tilesets/secondary/ss_anne_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SSAnne[][16] =
{
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ss_anne_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ViridianForest[] = INCGFX_U32("data/tilesets/secondary/viridian_forest_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ViridianForest[][16] =
{
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/viridian_forest_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UnusedGatehouse1[] = INCGFX_U32("data/tilesets/secondary/unused_gatehouse_1_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_UnusedGatehouse1[][16] =
{
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_1_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_RockTunnel[] = INCGFX_U32("data/tilesets/secondary/rock_tunnel_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_RockTunnel[][16] =
{
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/rock_tunnel_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DiglettsCave[] = INCGFX_U32("data/tilesets/secondary/digletts_cave_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DiglettsCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/digletts_cave_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SeafoamIslands[] = INCGFX_U32("data/tilesets/secondary/seafoam_islands_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeafoamIslands[][16] =
{
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/seafoam_islands_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UnusedGatehouse2[] = INCGFX_U32("data/tilesets/secondary/unused_gatehouse_2_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_UnusedGatehouse2[][16] =
{
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/unused_gatehouse_2_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_CeruleanCave[] = INCGFX_U32("data/tilesets/secondary/cerulean_cave_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_CeruleanCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cerulean_cave_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_GenericBuilding2[] = INCGFX_U32("data/tilesets/secondary/generic_building_2_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_GenericBuilding2[][16] =
{
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/generic_building_2_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PowerPlant[] = INCGFX_U32("data/tilesets/secondary/power_plant_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PowerPlant[][16] =
{
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SeaCottage[] = INCGFX_U32("data/tilesets/secondary/sea_cottage_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeaCottage[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sea_cottage_frlg/palettes/15.pal", ".gbapal"),
};

// Shared by SilphCo
const u32 gTilesetTiles_Condominiums[] = INCGFX_U32("data/tilesets/secondary/condominiums_frlg/tiles.png", ".4bpp.fastSmol");

// Shared by SilphCo
const u16 gTilesetPalettes_Condominiums[][16] =
{
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/condominiums_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_UndergroundPath[] = INCGFX_U32("data/tilesets/secondary/underground_path_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_UndergroundPath[][16] =
{
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/underground_path_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonTower[] = INCGFX_U32("data/tilesets/secondary/pokemon_tower_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PokemonTower[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_tower_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SafariZoneBuilding[] = INCGFX_U32("data/tilesets/secondary/safari_zone_building_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SafariZoneBuilding[][16] =
{
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/safari_zone_building_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonMansion[] = INCGFX_U32("data/tilesets/secondary/pokemon_mansion_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PokemonMansion[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_mansion_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_RestaurantHotel[] = INCGFX_U32("data/tilesets/secondary/restaurant_hotel_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_RestaurantHotel[][16] =
{
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/restaurant_hotel_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_School[] = INCGFX_U32("data/tilesets/secondary/school_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_School[][16] =
{
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/school_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_FanClubDaycare[] = INCGFX_U32("data/tilesets/secondary/fan_club_daycare_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_FanClubDaycare[][16] =
{
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/fan_club_daycare_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BurgledHouse[] = INCGFX_U32("data/tilesets/secondary/burgled_house_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BurgledHouse[][16] =
{
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/burgled_house_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MtEmber[] = INCGFX_U32("data/tilesets/secondary/mt_ember_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MtEmber[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_ember_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_BerryForest[] = INCGFX_U32("data/tilesets/secondary/berry_forest_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BerryForest[][16] =
{
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/berry_forest_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_NavelRock_Frlg[] = INCGFX_U32("data/tilesets/secondary/navel_rock_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_NavelRock_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/navel_rock_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TanobyRuins[] = INCGFX_U32("data/tilesets/secondary/tanoby_ruins_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TanobyRuins[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_ruins_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SeviiIslands123[] = INCGFX_U32("data/tilesets/secondary/sevii_islands_123_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeviiIslands123[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_123_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SeviiIslands45[] = INCGFX_U32("data/tilesets/secondary/sevii_islands_45_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeviiIslands45[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_45_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SeviiIslands67[] = INCGFX_U32("data/tilesets/secondary/sevii_islands_67_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeviiIslands67[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands_67_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TrainerTower[] = INCGFX_U32("data/tilesets/secondary/trainer_tower_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TrainerTower[][16] =
{
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/trainer_tower_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IslandHarbor_Frlg[] = INCGFX_U32("data/tilesets/secondary/island_harbor_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_IslandHarbor_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/island_harbor_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PokemonLeague[] = INCGFX_U32("data/tilesets/secondary/pokemon_league_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PokemonLeague[][16] =
{
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/pokemon_league_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_HallOfFame[] = INCGFX_U32("data/tilesets/secondary/hall_of_fame_frlg/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_HallOfFame[][16] =
{
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/hall_of_fame_frlg/palettes/15.pal", ".gbapal"),
};

const u16 gTilesetPalettes_DepartmentStore[][16] =
{
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/department_store_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DepartmentStore[] = INCGFX_U32("data/tilesets/secondary/department_store_frlg/tiles.png", ".4bpp.fastSmol");

const u16 ALIGNED(4) gTilesetPalettes_General_Frlg[][16] =
{
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/general_frlg/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_General_Frlg[] = INCGFX_U32("data/tilesets/primary/general_frlg/tiles.png", ".4bpp.smol");

#endif // IS_FRLG

const u32 gTilesetTiles_OrchidCentre[] = INCGFX_U32("data/tilesets/secondary/orchid_centre/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_OrchidCentre[][16] =
{
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_centre/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChanguCafe[] = INCGFX_U32("data/tilesets/secondary/changu_cafe/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguCafe[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_cafe/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_OrchidMart[] = INCGFX_U32("data/tilesets/secondary/orchid_mart/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_OrchidMart[][16] =
{
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/orchid_mart/palettes/15.pal", ".gbapal"),
};

// Sevii Islands begin
const u32 gTilesetTiles_SeviiIslands[] = INCGFX_U32("data/tilesets/secondary/sevii_islands/tiles.png", ".4bpp.fastSmol", "-num_tiles 502 -Wnum_tiles");

const u16 gTilesetPalettes_SeviiIslands[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_islands/palettes/15.pal", ".gbapal"),
};
// Sevii Islands end

// Gateway interiors (dev_scripts/gateways/tileset.py)
const u32 gTilesetTiles_Gateway[] = INCGFX_U32("data/tilesets/secondary/gateway/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Gateway[][16] =
{
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gateway/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuPeak[] = INCGFX_U32("data/tilesets/secondary/kantu_peak/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuPeak[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_SenokoGym[] = INCGFX_U32("data/tilesets/secondary/senoko_gym/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_SenokoGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_WindPowerPlant[] = INCGFX_U32("data/tilesets/secondary/wind_power_plant/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_WindPowerPlant[][16] =
{
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/wind_power_plant/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_GavaniPath[] = INCGFX_U32("data/tilesets/secondary/gavani_path/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_GavaniPath[][16] =
{
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/gavani_path/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MtDrake[] = INCGFX_U32("data/tilesets/secondary/mt_drake/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_MtDrake[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mt_drake/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_FerrumShrine[] = INCGFX_U32("data/tilesets/secondary/ferrum_shrine/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_FerrumShrine[][16] =
{
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ferrum_shrine/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TiksiDesert[] = INCGFX_U32("data/tilesets/secondary/tiksi_desert/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_TiksiDesert[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_desert/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TiksiNorth[] = INCGFX_U32("data/tilesets/secondary/tiksi_north/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_TiksiNorth[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_north/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_RegolisShrine[] = INCGFX_U32("data/tilesets/secondary/regolis_shrine/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_RegolisShrine[][16] =
{
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/regolis_shrine/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MuralHall[] = INCGFX_U32("data/tilesets/secondary/mural_hall/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_MuralHall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mural_hall/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DrakeCamp[] = INCGFX_U32("data/tilesets/secondary/drake_camp/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_DrakeCamp[][16] =
{
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_camp/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TiksiSnow[] = INCGFX_U32("data/tilesets/secondary/tiksi_snow/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_TiksiSnow[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_snow/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_FrigoCave[] = INCGFX_U32("data/tilesets/secondary/frigo_cave/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_FrigoCave[][16] =
{
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/frigo_cave/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TiksiTemple[] = INCGFX_U32("data/tilesets/secondary/tiksi_temple/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_TiksiTemple[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tiksi_temple/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TanobyChamber[] = INCGFX_U32("data/tilesets/secondary/tanoby_chamber/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_TanobyChamber[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tanoby_chamber/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DrakeVents[] = INCGFX_U32("data/tilesets/secondary/drake_vents/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_DrakeVents[][16] =
{
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/drake_vents/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DesalinationPlant[] = INCGFX_U32("data/tilesets/secondary/desalination_plant/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DesalinationPlant[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_plant/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DesalinationRuin[] = INCGFX_U32("data/tilesets/secondary/desalination_ruin/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DesalinationRuin[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_ruin/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DesalinationSite[] = INCGFX_U32("data/tilesets/secondary/desalination_site/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DesalinationSite[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_site/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DesalinationRebuilt[] = INCGFX_U32("data/tilesets/secondary/desalination_rebuilt/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DesalinationRebuilt[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_rebuilt/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DesalinationMembranes[] = INCGFX_U32("data/tilesets/secondary/desalination_membranes/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DesalinationMembranes[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_membranes/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DesalinationBoiler[] = INCGFX_U32("data/tilesets/secondary/desalination_boiler/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DesalinationBoiler[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_boiler/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_DesalinationInside[] = INCGFX_U32("data/tilesets/secondary/desalination_inside/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_DesalinationInside[][16] =
{
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/desalination_inside/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PowerPlantOutside[] = INCGFX_U32("data/tilesets/primary/power_plant_outside/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_PowerPlantOutside[][16] =
{
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_outside/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PowerPlantTurbines[] = INCGFX_U32("data/tilesets/secondary/power_plant_outside/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_PowerPlantTurbines[][16] =
{
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_outside/palettes/15.pal", ".gbapal"),
};

// Sevii: Celio's Gym (dev_scripts/sevii/switchboard.py)
const u32 gTilesetTiles_SwitchboardGym[] = INCGFX_U32("data/tilesets/secondary/switchboard_gym/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SwitchboardGym[][16] =
{
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/switchboard_gym/palettes/15.pal", ".gbapal"),
};

// Sevii: Lostelle's Gym (dev_scripts/sevii/mirror_hall.py)
const u32 gTilesetTiles_MirrorHall[] = INCGFX_U32("data/tilesets/secondary/mirror_hall/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MirrorHall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/mirror_hall/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PowerPlantInside[] = INCGFX_U32("data/tilesets/secondary/power_plant_inside/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PowerPlantInside[][16] =
{
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_inside/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PowerPlantGantry[] = INCGFX_U32("data/tilesets/secondary/power_plant_gantry/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PowerPlantGantry[][16] =
{
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_gantry/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PowerPlantBasement[] = INCGFX_U32("data/tilesets/primary/power_plant_basement/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PowerPlantBasement[][16] =
{
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/primary/power_plant_basement/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_PowerPlantBasement2[] = INCGFX_U32("data/tilesets/secondary/power_plant_basement/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PowerPlantBasement2[][16] =
{
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/power_plant_basement/palettes/15.pal", ".gbapal"),
};

// Sevii: Janine's Gym (dev_scripts/sevii/bramble_garden.py)
const u32 gTilesetTiles_BrambleGarden[] = INCGFX_U32("data/tilesets/secondary/bramble_garden/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BrambleGarden[][16] =
{
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bramble_garden/palettes/15.pal", ".gbapal"),
};

// Sevii: Lorelei's Gym (dev_scripts/sevii/cold_count.py)
const u32 gTilesetTiles_ColdCount[] = INCGFX_U32("data/tilesets/secondary/cold_count/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ColdCount[][16] =
{
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/cold_count/palettes/15.pal", ".gbapal"),
};

// Sevii: Crag's Gym (dev_scripts/sevii/boulder_floors.py)
const u32 gTilesetTiles_BoulderFloors[] = INCGFX_U32("data/tilesets/secondary/boulder_floors/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BoulderFloors[][16] =
{
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/boulder_floors/palettes/15.pal", ".gbapal"),
};

// Sevii: Lucy's Gym on Six Island: the Battle Pike's tiles in other colours (dev_scripts/sevii/silk_curtains.py)
const u32 gTilesetTiles_SilkCurtains[] = INCGFX_U32("data/tilesets/secondary/silk_curtains/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SilkCurtains[][16] =
{
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/silk_curtains/palettes/15.pal", ".gbapal"),
};

// Sevii: Morty's Gym (dev_scripts/sevii/vault.py)
const u32 gTilesetTiles_Vault[] = INCGFX_U32("data/tilesets/secondary/vault/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_Vault[][16] =
{
    INCGFX_U16("data/tilesets/secondary/vault/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/vault/palettes/15.pal", ".gbapal"),
};

// Sevii: the punks' den in the old Rocket Warehouse (dev_scripts/sevii/punks.py)
const u32 gTilesetTiles_PunkDen[] = INCGFX_U32("data/tilesets/secondary/punk_den/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_PunkDen[][16] =
{
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/punk_den/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuFallsDigging[] = INCGFX_U32("data/tilesets/secondary/kantu_falls_digging/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuFallsDigging[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_digging/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuFallsBuilding[] = INCGFX_U32("data/tilesets/secondary/kantu_falls_building/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuFallsBuilding[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_building/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuFallsRiver[] = INCGFX_U32("data/tilesets/secondary/kantu_falls_river/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuFallsRiver[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_river/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuFallsCentre[] = INCGFX_U32("data/tilesets/secondary/kantu_falls_centre/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuFallsCentre[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_centre/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TosaReserveWells[] = INCGFX_U32("data/tilesets/secondary/tosa_reserve_wells/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TosaReserveWells[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_reserve_wells/palettes/15.pal", ".gbapal"),
};

// Sevii: Lance's Gym (dev_scripts/sevii/quiet_walk.py)
const u32 gTilesetTiles_QuietWalk[] = INCGFX_U32("data/tilesets/secondary/quiet_walk/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_QuietWalk[][16] =
{
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/quiet_walk/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TrainCarriage[] = INCGFX_U32("data/tilesets/secondary/train_carriage/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TrainCarriage[][16] =
{
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/train_carriage/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuPeakMelting[] = INCGFX_U32("data/tilesets/secondary/kantu_peak_melting/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuPeakMelting[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_peak_melting/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuCaveIce[] = INCGFX_U32("data/tilesets/secondary/kantu_cave_ice/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuCaveIce[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_ice/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuCaveOpened[] = INCGFX_U32("data/tilesets/secondary/kantu_cave_opened/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuCaveOpened[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_cave_opened/palettes/15.pal", ".gbapal"),
};

// Sevii: the whirlpools round the Bronze Shrine, and the shrine (dev_scripts/sevii/whirlpool.py)
const u32 gTilesetTiles_SeviiWhirl[] = INCGFX_U32("data/tilesets/secondary/sevii_whirl/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeviiWhirl[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_whirl/palettes/15.pal", ".gbapal"),
};

// Sevii: Lavaridge's, for Ember Vents, the Tin Shrine and Magma Pass, with a tin shrine (dev_scripts/sevii/phase11.py)
const u32 gTilesetTiles_SeviiEmber[] = INCGFX_U32("data/tilesets/secondary/sevii_ember/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeviiEmber[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_ember/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_KantuFallsVisitorCentre[] = INCGFX_U32("data/tilesets/secondary/kantu_falls_visitor_centre/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_KantuFallsVisitorCentre[][16] =
{
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/kantu_falls_visitor_centre/palettes/15.pal", ".gbapal"),
};

// Sevii: Eight Island: a copy of gTileset_SeviiIslands with the owner's palms and the Fossil Lab (dev_scripts/eight_island/install_e1.py)
const u32 gTilesetTiles_EightIsland[] = INCGFX_U32("data/tilesets/secondary/eight_island/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_EightIsland[][16] =
{
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/eight_island/palettes/15.pal", ".gbapal"),
};

// Sevii: the owner's pieces for the longer sea routes, at half size (dev_scripts/sevii_sea_routes/install.py)
const u32 gTilesetTiles_SeviiSea[] = INCGFX_U32("data/tilesets/secondary/sevii_sea/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_SeviiSea[][16] =
{
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/sevii_sea/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IndustrialParkUnit2[] = INCGFX_U32("data/tilesets/secondary/industrial_park_unit2/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_IndustrialParkUnit2[][16] =
{
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit2/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IndustrialParkUnit4[] = INCGFX_U32("data/tilesets/secondary/industrial_park_unit4/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_IndustrialParkUnit4[][16] =
{
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit4/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IndustrialParkUnit3[] = INCGFX_U32("data/tilesets/secondary/industrial_park_unit3/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_IndustrialParkUnit3[][16] =
{
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit3/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IndustrialParkUnit1Office[] = INCGFX_U32("data/tilesets/secondary/industrial_park_unit1office/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_IndustrialParkUnit1Office[][16] =
{
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1office/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_IndustrialParkUnit1[] = INCGFX_U32("data/tilesets/secondary/industrial_park_unit1/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_IndustrialParkUnit1[][16] =
{
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/industrial_park_unit1/palettes/15.pal", ".gbapal"),
};

// Sevii: the Battle Garden's gardens (dev_scripts/battle_garden/install_gardens.py)
const u32 gTilesetTiles_BattleGarden[] = INCGFX_U32("data/tilesets/secondary/battle_garden/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattleGarden[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden/palettes/15.pal", ".gbapal"),
};

// Sevii: the Battle Garden's gardens (dev_scripts/battle_garden/install_gardens.py)
const u32 gTilesetTiles_BattleGardenPavilion[] = INCGFX_U32("data/tilesets/secondary/battle_garden_pavilion/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BattleGardenPavilion[][16] =
{
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/battle_garden_pavilion/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipHold[] = INCGFX_U32("data/tilesets/secondary/matt_ship_hold/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipHold[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_hold/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipEngineroom[] = INCGFX_U32("data/tilesets/secondary/matt_ship_engineroom/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipEngineroom[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_engineroom/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipPumproom[] = INCGFX_U32("data/tilesets/secondary/matt_ship_pumproom/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipPumproom[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_pumproom/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipPassage[] = INCGFX_U32("data/tilesets/secondary/matt_ship_passage/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipPassage[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_passage/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipCabins[] = INCGFX_U32("data/tilesets/secondary/matt_ship_cabins/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipCabins[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_cabins/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipCanteen[] = INCGFX_U32("data/tilesets/secondary/matt_ship_canteen/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipCanteen[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_canteen/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipBridge[] = INCGFX_U32("data/tilesets/secondary/matt_ship_bridge/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipBridge[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_bridge/palettes/15.pal", ".gbapal"),
};

// Orchid: Bura City's copy of gTileset_TosaPort with the TV studio; dev_scripts/tv_studio/install.py
const u32 gTilesetTiles_BuraCity[] = INCGFX_U32("data/tilesets/secondary/bura_city/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BuraCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_city/palettes/15.pal", ".gbapal"),
};

// Orchid: inside the Bura City TV studio; dev_scripts/tv_studio/install.py
const u32 gTilesetTiles_TVStudio[] = INCGFX_U32("data/tilesets/secondary/tv_studio/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_TVStudio[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tv_studio/palettes/15.pal", ".gbapal"),
};

// Orchid: Changu City's copy of gTileset_TosaPort with City Hall; dev_scripts/g3_city_hall/install.py
const u32 gTilesetTiles_ChanguCity[] = INCGFX_U32("data/tilesets/secondary/changu_city/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguCity[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city/palettes/15.pal", ".gbapal"),
};

// Orchid: Inside Changu City Hall (primary gTileset_Building); dev_scripts/g3_city_hall/install.py
const u32 gTilesetTiles_ChanguCityHall[] = INCGFX_U32("data/tilesets/secondary/changu_city_hall/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_ChanguCityHall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/changu_city_hall/palettes/15.pal", ".gbapal"),
};

// Orchid G4: inside the Bura City library (primary gTileset_Building); dev_scripts/g4_bura_library/install.py
const u32 gTilesetTiles_BuraLibrary[] = INCGFX_U32("data/tilesets/secondary/bura_library/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_BuraLibrary[][16] =
{
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/bura_library/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MattShipDeck[] = INCGFX_U32("data/tilesets/secondary/matt_ship_deck/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_MattShipDeck[][16] =
{
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/matt_ship_deck/palettes/15.pal", ".gbapal"),
};

// The Night Safari's trails (dev_scripts/night_safari/install.py)
const u32 gTilesetTiles_NightSafari[] = INCGFX_U32("data/tilesets/secondary/night_safari/tiles.png", ".4bpp.fastSmol");

const u16 gTilesetPalettes_NightSafari[][16] =
{
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/night_safari/palettes/15.pal", ".gbapal"),
};

// Orchid G15: Holon Village's stone-brick town, a copy of gTileset_Holon (dev_scripts/g15_holon/inst_village.py)
const u32 gTilesetTiles_HolonVillage[] = INCGFX_U32("data/tilesets/secondary/holon_village/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_HolonVillage[][16] =
{
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_village/palettes/15.pal", ".gbapal"),
};

// Orchid G15: HolonCrystalCave, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_caves.py)
const u32 gTilesetTiles_HolonCrystal[] = INCGFX_U32("data/tilesets/secondary/holon_crystal/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_HolonCrystal[][16] =
{
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_crystal/palettes/15.pal", ".gbapal"),
};

// Orchid G15: HolonDragonsHollow, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_caves.py)
const u32 gTilesetTiles_HolonHollow[] = INCGFX_U32("data/tilesets/secondary/holon_hollow/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_HolonHollow[][16] =
{
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_hollow/palettes/15.pal", ".gbapal"),
};

// Orchid G15: HolonStrangeCave, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_caves.py)
const u32 gTilesetTiles_HolonStrange[] = INCGFX_U32("data/tilesets/secondary/holon_strange/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_HolonStrange[][16] =
{
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/holon_strange/palettes/15.pal", ".gbapal"),
};

// Orchid G15: Ashfall Cave, a copy of gTileset_Cave (dev_scripts/g15_holon/inst_ashfall.py)
const u32 gTilesetTiles_Ashfall[] = INCGFX_U32("data/tilesets/secondary/ashfall/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_Ashfall[][16] =
{
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/ashfall/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_MeteorCrater[] = INCGFX_U32("data/tilesets/secondary/meteor_crater/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_MeteorCrater[][16] =
{
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/meteor_crater/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_Galangal[] = INCGFX_U32("data/tilesets/secondary/galangal/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_Galangal[][16] =
{
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/galangal/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_ChallengersCliff[] = INCGFX_U32("data/tilesets/secondary/challengers_cliff/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_ChallengersCliff[][16] =
{
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/challengers_cliff/palettes/15.pal", ".gbapal"),
};

const u32 gTilesetTiles_TosaRoutes[] = INCGFX_U32("data/tilesets/secondary/tosa_routes/tiles.png", ".4bpp.fastSmol");
const u16 gTilesetPalettes_TosaRoutes[][16] =
{
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/00.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/01.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/02.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/03.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/04.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/05.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/06.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/07.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/08.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/09.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/10.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/11.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/12.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/13.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/14.pal", ".gbapal"),
    INCGFX_U16("data/tilesets/secondary/tosa_routes/palettes/15.pal", ".gbapal"),
};
