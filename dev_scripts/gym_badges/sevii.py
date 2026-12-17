"""
Badge icon mockups for the Sevii League. Same rules as badges.py, with a 16-colour palette of their own.
Nothing here writes to the game.

usage (repo root): .venv/bin/python -B dev_scripts/gym_badges/sevii.py
"""
import os
from PIL import Image, ImageDraw
import badges as S

S.PAL[8] = ("v", (184, 144, 232))
S.PAL[9] = ("V", (104, 72, 168))
S.IDX.clear()
S.IDX.update({c: i for i, (c, _) in enumerate(S.PAL)})

NONE = "..............\n"
E = {}
E["Alloy"] = ["""
.....WWLM.....
..WW.WLLM.LM..
.WWLWLLLLLLMM.
.WLLLLMMMLLLM.
..LLMDDDDMLL..
WWLMDWRbbDMLLM
WLLMDRRbUDMLLM
LLLMDRRUUDMLMM
LLLMDRRUUDMLMD
..LLMDDDDMLM..
.LLLLMMMMLLMM.
.LLMLLLLLMMMD.
..MM.LLMM.DD..
.....LMMD.....
"""]
E["Mirage"] = ["""
......vv......
....vvvvvv....
..vvvWWWWvvV..
.vvWWyyyyWWvV.
vvWWyyKKyYWWvV
vWWWyKWKKYWWLV
vvWWyyKKYYWLvV
.vvWWyYYYWLvV.
..VvvWWLLvVV..
....VVVVVV....
......VV......
"""]
E["Bramble"] = ["""
......gg......
.g..gggggG..G.
..gggWgGggGG..
..gWggGgggGG..
.ggggGggggGGG.
.gGgggggggggG.
gggGggggggGGGG
ggggGggggGgGGG
.gggggggGggGG.
.gggggggggGGG.
..ggGggggGGG..
..gggGgGGGGG..
.G..gGGGGG..G.
......GG......
""", NONE * 4 + """.....vvvv.....
....vWWvvV....
....vWvvvV....
....vvvvVV....
....vvvVVV....
.....VVVV.....
""" + NONE * 4]
E["Tundra"] = ["""
.....WW.......
....WWWb......
....WWWb..W...
...WWWWbb.WWb.
...WWWbbbWWWb.
..WWWWWbbWWbbU
..WbWWbWUbWbUU
.WbbWbbUbUbbUU
.bbbbbbUUUUUUU
bbbWbbbUUUUUUU
bbWbbbUUUUUUUU
bbbbbbbUUUUUUU
WWWWWWWWWWLLLL
.LLLLLLLLMMMM.
"""]
E["Wisp"] = ["""
.......vv.....
......vvV.....
.....vvvV.....
.....vvvvV....
....vvvvvvV...
...vvvWvvvvV..
...vvWWWvvvV..
..vvWWWWWWvVV.
..vvWKWWKWvVV.
..vvWKWWKWvVV.
..vvWWWWWWvVV.
..VvvWWWWvvVV.
...VvvvvvVVV..
....VVVVVV....
"""]
E["Chitin"] = ["""
..G........G..
...G......G...
...GGDDDDGG...
....DMDDDD....
..ggggggggGG..
G.gWWggggggG.G
.GGGGGGGGGGGG.
.gWWggDggggGG.
ggWgggDgggggGG
.gggggDgggggG.
GgggggDggggGGG
.gggggDgggGGG.
G.ggggDggGGG.G
...gggDGGGG...
"""]
MONO = {}   # round 2: the standing stones were turned down
MONO["Obelisk"] = ["""
......WL......
.....WLLD.....
....WLLLDD....
...WLLLLDDD...
...MMMMMDDD...
...WLLLLMDD...
...WLUULMDD...
...WUbbUMDD...
...WUbbUMDD...
...WLUULMDD...
...WLLULMDD...
...WLUULMDD...
...WLLLLMDD...
..MMMMMMDDDD..
"""]
MONO["Tablet"] = ["""
..WWWWWWWWL...
.WLLLLLLLLMD..
.WLDLDDLDLMDD.
.WLDLLDLDLMDD.
.WLLLLLLLLMDD.
.WLDDLDLDDMDD.
.WLLDLDLLDMDD.
.WLLLLLLLLMDD.
.WLDLDDDLLMDD.
.WLDLLLDLLMDD.
.WLLLLLLLMMDD.
.WLLLLLLMMDD..
.LMMMMMMMDDD..
..DDDDDDDDD...
"""]
MONO["Boulder"] = ["""
....WWWWWW....
...WWWWWWWM...
..LWWWWWWMMM..
.LLLWWWWMMMMM.
LLLLLWWMMMMMMM
LLLLLLMMMMMMMM
LLLLLLMMMMMMMM
LLLLLLDDMMMMMM
.LLLLDDDDMMMM.
.LLLDDDDDDMMM.
..LDDDDDDDDM..
...DDDDDDDD...
....DDDDDD....
"""]
E["Monolith"] = MONO["Obelisk"]   # the owner's pick
E["Apex"] = ["""
..............
y............L
yy..........LM
yyy........LLM
yWyy..yL..LLLM
yyWyyyyLLLLLMM
YyyyyyyLLLLLMD
.yyyyyyLLLLLM.
.YYyyyyLLLLMD.
..yyyyyLLLLM..
..YYyyyLLLMD..
....yyyLLM....
....YYyLMD....
......YD......
""", """
......RR......
.....RRRR.....
.....WRRR.....
....RWRRRB....
....RRRRRB....
....RRRRBB....
.....RRBB.....
.....RRBB.....
......RB......
..............
..............
..............
..............
..............
"""]
WHERE = [("One Island", "Celio, Steel"), ("Two Island", "Lostelle, Psychic"), ("Three Island", "Janine, Poison"), ("Four Island", "Lorelei, Ice"),
         ("Five Island", "Morty, Ghost"), ("Six Island", "Lucy, Bug"), ("Seven Island", "Crag, Rock"), ("Navel Rock", "Lance, Dragon")]


