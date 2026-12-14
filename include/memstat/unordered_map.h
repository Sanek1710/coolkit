// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <unordered_map>

#include "memstat/memstat.h"
#include "memstat/pair.h"

namespace mem {

template <typename K, typename V, typename H, typename E, typename A>
struct Stat<std::unordered_map<K, V, H, E, A>> {
  template <typename eval_elem_mem_t>
  static size_t memstatf(const std::unordered_map<K, V, H, E, A> &map,
                        eval_elem_mem_t &&eval_elem_mem) {
    size_t size = sizeof(std::unordered_map<K, V, H, E, A>);
    size += map.size() * sizeof(void *);
    size += map.bucket_count() * sizeof(void *);

    for (const auto &item : map) {
      size += (eval_elem_mem)(item);
    }

    return size;
  }

  static size_t memstat(const std::unordered_map<K, V, H, E, A> &map) {
    return memstatf(map, Stat<std::pair<const K, V>>::memstat);
  }
};

}  // namespace mem
