"""
Round 2: the owner's picks (1A, 2B as "Triumph", 3B, 5B, 6B, 8B) plus new options for 4 (mud, earth) and 7 (plain).
None of the picks is green, so the two greens in the shared palette become two mud browns.
Nothing here writes to the game.

usage (repo root): .venv/bin/python -B dev_scripts/gym_badges/picks.py
"""
import os
from PIL import Image, ImageDraw
import badges as S

S.PAL[11] = ("n", (208, 152, 96))
S.PAL[12] = ("N", (88, 56, 32))
S.IDX.clear()
S.IDX.update({c: i for i, (c, _) in enumerate(S.PAL)})

MUD = {}
MUD["Silt"] = ["""
......nn......
....nnnnnn....
..nnWnnnnnnn..
nnnWnnBnnnnnnn
nnnBnnnnnnnnBB
BnnnnnnnBnnBBN
BBBnnnnnnBBBNN
BBBBBnnBBBNNNN
NNBBBBBBNNNNYY
NNNNBBBNNNYYYB
YYNNNNNNYYYYBB
..YYYNNYYYBB..
....YYYYBB....
......YB......
"""]
MUD["Clay"] = ["""
....nnnnnn....
..nnWnnnNnBB..
.nWWnnnNnnnBB.
.nWnnnnNnnnnB.
nWnnnnNnnnnnBB
nnnnnnNNnnnnBB
nnNNNNnnNNnnBB
NNnnnNnnnnNNNB
nnnnnNnnnnnnBB
nnnnNnnnnnnnBB
.nnnNnnnnnnBB.
.BnnNnnnnnBBB.
..BBBNBBBBBB..
....BBBBBB....
"""]
MUD["Mudskipper"] = ["""
...WW....WW...
..nWKn..nWKB..
..nKKnnnnKKB..
..nnnnnnnnnB..
.nWnnnnnnnnBB.
.nnnnnnnnnnBB.
.nNnnnnnnnNBB.
.nnNNNNNNNBBB.
..nnnnnnnnBB..
.NBnnnnnnBBBN.
NBBBBBBBBBBBBN
BBnBBBBBBnBBBN
.NNNNNNNNNNNN.
"""]
PLAIN = {}
PLAIN["Disc"] = ["""
.....WWWW.....
...WWLLLLLL...
..WLLMMMMLLM..
.WLMMLLLLWLLM.
.WLMLWWLLLWLM.
WLMLWWLLLLLWLM
WLMLWLLLLLLWLM
LLMLLLLLLLLWLM
LLMLLLLLLLLWMM
.LLMLLLLLLWLM.
.LLWLLLLLWLMM.
..LLWWWWWLMM..
...MLLLLMMD...
.....MMDD.....
"""]
PLAIN["Tile"] = ["""
..WWWWWWWWWL..
.WLLLLLLLLLLM.
WLWWWLLLLLLLLM
WLWWLLLLLLLLLM
WLWLLLLLLLLLLM
WLLLLLLLLLLLLM
WLLLLLLLLLLLLM
WLLLLLLLLLLLMM
WLLLLLLLLLLLMM
LLLLLLLLLLLMMD
LLLLLLLLLLMMMD
.LMMMMMMMMMMD.
..MMMMMMDDDD..
"""]
PLAIN["Button"] = ["""
.....WWWW.....
...WWLLLLLL...
..WLLMMMMLLM..
.WLMMLLLLWLLM.
.WMLDDLLDDLWM.
WLMLDKLLDKLWLM
WLMLLLLLLLLWLM
LLMLLLLLLLLWLM
LLMLDDLLDDLWMM
.LMLDKLLDKLWM.
.LLWLLLLLWLMM.
..LLWWWWWLMM..
...MLLLLMMD...
.....MMDD.....
"""]
PICK4, PICK7 = "Silt", "Button"   # 4 is named the Tectonic Badge

FINAL = {"Orchid": S.A["Orchid"], "Triumph": S.B["Fist"], "Bell": S.B["Bell"], "Tectonic": MUD[PICK4], "Lamp": S.B["Lamp"],
         "Pearl": S.B["Pearl"], "Plain": PLAIN[PICK7], "Frost": S.B["Frost"]}


def put(im, d, x, y, art, text, z):
    b = S.rgba(S.render(art, text))
    big = b.resize((16 * z, 16 * z), 0)
    im.paste(big, (x - 8 * z, y), big)
    d.text((x, y + 16 * z + 9), text, fill=(24, 24, 40), font=S.font(14, True), anchor="mt")
    im.paste(b, (x - 8, y + 16 * z + 30), b)


def sheet():
    im = Image.new("RGB", (1224, 424), (232, 230, 220))
    d = ImageDraw.Draw(im)
    for k, ((g, l), (n, L)) in enumerate(zip(S.GYMS, FINAL.items())):
        cx = 20 + k * 148 + 74
        d.text((cx, 16), g, fill=(24, 24, 40), font=S.font(17, True), anchor="mt")
        d.text((cx, 38), l, fill=(90, 90, 110), font=S.font(14), anchor="mt")
        put(im, d, cx, 66, L, n + " Badge", 7)
    d.line((20, 238, 1204, 238), fill=(190, 188, 178))
    for x0, t, o in ((20, "Options for 4, Moongrove", MUD), (632, "Options for 7, Plain Badge", PLAIN)):
        d.text((x0 + 22, 250), t, fill=(24, 24, 40), font=S.font(15, True))
        for k, (n, L) in enumerate(o.items()):
            put(im, d, x0 + 74 + k * 148, 278, L, "%s  %s" % ("abc"[k], n), 6)
    return im


if __name__ == "__main__":
    S.strip(FINAL).save(os.path.join(S.OUT, "badges_picks.png"))
    sheet().save(os.path.join(S.OUT, "picks.png"))
    sheet().crop((0, 0, 1224, 236)).save(os.path.join(S.OUT, "tosa_final.png"))
    S.permit(FINAL).resize((960, 640), 0).save(os.path.join(S.OUT, "picks_permit.png"))
    print("ok")
