// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Sanek1710

#pragma once

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>

#include "timer.h"

class ProgressBar {
  // First half fills up, second half empties out.
  inline static std::string loading =
      "##################################################"
      "--------------------------------------------------";
  inline static const std::size_t loading_size = loading.size() / 2;

 public:
  ProgressBar() { print("", ""); }
  ~ProgressBar() { print("\r", "\n"); }

  void operator()(std::size_t current, std::size_t total) {
    if (total == 0) return;
    const std::size_t percentage = 100 * (current + 1) / total;
    // Only the caller that advances the bar past the last printed percentage
    // does any output, so concurrent calls never interleave on a single step.
    std::size_t seen = last_percentage.load(std::memory_order_relaxed);
    while (seen < percentage) {
      if (last_percentage.compare_exchange_weak(seen, percentage,
                                                std::memory_order_relaxed)) {
        print_thread_safe("\r", "");
        return;
      }
    }
  }

 private:
  std::atomic<std::size_t> last_percentage{0};
  std::atomic_flag printing = ATOMIC_FLAG_INIT;
  BaseTimer timer;

  /// Serialize the actual write across threads with a tiny atomic spinlock so
  /// progress lines never interleave, without pulling in a mutex.
  void print_thread_safe(const char* start, const char* end) {
    while (printing.test_and_set(std::memory_order_acquire)) {
    }
    print(start, end);
    printing.clear(std::memory_order_release);
  }

  void print(const char* start, const char* end) {
    const std::size_t percentage = last_percentage.load();
    const std::size_t nmarks =
        std::min(loading_size, percentage * loading_size / 100);
    std::string_view loading_view{loading.data() + loading_size - nmarks,
                                  loading_size};
    const std::size_t ms = timer.elapsed();
    const std::size_t est_ms_left = ms * 100 / (percentage + 1);
    std::cerr << start << "[" << loading_view << "] " << percentage << "% ("
              << ms << " ms / " << est_ms_left << " ms)" << end;
  }
};

class IncrementalProgressBar : private ProgressBar {
 public:
  void operator()(std::size_t total) {
    ProgressBar::operator()(current, total);
    ++current;
  }

 private:
  std::size_t current = 0;
};
