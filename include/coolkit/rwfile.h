// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <fstream>
#include <iterator>
#include <string>
#include <string_view>

inline std::string read_file(const std::string& filename) {
  std::ifstream ifs{filename};
  return std::string{std::istreambuf_iterator<char>{ifs},
                     std::istreambuf_iterator<char>{}};
}

inline void read_file(const std::string& filename, std::string& out) {
  std::ifstream ifs{filename};
  out.assign(std::istreambuf_iterator<char>{ifs},
             std::istreambuf_iterator<char>{});
}

inline void write_file(const std::string& filename, std::string_view s) {
  std::ofstream ofs{filename};
  ofs.write(s.data(), static_cast<std::streamsize>(s.size()));
}
