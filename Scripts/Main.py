import sys
import os
import time
import argparse

parser = argparse.ArgumentParser(description="Runs a test of the Display module.")
parser.add_argument(
    "pydDirs",
    nargs="+",
    help="Directory (or directories) containing the .pyd module to add to sys.path",
)
args = parser.parse_args()

for pydDir in args.pydDirs:
    pydDir = os.path.abspath(pydDir)
    if not os.path.isdir(pydDir):
        parser.error(f"Directory does not exist: {pydDir}")
    if pydDir not in sys.path:
        sys.path.append(pydDir)
    if hasattr(os, "add_dll_directory"):
        os.add_dll_directory(pydDir)

if hasattr(os, "add_dll_directory") and os.path.isdir(r"C:\msys64\ucrt64\bin"):
    os.add_dll_directory(r"C:\msys64\ucrt64\bin")

import Display

controller = Display.DisplayController()
controller.init()

FEED_INTERVAL_S = 0.01  # 100 Hz (10x faster than 10 Hz data)
next_tick = time.perf_counter()

while True:
    now = time.perf_counter()
    if now >= next_tick:
        pt = Display.feedNextPoint(controller)
        next_tick += FEED_INTERVAL_S
        if now - next_tick > 0.2:
            next_tick = now
        if pt is not None:
            print(f"ref_cords={Display.getRefCordsSize()} x={pt.x} y={pt.y} t={pt.t}")
    controller.draw()
    time.sleep(0.002)
