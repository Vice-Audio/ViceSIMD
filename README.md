# Vice SIMD

[![MITNC-1.0 license](https://img.shields.io/badge/License-MITNC--1.0-2563eb)](LICENSE.md)

**English** · [한국어](README.ko.md)

Vice SIMD is a header-only C++20 library for fixed-width floating-point packets,
reductions, lane-wise logarithms and exponentials, and aligned allocation.
It requires a C++20 standard library and has no third-party dependencies.

```cmake
add_subdirectory(ViceSIMD)
target_link_libraries(your_target PRIVATE ViceSIMD::ViceSIMD)
```

Include `<viceaudio/simd/packet.hpp>` and use `viceaudio::simd::Packet<float>`
or `Packet<double>`. A packet holds `Packet::width` samples. Read and write
operations require that many accessible samples and accept unaligned addresses.
The optional `vector_math.hpp` header provides lane-wise math. Its exponential
raises the floating-point exception flag `FE_INVALID` for a NaN input lane.
`aligned_buffer.hpp` provides `AlignedAllocator<T>` with at least 64-byte
alignment.

`VICE_SIMD_ISA` selects the build target. `AUTO` uses the compiler's target
flags. `SCALAR` uses portable arithmetic. On x86, `SSE4` targets the
128-bit packet path and `AVX2` targets 256-bit packets with FMA. Select
one ISA per program and run it on a compatible CPU. Compile without fast-math
when relying on NaN and signed-zero behavior.

Run the standalone smoke test with CMake 3.20 or later and CTest.

```sh
cmake -S . -B build -DVICE_SIMD_ISA=SCALAR
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On 2026-11-28, Vice Audio extracted four SIMD headers from Lamp commit
`ae28b61919969d4f989b54088d2add6f1de5236f`. For standalone use, Vice Audio
changed the namespace from `viceaudio::dsp` to `viceaudio::simd`, renamed the
`LAMP_SIMD_` preprocessor macros to use the `VICE_SIMD_` prefix, and added
`VICE_SIMD_FORCE_SCALAR` to select the scalar path explicitly.
This revision is licensed under [MITNC-1.0](LICENSE.md). The earlier `v0.1.0-rc.1` release remains under AGPL-3.0-only.


[Source notice / 변경 고지](NOTICE.md)
