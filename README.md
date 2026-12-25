# bof3-core

Shared C11/C++23 ABI primitives for the BOF3 workspace: packed headers, status codes, handles, allocators, and diagnostic sinks.

## Build, test and install

```sh
cmake -S . -B build -G Ninja -DBUILD_TESTING=ON -DCMAKE_INSTALL_PREFIX="$PWD/prefix"
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build
```

Consume the installed package with CMake:

```cmake
find_package(Core CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE core::core)
```

Set `CMAKE_PREFIX_PATH` to the install prefix.

## Provenance

This project and the underlying [bof3-decomp](https://github.com/raulcorreia7/bof3-decomp)
decompilation diverged early and were built from a clean slate, and they contain no code from
`loopyd`. Earlier community work by `loopyd` was limited in scope (primarily an EMI extractor
and early experiments that were not carried forward), so the codebase here was written
independently from scratch.
