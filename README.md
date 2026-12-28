# ShadowEngine

2D raycast lighting and shadows in C++17 + raylib.

## Build

```bash
cmake -B build -G Ninja
cmake --build build
./build/ShadowEngine
```

## Controls

- Mouse: move light
- Left drag on empty space: draw box (`Shift` + drag for circle)
- Left drag on a shape: move it
- Right click: delete shape
- `S`: spotlight (wheel or `A`/`D` rotates)
- `Space`: debug rays
- `R`: clear shapes
