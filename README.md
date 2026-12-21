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
