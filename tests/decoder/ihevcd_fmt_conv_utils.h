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

#include <vector>

// clang-format off
#include "ihevc_typedefs.h"
extern "C" {
#include "ihevcd_fmt_conv.h"
#include "ihevcd_function_selector.h"
#include "iv.h"
}
// clang-format on

#include "TestCommon.h"
#include "dec_func_selector.h"

// Functions that take the same arguments share one pointer type:
//   FmtConv420spTo420spFn    : 420sp_to_420sp, 420sp_to_420sp_swap_uv
//   FmtConv444spTo444pFn     : 444sp_to_444p, 422sp_to_422p, 422sp_to_420p, 444sp_to_420p
//   HbdFmtConv420spTo420pFn  : HBD 420sp_to_420p, 422sp_to_422p, 422sp_to_420p, 444sp_to_420p
//   HbdFmtConv420spTo420spFn : HBD 420sp_to_420sp, 400_to_420p
// Each of the other types is used by one function only
using FmtConv420spTo420spFn = ihevcd_fmt_conv_420sp_to_420sp_ft*;
using FmtConv420spTo420pFn = ihevcd_fmt_conv_420sp_to_420p_ft*;
using FmtConv444spTo444pFn = ihevcd_fmt_conv_444sp_to_444p_ft*;
using FmtConvLumaCopyFn = ihevcd_fmt_conv_luma_copy_ft*;
using FmtConv400To420pFn = ihevcd_fmt_conv_400_to_420p_ft*;
using FmtConv400To420spFn = ihevcd_fmt_conv_400_to_420sp_ft*;
using HbdFmtConv420spTo420spFn = ihevcd_hbd_fmt_conv_420sp_to_420sp_ft*;
using HbdFmtConv420spTo420pFn = ihevcd_hbd_fmt_conv_420sp_to_420p_ft*;
using HbdFmtConv444spTo444pFn = ihevcd_hbd_fmt_conv_444sp_to_444p_ft*;
using HbdFmtConv400To420spFn = ihevcd_hbd_fmt_conv_400_to_420sp_ft*;

enum class FmtConvOp {
  k420spTo420sp,
  k420spTo420spSwapUv,
  k420spTo420p,
  k422spTo422p,
  k422spTo420p,
  k444spTo420p,
  k444spTo444p,
  k400To420p,
  k400To420sp,
  kLumaCopy,
};

// Configuration for format conversion buffers
struct FmtConvConfig {
  FmtConvOp op = FmtConvOp::k420spTo420sp;
  int wd = 0;
  int ht = 0;
  int src_pad = 0;
  int dst_pad = 0;
  int bit_depth = 8;
};

// Buffers for format conversion
template <typename T>
struct FmtConvBuffers {
  std::vector<T> y_src;
  std::vector<T> uv_src;
  std::vector<T> y_dst;
  std::vector<T> uv_dst;  // 420sp output only
  std::vector<T> u_dst;   // planar outputs only
  std::vector<T> v_dst;
  WORD32 src_y_strd;
  WORD32 src_uv_strd;
  WORD32 dst_y_strd;
  WORD32 dst_uv_strd;
};

// Creates format conversion buffers with random sources and random destinations
template <typename T>
FmtConvBuffers<T> CreateFmtConvBuffers(const FmtConvConfig& cfg);
