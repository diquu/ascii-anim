import argparse
import random
from pathlib import Path

import cube
import donut
import fire
import helix
import knot
import life
import plasma
import rain
import reaction
import spiral
import starfield
import tesseract
import tunnel
import wave_anim as wave
from engine import play

ANIMATIONS = {
    "donut": donut.frames,
    "fire": fire.frames,
    "cube": cube.frames,
    "plasma": plasma.frames,
    "tunnel": tunnel.frames,
    "starfield": starfield.frames,
    "helix": helix.frames,
    "rain": rain.frames,
    "life": life.frames,
    "spiral": spiral.frames,
    "tesseract": tesseract.frames,
    "reaction": reaction.frames,
    "knot": knot.frames,
    "wave": wave.frames,
}


def read_version():
    try:
        from importlib.metadata import version

        return version("ascii-anim")
    except Exception:
        pass
    for parent in Path(__file__).resolve().parents:
        candidate = parent / "VERSION"
        if candidate.is_file():
            return candidate.read_text(encoding="utf-8").strip()
    return "0.1.0"


def main():
    parser = argparse.ArgumentParser(description="Terminal ASCII animations")
    parser.add_argument("--version", action="version", version=read_version())
    parser.add_argument("animation", nargs="?", default="donut", choices=sorted(ANIMATIONS))
    parser.add_argument("--fps", type=float, default=60.0)
    parser.add_argument("--frames", type=int, default=0, help="stop after N frames (0 = forever)")
    parser.add_argument("--seed", type=int, default=None, help="seed for animations that use randomness")
    args = parser.parse_args()
    if args.fps <= 0:
        parser.error("--fps must be positive")
    if args.seed is not None:
        random.seed(args.seed)
    play(ANIMATIONS[args.animation], args.fps, args.frames)


if __name__ == "__main__":
    main()
