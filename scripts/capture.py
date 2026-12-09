import argparse
import random
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "python"))
import main as animations_main  # noqa: E402

try:
    from PIL import Image, ImageDraw, ImageFont
except ImportError:
    sys.exit("Pillow is required: pip install Pillow")


def find_font(size):
    candidates = [
        Path(r"C:\Windows\Fonts\consola.ttf"),
        Path(r"C:\Windows\Fonts\cour.ttf"),
        Path("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"),
        Path("/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf"),
    ]
    for candidate in candidates:
        if candidate.is_file():
            return ImageFont.truetype(str(candidate), size)
    return ImageFont.load_default(size=size)


def main():
    parser = argparse.ArgumentParser(description="Render animations to GIF captures")
    parser.add_argument("animation", nargs="?", default="donut", choices=sorted(animations_main.ANIMATIONS))
    parser.add_argument("--all", action="store_true", help="capture every animation")
    parser.add_argument("--frames", type=int, default=45)
    parser.add_argument("--fps", type=int, default=15)
    parser.add_argument("--seed", type=int, default=None)
    parser.add_argument("--cols", type=int, default=80)
    parser.add_argument("--rows", type=int, default=24)
    parser.add_argument("--out", default="assets")
    args = parser.parse_args()

    names = sorted(animations_main.ANIMATIONS) if args.all else [args.animation]
    font = find_font(16)
    cell_w = int(font.getlength("M")) + 1
    cell_h = 18
    out_dir = ROOT / args.out
    out_dir.mkdir(parents=True, exist_ok=True)

    for name in names:
        if args.seed is not None:
            random.seed(args.seed)
        factory = animations_main.ANIMATIONS[name](args.cols, args.rows, 1.0 / args.fps)
        images = []
        for _ in range(args.frames):
            frame = next(factory)
            img = Image.new("RGB", (args.cols * cell_w, args.rows * cell_h), "black")
            draw = ImageDraw.Draw(img)
            for row, line in enumerate(frame.splitlines()):
                draw.text((0, row * cell_h), line, font=font, fill="white")
            images.append(img)
        target = out_dir / f"{name}.gif"
        images[0].save(target, save_all=True, append_images=images[1:], duration=int(1000 / args.fps), loop=0)
        print(f"wrote {target}")


if __name__ == "__main__":
    main()