def sheet():
    im = Image.new("RGB", (1224, 424), (232, 230, 220))
    d = ImageDraw.Draw(im)
    for k, ((g, l), (n, L)) in enumerate(zip(WHERE, E.items())):
        cx = 20 + k * 148 + 74
        d.text((cx, 16), g, fill=(24, 24, 40), font=S.font(17, True), anchor="mt")
        d.text((cx, 38), l, fill=(90, 90, 110), font=S.font(14), anchor="mt")
        b = S.rgba(S.render(L, n))
        big = b.resize((112, 112), 0)
        im.paste(big, (cx - 56, 66), big)
        d.text((cx, 187), n + " Badge", fill=(24, 24, 40), font=S.font(14, True), anchor="mt")
        im.paste(b, (cx - 8, 210), b)
    d.line((20, 238, 1204, 238), fill=(190, 188, 178))
    d.text((42, 250), "Options for the Monolith Badge", fill=(24, 24, 40), font=S.font(15, True))
    for k, (n, L) in enumerate(MONO.items()):
        cx = 94 + k * 148
        b = S.rgba(S.render(L, n))
        big = b.resize((96, 96), 0)
        im.paste(big, (cx - 48, 278), big)
        d.text((cx, 383), "%s  %s" % ("abc"[k], n), fill=(24, 24, 40), font=S.font(14, True), anchor="mt")
        im.paste(b, (cx - 8, 402), b)
    return im


if __name__ == "__main__":
    S.strip(E).save(os.path.join(S.OUT, "badges_sevii.png"))
    sheet().save(os.path.join(S.OUT, "sevii.png"))
    sheet().crop((0, 0, 1224, 236)).save(os.path.join(S.OUT, "sevii_final.png"))
    S.permit(E).resize((960, 640), 0).save(os.path.join(S.OUT, "sevii_permit.png"))
    print("ok")
