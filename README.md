# misc-tests

A scratch space for testing small C++ ideas on their own before they go into
other projects. The first one is a persistent like counter for my
cpp-https-server.

## Layout

```
misc-tests/
├── CMakeLists.txt
├── include/   headers for experiment code
├── src/       implementations, built into one library
└── tests/     one small program per file, each with its own main()
```

## Adding an experiment

Put reusable code in `include/` and `src/`. Put a program with `main()` in
`tests/`. Each file in `tests/` becomes its own executable, named after the
file, so `tests/like_counter_test.cpp` builds to `build/like_counter_test`.

## Building and running

```
cmake -B build && cmake --build build
./build/hello
```

## Requirements

- A C++23 compiler (GCC 14+ or Clang 18+)
- CMake 3.20+
