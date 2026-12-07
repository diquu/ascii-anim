import argparse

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
}


def main():
    parser = argparse.ArgumentParser(description="Terminal ASCII animations")
    parser.add_argument("animation", nargs="?", default="donut", choices=sorted(ANIMATIONS))
    parser.add_argument("--fps", type=float, default=60.0)
    parser.add_argument("--frames", type=int, default=0, help="stop after N frames (0 = forever)")
    args = parser.parse_args()
    if args.fps <= 0:
        parser.error("--fps must be positive")
    play(ANIMATIONS[args.animation], args.fps, args.frames)


if __name__ == "__main__":
    main()
