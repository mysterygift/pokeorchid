"""Plays a hall's whole solution in the emulator like replay.py and keeps a picture every 3rd frame, for a GIF.

    WORK=... python record.py world.txt <folder>"""
import os
import sys

import replay
import t_boot

out = sys.argv[2]
os.makedirs(out, exist_ok=True)
start0 = t_boot.start


def start():
    e = start0()
    run, n = e.frames, [0]

    def frames(k):
        for _ in range(k):
            run(1)
            n[0] += 1
            if n[0] % 3 == 0 and recording[0]:
                shot0(f"{out}/{n[0] // 3:05d}.png", scale=1)
    shot0, recording = e.shot, [False]
    e.frames = frames
    e.record = lambda on=True: recording.__setitem__(0, on)
    e.shot = lambda *a, **k: None
    return e


replay.start = start
replay.replay(sys.argv[1], record=True)
