# C Project Template

A reusable, cross-platform C17 project template using CMake. Includes a static library, executable, unit tests, compiler warnings, optional sanitizers, and CMake package installation support.

## Requirements

- CMake 3.28 or newer
- A C17-compatible compiler:
  - GCC
  - Clang
  - AppleClang
  - MSVC
- [just](https://just.systems/) (optional, for convenient commands)
- [utest.h](https://github.com/sheredom/utest) is vendored under `third_party/utest/`

## Project Structure

```text
c-template/
├── cmake/              # CMake helper modules and package configuration
├── include/            # Public library headers
├── src/
│   ├── lib/            # Library implementation
│   └── main.c          # Executable entry point
├── tests/              # Unit tests
├── third_party/        # Vendored dependencies
├── build/
│   ├── debug/
│   └── release/
├── CMakeLists.txt
├── CMakePresets.json
├── justfile
└── README.md
```

## Building

The project provides Debug and Release CMake presets.

### Using just

```sh
just configure       # Configure Debug
just build           # Build Debug
just release         # Build Release
just test            # Run Debug tests
just check           # Configure, build, and test Debug
just run             # Build and run Debug
just run-release     # Build and run Release
just clean           # Clean the build directory
```

Arguments can be passed to the executable:

```sh
just run -- --help
```

### Using CMake directly

Run the complete Debug workflow:

```sh
cmake --workflow --preset build
```

Run the complete Release workflow:

```sh
cmake --workflow --preset release
```

Or configure, build, and test individual steps:

```sh
cmake --preset build
cmake --build --preset build
ctest --preset build
```

Replace `build` with `release` to use the Release preset.

## Compiler and Editor Support

The project uses strict C17 with compiler extensions disabled.

Project targets enable warnings-as-errors:

- GCC and Clang: `-Wall -Wextra -Wpedantic -Werror`
- MSVC: `/W4 /WX`

CMake exports compilation databases for clangd. The `just` commands copy the active configuration's compilation database to `build/compile_commands.json`, which is the location configured in `.clangd`.

After switching between Debug and Release, restart the language server if diagnostics or autocomplete appear out of date.

## Sanitizers

Sanitizers are enabled by default in Debug builds when supported by the compiler.

- AddressSanitizer (ASan): detects many memory errors, including out-of-bounds access and use-after-free.
- UndefinedBehaviorSanitizer (UBSan): detects various forms of undefined behavior.
- Leak detection: depends on the platform and sanitizer runtime.

GCC, Clang, and AppleClang are checked for ASan and UBSan support. MSVC configurations use AddressSanitizer where supported; UBSan and LeakSanitizer are not configured for MSVC.

Sanitizer availability and leak-detection behavior vary by compiler and platform.

Disable sanitizers with:

```sh
cmake --preset build -DENABLE_SANITIZERS=OFF
```

## CMake Options

| Option | Default | Description |
|---|---:|---|
| `BUILD_TESTING` | `ON` | Build and register unit tests |
| `ENABLE_SANITIZERS` | `ON` | Enable supported sanitizers in Debug builds |
| `ENABLE_PIC` | `OFF` | Enable position-independent code for the static library |

Options can be overridden during CMake configuration with `-DOPTION=VALUE`.

## Installation

Install the Release build to a chosen prefix:

```sh
cmake --install build/release --prefix <install-prefix>
```

Installation includes:

- The executable
- The static library
- Public headers
- CMake package configuration and exported targets

### Using the Installed Library

A downstream CMake project can locate the installed package using `CMAKE_PREFIX_PATH`:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=<install-prefix>
```

Then use the exported library target:

```cmake
find_package(my_project CONFIG REQUIRED)

target_link_libraries(consumer PRIVATE
    my_project::my_project_lib
)
```

The installed public headers are available through the imported target's include directories.

## Starting a New Project

1. Copy this template.
2. Change the project name in the root `project()` declaration in `CMakeLists.txt`.
3. Replace the example arithmetic library and executable with your own code.
4. Update the tests and documentation as your project grows.

CMake is the source of truth for configuration and builds. `just` is an optional convenience wrapper.
