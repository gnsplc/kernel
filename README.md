# PLC Kernel

Portable, freestanding C++20 PLC kernel (`gnsplc/kernel`). Contains no architecture-specific assembly, linker scripts, or hardware addresses.

## Structure

```text
kernel/
├── CMakeLists.txt       # Defines the static library target `kernel`
├── include/
│   └── kernel.hpp       # Declares init(), loop(), and extern "C" kernel_main()
└── src/
    ├── entry.cpp        # Owns kernel_main(): init(); for (;;) { loop(); }
    └── app.cpp          # Application hooks: init() and loop()
```

## Execution flow

Platform startup code calls `kernel_main()` once the CPU and stack are ready:

```cpp
extern "C" void kernel_main() {
    init();
    for (;;) {
        loop();
    }
}
```

Currently `init()` initializes the console and writes `Hello World!\n`; `loop()` is the placeholder for the PLC scan cycle.

## Hardware dependencies

The kernel only includes `hal.hpp` from `platform/include/` and calls:

- `hal::console_init()`
- `hal::console_write(const char* text)`

## Building

This repository is designed as a CMake submodule of `gnsplc/workspace`. Its `CMakeLists.txt` defines a `STATIC` library target named `kernel` and expects the parent build to provide:

- `platform_hal` — `INTERFACE` target exposing `platform/include`
- `plc_options` — `INTERFACE` target carrying freestanding compiler options

Build from the top-level workspace:

```bash
cmake -S . -B build/amd64 -DARCH=amd64 -DBOARD=plcsim
cmake --build build/amd64
```
