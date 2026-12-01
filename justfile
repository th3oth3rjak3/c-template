
# Shell configuration.
[unix]
set shell := ["sh", "-cu"]

[windows]
set shell := ["powershell.exe", "-NoLogo", "-NoProfile", "-Command"]

# Internal configuration helpers.
[private]
configure-debug:
    cmake --preset build
    cmake -E copy build/debug/compile_commands.json build/compile_commands.json

[private]
configure-release:
    cmake --preset release
    cmake -E copy build/release/compile_commands.json build/compile_commands.json

# Configure Debug.
configure: configure-debug

# Build Debug.
build: configure-debug
    cmake --build --preset build

# Build Release.
release: configure-release
    cmake --build --preset release

# Run Debug tests.
test *args: build
    ctest --preset build {{args}}

# Configure, build, and test Debug.
check:
    cmake --workflow --preset build
    cmake -E copy build/debug/compile_commands.json build/compile_commands.json

# Run Debug.
[unix]
run *args: configure-debug
    cmake --build --preset build
    ./build/debug/my_project {{args}}

[windows]
run *args: configure-debug
    cmake --build --preset build
    ./build/debug/my_project.exe {{args}}

# Run Release.
[unix]
run-release *args: configure-release
    cmake --build --preset release
    ./build/release/my_project {{args}}

[windows]
run-release *args: configure-release
    cmake --build --preset release
    ./build/release/my_project.exe {{args}}

# Remove all build artifacts.
clean:
    cmake -E rm -rf build
