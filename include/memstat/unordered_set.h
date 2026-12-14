// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <unordered_set>

#include "memstat/memstat.h"

namespace mem {

template <typename T, typename H, typename E, typename A>
struct Stat<std::unordered_set<T, H, E, A>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::unordered_set<T, H, E, A> &set,
                        eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::unordered_set<T, H, E, A>);
    size += set.size() * sizeof(void *);
    size += set.bucket_count() * sizeof(void *);

    for (const auto &item : set) {
      size += (eval_elem_mem)(item);
    }

    return size;
  }

  static size_t memstat(const std::unordered_set<T, H, E, A> &set) {
    return memstatf(set, Stat<T>::memstat);
  }
};

}  // namespace mem
