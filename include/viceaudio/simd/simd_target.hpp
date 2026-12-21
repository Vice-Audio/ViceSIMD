// Copyright (C) 2026 Vice Audio
// SPDX-License-Identifier: LicenseRef-MITNC-1.0
#pragma once

#if !defined(VICE_SIMD_FORCE_SCALAR) && (defined(_M_X64) || defined(__x86_64__) || defined(_M_IX86) || defined(__i386__))
#define VICE_SIMD_X86 1
#else
#define VICE_SIMD_X86 0
#endif

#ifndef VICE_SIMD_AVX2
#if VICE_SIMD_X86 && defined(__AVX2__)
#define VICE_SIMD_AVX2 1
#else
#define VICE_SIMD_AVX2 0
#endif
#endif
#ifndef VICE_SIMD_SSE4
#if VICE_SIMD_X86 && !VICE_SIMD_AVX2 && defined(__SSE4_1__)
#define VICE_SIMD_SSE4 1
#else
#define VICE_SIMD_SSE4 0
#endif
#endif
#ifndef VICE_SIMD_SSE2
#define VICE_SIMD_SSE2 (VICE_SIMD_X86 && !VICE_SIMD_SSE4 && !VICE_SIMD_AVX2)
#endif

#ifdef _MSC_VER
#define VICE_SIMD_NOINLINE __declspec(noinline)
#else
#define VICE_SIMD_NOINLINE __attribute__((noinline))
#endif
