// Copyright (C) 2026 Vice Audio
// SPDX-License-Identifier: LicenseRef-MITNC-1.0
#pragma once

#include <cstddef>
#include <limits>
#include <new>

namespace viceaudio::simd {
// Prepared DSP buffers have a stable 64-byte boundary for all supported ISAs.
template<class T>
struct AlignedAllocator {
    using value_type = T;
    constexpr AlignedAllocator() noexcept = default;
    template<class U> constexpr AlignedAllocator(const AlignedAllocator<U>&) noexcept {}

    [[nodiscard]] T* allocate(std::size_t count) {
        if (count > std::numeric_limits<std::size_t>::max() / sizeof(T))
            throw std::bad_array_new_length{};
        return static_cast<T*>(::operator new(count * sizeof(T), alignment));
    }
    void deallocate(T* ptr, std::size_t) noexcept {
        ::operator delete(ptr, alignment);
    }
    template<class U> constexpr bool operator==(const AlignedAllocator<U>&) const noexcept { return true; }
private:
    static constexpr std::align_val_t alignment{alignof(T) > 64 ? alignof(T) : 64};
};
}
