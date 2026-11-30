# C Project Template

A minimal, strict ISO C17 project template configured with CMake and `clang-format`.

## Requirements

* **C Compiler:** GCC, Clang, or MSVC with C17 support
* **CMake:** Version `3.20` or newer
* **Build Tool:** `make`, `ninja`, or equivalent generator supported by CMake
* **clang-format:** Version `16` or newer (required for `InsertNewlineAtEOF`)
* **Git**

## Project Structure

```text
.
├── CMakeLists.txt    # Build configuration (C17, strict warnings, compile_commands.json)
├── .clang-format     # Code formatting rules
├── .gitignore        # Build artifacts, caches, and editor noise
├── include/          # Public header files (.h)
├── src/              # Source files (.c)
└── tests/            # Test files