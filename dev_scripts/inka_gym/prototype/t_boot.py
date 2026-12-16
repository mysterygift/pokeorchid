# Boots the test ROM for the replay. WORK = folder holding pokeemerald.gba/.elf (a throwaway copy of the game built with install_proto.py),
# the solver (yard) and shots/. Only one emulator can run at a time: start() refuses if another one is up.
import os
import subprocess
import sys

S = os.environ["WORK"]
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../mgba_headless"))
import gba, boot                                          # noqa: E401,E402


def start():
    if subprocess.run(["pgrep", "-x", "mgba-rom-test-mac"], capture_output=True).stdout:
        sys.exit("EMULATOR BUSY (another session)")
    e = gba.Emu(S + "/pokeemerald.gba", S + "/pokeemerald.elf")
    e.frames(400)
    e.press("START", after=120)
    e.press("SELECT", after=400)
    return e


D = dict(U="UP", D="DOWN", L="LEFT", R="RIGHT")
