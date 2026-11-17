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

#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

// clang-format off
#include "func_selector.h"
#include "ihevc_defs.h"
#include "ihevc_macros.h"
#include "ihevc_platform_macros.h"
#include "ihevc_structs.h"
#include "ihevc_typedefs.h"
#include "TestCommon.h"
#include "ihevc_itrans_utils.h"
// clang-format on

namespace {

// Test parameters: trans_size, arch, non_zero_cols, offset (0 for U, 1 for V), bit_depth,
// variant
using ChromaReconTestParam = std::tuple<int, IV_ARCH_T, int, int, int, ReconVariant>;

class ChromaReconTest : public ::testing::TestWithParam<ChromaReconTestParam> {
 protected:
  void SetUp() override {
    std::tie(trans_size, arch, num_non_zero_cols, offset, bit_depth, variant) = GetParam();

    ref = get_ref_func_ptr();
    tst = get_tst_func_ptr(arch);
  }

  void RunTest() {
    if (bit_depth == 8) {
      RunTest8bit();
    } else {
      RunTestHbd();
    }
  }

  void RunTestHbd() {
    HbdChromaReconFn ref_fn = GetHbdChromaReconFn(ref, trans_size);
    HbdChromaReconFn tst_fn = GetHbdChromaReconFn(tst, trans_size);
    if (tst_fn == nullptr || tst_fn == ref_fn) {
      GTEST_SKIP() << "Architecture does not implement this function";
    }

    const ITransReconConfig cfg{trans_size, /*nz_rows=*/trans_size, num_non_zero_cols, bit_depth,
                                /*is_chroma=*/true, /*plane=*/offset,
                                /*sparse=*/variant == ReconVariant::kSparse,
                                /*full_range=*/variant == ReconVariant::kFull,
                                /*saturate=*/variant == ReconVariant::kFull,
                                /*separate_pred=*/true};
    ITransReconBuffers<UWORD16> ref_buf = CreateITransReconBuffers<UWORD16>(cfg);
    ITransReconBuffers<UWORD16> tst_buf = ref_buf;

    ref_fn(ref_buf.src.data(), ref_buf.pred_ptr(), ref_buf.dst_ptr(), ref_buf.src_strd,
           ref_buf.pred_strd, ref_buf.dst_strd, ref_buf.zero_cols, static_cast<UWORD8>(bit_depth));
    tst_fn(tst_buf.src.data(), tst_buf.pred_ptr(), tst_buf.dst_ptr(), tst_buf.src_strd,
           tst_buf.pred_strd, tst_buf.dst_strd, tst_buf.zero_cols, static_cast<UWORD8>(bit_depth));

    // Compare all of dst (stride padding too) so writes outside the block are caught
    ASSERT_EQ(ref_buf.dst, tst_buf.dst);
  }

  void RunTest8bit() {
    // 8-bit only; HBD uses CreateITransReconBuffers
    src_strd = trans_size;
    pred_strd = trans_size * 2;
    dst_strd = trans_size * 2;

    pi2_src.resize(trans_size * trans_size);
    pu1_pred.resize(trans_size * trans_size * 2);
    pu1_dst_ref.resize(trans_size * trans_size * 2);
    pu1_dst_tst.resize(trans_size * trans_size * 2);

    FillRandomSubBlock(pi2_src.data(), trans_size, src_strd, trans_size,
                       num_non_zero_cols, static_cast<WORD16>(-512),
                       static_cast<WORD16>(511), 0);
    FillRandom(pu1_pred, static_cast<UWORD8>(0), static_cast<UWORD8>(255), 1);

    WORD32 zero_cols = ComputeZeroMask(trans_size, num_non_zero_cols);

    ChromaReconFn ref_fn = GetChromaReconFn(ref, trans_size);
    ChromaReconFn tst_fn = GetChromaReconFn(tst, trans_size);

    std::fill(pu1_dst_ref.begin(), pu1_dst_ref.end(), 0xAA);
    ref_fn(pi2_src.data(), pu1_pred.data() + offset,
           pu1_dst_ref.data() + offset, src_strd, pred_strd, dst_strd,
           zero_cols);

    std::fill(pu1_dst_tst.begin(), pu1_dst_tst.end(), 0xAA);
    tst_fn(pi2_src.data(), pu1_pred.data() + offset,
           pu1_dst_tst.data() + offset, src_strd, pred_strd, dst_strd,
           zero_cols);

    ASSERT_NO_FATAL_FAILURE(compare_output<UWORD8>(
        pu1_dst_ref, pu1_dst_tst, trans_size * 2, trans_size, dst_strd));
  }

  int trans_size;
  int offset;
  int bit_depth;
  ReconVariant variant;
  IV_ARCH_T arch;
  const ihevc_func_selector_t* ref;
  const ihevc_func_selector_t* tst;

  WORD32 src_strd;
  WORD32 pred_strd;
  WORD32 dst_strd;
  WORD32 num_non_zero_cols;
  std::vector<WORD16> pi2_src;
  std::vector<UWORD8> pu1_pred;
  std::vector<UWORD8> pu1_dst_ref;
  std::vector<UWORD8> pu1_dst_tst;
};

TEST_P(ChromaReconTest, Run) { RunTest(); }

std::string PrintChromaReconTestParam(
    const testing::TestParamInfo<ChromaReconTestParam>& info) {
  WORD32 trans_size, non_zero_cols, offset, bit_depth;
  IV_ARCH_T arch;
  ReconVariant variant;
  std::tie(trans_size, arch, non_zero_cols, offset, bit_depth, variant) = info.param;
  std::stringstream ss;
  ss << "size_" << trans_size << "_nzc_" << non_zero_cols << "_component_"
     << (offset == 0 ? "U" : "V") << "_bd_" << bit_depth << "_"
     << GetReconVariantStr(variant) << "_" << get_arch_str(arch);
  return ss.str();
}

std::vector<ChromaReconTestParam> GenerateChromaReconTestParams() {
  std::vector<ChromaReconTestParam> params;
  // 0: all columns zero
  const WORD32 nz_options[] = {0, 1, 2, 4, 8, 16, 32};
  const int offsets[] = {0, 1};
  const ReconVariant variants[] = {ReconVariant::kSmall, ReconVariant::kFull,
                                   ReconVariant::kSparse};

  auto add_params_for_size = [&](int size) {
    for (auto arch : getTstArch()) {
      for (WORD32 nnzc : nz_options) {
        if (nnzc > size) continue;
        for (int offset : offsets) {
          for (int bit_depth : {8, 10}) {
            for (ReconVariant variant : variants) {
              // 8-bit: small only
              if (bit_depth == 8 && variant != ReconVariant::kSmall) continue;
              params.emplace_back(size, arch, nnzc, offset, bit_depth, variant);
            }
          }
        }
      }
    }
  };

  add_params_for_size(4);
  add_params_for_size(8);
  add_params_for_size(16);
  add_params_for_size(32);

  return params;
}

INSTANTIATE_TEST_SUITE_P(ChromaRecon, ChromaReconTest,
                         ::testing::ValuesIn(GenerateChromaReconTestParams()),
                         PrintChromaReconTestParam);

}  // namespace
