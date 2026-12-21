// Copyright (C) 2026 Vice Audio
// SPDX-License-Identifier: LicenseRef-MITNC-1.0
#pragma once

#include "simd_target.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <cstdint>
#include <limits>
#include <type_traits>
#if VICE_SIMD_X86
#include <immintrin.h>
#endif

namespace viceaudio::simd {
template<class T> inline constexpr std::size_t nativeWidth = (VICE_SIMD_AVX2 ? 32u : 16u) / sizeof(T);

// The value is a fixed sample group. Loads have no alignment precondition and
// the type owns no memory. Intrinsics below define native FP operand order.
template<class T, std::size_t N = nativeWidth<T>>
struct Packet {
    using Sample = T;
    static constexpr std::size_t width = N;
    std::array<T, N> lanes{};

    static Packet read(const T* source) noexcept {
        Packet p;
        std::memcpy(p.lanes.data(), source, sizeof(T) * N);
        return p;
    }
    void write(T* destination) const noexcept {
        std::memcpy(destination, lanes.data(), sizeof(T) * N);
    }
    static constexpr Packet filled(T value) noexcept {
        Packet p;
        p.lanes.fill(value);
        return p;
    }
};

namespace detail {
template<class T, std::size_t N> struct Arithmetic {
    using P = Packet<T,N>;
    static P add(P a, P b) noexcept {
        for (std::size_t i = 0; i < N; ++i) a.lanes[i] = a.lanes[i] + b.lanes[i];
        return a;
    }
    static P subtract(P a, P b) noexcept {
        for (std::size_t i = 0; i < N; ++i) a.lanes[i] = a.lanes[i] - b.lanes[i];
        return a;
    }
    static P multiply(P a, P b) noexcept {
        for (std::size_t i = 0; i < N; ++i) a.lanes[i] = a.lanes[i] * b.lanes[i];
        return a;
    }
    static P divide(P a, P b) noexcept {
        for (std::size_t i = 0; i < N; ++i) a.lanes[i] = a.lanes[i] / b.lanes[i];
        return a;
    }
    static P maximum(P a, P b) noexcept {
        for (std::size_t i = 0; i < N; ++i) a.lanes[i] = a.lanes[i] > b.lanes[i] ? a.lanes[i] : b.lanes[i];
        return a;
    }
    static P minimum(P a, P b) noexcept {
        for (std::size_t i = 0; i < N; ++i) a.lanes[i] = a.lanes[i] < b.lanes[i] ? a.lanes[i] : b.lanes[i];
        return a;
    }
    static P multiplyAdd(P a, P b, P c) noexcept { return add(multiply(a,b),c); }
    static P subtractProduct(P a, P b, P c) noexcept { return subtract(c,multiply(a,b)); }
};
#if VICE_SIMD_X86
template<> struct Arithmetic<float, 4> {
    using P = Packet<float, 4>;
    static auto reg(P p) noexcept { return _mm_loadu_ps(p.lanes.data()); }
    static P packet(decltype(_mm_setzero_ps()) r) noexcept {
        P p;
        _mm_storeu_ps(p.lanes.data(), r);
        return p;
    }
    static P add(P a, P b) noexcept { return packet(_mm_add_ps(reg(a), reg(b))); }
    static P subtract(P a, P b) noexcept { return packet(_mm_sub_ps(reg(a), reg(b))); }
    static P multiply(P a, P b) noexcept { return packet(_mm_mul_ps(reg(a), reg(b))); }
    static P divide(P a, P b) noexcept { return packet(_mm_div_ps(reg(a), reg(b))); }
    static P minimum(P a, P b) noexcept { return packet(_mm_min_ps(reg(a), reg(b))); }
    static P maximum(P a, P b) noexcept { return packet(_mm_max_ps(reg(a), reg(b))); }
    static P multiplyAdd(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm_fmadd_ps(reg(a), reg(b), reg(c)));
#else
        return add(multiply(a,b),c);
#endif
    }
    static P subtractProduct(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm_fnmadd_ps(reg(a), reg(b), reg(c)));
#else
        return subtract(c,multiply(a,b));
#endif
    }
};
#endif
#if VICE_SIMD_X86
template<> struct Arithmetic<double, 2> {
    using P = Packet<double, 2>;
    static auto reg(P p) noexcept { return _mm_loadu_pd(p.lanes.data()); }
    static P packet(decltype(_mm_setzero_pd()) r) noexcept {
        P p;
        _mm_storeu_pd(p.lanes.data(), r);
        return p;
    }
    static P add(P a, P b) noexcept { return packet(_mm_add_pd(reg(a), reg(b))); }
    static P subtract(P a, P b) noexcept { return packet(_mm_sub_pd(reg(a), reg(b))); }
    static P multiply(P a, P b) noexcept { return packet(_mm_mul_pd(reg(a), reg(b))); }
    static P divide(P a, P b) noexcept { return packet(_mm_div_pd(reg(a), reg(b))); }
    static P minimum(P a, P b) noexcept { return packet(_mm_min_pd(reg(a), reg(b))); }
    static P maximum(P a, P b) noexcept { return packet(_mm_max_pd(reg(a), reg(b))); }
    static P multiplyAdd(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm_fmadd_pd(reg(a), reg(b), reg(c)));
#else
        return add(multiply(a,b),c);
#endif
    }
    static P subtractProduct(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm_fnmadd_pd(reg(a), reg(b), reg(c)));
