// SPDX-License-Identifier: GPL-2.0-only
// Copyright © mozahzah. All rights reserved.
// Author: mozahzah

#pragma once

#include <atomic>
#include <cstdlib>
#include <memory>
#include <new>
#include <optional>
#include <type_traits>

using size_t = std::size_t;

#ifdef __cpp_lib_hardware_interference_size
    #define CACHE_LINE_SIZE std::hardware_destructive_interference_size
#else
    #define CACHE_LINE_SIZE 64
#endif

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x) __builtin_expect((x), 1)
    #define UNLIKELY(x) __builtin_expect((x), 0)
#else
    #define LIKELY(x) (x)
    #define UNLIKELY(x) (x)
#endif