#!/usr/bin/env python3
"""Fail if Python, Rust and ImGui do not register the same animations."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "python"))
import main as python_main  # noqa: E402

python_names = set(python_main.ANIMATIONS)

rust_text = (ROOT / "rust" / "src" / "main.rs").read_text(encoding="utf-8")
match = re.search(r"const NAMES: \[&str; \d+\] = \[(.*?)\];", rust_text, re.S)
rust_names = set(re.findall(r'"([^"]+)"', match.group(1))) if match else set()

cpp_text = (ROOT / "imgui" / "src" / "animations.cpp").read_text(encoding="utf-8")
match = re.search(r"animation_names\(\) \{(.*?)\n\}", cpp_text, re.S)
imgui_names = set(re.findall(r'"([^"]+)"', match.group(1))) if match else set()

ok = True
for label, names in [("rust", rust_names), ("imgui", imgui_names)]:
    if names != python_names:
        ok = False
        print(f"{label}: only in {label}: {sorted(names - python_names)}")
        print(f"{label}: missing from {label}: {sorted(python_names - names)}")

if not rust_names or not imgui_names:
    print("could not extract a registry from rust or imgui")
    sys.exit(2)

print(f"python {len(python_names)} rust {len(rust_names)} imgui {len(imgui_names)}")
if ok:
    print("registries match")
else:
    sys.exit(1)
