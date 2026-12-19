// Copyright (c) 2026, nevlife.
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
//    * Redistributions of source code must retain the above copyright
//      notice, this list of conditions and the following disclaimer.
//
//    * Redistributions in binary form must reproduce the above copyright
//      notice, this list of conditions and the following disclaimer in the
//      documentation and/or other materials provided with the distribution.
//
//    * Neither the name of the copyright holder nor the names of its
//      contributors may be used to endorse or promote products derived from
//      this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.

#ifndef RVIZ_DEFAULT_PLUGINS__DISPLAYS__LATENCY_LOG_HPP_
#define RVIZ_DEFAULT_PLUGINS__DISPLAYS__LATENCY_LOG_HPP_

#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <mutex>

#include "builtin_interfaces/msg/time.hpp"

namespace rviz_default_plugins
{

/// RVIZ_LATENCY_LOG=<file>: one line "<kind> <steady_clock ns> <age_us>" each time a message
/// reaches the GPU (texture written, cloud drawn), age = system clock now - header.stamp.
/// For measurements; unset writes nothing.
inline void logLatency(const char * kind, const builtin_interfaces::msg::Time & stamp)
{
  static std::FILE * file = [] {
      const char * path = std::getenv("RVIZ_LATENCY_LOG");
      return path != nullptr ? std::fopen(path, "a") : nullptr;
    }();
  if (file == nullptr) {
    return;
  }
  static std::mutex mutex;
  const auto now = std::chrono::system_clock::now().time_since_epoch();
  const double age_us = std::chrono::duration<double, std::micro>(now).count() -
    (static_cast<double>(stamp.sec) * 1e6 + static_cast<double>(stamp.nanosec) * 1e-3);
  const auto steady = std::chrono::duration_cast<std::chrono::nanoseconds>(
    std::chrono::steady_clock::now().time_since_epoch()).count();
  std::lock_guard<std::mutex> lock(mutex);
  std::fprintf(file, "%s %" PRId64 " %.0f\n", kind, static_cast<int64_t>(steady), age_us);
  std::fflush(file);
}

}  // namespace rviz_default_plugins

#endif  // RVIZ_DEFAULT_PLUGINS__DISPLAYS__LATENCY_LOG_HPP_
