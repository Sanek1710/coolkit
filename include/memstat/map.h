// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <map>

#include "memstat/memstat.h"
#include "memstat/pair.h"

namespace mem {

template <typename K, typename V, typename C, typename A>
struct Stat<std::map<K, V, C, A>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::map<K, V, C, A> &map,
                        eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::map<K, V, C, A>);
    size += map.size() * (3 * sizeof(void *));

    for (const auto &el : map) {
      size += (eval_elem_mem)(el);
    }

    return size;
  }
  static size_t memstat(const std::map<K, V, C, A> &map) {
    return memstatf(map, Stat<std::pair<const K, V>>::memstat);
  }
};

}  // namespace mem
