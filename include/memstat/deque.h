// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <deque>

#include "memstat/memstat.h"

namespace mem {

template <typename T, typename A>
struct Stat<std::deque<T, A>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::deque<T, A> &deq,
                        eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::deque<T, A>);
    constexpr size_t block_size = 512;
    size += ~(deq.size() * sizeof(T) - 1) % block_size;

    for (const auto &elem : deq) size += (eval_elem_mem)(elem);

    return size;
  }

  static size_t memstat(const std::deque<T, A> &deq) {
    return memstatf(deq, Stat<T>::memstat);
  }
};

}  // namespace mem
