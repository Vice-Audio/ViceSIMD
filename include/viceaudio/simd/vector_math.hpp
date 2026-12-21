// Copyright (C) 2026 Vice Audio
// SPDX-License-Identifier: LicenseRef-MITNC-1.0
#pragma once

#include "packet.hpp"
#include <cfenv>
#include <cmath>

namespace viceaudio::simd {
template<class T, std::size_t N>
inline Packet<T, N> naturalLog(Packet<T, N> input) noexcept {
    for (auto& value : input.lanes) value = std::log(value);
    return input;
}

template<class T, std::size_t N>
inline Packet<T, N> binaryLog(Packet<T, N> input) noexcept {
    for (auto& value : input.lanes) value = std::log2(value);
    return input;
}

template<class T, std::size_t N>
inline Packet<T, N> exponential(Packet<T, N> input) noexcept {
    bool invalid = false;
    for (auto& value : input.lanes) {
        invalid |= std::isnan(value);
        value = std::exp(value);
    }
    // A NaN in the overlap analyser's bulk exp sets the invalid flag.
    // Its scalar tail has its own, ordinary std::exp semantics.
    if (invalid) std::feraiseexcept(FE_INVALID);
    return input;
}
} // namespace viceaudio::simd
