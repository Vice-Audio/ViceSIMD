// Copyright (C) 2026 Vice Audio
// SPDX-License-Identifier: LicenseRef-MITNC-1.0
#include <viceaudio/simd/aligned_buffer.hpp>
#include <viceaudio/simd/packet.hpp>
#include <viceaudio/simd/vector_math.hpp>

#include <algorithm>
#include <array>
#include <cfenv>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

using namespace viceaudio::simd;

#if defined(VICE_SIMD_TEST_SCALAR)
static_assert(!VICE_SIMD_X86 && !VICE_SIMD_AVX2 && !VICE_SIMD_SSE4);
#elif defined(VICE_SIMD_TEST_SSE4)
static_assert(VICE_SIMD_X86 && !VICE_SIMD_AVX2 && VICE_SIMD_SSE4);
#elif defined(VICE_SIMD_TEST_AVX2)
static_assert(VICE_SIMD_X86 && VICE_SIMD_AVX2 && !VICE_SIMD_SSE4);
#endif

template<class P>
bool packetChecks() {
    using T = typename P::Sample;
    alignas(64) std::array<T, P::width + 2> input{}, output{};
    for (std::size_t i = 0; i < P::width; ++i)
        input[i + 1] = T(i + 1);
    const auto packet = P::read(input.data() + 1);
    const auto six = P::filled(T(6));
    const auto two = P::filled(T(2));
    const auto three = P::filled(T(3));
    ((packet + six) - two * three / P::filled(T(1))).write(output.data() + 1);
    if (output != input ||
        horizontalSum(packet) != T(P::width * (P::width + 1) / 2) ||
        horizontalMaximum(packet) != T(P::width))
        return false;

    const auto filledWith = [](P value, T expected) {
        return std::all_of(value.lanes.begin(), value.lanes.end(),
                           [&](T lane) { return lane == expected; });
    };
    const auto ten = P::filled(T(10));
    if (!filledWith(multiplyAdd(two, three, ten), T(16)) ||
        !filledWith(subtractProduct(two, three, ten), T(4)) ||
        !filledWith(limit(ten, two, three), T(3)) ||
        !filledWith(magnitude(P::filled(T(-2))), T(2)) ||
        !filledWith(naturalLog(P::filled(T(1))), T(0)) ||
        !filledWith(binaryLog(P::filled(T(8))), T(3)) ||
        !filledWith(exponential(P::filled(T(0))), T(1)))
        return false;

    const auto nan = P::filled(std::numeric_limits<T>::quiet_NaN());
    if (!std::isnan(minimum(two, nan).lanes.front()) ||
        !std::isnan(maximum(two, nan).lanes.front()) ||
        !filledWith(minimum(nan, two), T(2)) ||
        !filledWith(maximum(nan, two), T(2)) ||
        !std::signbit(minimum(P::filled(T(0)), P::filled(T(-0.0))).lanes.front()))
        return false;

    std::feclearexcept(FE_ALL_EXCEPT);
    const auto expNan = exponential(nan);
    return std::isnan(expNan.lanes.front()) && (std::fetestexcept(FE_INVALID) & FE_INVALID);
}

int main() {
    struct alignas(128) OverAligned { char byte; };
    std::vector<float, AlignedAllocator<float>> samples(8);
    std::vector<OverAligned, AlignedAllocator<OverAligned>> blocks(2);
    if (reinterpret_cast<std::uintptr_t>(samples.data()) % 64 ||
        reinterpret_cast<std::uintptr_t>(blocks.data()) % 128) {
        std::cerr << "Aligned allocator checks failed\n";
        return 1;
    }
    if (!packetChecks<Packet<float>>() || !packetChecks<Packet<double>>() ||
        !packetChecks<Packet<float, 4>>() || !packetChecks<Packet<double, 2>>()) {
        std::cerr << "Packet checks failed\n";
        return 1;
    }
    std::cout << "Vice SIMD checks passed, float lanes=" << Packet<float>::width
              << ", double lanes=" << Packet<double>::width
              << ", x86=" << VICE_SIMD_X86
              << ", SSE4=" << VICE_SIMD_SSE4
              << ", AVX2=" << VICE_SIMD_AVX2 << '\n';
}
