# Contributing

The local checks mirror CI:

```
python -m compileall -q python
python python/main.py donut --frames 2
cargo test --manifest-path rust/Cargo.toml
cargo build --release --manifest-path rust/Cargo.toml
```

The ImGui example needs CMake. On Windows it links `opengl32`; on Linux it needs OpenGL and X11 development packages (the CI job lists the apt packages). CI covers both builds. Keep a pull request to one change, and paste the commands you ran in its description.

## Releasing

`VERSION` at the root is the single version source. To release:

1. Put the new version in `VERSION`, in `rust/Cargo.toml` and in `pyproject.toml` (all three to the same value).
2. Run `cargo update --manifest-path rust/Cargo.toml` so the lockfile records the bump, and add the `CHANGELOG.md` entry.
3. Commit, then tag `v<version>` and push the tag. The release workflow checks the tag against `VERSION` before publishing anything.
