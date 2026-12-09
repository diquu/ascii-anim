# ascii-anim

![CI](https://img.shields.io/github/actions/workflow/status/diquu/ascii-anim/ci.yml?branch=main) ![License](https://img.shields.io/github/license/diquu/ascii-anim)

Gallery: <https://diquu.github.io/ascii-anim/>

Animaciones para terminal hechas con caracteres de sombreado. Ningún cuadro contiene palabras: todo es dibujo.

| animación | qué se ve |
| --- | --- |
| `donut` | toro 3D girando, con sombreado y z-buffer |
| `fire` | fuego procedural |
| `cube` | cubo wireframe girando, con estelas |
| `plasma` | campo de ondas a pantalla completa |
| `tunnel` | túnel en perspectiva |
| `starfield` | estrellas viajando hacia la cámara |
| `helix` | doble hélice girando |
| `rain` | lluvia de caracteres cayendo |
| `life` | autómata celular de Conway |
| `spiral` | brazos espirales girando |
| `tesseract` | hipercubo 4D girando |
| `reaction` | reacción-difusión de Gray-Scott |
| `knot` | nudo trébol 3D girando |

## Capturas

| | |
| --- | --- |
| ![donut](assets/donut.gif) | ![fire](assets/fire.gif) |
| ![cube](assets/cube.gif) | ![plasma](assets/plasma.gif) |
| ![tunnel](assets/tunnel.gif) | ![starfield](assets/starfield.gif) |
| ![helix](assets/helix.gif) | ![rain](assets/rain.gif) |
| ![life](assets/life.gif) | ![spiral](assets/spiral.gif) |
| ![tesseract](assets/tesseract.gif) | ![reaction](assets/reaction.gif) |
| ![knot](assets/knot.gif) | ![wave](assets/wave.gif) |

Tres implementaciones de la misma galería:

- `python/`: un archivo por animación, entrada `main.py`.
- `rust/`: un módulo por animación, binario de terminal.
- `imgui/`: visor de escritorio en C++ con Dear ImGui.

## Python

```bash
cd python
python main.py donut
python main.py fire --fps 30
```

Cada archivo también corre solo: `python tunnel.py`.
Solo librería estándar.

## Rust

```bash
cd rust
cargo run --release -- donut
cargo run --release -- starfield
```

Sin dependencias externas.

## ImGui

```bash
cd imgui
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/ascii-imgui
```

La ventana trae selector de animación, control de fps y pausa.
Requiere un compilador de C++17 y CMake; las dependencias se descargan solas en el build.

## Opciones

- `--fps N`: cuadros por segundo (60 por defecto).
- `--frames N`: corta después de N cuadros (útil para grabar o testear).

`Ctrl+C` termina la animación.

## Licencia

MIT. Ver `LICENSE`.
