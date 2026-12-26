"""Every place on each region map, and whether it has a map preview picture (and so a save slot for 'visited').

python3 dev_scripts/townmap_previews/inventory.py [--md OUT.md]
"""
import json, os, re, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
LAYOUTS = [
    ("Tosa", "region_map_layout.h"),
    ("Tiksi", "region_map_layout_tiksi.h"),
    ("Sevii 1-3", "region_map_layout_sevii123.h"),
    ("Sevii 4-5", "region_map_layout_sevii45.h"),
    ("Sevii 6-7", "region_map_layout_sevii67.h"),
    ("Voyages (Eon, Holon, Sinnoh)", "region_map_layout_voyages.h"),
]


def names():
    d = json.load(open(os.path.join(ROOT, "src/data/region_map/region_map_sections.json")))
    return {m["id"]: m.get("name", "") for m in d["map_sections"]}


def previews():
    """MPS id -> (mapsec, byMap, custom name)"""
    src = open(os.path.join(ROOT, "src/map_preview_screen.c")).read()
    out = {}
    for m in re.finditer(r"\n    \[(MPS_\w+)\] = \{(.*?)\n    \}", src, re.S):
        body = m.group(2)
        sec = re.search(r"\.mapsec = (MAPSEC_\w+)", body).group(1)
        by = ".byMap = TRUE" in body
        nm = re.search(r'\.name = COMPOUND_STRING\("([^"]*)"\)', body)
        out[m.group(1)] = (sec, by, nm.group(1) if nm else None)
    return out


def layout_sections(fn):
    src = open(os.path.join(ROOT, "src/data/region_map", fn)).read()
    seen, order = set(), []
    for block in re.split(r"static const mapsec_u8_t ", src)[1:]:
        for s in re.findall(r"MAPSEC_\w+", block):
            if s != "MAPSEC_NONE" and s not in seen:
                seen.add(s); order.append(s)
    return order


def main():
    nm, pv = names(), previews()
    bysec = {}
    for k, (sec, by, cname) in pv.items():
        bysec.setdefault(sec, []).append((k, by, cname))
    lines, total, with_pic = [], 0, 0
    for region, fn in LAYOUTS:
        secs = layout_sections(fn)
        lines.append("\n## %s (%d places)\n" % (region, len(secs)))
        lines.append("| Map section | Name | Picture |")
        lines.append("|---|---|---|")
        for s in secs:
            total += 1
            own = [k for k, by, _ in bysec.get(s, []) if not by]
            inside = [(k, c) for k, by, c in bysec.get(s, []) if by]
            if own:
                with_pic += 1
                pic = own[0]
            elif inside:
                pic = "none of its own; inside it: " + ", ".join(c or k for k, c in inside)
            else:
                pic = "none"
            lines.append("| %s | %s | %s |" % (s, nm.get(s, "?"), pic))
    head = "# Town Map places and their preview pictures\n\n%d places on the maps, %d with a picture of their own.\n" % (total, with_pic)
    text = head + "\n".join(lines) + "\n"
    if "--md" in sys.argv:
        open(sys.argv[sys.argv.index("--md") + 1], "w").write(text)
    print(text)


if __name__ == "__main__":
    main()
