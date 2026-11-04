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

#include "ihevcd_fmt_conv_utils.h"

#include <vector>

template <typename T>
FmtConvBuffers<T> CreateFmtConvBuffers(const FmtConvConfig& cfg) {
  const bool src_420 = (cfg.op == FmtConvOp::k420spTo420sp ||
                        cfg.op == FmtConvOp::k420spTo420spSwapUv ||
                        cfg.op == FmtConvOp::k420spTo420p);
  const bool src_444 = (cfg.op == FmtConvOp::k444spTo420p || cfg.op == FmtConvOp::k444spTo444p);
  // 4:0:0 and luma copy have no chroma source
  const bool src_y_only = (cfg.op == FmtConvOp::k400To420p || cfg.op == FmtConvOp::k400To420sp ||
                           cfg.op == FmtConvOp::kLumaCopy);
  const T max_val = static_cast<T>((1 << cfg.bit_depth) - 1);

  FmtConvBuffers<T> b;
  // Interleaved UV rows: 4:4:4 has twice the luma samples, 4:2:0 has half the rows
  b.src_y_strd = cfg.wd + cfg.src_pad;
  b.src_uv_strd = src_444 ? 2 * b.src_y_strd : b.src_y_strd;
  const int src_uv_rows = src_y_only ? 0 : src_420 ? (cfg.ht >> 1) : cfg.ht;

  int dst_uv_rows = 0;
  bool dst_interleaved = false;
  b.dst_y_strd = cfg.wd + cfg.dst_pad;
  b.dst_uv_strd = 0;
  switch (cfg.op) {
    case FmtConvOp::k420spTo420sp:
    case FmtConvOp::k420spTo420spSwapUv:
      b.dst_uv_strd = b.dst_y_strd;
      dst_uv_rows = cfg.ht >> 1;
      dst_interleaved = true;
      break;
    case FmtConvOp::k400To420sp:
      b.dst_uv_strd = b.dst_y_strd;
      dst_uv_rows = (cfg.ht + 1) / 2;
      dst_interleaved = true;
      break;
    case FmtConvOp::k420spTo420p:
      b.dst_uv_strd = b.dst_y_strd / 2;
      dst_uv_rows = cfg.ht >> 1;
      break;
    case FmtConvOp::k422spTo422p:
      b.dst_uv_strd = (b.dst_y_strd + 1) / 2;
      dst_uv_rows = cfg.ht;
      break;
    case FmtConvOp::k422spTo420p:
    case FmtConvOp::k444spTo420p:
    case FmtConvOp::k400To420p:
      b.dst_uv_strd = (b.dst_y_strd + 1) / 2;
      dst_uv_rows = (cfg.ht + 1) / 2;
      break;
    case FmtConvOp::k444spTo444p:
      b.dst_uv_strd = b.dst_y_strd;
      dst_uv_rows = cfg.ht;
      break;
    case FmtConvOp::kLumaCopy:
      break;
  }

  b.y_src.resize(b.src_y_strd * cfg.ht);
  b.uv_src.resize(b.src_uv_strd * src_uv_rows);
  // Guard row below each destination catches writes past the last row
  b.y_dst.resize(b.dst_y_strd * (cfg.ht + 1));
  if (dst_interleaved) {
    b.uv_dst.resize(b.dst_uv_strd * (dst_uv_rows + 1));
  } else if (cfg.op != FmtConvOp::kLumaCopy) {
    b.u_dst.resize(b.dst_uv_strd * (dst_uv_rows + 1));
    b.v_dst.resize(b.dst_uv_strd * (dst_uv_rows + 1));
  }

  FillRandom(b.y_src, static_cast<T>(0), max_val, 1337);
  FillRandom(b.uv_src, static_cast<T>(0), max_val, 1338);
  // Random destinations, so stray and missing writes are caught
  FillRandom(b.y_dst, static_cast<T>(0), max_val, 42);
  FillRandom(b.uv_dst, static_cast<T>(0), max_val, 43);
  FillRandom(b.u_dst, static_cast<T>(0), max_val, 44);
  FillRandom(b.v_dst, static_cast<T>(0), max_val, 45);
  return b;
}

// Explicit instantiations for 8-bit and HBD
template FmtConvBuffers<UWORD8> CreateFmtConvBuffers<UWORD8>(const FmtConvConfig& cfg);
template FmtConvBuffers<UWORD16> CreateFmtConvBuffers<UWORD16>(const FmtConvConfig& cfg);
