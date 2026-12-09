import platform
import random
import sys
import time
from datetime import date
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "python"))
import main as animations_main  # noqa: E402

FRAMES = 200
COLS = 80
ROWS = 24

print("# Performance")
print()
print(
    f"Measured on {date.today().isoformat()} with Python {platform.python_version()} "
    f"on {platform.platform()}. Times are for generating {FRAMES} frames of "
    f"{COLS}x{ROWS} in the Python implementation, seed fixed per animation."
)
print()
print("| Animation | Seconds for 200 frames | Frames/s |")
print("| --- | --- | --- |")
for name in sorted(animations_main.ANIMATIONS):
    random.seed(1234)
    factory = animations_main.ANIMATIONS[name](COLS, ROWS, 1 / 60)
    start = time.perf_counter()
    for _ in range(FRAMES):
        next(factory)
    elapsed = time.perf_counter() - start
    print(f"| {name} | {elapsed:.3f} | {FRAMES / elapsed:.0f} |")
