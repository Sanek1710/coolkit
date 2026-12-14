// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

// Lightweight coolkit entry point. Only the memstat specializations for
// standard headers included before this point are activated; include
// "memstat/auto.h" again (or a specific "memstat/<container>.h") to pick up
// more standard headers.
#include "macro.h"
#include "memstat/auto.h"
#include "memstat/memstat.h"

// Convenience macros for adding memstat to structures
#define MEMSTAT_FIELD(res, field) \
  res += ::mem::memstat(field) - sizeof(field)
#define INLINE_MEMSTAT(Type, fields...)                    \
  size_t memstat() const {                                 \
    size_t size = sizeof(Type);                            \
    PP_FOREACH_LIST(PP_BIND(MEMSTAT_FIELD, size), fields); \
    return size;                                           \
  }

#define OBJ_MEMSTAT_FIELD(res, obj, field) \
  res += ::mem::memstat(obj.field) - sizeof(obj.field)
#define MEMSTAT_STRUCT(Type, fields...)                               \
  namespace mem {                                                     \
  template <>                                                         \
  struct Stat<Type> {                                                 \
    static size_t memstat(const Type& obj) {                          \
      size_t size = sizeof(Type);                                     \
      PP_FOREACH_LIST(PP_BIND(OBJ_MEMSTAT_FIELD, size, obj), fields); \
      return size;                                                    \
    }                                                                 \
  };                                                                  \
  }
