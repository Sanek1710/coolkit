// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <string>

#include "memstat/memstat.h"

namespace mem {

template <typename C, typename T, typename A>
struct Stat<std::basic_string<C, T, A>> {
  static size_t memstat(const std::basic_string<C, T, A> &str) {
    static const size_t sso_length = std::basic_string<C, T, A>{}.capacity();
    size_t size = sizeof(std::basic_string<C, T, A>);
    if (str.capacity() > sso_length) size += (str.capacity() + 1) * sizeof(C);
    return size;
  }
};

}  // namespace mem
