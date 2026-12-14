// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

// no pragma once since we actually want to include it multiple times
// in case new stl headers were added along include chains

#include "memstat.h"

#if defined(_DEQUE_) || defined(_GLIBCXX_DEQUE) || defined(_LIBCPP_DEQUE)
#include "memstat/deque.h"
#endif

#if defined(_FORWARD_LIST_) || defined(_GLIBCXX_FORWARD_LIST) || \
    defined(_LIBCPP_FORWARD_LIST)
#include "memstat/forward_list.h"
#endif

#if defined(_LIST_) || defined(_GLIBCXX_LIST) || defined(_LIBCPP_LIST)
#include "memstat/list.h"
#endif

#if defined(_MAP_) || defined(_GLIBCXX_MAP) || defined(_LIBCPP_MAP)
#include "memstat/map.h"
#endif

#if defined(_OPTIONAL_) || defined(_GLIBCXX_OPTIONAL) || \
    defined(_LIBCPP_OPTIONAL)
#include "memstat/optional.h"
#endif

#if defined(_UTILITY_) || defined(_GLIBCXX_UTILITY) || \
    defined(_LIBCPP_UTILITY)
#include "memstat/pair.h"
#endif

#if defined(_SET_) || defined(_GLIBCXX_SET) || defined(_LIBCPP_SET)
#include "memstat/set.h"
#endif

#if defined(_STRING_) || defined(_GLIBCXX_STRING) || defined(_LIBCPP_STRING)
#include "memstat/string.h"
#endif

#if defined(_UNORDERED_MAP_) || defined(_GLIBCXX_UNORDERED_MAP) || \
    defined(_LIBCPP_UNORDERED_MAP)
#include "memstat/unordered_map.h"
#endif

#if defined(_UNORDERED_SET_) || defined(_GLIBCXX_UNORDERED_SET) || \
    defined(_LIBCPP_UNORDERED_SET)
#include "memstat/unordered_set.h"
#endif

#if defined(_VECTOR_) || defined(_GLIBCXX_VECTOR) || defined(_LIBCPP_VECTOR)
#include "memstat/vector.h"
#endif
