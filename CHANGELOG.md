# Changelog

## Unreleased

- New `wave` animation in Python, Rust and ImGui
- `--seed` option in Python and Rust, and `scripts/capture.py` to regenerate GIF captures
- ImGui example builds on Linux as well as Windows
- Registries for the three implementations are checked against each other in CI

## 0.1.0

First released version.

- 13 terminal animations (donut, fire, cube, plasma, tunnel, starfield, helix, rain, life, spiral, tesseract, reaction, knot) in Python, Rust and Dear ImGui
- Shared GIF captures in `assets/`
- CI smoke tests for every animation in Python and Rust, plus a Windows build of the ImGui version
