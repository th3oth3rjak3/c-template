default: test

build:
    cmake -B build && cmake --build build

test: build
    ctest --test-dir build --output-on-failure

test-verbose: build
    ctest --test-dir build --verbose

clean:
    rm -rf build