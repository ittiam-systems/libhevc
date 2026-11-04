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
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// clang-format off
#include "TestCommon.h"
#include "dec_func_selector.h"
#include "ihevc_typedefs.h"
#include "ihevcd_fmt_conv_utils.h"
// clang-format on

namespace {

// ---------------------------- Test Param -----------------------------------

const char* GetOpStr(FmtConvOp op) {
  switch (op) {
    case FmtConvOp::k420spTo420sp: return "420sp_to_420sp";
    case FmtConvOp::k420spTo420spSwapUv: return "420sp_to_420sp_swap_uv";
    case FmtConvOp::k420spTo420p: return "420sp_to_420p";
    case FmtConvOp::k422spTo422p: return "422sp_to_422p";
    case FmtConvOp::k422spTo420p: return "422sp_to_420p";
    case FmtConvOp::k444spTo420p: return "444sp_to_420p";
    case FmtConvOp::k444spTo444p: return "444sp_to_444p";
    case FmtConvOp::k400To420p: return "400_to_420p";
    case FmtConvOp::k400To420sp: return "400_to_420sp";
    case FmtConvOp::kLumaCopy: return "luma_copy";
    default: return "unknown";
  }
}

// Param: op, width, height, src pad, dst pad, bit_depth, arch
using FmtConvTestParam = std::tuple<FmtConvOp, int, int, int, int, int, IV_ARCH_T>;

std::string PrintFmtConvTestParam(const testing::TestParamInfo<FmtConvTestParam>& info) {
  FmtConvOp op;
  int wd, ht, src_pad, dst_pad, bit_depth;
  IV_ARCH_T arch;
  std::tie(op, wd, ht, src_pad, dst_pad, bit_depth, arch) = info.param;
  return std::string(GetOpStr(op)) + "_" + std::to_string(wd) + "x" + std::to_string(ht) +
         "_src_pad_" + std::to_string(src_pad) + "_dst_pad_" + std::to_string(dst_pad) + "_bd_" +
         std::to_string(bit_depth) + "_" + get_arch_str(arch);
}

// ---------------------------- Test Class -----------------------------------

class FmtConvTest : public ::testing::TestWithParam<FmtConvTestParam> {
 protected:
  void SetUp() override {
    IV_ARCH_T arch;
    std::tie(cfg.op, cfg.wd, cfg.ht, cfg.src_pad, cfg.dst_pad, cfg.bit_depth, arch) = GetParam();
    ref = get_dec_ref_func_ptr();
    tst = get_dec_tst_func_ptr(arch);
    if (tst == nullptr) {
      GTEST_SKIP() << "No function table for this architecture";
    }
  }

  // --------------------------- Overloads for Invoke ---------------------------

  void Invoke(FmtConv420spTo420spFn fn, FmtConvBuffers<UWORD8>& buf) {
    fn(buf.y_src.data(), buf.uv_src.data(), buf.y_dst.data(), buf.uv_dst.data(), cfg.wd, cfg.ht,
       buf.src_y_strd, buf.src_uv_strd, buf.dst_y_strd, buf.dst_uv_strd);
  }

  void Invoke(FmtConv420spTo420pFn fn, FmtConvBuffers<UWORD8>& buf) {
    fn(buf.y_src.data(), buf.uv_src.data(), buf.y_dst.data(), buf.u_dst.data(), buf.v_dst.data(),
       cfg.wd, cfg.ht, buf.src_y_strd, buf.src_uv_strd, buf.dst_y_strd, buf.dst_uv_strd,
       is_u_first, disable_luma_copy);
  }

  void Invoke(FmtConv444spTo444pFn fn, FmtConvBuffers<UWORD8>& buf) {
    fn(buf.y_src.data(), buf.uv_src.data(), buf.y_dst.data(), buf.u_dst.data(), buf.v_dst.data(),
       cfg.wd, cfg.ht, buf.src_y_strd, buf.src_uv_strd, buf.dst_y_strd, buf.dst_uv_strd);
  }

  void Invoke(FmtConvLumaCopyFn fn, FmtConvBuffers<UWORD8>& buf) {
    fn(buf.y_src.data(), buf.y_dst.data(), cfg.wd, cfg.ht, buf.src_y_strd, buf.dst_y_strd);
  }

