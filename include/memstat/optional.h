// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <optional>

#include "memstat/memstat.h"

namespace mem {

template <typename T>
struct Stat<std::optional<T>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::optional<T> &opt,
                        eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::optional<T>);
    if (opt) {
      size -= sizeof(T);
      size += (eval_elem_mem)(*opt);
    };
    return size;
  }

  static size_t memstat(const std::optional<T> &opt) {
    return memstatf(opt, Stat<T>::memstat);
  }
};

}  // namespace mem
