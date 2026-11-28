# Radio Unit Frame Validation Lab

A small, deterministic C++17 project that models frame validation at a radio unit ingress boundary. It demonstrates input validation, explicit result codes, accepted and rejected counters, and a repeatable CMake/CTest workflow.

This is a learning and portfolio project. It is not a 4G or 5G protocol implementation and does not communicate with radio hardware.

## Validation rules

A frame is accepted when:

- Its payload is non-empty and no larger than the configured byte limit (4,096 bytes by default).
- Its sequence number is strictly greater than the last accepted sequence number. The first accepted sequence must therefore be greater than zero.
- Its signal level is between -120 dBm and 0 dBm, inclusive.

Rejected frames increment the rejected counter and do not advance the last accepted sequence number. A later frame can use a sequence greater than the last accepted frame, even if a frame with that sequence was rejected.

## Build and test

Requirements: CMake 3.16 or newer and a C++17 compiler. GCC/Clang and MSVC warning options are selected by CMake.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The tests use explicit checks, so they remain active in Release builds where `NDEBUG` disables C/C++ `assert` statements.

## Run the demo

```sh
./build/radio_unit_demo
```

On multi-configuration generators such as Visual Studio, the executable may be under `build/Debug` or `build/Release`.

The demo accepts two sequential frames, rejects a duplicate sequence, and prints the final accepted and rejected counters.

## Project layout

```text
include/radio/       Public frame and radio-unit interfaces
src/                 Validation logic, radio-unit logic, and demo
tests/               CTest executable
.github/workflows/   Ubuntu build and test workflow
```
