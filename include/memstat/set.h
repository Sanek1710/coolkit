// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <set>

#include "memstat/memstat.h"

namespace mem {

template <typename T, typename C, typename A>
struct Stat<std::set<T, C, A>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::set<T, C, A> &set,
                        eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::set<T, C, A>);
    size += set.size() * (3 * sizeof(void *));

    for (const auto &el : set) {
      size += (eval_elem_mem)(el);
    }

    return size;
  }

  static size_t memstat(const std::set<T, C, A> &set) {
    return memstatf(set, Stat<T>::memstat);
  }
};

}  // namespace mem
