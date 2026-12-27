"""People and item balls on a drawn map."""
from lib import *
ball = Image.open(ROOT + '/graphics/object_events/pics/misc/ball_poke.png')


def dress(im, people, balls=()):
    for b in balls:
        s = ball.crop((0, 0, 16, ball.height)); a = s.convert('RGBA'); z = Image.new('L', s.size); z.putdata([255 if v else 0 for v in s.get_flattened_data()]); a.putalpha(z)
        im.alpha_composite(a, (b[0] * 16, b[1] * 16 + 16 - ball.height))
    for p in sorted(people, key=lambda p: p[2]): kit.person(im, p[0], p[1], p[2], face=p[3])
    return im

