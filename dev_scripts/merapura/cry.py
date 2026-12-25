#!/usr/bin/env python3
"""Merapura's cry: a new Gen 3-style sample, synthesised from scratch (no recordings).

Gen 3 cries are short 8-bit mono samples at 10512 Hz that the game repitches per species, and
the build packs them with `wav2agb -c` (audio_rules.mk). This makes one in that format:

  - a lion's roar: a buzzy sawtooth voice that snarls up from 120 Hz, holds near 200 Hz with a
    6.5 Hz vibrato, then falls away to 95 Hz, shaped by three vowel formants that close from "aah"
    to "ooh", with a 34 Hz growl (amplitude roughness) and breath noise;
  - a metallic edge (Steel): inharmonic bar/bell partials (2.76x, 5.40x, 8.93x the voice) and a
    little ring modulation, so it rings like struck metal;
  - water at the end (Water): the tail of the roar gurgles (an 18 Hz flutter growing in) and a few
    bubble chirps pop up through it.

It is synthesised at 4x the rate, low-pass filtered and decimated to 10512 Hz, soft-clipped and
quantised to 8 bits, which gives the grit of the vanilla cries.

    .venv/bin/python dev_scripts/merapura/cry.py [OUT.wav]   (default dev_scripts/merapura/out/merapura_cry.wav)
"""
import math
import os
import random
import struct
import sys
import wave

RATE = 10512
OS = 4
SR = RATE * OS
DUR = 1.45

random.seed(1126)


def lerp(a, b, u):
    return a + (b - a) * u


def f0_at(t):
    if t < 0.12:
        return lerp(120, 210, (t / 0.12) ** 0.7)
    if t < 0.85:
        u = (t - 0.12) / 0.73
        return lerp(210, 190, u) * (1 + 0.03 * math.sin(2 * math.pi * 6.5 * (t - 0.12)))
    u = (t - 0.85) / (DUR - 0.85)
    return lerp(190, 95, u ** 0.8)


def env_at(t):
    if t < 0.03:
        return t / 0.03
    if t < 0.85:
        return 1.0 - 0.15 * (t - 0.03) / 0.82
    u = (t - 0.85) / (DUR - 0.85)
    return 0.85 * math.exp(-1.8 * u) * (1 - u * u)


class Reson:
    """Two-pole resonator (band-pass) whose centre can move sample by sample."""

    def __init__(self, bw):
        self.bw = bw
        self.y1 = self.y2 = 0.0

    def __call__(self, x, fc):
        r = math.exp(-math.pi * self.bw / SR)
        c = 2 * r * math.cos(2 * math.pi * fc / SR)
        y = (1 - r) * x + c * self.y1 - r * r * self.y2
        self.y2, self.y1 = self.y1, y
        return y


def synth():
    n = int(DUR * SR)
    out = []
    ph = 0.0
    ph_m = [0.0, 0.0, 0.0]
    ph_ring = 0.0
    f1, f2, f3, fn = Reson(160), Reson(220), Reson(320), Reson(1800)
    fb = Reson(300)
    # bubble chirps in the falling tail: (start s, length s, from Hz, to Hz)
    bubbles = [(0.92 + 0.5 * random.random(), 0.02 + 0.02 * random.random(),
                380 + 200 * random.random(), 800 + 500 * random.random()) for _ in range(6)]
    bph = [0.0] * len(bubbles)
    for i in range(n):
        t = i / SR
        f0 = f0_at(t)
        ph += f0 / SR
        # band-limited sawtooth: harmonics up to ~4.5 kHz
        saw = 0.0
        kmax = max(1, int(4500 / f0))
        for k in range(1, kmax + 1):
            saw += math.sin(2 * math.pi * k * ph) / k
        saw *= 0.55
        # growl: roughness on the voice
        growl = 1 - 0.35 * (0.5 + 0.5 * math.sin(2 * math.pi * 34 * t))
        voice = saw * growl
        # vowel formants close from "aah" to "ooh"
        u = min(1.0, t / DUR)
        v = (1.6 * f1(voice, lerp(760, 480, u)) + 1.3 * f2(voice, lerp(1250, 860, u))
             + 1.0 * f3(voice, lerp(2500, 2050, u)) + 0.3 * voice)
        # metal: inharmonic partials and a little ring modulation
        metal = 0.0
        for j, (ratio, amp) in enumerate(((2.76, 0.22), (5.40, 0.13), (8.93, 0.07))):
            ph_m[j] += f0 * ratio / SR
            metal += amp * math.sin(2 * math.pi * ph_m[j])
        ph_ring += 1.41 * f0 / SR
        ring = v * math.sin(2 * math.pi * ph_ring)
        # breath
        noise = fn(random.uniform(-1, 1), 2100) * 2.6
        s = v + 0.55 * metal * (0.6 + 0.4 * math.sin(2 * math.pi * 3 * t)) + 0.22 * ring + 0.30 * noise
        # water: an 18 Hz gurgle grows in through the tail
        if t > 0.8:
            w = min(1.0, (t - 0.8) / 0.3)
            s *= 1 - 0.55 * w * (0.5 + 0.5 * math.sin(2 * math.pi * 18 * t))
            s += 0.5 * w * fb(s, lerp(600, 1400, 0.5 + 0.5 * math.sin(2 * math.pi * 5 * t)))
        for j, (bs, bl, fa, fz) in enumerate(bubbles):
            if bs <= t < bs + bl:
                q = (t - bs) / bl
                bph[j] += lerp(fa, fz, q) / SR
                s += 0.35 * math.sin(2 * math.pi * bph[j]) * math.sin(math.pi * q)
        out.append(s * env_at(t))
    return out


def lowpass_decimate(x):
    taps = 95
    fc = 4700 / SR
    h = []
    for k in range(taps):
        m = k - (taps - 1) / 2
        sinc = 2 * fc if m == 0 else math.sin(2 * math.pi * fc * m) / (math.pi * m)
        h.append(sinc * (0.42 - 0.5 * math.cos(2 * math.pi * k / (taps - 1)) + 0.08 * math.cos(4 * math.pi * k / (taps - 1))))
    out = []
    for i in range(0, len(x), OS):
        acc = 0.0
        for k in range(taps):
            j = i - k + taps // 2
            if 0 <= j < len(x):
                acc += h[k] * x[j]
        out.append(acc)
    return out


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                                "out", "merapura_cry.wav")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    y = lowpass_decimate(synth())
    peak = max(abs(v) for v in y) or 1
    y = [math.tanh(2.6 * v / peak) / math.tanh(2.6) for v in y]
    data = bytes(max(0, min(255, int(round(128 + 124 * v)))) for v in y)
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(1)
        w.setframerate(RATE)
        w.writeframes(data)
    print(path, "%.2f s, %d samples at %d Hz, 8-bit mono" % (len(y) / RATE, len(y), RATE))


if __name__ == "__main__":
    main()