  void Invoke(FmtConv400To420pFn fn, FmtConvBuffers<UWORD8>& buf) {
    fn(buf.y_src.data(), buf.y_dst.data(), buf.u_dst.data(), buf.v_dst.data(), cfg.wd, cfg.ht,
       buf.src_y_strd, buf.dst_y_strd, buf.dst_uv_strd);
  }

  void Invoke(FmtConv400To420spFn fn, FmtConvBuffers<UWORD8>& buf) {
    fn(buf.y_src.data(), buf.y_dst.data(), buf.uv_dst.data(), cfg.wd, cfg.ht, buf.src_y_strd,
       buf.dst_y_strd, buf.dst_uv_strd);
  }

  // HBD 400_to_420p has the same argument types but different meanings, so it is picked by op
  void Invoke(HbdFmtConv420spTo420spFn fn, FmtConvBuffers<UWORD16>& buf) {
    if (cfg.op == FmtConvOp::k400To420p) {
      fn(buf.y_src.data(), buf.y_dst.data(), buf.u_dst.data(), buf.v_dst.data(), cfg.wd, cfg.ht,
         buf.src_y_strd, buf.dst_y_strd, buf.dst_uv_strd, cfg.bit_depth);
    } else {
      fn(buf.y_src.data(), buf.uv_src.data(), buf.y_dst.data(), buf.uv_dst.data(), cfg.wd, cfg.ht,
         buf.src_y_strd, buf.src_uv_strd, buf.dst_y_strd, buf.dst_uv_strd);
    }
  }

  void Invoke(HbdFmtConv420spTo420pFn fn, FmtConvBuffers<UWORD16>& buf) {
    fn(buf.y_src.data(), buf.uv_src.data(), buf.y_dst.data(), buf.u_dst.data(), buf.v_dst.data(),
       cfg.wd, cfg.ht, buf.src_y_strd, buf.src_uv_strd, buf.dst_y_strd, buf.dst_uv_strd,
       is_u_first, disable_luma_copy);
  }

  void Invoke(HbdFmtConv444spTo444pFn fn, FmtConvBuffers<UWORD16>& buf) {
    fn(buf.y_src.data(), buf.uv_src.data(), buf.y_dst.data(), buf.u_dst.data(), buf.v_dst.data(),
       cfg.wd, cfg.ht, buf.src_y_strd, buf.src_uv_strd, buf.dst_y_strd, buf.dst_uv_strd);
  }

  void Invoke(HbdFmtConv400To420spFn fn, FmtConvBuffers<UWORD16>& buf) {
    fn(buf.y_src.data(), buf.y_dst.data(), buf.uv_dst.data(), cfg.wd, cfg.ht, buf.src_y_strd,
       buf.dst_y_strd, buf.dst_uv_strd, cfg.bit_depth);
  }

  // Unified runner for all format conversions
  template <typename PixelType, typename FuncPtr>
  void RunImpl(FuncPtr ref_fn, FuncPtr tst_fn) {
    if (tst_fn == nullptr || tst_fn == ref_fn) {
      GTEST_SKIP() << "Architecture does not implement this function";
    }

    // The 420sp_to_420p pointer types take is_u_first and disable_luma_copy
    constexpr bool is_420sp_to_420p_type =
        std::is_same<FuncPtr, FmtConv420spTo420pFn>::value ||
        std::is_same<FuncPtr, HbdFmtConv420spTo420pFn>::value;
    const int num_arg_combos = is_420sp_to_420p_type ? 4 : 1;
    const FmtConvBuffers<PixelType> random_buf = CreateFmtConvBuffers<PixelType>(cfg);
    const int max_val = (1 << cfg.bit_depth) - 1;

    // Source pixels: random (-1), then the all-zero and all-maximum limits
    for (int fill : {-1, 0, max_val}) {
      SCOPED_TRACE("source fill " + std::to_string(fill));

      FmtConvBuffers<PixelType> init_buf = random_buf;
      if (fill >= 0) {
        std::fill(init_buf.y_src.begin(), init_buf.y_src.end(), static_cast<PixelType>(fill));
        std::fill(init_buf.uv_src.begin(), init_buf.uv_src.end(), static_cast<PixelType>(fill));
      }

      for (int arg_bits = 0; arg_bits < num_arg_combos; ++arg_bits) {
        is_u_first = arg_bits & 1;
        disable_luma_copy = (arg_bits >> 1) & 1;
        SCOPED_TRACE("is_u_first " + std::to_string(is_u_first) + ", disable_luma_copy " +
                     std::to_string(disable_luma_copy));

        FmtConvBuffers<PixelType> ref_buf = init_buf;
        FmtConvBuffers<PixelType> tst_buf = init_buf;

        Invoke(ref_fn, ref_buf);
        Invoke(tst_fn, tst_buf);

        // Compare all of each destination, so writes outside the picture are caught
        ASSERT_EQ(ref_buf.y_dst, tst_buf.y_dst);
        ASSERT_EQ(ref_buf.uv_dst, tst_buf.uv_dst);
        ASSERT_EQ(ref_buf.u_dst, tst_buf.u_dst);
        ASSERT_EQ(ref_buf.v_dst, tst_buf.v_dst);
      }
    }
  }

