# Adding an animation

Every animation exists in three implementations with the same name. Adding one means touching all three, plus the capture and the docs.

## Checklist

1. Python: add `python/<name>.py` with a `frames(w, h, dt)` generator on top of `engine.blank`, `engine.render` and `engine.shade`, following an existing module such as `fire.py`. Register it in `ANIMATIONS` in `python/main.py`, and add `wave`-style import lines in the same lists.
2. Rust: add `rust/src/<name>.rs` implementing the `Animation` trait (`frame(&mut self, dt) -> String`) on `Canvas`. Register it in `mod`, `NAMES` and the match in `rust/src/main.rs`. If the animation is random, take the `seed: u64` constructor argument and build its `Rng` with `Rng::new_seeded(seed)`; if it is deterministic, name the parameter `_seed`.
3. ImGui: add the class to `imgui/src/animations.cpp`, a `make_animation` case, and the name in `animation_names()`.
4. Run `python scripts/check_registries.py`. It fails listing exactly which registry is missing the name.
5. Run the tests: `python -m pytest tests -q` picks the new factory up by parametrization, and `cargo test --manifest-path rust/Cargo.toml` must stay green. Add the name to the smoke loops in `.github/workflows/ci.yml` (Python and Rust).
6. Capture the GIF: `python scripts/capture.py <name> --frames 45`. With `--seed` the capture is reproducible for animations that use randomness.
7. Add the cell to the captures table in `README.md` and a `CHANGELOG.md` entry under an Unreleased heading.

## Contracts

- Python factories are generators called as `factory(w, h, dt)` and yield one rendered frame per step.
- Rust animations are stateful structs behind the `Animation` trait; `frame(dt)` receives the elapsed seconds since the previous frame.
- ImGui classes mirror the Rust ones: constructor `(int w, int h)`, `frame(double dt)` returning one string.
- Frames are `h` lines of at most `w` characters, built with the shared canvas helpers, not by hand-rolled grids.
