"""The three tilesets: which palettes and which pieces each holds."""
import art_base
import art_cargo
import art_tower
import carried
from kit import Art, CARGO, HIDDEN, Pack, Piece, TOWER

SHARED = {"big crate", "carton pile", "drum, blue", "drum, orange", "lockers", "mesh h", "mesh post", "mesh v", "mesh gate",
          "mesh tl", "mesh tr", "mesh bl", "mesh br", "carton", "open carton", "loaded pallet",
          "pallet", "Pokémon carrier", "sacks", "racking a", "floor hatch, shut"}                          # cargo pieces the base uses too
FROM_TOWER = {"console l", "console radar", "console list", "console map", "console radio", "console r", "rack a", "rack b",
              "chair up", "chair down", "chair left", "chair right", "filing cabinet", "bin"}
AT_BASE_WALL = {"holding tank", "generator", "vault", "base lockers", "base big crate", "base loaded pallet", "base rack a",
                "base rack b", "base filing cabinet", "base racking a", "base carton pile"}
CRATES = ("crate 621", "crate 590", "crate 598", "crate 591", "crate 606")


def against(pieces, names, wall, floor, tag):
    """the same props standing against a wall: their top row sits on the wall's lower half instead of the floor"""
    return [Piece(x.name + tag, x.art, [(wall, 1), (floor, 0)], solid=x.solid, group=x.group) for x in pieces
            if x.name in names]


def cargo():
    p = Pack(CARGO)
    return p, [p.add(x) and x for x in carried.pieces() + art_cargo.pieces()
              + against(art_cargo.pieces(), {"charger", "lockers", "carton pile", "big crate",
                                             "loaded pallet", "racking a", "racking b"}, "wall", "tarmac", " | wall")]


def tower():
    p = Pack(TOWER)
    old = {x.name: x for x in carried.pieces()}
    ps = art_tower.pieces() + [Piece("mat " + s, old["mat " + s].art, "lino", solid=False, group="tower shell") for s in "lr"]
    mat = Art()                                                                  # one cell: the two ends of the exit mat
    mat.px = [a[:8] + b[8:] for a, b in zip(old["mat l"].art.px, old["mat r"].art.px)]
    ps.append(Piece("car mat", mat, [("car floor", 2)], solid=False, group="inside the lift"))
    ps += against(art_tower.pieces(), {"plant", "model plane", "sofa"}, "hall wall", "lino, shade", " | wall")
    ps += against(art_tower.pieces(), {"rack a", "rack b", "weather post", "water cooler", "bookshelf", "filing cabinet",
                                       "coffee bar"}, "hall wall", "carpet, shade", " | wall")
    more = art_tower.either_floor()                                              # last, so the pieces before keep their ids
    ps += more
    for floor in ("carpet", "lino"):
        ps += against(more, {n + " | " + floor for n in ("sofa", "plant", "model plane", "bookshelf", "coffee bar")},
                      "hall wall", floor + ", shade", ", wall")
    ps += against(art_tower.pieces(), {"binoculars"}, "hall wall", "carpet, shade", " | wall")
    return p, [p.add(x) and x for x in ps]


def base():
    p = Pack(HIDDEN)
    ps = art_base.pieces(SHARED)
    ps += [Piece("base " + n, art_base.recast(x.art), "plates", group="from the warehouse")
           for n, x in ((x.name, x) for x in carried.pieces()) if n in CRATES]
    for x in art_tower.pieces():                                                 # screens and racks, same as upstairs
        if x.name in FROM_TOWER:
            ps.append(Piece("base " + x.name, art_base.recast(x.art), "plates", solid=x.solid, over=x.over, group="from the tower"))
    ps += against(ps, AT_BASE_WALL, "base wall, plain", "plates", " | wall")
    return p, [p.add(x) and x for x in ps]
