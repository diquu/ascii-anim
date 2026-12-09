import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "python"))
import main as animations_main  # noqa: E402


def main():
    out = ROOT / "site"
    (out / "assets").mkdir(parents=True, exist_ok=True)
    for gif in (ROOT / "assets").glob("*.gif"):
        shutil.copy2(gif, out / "assets" / gif.name)
    figures = "\n".join(
        f'<figure><img src="assets/{name}.gif" alt="{name} animation">'
        f"<figcaption>{name}</figcaption></figure>"
        for name in sorted(animations_main.ANIMATIONS)
    )
    template = (ROOT / "site-src" / "index.html").read_text(encoding="utf-8")
    html = template.replace("<!-- FIGURES -->", f'<div class="grid">\n{figures}\n</div>')
    (out / "index.html").write_text(html, encoding="utf-8")
    print(f"wrote {out / 'index.html'} with {len(animations_main.ANIMATIONS)} figures")


if __name__ == "__main__":
    main()
