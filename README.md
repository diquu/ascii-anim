# ascii-anim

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
| ![donut](python/donut.gif) | ![fire](python/fire.gif) |
| ![cube](python/cube.gif) | ![plasma](python/plasma.gif) |
| ![tunnel](python/tunnel.gif) | ![starfield](python/starfield.gif) |
| ![helix](python/helix.gif) | ![rain](python/rain.gif) |
| ![life](python/life.gif) | ![spiral](python/spiral.gif) |
| ![tesseract](python/tesseract.gif) | ![reaction](python/reaction.gif) |
| ![knot](python/knot.gif) | |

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
