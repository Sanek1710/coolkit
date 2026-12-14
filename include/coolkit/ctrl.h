// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <cctype>
#include <ostream>
#include <string_view>

namespace ctrl_detail {

inline std::ostream& print_char(std::ostream& os, char c) {
  // clang-format off
  switch (c) {
    case '\\': return os << "\\\\";
    case '\0': return os << "\\0";
    case '\a': return os << "\\a";
    case '\b': return os << "\\b";
    case '\t': return os << "\\t";
    case '\n': return os << "\\n";
    case '\v': return os << "\\v";
    case '\f': return os << "\\f";
    case '\r': return os << "\\r";
    default: break;
  }
  // clang-format on
  const auto uc = static_cast<unsigned char>(c);
  if (!std::iscntrl(uc)) return os << c;
  return os << "\\.";
}

}  // namespace ctrl_detail

struct ctrl_str {
  ctrl_str(std::string_view sv) : sv(sv) {}
  ctrl_str(char c) : letter(c), sv(&letter, 1) {}

  ctrl_str(const ctrl_str& other) : letter(other.letter), sv(other.sv) {
    if (other.sv.data() == &other.letter) sv = std::string_view(&letter, 1);
  }

  ctrl_str& operator=(const ctrl_str& other) {
    if (this == &other) return *this;
    letter = other.letter;
    sv = other.sv.data() == &other.letter ? std::string_view(&letter, 1)
                                          : other.sv;
    return *this;
  }

  char letter = '\0';
  std::string_view sv;
};

inline std::ostream& operator<<(std::ostream& os, const ctrl_str& ctrls) {
  for (char c : ctrls.sv) ctrl_detail::print_char(os, c);
  return os;
}