#else
        return subtract(c,multiply(a,b));
#endif
    }
};
#endif
#if VICE_SIMD_AVX2
template<> struct Arithmetic<float, 8> {
    using P = Packet<float, 8>;
    static auto reg(P p) noexcept { return _mm256_loadu_ps(p.lanes.data()); }
    static P packet(decltype(_mm256_setzero_ps()) r) noexcept {
        P p;
        _mm256_storeu_ps(p.lanes.data(), r);
        return p;
    }
    static P add(P a, P b) noexcept { return packet(_mm256_add_ps(reg(a), reg(b))); }
    static P subtract(P a, P b) noexcept { return packet(_mm256_sub_ps(reg(a), reg(b))); }
    static P multiply(P a, P b) noexcept { return packet(_mm256_mul_ps(reg(a), reg(b))); }
    static P divide(P a, P b) noexcept { return packet(_mm256_div_ps(reg(a), reg(b))); }
    static P minimum(P a, P b) noexcept { return packet(_mm256_min_ps(reg(a), reg(b))); }
    static P maximum(P a, P b) noexcept { return packet(_mm256_max_ps(reg(a), reg(b))); }
    static P multiplyAdd(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm256_fmadd_ps(reg(a), reg(b), reg(c)));
#else
        return add(multiply(a,b),c);
#endif
    }
    static P subtractProduct(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm256_fnmadd_ps(reg(a), reg(b), reg(c)));
#else
        return subtract(c,multiply(a,b));
#endif
    }
};
#endif
#if VICE_SIMD_AVX2
template<> struct Arithmetic<double, 4> {
    using P = Packet<double, 4>;
    static auto reg(P p) noexcept { return _mm256_loadu_pd(p.lanes.data()); }
    static P packet(decltype(_mm256_setzero_pd()) r) noexcept {
        P p;
        _mm256_storeu_pd(p.lanes.data(), r);
        return p;
    }
    static P add(P a, P b) noexcept { return packet(_mm256_add_pd(reg(a), reg(b))); }
    static P subtract(P a, P b) noexcept { return packet(_mm256_sub_pd(reg(a), reg(b))); }
    static P multiply(P a, P b) noexcept { return packet(_mm256_mul_pd(reg(a), reg(b))); }
    static P divide(P a, P b) noexcept { return packet(_mm256_div_pd(reg(a), reg(b))); }
    static P minimum(P a, P b) noexcept { return packet(_mm256_min_pd(reg(a), reg(b))); }
    static P maximum(P a, P b) noexcept { return packet(_mm256_max_pd(reg(a), reg(b))); }
    static P multiplyAdd(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm256_fmadd_pd(reg(a), reg(b), reg(c)));
#else
        return add(multiply(a,b),c);
#endif
    }
    static P subtractProduct(P a, P b, P c) noexcept {
#if VICE_SIMD_AVX2
        return packet(_mm256_fnmadd_pd(reg(a), reg(b), reg(c)));
#else
        return subtract(c,multiply(a,b));
#endif
    }
};
#endif
} // namespace detail
template<class T, std::size_t N>
inline Packet<T,N> operator+(Packet<T,N> a, Packet<T,N> b) noexcept {
    return detail::Arithmetic<T,N>::add(a, b);
}
template<class T, std::size_t N>
inline Packet<T,N> operator-(Packet<T,N> a, Packet<T,N> b) noexcept {
    return detail::Arithmetic<T,N>::subtract(a, b);
}
template<class T, std::size_t N>
inline Packet<T,N> operator*(Packet<T,N> a, Packet<T,N> b) noexcept {
    return detail::Arithmetic<T,N>::multiply(a, b);
}
template<class T, std::size_t N>
inline Packet<T,N> operator/(Packet<T,N> a, Packet<T,N> b) noexcept {
    return detail::Arithmetic<T,N>::divide(a, b);
}
template<class T, std::size_t N>
inline Packet<T,N> minimum(Packet<T,N> a, Packet<T,N> b) noexcept {
    return detail::Arithmetic<T,N>::minimum(a, b);
}
template<class T, std::size_t N>
inline Packet<T,N> maximum(Packet<T,N> a, Packet<T,N> b) noexcept {
    return detail::Arithmetic<T,N>::maximum(a, b);
}
template<class T, std::size_t N>
inline Packet<T,N> multiplyAdd(Packet<T,N> a, Packet<T,N> b, Packet<T,N> c) noexcept {
    return detail::Arithmetic<T,N>::multiplyAdd(a, b, c);
}
template<class T, std::size_t N>
inline Packet<T,N> subtractProduct(Packet<T,N> a, Packet<T,N> b, Packet<T,N> c) noexcept {
    return detail::Arithmetic<T,N>::subtractProduct(a, b, c);
}

