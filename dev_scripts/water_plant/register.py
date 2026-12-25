"""Tell the game about the water plant's tilesets and layouts. Safe to run again: what's there already is left alone.
usage, from the repo root: python3 dev_scripts/water_plant/register.py"""
import json
import re

SETS = {
    "kantu_falls_digging": "The water plant at Kantu Falls (dev_scripts/water_plant/install_site.py): gTileset_TosaReserveShrines as that map uses it, with the site at stages 2 and 3",
    "kantu_falls_building": "The same at stage 4", "kantu_falls_river": "The same at stages 5 and 6", "kantu_falls_centre": "The same at stage 7, the visitor centre",
    "tosa_reserve_wells": "The Reserve's wells (dev_scripts/water_plant/install_site.py): gTileset_TosaReserve as North Tosa Reserve uses it, with the wells at every stage",
    "kantu_cave_ice": "Kantu Cave's three new rooms (dev_scripts/water_plant/install_cave.py): the blocks of gTileset_Cave they use, with heaters, warm pools, icicles and the Spring",
    "kantu_cave_opened": "Kantu Cave's first room from stage 5 (dev_scripts/water_plant/install_cave.py): the blocks of gTileset_Cave it uses, with the opening melted in its back wall and Team Torrent's machines",
    "kantu_falls_visitor_centre": "The visitor centre's room at Kantu Falls (dev_scripts/water_plant/install_centre.py): sheet 14, with the right half of the back wall bare for Professor Palm's findings",
    "kantu_peak_melting": "Kantu Peak at stage 5 (dev_scripts/water_plant/install_site.py): gTileset_KantuPeak, with the ice caps melting",
}
MAPS = {"KantuFalls": (65, 84, {"Pegs": "kantu_falls_digging", "Digging": "kantu_falls_digging", "Building": "kantu_falls_building", "WarmRiver": "kantu_falls_river", "Stopped": "kantu_falls_river", "Centre": "kantu_falls_centre"}),
        "NorthTosaReserve": (40, 100, {k: "tosa_reserve_wells" for k in ("Pegs", "Digging", "Wells", "WarmPonds", "FilledIn")}),
        "KantuPeak": (58, 60, {"Melting": "kantu_peak_melting"}),
        "KantuCave": (None, None, {"Galleries": "kantu_cave_ice", "MeltHall": "kantu_cave_ice", "Spring": "kantu_cave_ice", "Opened": "kantu_cave_opened"}),
        "KantuFalls ": (None, None, {"VisitorCentre": "kantu_falls_visitor_centre"})}                      # the space: one more key for the same map's rooms
ROOM_SIZES = {"Galleries": (27, 33), "MeltHall": (35, 33), "Spring": (23, 26), "Opened": (19, 16), "VisitorCentre": (21, 16)}         # the cave's rooms, as melt_hall.py and cave.py draw them
camel = lambda s: "".join(w.title() for w in s.split("_"))
snake = lambda s: re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", s).upper()


def add(path, mark, text, before=None):
    t = open(path).read()
    if mark in t:
        return
    t = t.replace(before, text + before, 1) if before else t.rstrip("\n") + "\n" + text
    open(path, "w").write(t)
    print(path, mark)


def main():
    import os
    d = "src/data/tilesets/"
    for s, why in SETS.items():
        if not os.path.isdir("data/tilesets/secondary/" + s):
            continue
        n, f = camel(s), "data/tilesets/secondary/" + s
        add(d + "graphics.h", "gTilesetTiles_%s[]" % n, '\nconst u32 gTilesetTiles_%s[] = INCGFX_U32("%s/tiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_%s[][16] =\n{\n%s};\n' % (
            n, f, n, "".join('    INCGFX_U16("%s/palettes/%02d.pal", ".gbapal"),\n' % (f, i) for i in range(16))))
        add(d + "metatiles.h", "gMetatiles_%s[]" % n, '\nconst u16 gMetatiles_%s[] = INCBIN_U16("%s/metatiles.bin");\nconst u16 gMetatileAttributes_%s[] = INCBIN_U16("%s/metatile_attributes.bin");\n' % (n, f, n, f))
        add(d + "headers.h", "gTileset_%s =" % n, "\n// %s\nconst struct Tileset gTileset_%s =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_%s,\n    .palettes = gTilesetPalettes_%s,\n"
            "    .metatiles = gMetatiles_%s,\n    .metatileAttributes = gMetatileAttributes_%s,\n    .callback = NULL,\n};\n" % (why, n, n, n, n, n))
        add("include/tilesets.h", "gTileset_%s;" % n, "extern const struct Tileset gTileset_%s;\n" % n, "\n#endif //GUARD_tilesets_H")
    p = "data/layouts/layouts.json"
    t = open(p).read()
    have = {l.get("id") for l in json.loads(t)["layouts"]}
    for m, (w, h, looks) in MAPS.items():
        for k, s in looks.items():
            m = m.strip()
            i, f = "LAYOUT_%s_%s" % (snake(m), snake(k)), "data/layouts/%s_%s" % (m, k)
            if i in have or not os.path.isdir(f):
                continue
            ww, hh = (w, h) if w else ROOM_SIZES[k]
            e = {"id": i, "name": "%s_%s_Layout" % (m, k), "width": ww, "height": hh, "primary_tileset": "gTileset_General", "secondary_tileset": "gTileset_" + camel(s), "border_filepath": f + "/border.bin", "blockdata_filepath": f + "/map.bin", "layout_version": "emerald"}
            t = t.rstrip()
            assert t.endswith("}\n  ]\n}")
            t = t[:-len("\n  ]\n}")] + ",\n" + "\n".join("    " + q for q in json.dumps(e, indent=2).split("\n")) + "\n  ]\n}\n"
            print(i)
    json.loads(t)
    open(p, "w").write(t)


if __name__ == "__main__":
    main()
