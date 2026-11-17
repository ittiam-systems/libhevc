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
#include "ihevc_macros.h"
#include "ihevc_typedefs.h"
#include "ihevc_platform_macros.h"
#include "TestCommon.h"
#include "func_selector.h"
#include "ihevc_itrans_utils.h"
// clang-format on

namespace {

// Test parameters: trans_size, ttype (0: normal, 1: ttype1), arch, non_zero_cols, bit_depth,
// variant
using ReconTestParam = std::tuple<int, int, IV_ARCH_T, int, int, ReconVariant>;

class ReconTest : public ::testing::TestWithParam<ReconTestParam> {
 protected:
  void SetUp() override {
    std::tie(trans_size, ttype, arch, num_non_zero_cols, bit_depth, variant) = GetParam();

    ref = get_ref_func_ptr();
    tst = get_tst_func_ptr(arch);
  }

  void ReferenceRecon(const std::vector<WORD16>& src,
                      const std::vector<UWORD8>& pred, std::vector<UWORD8>& dst,
                      WORD32 zero_cols) {
    for (int col = 0; col < trans_size; col++) {
      if ((zero_cols >> col) & 1) {
        for (int row = 0; row < trans_size; row++) {
          dst[row * dst_strd + col] = pred[row * pred_strd + col];
        }
      } else {
        for (int row = 0; row < trans_size; row++) {
          WORD32 val = src[row * src_strd + col] + pred[row * pred_strd + col];
          dst[row * dst_strd + col] = CLIP_U8(val);
        }
      }
    }
  }

  void RunTest() {
    if (bit_depth == 8) {
      RunTest8bit();
    } else {
      RunTestHbd();
    }
  }

  void RunTestHbd() {
    HbdReconFn ref_fn = GetHbdReconFn(ref, trans_size, ttype);
    HbdReconFn tst_fn = GetHbdReconFn(tst, trans_size, ttype);
    if (tst_fn == nullptr || tst_fn == ref_fn) {
      GTEST_SKIP() << "Architecture does not implement this function";
    }

    const ITransReconConfig cfg{trans_size, /*nz_rows=*/trans_size, num_non_zero_cols, bit_depth,
                                /*is_chroma=*/false, /*plane=*/0,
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
    pred_strd = trans_size;
    dst_strd = trans_size;

    pi2_src.resize(trans_size * trans_size);
    pu1_pred.resize(trans_size * trans_size);
    pu1_dst_ref.resize(trans_size * trans_size);
    pu1_dst_tst.resize(trans_size * trans_size);

    // Residuals are typically in the range of S16 after inverse transform
    FillRandomSubBlock(pi2_src.data(), trans_size, src_strd, trans_size,
                       num_non_zero_cols, static_cast<WORD16>(-512),
                       static_cast<WORD16>(511), 0);
    FillRandom(pu1_pred, static_cast<UWORD8>(0), static_cast<UWORD8>(255), 1);

    WORD32 zero_cols = ComputeZeroMask(trans_size, num_non_zero_cols);

    // 1. Reference path (manual C++)
    ReferenceRecon(pi2_src, pu1_pred, pu1_dst_ref, zero_cols);

    // 2. Test path from selector (generic C)
    ReconFn ref_fn = GetReconFn(ref, trans_size, ttype);
    std::fill(pu1_dst_tst.begin(), pu1_dst_tst.end(), 0xAA);
    ref_fn(pi2_src.data(), pu1_pred.data(), pu1_dst_tst.data(), src_strd,
           pred_strd, dst_strd, zero_cols);

    ASSERT_NO_FATAL_FAILURE(compare_output<UWORD8>(
        pu1_dst_ref, pu1_dst_tst, trans_size, trans_size, dst_strd));

    // 3. Test path from selector (SIMD, falls back to C on x86 since no
    // overrides)
    ReconFn tst_fn = GetReconFn(tst, trans_size, ttype);
    std::fill(pu1_dst_tst.begin(), pu1_dst_tst.end(), 0xAA);
    tst_fn(pi2_src.data(), pu1_pred.data(), pu1_dst_tst.data(), src_strd,
           pred_strd, dst_strd, zero_cols);

    ASSERT_NO_FATAL_FAILURE(compare_output<UWORD8>(
        pu1_dst_ref, pu1_dst_tst, trans_size, trans_size, dst_strd));
  }

  int trans_size;
  int ttype;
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

TEST_P(ReconTest, Run) { RunTest(); }

std::string PrintReconTestParam(
    const testing::TestParamInfo<ReconTestParam>& info) {
  WORD32 trans_size, ttype, non_zero_cols, bit_depth;
  IV_ARCH_T arch;
  ReconVariant variant;
  std::tie(trans_size, ttype, arch, non_zero_cols, bit_depth, variant) = info.param;
  std::stringstream ss;
  ss << "size_" << trans_size << "_ttype_" << ttype << "_nzc_" << non_zero_cols
     << "_bd_" << bit_depth << "_" << GetReconVariantStr(variant) << "_"
     << get_arch_str(arch);
  return ss.str();
}

std::vector<ReconTestParam> GenerateReconTestParams() {
  std::vector<ReconTestParam> params;
  // 0: all columns zero
  const WORD32 nz_options[] = {0, 1, 2, 4, 8, 16, 32};
  const ReconVariant variants[] = {ReconVariant::kSmall, ReconVariant::kFull,
                                   ReconVariant::kSparse};

  auto add_params_for_size = [&](int size, const int* ttypes, int num_ttypes) {
    for (int t = 0; t < num_ttypes; t++) {
      int ttype = ttypes[t];
      for (auto arch : getTstArch()) {
        for (WORD32 nnzc : nz_options) {
          if (nnzc > size) continue;
          for (int bit_depth : {8, 10}) {
            for (ReconVariant variant : variants) {
              // 8-bit: small only
              if (bit_depth == 8 && variant != ReconVariant::kSmall) continue;
              params.emplace_back(size, ttype, arch, nnzc, bit_depth, variant);
            }
          }
        }
      }
    }
  };

  const int ttypes4[] = {0, 1};
  const int ttypesOther[] = {0};

  add_params_for_size(4, ttypes4, 2);
  add_params_for_size(8, ttypesOther, 1);
  add_params_for_size(16, ttypesOther, 1);
  add_params_for_size(32, ttypesOther, 1);

  return params;
}

INSTANTIATE_TEST_SUITE_P(Recon, ReconTest,
                         ::testing::ValuesIn(GenerateReconTestParams()),
                         PrintReconTestParam);

}  // namespace
