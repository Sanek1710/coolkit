// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <cstddef>
#include <cstdio>
#include <ostream>
#include <type_traits>
#include <utility>

namespace mem {

// Helper to detect if type has memstat method
template <typename T, typename = void>
struct has_memstat_method : std::false_type {};

template <typename T>
struct has_memstat_method<T, std::void_t<decltype(std::declval<T>().memstat())>>
    : std::true_type {};

template <typename T>
constexpr bool has_memstat_method_v = has_memstat_method<T>::value;

struct Size {
  Size(size_t nbytes) : nbytes{nbytes} {}

  size_t nbytes;
};

inline std::ostream &operator<<(std::ostream &os, Size memsize) {
  static constexpr size_t kibi = 1024UL;

  char buffer[32];  // NOLINT(*-magic-numbers)
  const auto dbl_nbytes = static_cast<double>(memsize.nbytes);

  // NOLINTBEGIN(*-vararg)
  if (memsize.nbytes < kibi) {
    (void)std::snprintf(buffer, sizeof(buffer), "%6.2lf B", dbl_nbytes);
  } else if (memsize.nbytes < kibi * kibi) {
    (void)std::snprintf(buffer, sizeof(buffer), "%6.2lf K", dbl_nbytes / kibi);
  } else if (memsize.nbytes < kibi * kibi * kibi) {
    (void)std::snprintf(buffer, sizeof(buffer), "%6.2lf M",
                        dbl_nbytes / kibi / kibi);
  } else {
    (void)std::snprintf(buffer, sizeof(buffer), "%6.2lf G",
                        dbl_nbytes / kibi / kibi / kibi);
  }
  // NOLINTEND(*-vararg)
  return os << buffer;
}

// Types without a matching specialization (or a memstat method) are
// intentionally unsupported, so that an estimate is never silently wrong.
template <typename T, typename = void>
struct Stat {
  static constexpr bool is_default = true;

  static size_t memstat(const T &val) {
    if constexpr (has_memstat_method_v<T>) {
      return val.memstat();
    } else {
      static_assert(std::is_trivially_copyable_v<T>,
                    "memstat is not available for this type");
      return sizeof(T);
    }
  }
};

namespace detail {

template <typename T, typename = void>
struct is_default_stat : std::false_type {};

template <typename T>
struct is_default_stat<T, std::void_t<decltype(Stat<T>::is_default)>>
    : std::true_type {};

}  // namespace detail

// Main function
template <typename T>
size_t memstat(const T &val) {
  return Stat<T>::memstat(val);
}

// Detect whether a memstat estimate is available for T.
template <typename T>
struct has_stat
    : std::bool_constant<!detail::is_default_stat<T>::value ||
                         has_memstat_method_v<T> ||
                         std::is_trivially_copyable_v<T>> {};

template <typename T>
constexpr bool has_stat_v = has_stat<T>::value;

struct default_memstat {
  template <typename T>
  constexpr size_t operator()(const T &value) const {
    return memstat(value);
  }
};

template <typename Container, typename... eval_elem_mem_t>
size_t memstat_container(const Container &container,
                         eval_elem_mem_t &&...eval_elem_mem) {
  return Stat<Container>::memstatf(
      container, std::forward<eval_elem_mem_t>(eval_elem_mem)...);
}

}  // namespace mem
