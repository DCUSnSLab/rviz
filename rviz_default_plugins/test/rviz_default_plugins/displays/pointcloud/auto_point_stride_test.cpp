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

#include <gmock/gmock.h>

#include "rviz_default_plugins/displays/pointcloud/auto_point_stride.hpp"

using rviz_default_plugins::AutoPointStride;

TEST(AutoPointStride, stays_at_one_while_frames_are_on_time) {
  AutoPointStride stride;
  for (int i = 0; i < 300; ++i) {
    stride.frame(33.3);
  }
  EXPECT_EQ(stride.stride(), 1u);
}

TEST(AutoPointStride, doubles_on_slow_frames_up_to_the_limit_and_halves_when_fast) {
  AutoPointStride stride;
  stride.frame(80.0);
  EXPECT_EQ(stride.stride(), 2u);
  for (int i = 0; i < 100; ++i) {
    stride.frame(80.0);
  }
  EXPECT_EQ(stride.stride(), AutoPointStride::max_stride);
  int frames = 0;
  while (stride.stride() == AutoPointStride::max_stride && frames < 1000) {
    stride.frame(33.3);
    ++frames;
  }
  EXPECT_GE(frames, AutoPointStride::fast_frames);
  EXPECT_EQ(stride.stride(), AutoPointStride::max_stride / 2);
}

TEST(AutoPointStride, a_single_late_frame_does_not_raise_it) {
  AutoPointStride stride;
  for (int i = 0; i < 50; ++i) {
    stride.frame(33.3);
  }
  stride.frame(100.0);
  EXPECT_EQ(stride.stride(), 1u);
}
