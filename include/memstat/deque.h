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
    constexpr size_t block_bytes = 512;
    constexpr size_t elem_bytes = sizeof(T);
    constexpr size_t elems_per_block =
        block_bytes / elem_bytes > 0 ? block_bytes / elem_bytes : 1;
    const size_t blocks =
        (deq.size() + elems_per_block - 1) / elems_per_block;
    size += blocks * elems_per_block * elem_bytes - deq.size() * elem_bytes;

    for (const auto &elem : deq) size += (eval_elem_mem)(elem);

    return size;
  }

  static size_t memstat(const std::deque<T, A> &deq) {
    return memstatf(deq, Stat<T>::memstat);
  }
};

}  // namespace mem
