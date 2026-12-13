"""Before/after sheets for art_depth.py. Writes only to ./out; every picture is rendered from packed tiles."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kit                                                            # noqa: E402
import art_depth                                                      # noqa: E402
import export_tileset as E                                            # noqa: E402
import test_map as T                                                  # noqa: E402
from art_depth import depth                                           # noqa: E402
from PIL import Image                                                 # noqa: E402

NPC = T.PEOPLE, T.PALS
PLAYER = ("brendan/walking.png", "brendan.pal")


def packed(legends, defs):
    p = kit.Packer(legends)
    return (p, *p.pack(defs))


def grid(pk, rows, people=()):
    im = Image.new("RGBA", (16 * max(len(r) for r in rows), 16 * len(rows)), (0, 0, 0, 255))
    for y, r in enumerate(rows):
        for x, lab in enumerate(r):
            im.alpha_composite(pk[0].render_metatile(pk[1][E.LABELS.index(lab)]), (x * 16, y * 16))
    for x, y, frame in people:
        im.alpha_composite(kit.sprite(T.PEOPLE + PLAYER[0], T.PALS + PLAYER[1], frame), (x * 16, y * 16 - 16))
    return im


def room(pk, box=None, thawed=False):
    people = [("team_aqua/aqua_member_m.png", "npc_4.pal", 0, T.NPCS["grunt1"], False),
              ("team_aqua/aqua_member_f.png", "npc_4.pal", 2, T.NPCS["grunt2"], True),
              ("team_aqua/aqua_member_m.png", "npc_4.pal", 2, T.NPCS["grunt3"], True),
              ("team_aqua/aqua_member_f.png", "npc_4.pal", 2, T.NPCS["grunt4"], False),
              ("scientist_1.png", "npc_4.pal", 1, T.NPCS["aide"], False), ("wally.png", "npc_2.pal", 1, T.NPCS["haru"], False),
              (*PLAYER, 0, (14, 12), False), (*PLAYER, 0, (10, 31), False)]
    im = T.render(pk[0], pk[1], E.ID, thawed, people)
    return im.crop(box) if box else im


def cam(pk, cx, cy, thawed=False):
    x, y = max(0, min(T.W * 16 - 240, cx * 16 - 112)), max(0, min(T.H * 16 - 160, cy * 16 - 72))
    return room(pk, (x, y, x + 240, y + 160), thawed)


H = lambda c, row, n, mid="": [f"{c}_H_{row}_L"] + [f"{c}_H_{row}_M{mid if i == 1 else ''}" for i in range(n - 2)] + [f"{c}_H_{row}_R"]  # noqa: E731
BOXES = [["Floor"] * 11,
         ["Floor"] + H("Navy", "Top", 4, "_Frost") + ["Floor_ShadeW", "Green_V_Top_L", "Green_V_Top_R", "Floor_ShadeW", "Floor", "Floor"],
         ["Floor"] + H("Navy", "Mid", 4) + ["Floor_ShadeW", "Green_V_Mid_L_Frost", "Green_V_Mid_R", "Floor_ShadeW", "Floor", "Floor"],
         ["Floor"] + H("Navy", "Bot", 4, "_Icicles") + ["Floor_ShadeW", "Green_V_FaceA_L", "Green_V_FaceA_R", "Floor_ShadeW", "Floor", "Floor"],
         ["Floor"] + ["Floor_ShadeN"] * 4 + ["Floor", "Green_V_FaceB_L", "Green_V_FaceB_R", "Floor_ShadeW", "Floor", "Floor"],
         H("Rust", "Top", 5, "_Frost") + H("Amber", "Top", 4) + ["Floor_ShadeW", "Floor"],
         H("Rust", "Bot", 5, "_Label") + H("Amber", "Bot", 4, "_Icicles") + ["Floor_ShadeW", "Floor"],
         ["Floor_ShadeN"] * 9 + ["Floor"] * 2]
PROPS = [["Floor", "Floor", "Floor", "Floor", "Floor", "Floor", "Floor"],
         ["Crate", "Crate", "Barrel", "FishBoxes", "FishBoxes", "IceBlock", "Cone"],
         ["Floor", "WetSign", "Floor", "Console_On", "Floor", "Console_Off", "Floor"],
         ["Crate", "Floor", "Barrel", "Floor", "Gate", "Floor", "Floor"],
         ["Ice", "Ice_B", "Ice", "Ice", "Ice_B", "Ice", "Ice"],
         ["Crate_OnIce", "IceBlock_OnIce", "Ice", "Barrel_OnIce", "Cone_OnIce", "Ice_B", "Ice"]]
WALLS = [["Cap_NW"] + ["Cap_N"] * 9 + ["Cap_NE"],
         ["Cap_W", "Wall_Upper", "Wall_Pipes_Upper", "Wall_Pipes_Upper", "Wall_Frost_Upper", "Wall_Vent_Upper_L", "Wall_Vent_Upper_R",
          "Wall_Upper", "Wall_Gauge_Upper", "Wall_Pipes_Upper", "Cap_E"],
         ["Cap_W", "Wall_Lower", "Wall_Pipes_Lower", "Wall_Pipes_Lower", "Wall_Frost_Lower", "Wall_Vent_Lower_L", "Wall_Vent_Lower_R",
          "Wall_Lower", "Wall_Gauge_Lower", "Wall_Pipes_Lower", "Cap_E"],
         ["Cap_W"] + ["Floor_ShadeN"] * 9 + ["Cap_E"], ["Cap_W"] + ["Floor"] * 9 + ["Cap_E"], ["Cap_SW"] + ["Cap_S"] * 9 + ["Cap_SE"]]

if __name__ == "__main__":
    os.makedirs(kit.OUT, exist_ok=True)
    A0 = __import__("art_interior")
    packs = [packed(A0.LEGENDS, E.metatile_defs()), packed(art_depth.LEGENDS, E.DEFS)]
    for n, p in zip(("before", "after"), packs):
        print(f"{n:7s} tiles {p[0].bank.new_count + 1} of 512, metatiles {len(p[1])}, colours",
              {k: len(v) - 1 for k, v in p[0].palettes.items()})
    assert packs[0][2] == packs[1][2], "attributes changed"
    print("changed floors:", [m.label for i, m in enumerate(E.DEFS) if m.group == "floors" and
          packs[0][0].render_metatile(packs[0][1][i]).tobytes() != packs[1][0].render_metatile(packs[1][1][i]).tobytes()] or "none")

    def save(name, title, sub, cells, scale):
        depth.sheet(title, sub, cells, scale).save(os.path.join(kit.OUT, name))
    save("mockup_0_room.png", "Cold Storage: the whole room", "the real map, rendered from packed tiles, 2x", [("", [room(p) for p in packs])], 2)
    save("mockup_1_containers.png", "Containers", "same cells, real floor tiles, player for scale, 4x",
         [("", [grid(p, BOXES, [(5, 4, 0), (9, 7, 0)]) for p in packs])], 4)
    save("mockup_2_props.png", "Loose props", "on deck and on ice, 5x", [("", [grid(p, PROPS, [(4, 2, 0), (2, 5, 0)]) for p in packs])], 5)
    save("mockup_3_walls.png", "Walls", "4x", [("", [grid(p, WALLS, [(3, 4, 0)]) for p in packs])], 4)
    save("mockup_4_screens.png", "On the game screen", "240x160, 3x", [(c, [cam(p, *a) for p in packs]) for c, a in
         (("Boss room", (10, 5)), ("Console and gate", (12, 12)), ("Maze", (13, 22)))], 3)
