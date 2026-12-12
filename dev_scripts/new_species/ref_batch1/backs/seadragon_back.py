import sys; sys.path.insert(0, '/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts')
from backkit import Back
D = '/Users/arandavies/Documents/pokedev/dev_scripts/new_species/ref_batch1/gen3/seadragon'
b = Back(D)
b.mirror().grow(1.1).place(cx=32, bottom=63)
HL = b.add_colour('#88cce9')
C = dict(K='#101010', D='#324a85', S='#3571a2', B='#51a4d0', H=HL, g='#707c89', w='#bfccd0', W='#fcfcfc')


def shade(region, col, depth=2, dirs=((1, 0), (0, 1), (1, 1))):
    """Shadow rim: region pixels within `depth` of its edge along the given directions."""
    out = set()
    for x, y in region:
        for dx, dy in dirs:
            if any((x + dx * k, y + dy * k) not in region for k in range(1, depth + 1)):
                out.add((x, y))
    b.set(out, col)


# back of the head: horn, both ear fins, no eye or white muzzle
b.erase(b.box(26, 3, 51, 29))
b.patch(26, 3, '''
    __________________________
    __gggK_________g__________
    _gWWWgK_______gwK____gggg_
    __gWWWWK__KKKKgwK___gWWWK_
    ___KwWWwKKBHHBBBBKKgWWwK__
    ____KwwKBHHHBBBBBBSKwwK___
    _____KKHHBBBBBBBBBSSKK____
    ______KHBBBBBBBBBBSSK_____
    ______KBBBBBBBBBBBSSK_____
    ______KBBBBBBBBBBBSSKKK___
    ______KBBBBBBBBBBBSSBBBK__
    ______KBBBBBBBBBBBSSBBSK__
    ______KBBBBBBBBBBSSSSSSK__
    ______KBBBBBBBBBBSSSKKK___
    _______KSBBBBBBBSSSK______
    ________KSSSSSSSSSK_______
    _________KSSSSSSSK________
    _________KBBBBBSSK________
    _________KBHBBBSSK________
    _________KBHBBBSSK________
    _________KBHBBBSSK________
    _________KBBBBBSSK________
    _________KBBBBBSSK________
    _________KBBBBBSSK________
    _________KBBBBBSSK________
    _________KBBBBBSSK________
    _________KBBBBBSSK________''', **C)


# the white leaf tail fin, relit from the top-left (grey rim on the lit edges, dark on the far ones)
b.patch(4, 3, '''
    ___ggggg_____________
    __gWWWWWgg___________
    __gWWWWWWWg__________
    __gWWWWWWWWg_________
    __gWWWWWWWWWK________
    __gWWWWWWWWWWK_______
    __gWWWWWWWWWwK_______
    __gWWWWWWWWWWwK______
    __gWWWWWWWWWWwK______
    __gWWWWWWWWWWWwK_____
    ___gWWWWWWWWWwwK_____
    ___gWWWWWWWWWWwwK____
    ____KWWWWWWWWWwwK____
    _____KWWWWWWWWwwK____
    ______KWWWWWWWWwwK___
    _______KwWWWBWWwwK___''', **C)

# below the head: the tail stem and its curl (now on the near, lit side), the blue back with
# no white belly or chest gem, the small arm fins, and the flippers seen from above
b.patch(4, 19, '''
________KwwwBBSwwK____
________KwwwBBSwwK____
________KwwwBBSwwK____
_________KwwBBSwwK____
__________KwBBSwwK____
___________KwBSwK_____
___________DBBSK______
___________DBBSK______
____________DBBSK_____
____________DBBSK_____
____________DBBSK_____
____________DBBSK_____
___________DBBSK______
___________DBBSK______
__________DBBSK_______
__________DBBSK_______
_________DBBSK________
________DBBBSK________
______DBBBBSK_________
____DDBBBBSK__________
___DBHHBBBSK__________
__DBHHBBBBSK_________D
__DBHBBBBBSK______KDHH
__DBBBBBBBSSKKKKDHHHBB
__DBBBBBBBSSSKHHHBBBBB
__DBBBBBBSSSSKHBBBBBBB
___KBBBBSSSSSKBBBBBBBB
____KBBBSSSSKBBBBBBBBB
_____KBSSSSSKBBBBBBBBB
______KKKKKKSBBBBBBBBB
________DSSSSBBBBBBBBB
________DSSSBBBBBBBBBB
___DDDDDDBBBBBBBBBBBBB
__DBBBBBSDBBBBBBBBBBBB
__KwwwwwKDBBBBBBBBBBBB
___KKKKK_DBBBBBBBBBBBB
_________DBBBBBBBBBBBB
________DBBBBBBBBBSSSS
________DBBBBBBSSSSwww
_______DBBBBBBBSSSSSSK
______DBBBBBBBSSSSKKK_
_____DBBBBBBSSKKKK____
____DBBBBSSKKK________
____KwwwKK____________
_____KKK______________''', **C)
b.patch(26, 28, '''
_________KBBBBBSSK________________
_________KBBBBBSSK________________
________KBBBBBBSSK________________
_______KBBBBBBBBSSK_______________
____ggKBBBBBBBBBSSKgg_____________
__ggWWKBBBBBBBBBSSKWWgg___________
_gWWWwKBBBBBBBBBSSKWWWwK__________
__KwwKBBBBBBBBBBSSKwwKK___________
___KKBBBBBBBBBBBSSKKK_____________
___DBBBBBBBBBBBBSSK_______________
_DDHHHBBBBBBBBBBBSSK______________
DDDHHHHBBBBBBBBBBSSK______________
HHHHBBBBBBBBBBBBBSSK______________
HHBBBBBBBBBBBBBBBBSSK_____________
BBBBBBBBBBBBBBBBBSSSK_____________
BBBBBBBBBBBBBBBBBSSSK_____________
BBBBBBBBBBBBBBBBBBSSSK____________
BBBBBBBBBBBBBBBBBBSSSK____________
BBBBBBBBBBBBBBBBBSSSSK____________
BBBBBBBBBBBBBBBBBSSSSK____________
BBBBBBBBBBBBBBBBBSSSSSK___________
BBBBBBBBBBBBBBBBSSSSSKDD__________
BBBBBBBBBBBBBBBSSSSSKBBD__________
BBBBBBBBBBBBBBSSSSSKBBBBDD________
BBBBBBBBBBBBSSSSSSSKBBBBBBD_______
BBBBBBBBBBSSSSSSSSKSBBBBBBBDDD____
BBBBBBSSSSSSSSSK___KKSBBBBBBBBD___
SSSSSSwwwwwwKKK______KKSSSSBBBBBD_
wwwKKKKKKKKK___________KKwwwwwwwK_
SSSK______________________KKKKKKK_
KKK_______________________________
__________________________________
__________________________________
__________________________________
__________________________________
__________________________________''', **C)
b.preview('/private/tmp/claude-501/s/205438372216/scratchpad/backs/sd.png')
b.check()
b.save()
