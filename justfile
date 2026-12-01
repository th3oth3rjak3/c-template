default: run

# ============================================================
# Unix-like systems
# ============================================================

[unix]
set shell := ['sh', '-cu']

[unix]
configure:
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

[unix]
build:
    cmake --build build

[unix]
test: build
    ctest --test-dir build --output-on-failure

[unix]
test-verbose: build
    ctest --test-dir build --verbose

[unix]
run: build
    ./build/c_template

[unix]
clean:
    rm -rf build

# ============================================================
# Windows
# ============================================================

[windows]
set shell := ["powershell.exe", "-NoLogo", "-NoProfile", "-Command"]

[windows]
configure:
    cmake -S . -B build

[windows]
build:
    cmake --build build --config Debug -- /nologo /verbosity:minimal

[windows]
test: build
    ctest --test-dir build -C Debug --output-on-failure

[windows]
test-verbose: build
    ctest --test-dir build -C Debug --verbose

[windows]
run: build
    & .\build\Debug\c_template.exe

[windows]
clean:
    Remove-Item -Recurse -Force -ErrorAction SilentlyContinue .\build