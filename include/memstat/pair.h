// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <utility>

#include "memstat/memstat.h"

namespace mem {

template <typename T1, typename T2>
struct Stat<std::pair<T1, T2>> {
  template <typename eval_elem1_mem_t, typename eval_elem2_mem_t>
  static size_t memstatf(const std::pair<T1, T2> &pair,
                        eval_elem1_mem_t &&eval_elem1_mem,
                        eval_elem2_mem_t &&eval_elem2_mem) {
    size_t size = sizeof(std::pair<T1, T2>) - sizeof(T1) - sizeof(T2);

    size += (eval_elem1_mem)(pair.first);
    size += (eval_elem2_mem)(pair.second);

    return size;
  }

  static size_t memstat(const std::pair<T1, T2> &pair) {
    return memstatf(pair, Stat<T1>::memstat, Stat<T2>::memstat);
  }
};

}  // namespace mem
