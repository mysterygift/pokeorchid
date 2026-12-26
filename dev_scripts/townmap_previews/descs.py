"""Reads the owner's descriptions file (descriptions.md) and checks each one fits the Town Map's boxes.

python3 descs.py            -> a line per place that is too long, missing or extra; exit 1 if any
python3 descs.py --all      -> every place with its line counts

descriptions.md: a "## Region" heading, then for each place a "### Place name (MAPSEC_ID)" heading and its text
as one paragraph. Anything else (notes, blank lines) is ignored.
"""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "orchid_ui"))
import gamefont  # noqa: E402

FILE = os.path.join(HERE, "descriptions.md")

# the boxes (mockup.py): A, the side card, small font 108 px; B, the panel, normal font 226 px
A_WIDTH, A_FONT, A_LINES_PIC, A_LINES_TEXT = 108, "small", 5, 9
B_WIDTH, B_FONT, B_LINES = 226, "normal", 3


def load(path=FILE):
    """[(region, name, mapsec, text)] in file order"""
    out, region, cur = [], None, None
    for line in open(path, encoding="utf-8"):
        line = line.rstrip("\n")
        m = re.match(r"^## (.+)$", line)
        if m:
            region, cur = m.group(1).strip(), None
            continue
        m = re.match(r"^### (.+?) \((MAPSEC_\w+)\)\s*$", line)
        if m:
            cur = [region, m.group(1).strip(), m.group(2), ""]
            out.append(cur)
            continue
        if cur is not None and line.strip() and not line.startswith(("#", ">", "<!--")):
            cur[3] = (cur[3] + " " + line.strip()).strip()
    return [tuple(x) for x in out]


def wrap(s, width, font):
    lines, cur = [], ""
    for w in s.split():
        t = (cur + " " + w).strip()
        if gamefont.text_width(t, font) <= width:
            cur = t
        else:
            lines.append(cur)
            cur = w
    if cur:
        lines.append(cur)
    return lines


def fits(text, has_picture):
    """layout B (the owner's pick, 2026-12-26) is the one built; A's line count is shown for reference only"""
    a = len(wrap(text, A_WIDTH, A_FONT))
    b = len(wrap(text, B_WIDTH, B_FONT))
    return a, b, b <= B_LINES


def main():
    sys.path.insert(0, HERE)
    import inventory
    pv = inventory.previews()
    pictured = {sec for sec, by, _ in pv.values() if not by}
    on_maps = []
    for _, fn in inventory.LAYOUTS:
        on_maps += inventory.layout_sections(fn)
    entries = load()
    bad = 0
    seen = set()
    for region, name, sec, text in entries:
        if sec in seen:
            print("TWICE   %s %s" % (sec, name)); bad += 1
        seen.add(sec)
        a, b, ok = fits(text, sec in pictured)
        flags = []
        if not ok:
            flags.append("TOO LONG")
        if "!" in text:
            flags.append("EXCLAMATION")
        if not text:
            flags.append("EMPTY")
        if sec not in on_maps:
            flags.append("NOT ON A MAP")
        if flags or "--all" in sys.argv:
            print("%-14s A%d B%d %3d  %-30s %s" % (",".join(flags) or "ok", a, b, len(text), sec, name))
        bad += bool(flags)
    for sec in on_maps:
        if sec not in seen:
            print("MISSING %s" % sec); bad += 1
    total = sum(len(t) + 1 for *_, t in entries)
    print("%d places, %d bytes of text, %d problems" % (len(entries), total, bad))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
