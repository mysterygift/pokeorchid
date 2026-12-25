#!/usr/bin/env python3
"""Turn the owner's Merapura cry (merlion_cry_source.wav, 44.1 kHz 16-bit) into a Gen 3 cry:
mono, 10512 Hz, 8-bit, trailing silence cut. Writes out/merapura_cry.wav and, with --install,
sound/direct_sound_samples/cries/merapura.wav. (cry.py is the older synthesised stand-in.)"""
import math, os, shutil, struct, sys, wave

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "merlion_cry_source.wav")
OUT = os.path.join(HERE, "out", "merapura_cry.wav")
DEST = os.path.join(HERE, "..", "..", "sound", "direct_sound_samples", "cries", "merapura.wav")
RATE = 10512


def read(path):
    w = wave.open(path)
    n, ch, sw, sr = w.getnframes(), w.getnchannels(), w.getsampwidth(), w.getframerate()
    raw = w.readframes(n)
    assert sw == 2, "expects 16-bit"
    d = struct.unpack("<%dh" % (n * ch), raw)
    mono = [sum(d[i * ch:(i + 1) * ch]) / ch / 32768.0 for i in range(n)]
    return mono, sr


def trim(x, sr, thresh=0.004, tail=0.03):
    last = max(i for i, v in enumerate(x) if abs(v) > thresh)
    first = min(i for i, v in enumerate(x) if abs(v) > thresh)
    end = min(len(x), last + int(tail * sr))
    return x[max(0, first - int(0.005 * sr)):end]


def resample(x, sr, rate, taps=48):
    cut = 0.45 * rate / sr          # just under the new Nyquist, in source cycles per sample
    ratio = sr / rate
    out = []
    for j in range(int(len(x) / ratio)):
        c = j * ratio
        i0 = int(c)
        acc = wsum = 0.0
        for i in range(i0 - taps, i0 + taps + 1):
            if 0 <= i < len(x):
                t = i - c
                s = 2 * cut * (math.sin(2 * math.pi * cut * t) / (2 * math.pi * cut * t) if t else 1.0)
                win = 0.5 + 0.5 * math.cos(math.pi * t / (taps + 1))
                acc += x[i] * s * win
                wsum += s * win
        out.append(acc / wsum if wsum else 0.0)
    return out


def main():
    x, sr = read(SRC)
    x = trim(x, sr)
    y = resample(x, sr, RATE)
    fade = int(0.02 * RATE)                       # short fade so the cut makes no click
    for k in range(fade):
        y[-1 - k] *= k / fade
    peak = max(abs(v) for v in y) or 1.0
    y = [v * 0.97 / peak for v in y]
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    w = wave.open(OUT, "wb")
    w.setnchannels(1); w.setsampwidth(1); w.setframerate(RATE)
    w.writeframes(bytes(max(0, min(255, int(round(128 + 127 * v)))) for v in y))
    w.close()
    print("wrote %s: %d samples, %.2f s" % (OUT, len(y), len(y) / RATE))
    if "--install" in sys.argv:
        shutil.copy(OUT, DEST)
        print("installed", os.path.normpath(DEST))


main()
