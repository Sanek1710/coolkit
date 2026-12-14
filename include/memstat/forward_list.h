// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <forward_list>

#include "memstat/memstat.h"

namespace mem {

template <typename T, typename A>
struct Stat<std::forward_list<T, A>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::forward_list<T, A> &lst,
                        eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::forward_list<T, A>);
    size += lst.size() * (sizeof(void *));

    for (const auto &elem : lst) size += (eval_elem_mem)(elem);

    return size;
  }

  static size_t memstat(const std::forward_list<T, A> &lst) {
    return memstatf(lst, Stat<T>::memstat);
  }
};

}  // namespace mem