template<class P> inline P limit(P x, P lo, P hi) noexcept { return minimum(maximum(lo,x),hi); }

template<class P> inline P magnitude(P x) noexcept {
    for (auto& value : x.lanes) value = std::abs(value);
    return x;
}

// The first operand wins when both operands carry NaN payloads. Inspecting
// integer bits avoids raising a second floating-point exception for sNaN.
template<class T>
inline T orderedSum(T first, T second) noexcept {
    using U = std::conditional_t<sizeof(T) == 4, std::uint32_t, std::uint64_t>;
    constexpr U infinity = std::bit_cast<U>(std::numeric_limits<T>::infinity());
    constexpr U quiet = (infinity & -infinity) >> 1;
    const T result = first + second;
    const U bits = std::bit_cast<U>(first);
    if ((bits & (std::numeric_limits<U>::max() >> 1)) > infinity)
        return std::bit_cast<T>(bits | (std::bit_cast<U>(result) & quiet));
    return result;
}

// Fold wide registers to 128 bits, then pair the outer and inner float
// lanes. Preserve the ISA-specific ordering of exceptional operands.
template<class T, std::size_t N>
inline T horizontalSum(Packet<T,N> x) noexcept {
    constexpr std::size_t narrow = 16 / sizeof(T);
    for (std::size_t step = N / 2; step >= narrow; step /= 2)
        for (std::size_t i = 0; i < step; ++i)
            x.lanes[i] = orderedSum(x.lanes[i], x.lanes[i + step]);
    if constexpr (sizeof(T) == 4 && N >= 4) {
        if constexpr (VICE_SIMD_AVX2)
            return orderedSum(orderedSum(x.lanes[0], x.lanes[3]), orderedSum(x.lanes[1], x.lanes[2]));
        else
            return orderedSum(orderedSum(x.lanes[2], x.lanes[1]), orderedSum(x.lanes[3], x.lanes[0]));
    } else if constexpr (N >= 2) {
        if constexpr (VICE_SIMD_AVX2) return orderedSum(x.lanes[0], x.lanes[1]);
        else return orderedSum(x.lanes[1], x.lanes[0]);
    } else return x.lanes[0];
}
template<class T, std::size_t N>
inline T horizontalMaximum(Packet<T,N> x) noexcept {
#if VICE_SIMD_X86
    if constexpr (std::is_same_v<T,float> && (N == 4 || N == 8)) {
        auto half = _mm_loadu_ps(x.lanes.data());
#if VICE_SIMD_AVX2
        if constexpr (N == 8)
            half = _mm_max_ps(half, _mm_loadu_ps(x.lanes.data() + 4));
#endif
        const auto reverse = _mm_shuffle_ps(half, half, _MM_SHUFFLE(0,1,2,3));
        const auto pairs = _mm_max_ps(half, reverse);
        const auto adjacent = _mm_shuffle_ps(pairs, pairs, _MM_SHUFFLE(2,3,0,1));
        return _mm_cvtss_f32(_mm_max_ps(pairs, adjacent));
    }
#endif
    for (std::size_t step = N / 2; step; step /= 2)
        for (std::size_t i = 0; i < step; ++i)
            x.lanes[i] = x.lanes[i] > x.lanes[i+step] ? x.lanes[i] : x.lanes[i+step];
    return x.lanes[0];
}
} // namespace viceaudio::simd
