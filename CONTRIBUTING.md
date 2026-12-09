# Contributing

The local checks mirror CI:

```
python -m compileall -q python
python python/main.py donut --frames 2
cargo test --manifest-path rust/Cargo.toml
cargo build --release --manifest-path rust/Cargo.toml
```

The ImGui example needs CMake and Windows (`opengl32`). CI covers that build. Keep a pull request to one change, and paste the commands you ran in its description.