  void Run() {
    const bool hbd = (cfg.bit_depth != 8);
    switch (cfg.op) {
      case FmtConvOp::k420spTo420sp:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_420sp_to_420sp_fptr,
                           tst->ihevcd_hbd_fmt_conv_420sp_to_420sp_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_420sp_to_420sp_fptr,
                          tst->ihevcd_fmt_conv_420sp_to_420sp_fptr);
        }
        break;
      case FmtConvOp::k420spTo420spSwapUv:
        RunImpl<UWORD8>(ref->ihevcd_fmt_conv_420sp_to_420sp_swap_uv_fptr,
                        tst->ihevcd_fmt_conv_420sp_to_420sp_swap_uv_fptr);
        break;
      case FmtConvOp::k420spTo420p:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_420sp_to_420p_fptr,
                           tst->ihevcd_hbd_fmt_conv_420sp_to_420p_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_420sp_to_420p_fptr,
                          tst->ihevcd_fmt_conv_420sp_to_420p_fptr);
        }
        break;
      case FmtConvOp::k422spTo422p:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_422sp_to_422p_fptr,
                           tst->ihevcd_hbd_fmt_conv_422sp_to_422p_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_422sp_to_422p_fptr,
                          tst->ihevcd_fmt_conv_422sp_to_422p_fptr);
        }
        break;
      case FmtConvOp::k422spTo420p:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_422sp_to_420p_fptr,
                           tst->ihevcd_hbd_fmt_conv_422sp_to_420p_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_422sp_to_420p_fptr,
                          tst->ihevcd_fmt_conv_422sp_to_420p_fptr);
        }
        break;
      case FmtConvOp::k444spTo420p:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_444sp_to_420p_fptr,
                           tst->ihevcd_hbd_fmt_conv_444sp_to_420p_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_444sp_to_420p_fptr,
                          tst->ihevcd_fmt_conv_444sp_to_420p_fptr);
        }
        break;
      case FmtConvOp::k444spTo444p:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_444sp_to_444p_fptr,
                           tst->ihevcd_hbd_fmt_conv_444sp_to_444p_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_444sp_to_444p_fptr,
                          tst->ihevcd_fmt_conv_444sp_to_444p_fptr);
        }
        break;
      case FmtConvOp::k400To420p:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_400_to_420p_fptr,
                           tst->ihevcd_hbd_fmt_conv_400_to_420p_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_400_to_420p_fptr,
                          tst->ihevcd_fmt_conv_400_to_420p_fptr);
        }
        break;
      case FmtConvOp::k400To420sp:
        if (hbd) {
          RunImpl<UWORD16>(ref->ihevcd_hbd_fmt_conv_400_to_420sp_fptr,
                           tst->ihevcd_hbd_fmt_conv_400_to_420sp_fptr);
        } else {
          RunImpl<UWORD8>(ref->ihevcd_fmt_conv_400_to_420sp_fptr,
                          tst->ihevcd_fmt_conv_400_to_420sp_fptr);
        }
        break;
      case FmtConvOp::kLumaCopy:
        RunImpl<UWORD8>(ref->ihevcd_fmt_conv_luma_copy_fptr, tst->ihevcd_fmt_conv_luma_copy_fptr);
        break;
    }
  }

  FmtConvConfig cfg;
  WORD32 is_u_first = 1;
  WORD32 disable_luma_copy = 0;
  const ihevcd_func_selector_t* ref;
  const ihevcd_func_selector_t* tst;
};

