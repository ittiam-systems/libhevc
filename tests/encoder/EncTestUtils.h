/******************************************************************************
 *
 * Copyright (C) 2026 Ittiam Systems Pvt Ltd, Bangalore
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at:
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 ******************************************************************************/

#pragma once

#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <vector>

#include "EncHelper.h"
#include "TestEnums.h"

namespace libhevc {
namespace test {

struct LeakyBucketTrace {
  std::vector<double> peakFullnessBits;
  std::vector<double> postDrainFullnessBits;
};

// Simulates a standard CBR encoder leaky bucket: each frame adds its coded
// bits before draining bitrate / fps bits.
LeakyBucketTrace simulateLeakyBucket(
    const std::vector<EncHelper::FrameInfo>& frames, double bitrateBps,
    double fps);

// Reads and encodes frames [startIdx, endIdx) with GTest fatal assertions on
// failure. Callers should wrap invocations in ASSERT_NO_FATAL_FAILURE(...).
void encodeFrameRange(EncHelper& helper, size_t startIdx, size_t endIdx);

// Decodes an encoded HEVC bitstream and asserts that every decoded frame
// matches the encoder's reconstruction MD5 checksums.
void verifyBitstreamDecodesMatchingRecon(
    const std::string& bitstreamPath, const std::string& reconMd5Path,
    size_t cores, Format format = Format::yuv420sp_uv);

// Formats a core-count test parameter as "1Core", "2Cores", etc.
std::string coreCountParamName(const ::testing::TestParamInfo<size_t>& info);

}  // namespace test
}  // namespace libhevc
