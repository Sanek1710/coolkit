// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <utility>
#include <vector>

#include "memstat/memstat.h"

namespace mem {

template <typename T, typename A>
struct Stat<std::vector<T, A>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::vector<T, A> &vec,
                         eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::vector<T, A>);
    size += (vec.capacity() - vec.size()) * sizeof(T);

    for (const auto &elem : vec) size += (eval_elem_mem)(elem);

    return size;
  }

  static size_t memstat(const std::vector<T, A> &vec) {
    return memstatf(vec, Stat<T>::memstat);
  }
};

}  // namespace mem