// ---------------------------- Test cases -----------------------------------

TEST_P(FmtConvTest, Run) { Run(); }

// ---------------------------- Instantiation --------------------------------

std::vector<FmtConvTestParam> GenerateFmtConvTestParams() {
  const std::vector<std::pair<FmtConvOp, std::vector<int>>> ops = {
      {FmtConvOp::k420spTo420sp, {8, 10}},
      {FmtConvOp::k420spTo420spSwapUv, {8}},
      {FmtConvOp::k420spTo420p, {8, 10}},
      {FmtConvOp::k422spTo422p, {8, 10}},
      {FmtConvOp::k422spTo420p, {8, 10}},
      {FmtConvOp::k444spTo420p, {8, 10}},
      {FmtConvOp::k444spTo444p, {8, 10}},
      {FmtConvOp::k400To420p, {8, 10}},
      {FmtConvOp::k400To420sp, {8, 10}},
      {FmtConvOp::kLumaCopy, {8}},
  };

  // 0 for tight rows, 2 to catch wrong strides and writes past the row end
  const int pads[] = {0, 2};
  // 8-bit 4:2:0 SIMD runs only for widths >= 32
  const std::vector<int> simd_widths = {32, 34, 46, 48, 50, 62, 64, 96, 1920};
  // Widths the decoder also passes to the other ops: even for 4:2:x, any for 4:4:4 and 4:0:0
  const std::vector<int> extra_widths_even = {2, 4, 6, 14, 16, 30};
  const std::vector<int> extra_widths_any = {1, 3, 4, 7, 8, 15, 16, 17, 24, 31, 33, 35, 47, 49};
  // 4:2:0 heights are even and other heights can be odd
  const std::vector<int> heights_even = {2, 4, 6, 8, 14, 64};
  const std::vector<int> heights_any = {1, 2, 3, 4, 6, 7, 16, 64};

  std::vector<FmtConvTestParam> params;
  for (const auto& op_info : ops) {
    const FmtConvOp op = op_info.first;
    const bool min_width_32 = (op == FmtConvOp::k420spTo420sp || op == FmtConvOp::k420spTo420p);
    const bool src_420 = min_width_32 || op == FmtConvOp::k420spTo420spSwapUv;
    const bool even_width = src_420 || op == FmtConvOp::k422spTo422p ||
                            op == FmtConvOp::k422spTo420p;
    // The decoder needs an even output stride, except for 4:4:4 planar and gray output
    const bool even_stride = op != FmtConvOp::k444spTo444p && op != FmtConvOp::kLumaCopy;
    for (int bit_depth : op_info.second) {
      std::vector<int> widths = simd_widths;
      const std::vector<int>& extra_widths = even_width ? extra_widths_even : extra_widths_any;
      if (!min_width_32 || bit_depth != 8) {
        widths.insert(widths.begin(), extra_widths.begin(), extra_widths.end());
      }
      for (int wd : widths) {
        for (int ht : src_420 ? heights_even : heights_any) {
          for (int src_pad : pads) {
            for (int dst_pad : pads) {
              // Odd widths: pad 1 instead of 0 and 3 instead of 2, so the stride stays even
              const bool odd_stride = (wd + dst_pad) % 2 != 0;
              const int pad = (even_stride && odd_stride) ? dst_pad + 1 : dst_pad;
              for (auto arch : getTstArch()) {
                params.emplace_back(op, wd, ht, src_pad, pad, bit_depth, arch);
              }
            }
          }
        }
      }
    }
  }
  return params;
}

INSTANTIATE_TEST_SUITE_P(FmtConv, FmtConvTest, ::testing::ValuesIn(GenerateFmtConvTestParams()),
                         PrintFmtConvTestParam);
}  // namespace
