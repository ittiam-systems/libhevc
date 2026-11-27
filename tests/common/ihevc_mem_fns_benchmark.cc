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

#include <benchmark/benchmark.h>

#include <string>
#include <vector>

// clang-format off
#include "ihevc_typedefs.h"
extern "C" {
#include "ihevc_function_selector.h"
#include "ihevc_mem_fns.h"
#include "iv.h"
}
// clang-format on

#include "BenchmarkCommon.h"
#include "TestCommon.h"
#include "func_selector.h"

namespace {

using MemsetFn = ihevc_memset_16bit_ft*;

struct MemsetBenchConfig {
  UWORD32 num_words;
  IV_ARCH_T arch;
};

// 10-bit mid-gray, the value the decoder fills the first picture with
constexpr UWORD16 kValue = 1 << (10 - 1);

// Extra words after the block, so writes past num_words are caught
constexpr UWORD32 kGuard = 32;

MemsetFn GetFn(IV_ARCH_T arch) {
  const ihevc_func_selector_t* sel = get_func_ptr(arch);
  return sel ? sel->ihevc_memset_16bit_fptr : nullptr;
}

void BM_Memset(benchmark::State& state, MemsetBenchConfig config) {
  MemsetFn fn = GetFn(config.arch);
  if (!fn) {
    state.SkipWithError("Target function pointer is null");
    return;
  }

  const UWORD32 num_words = config.num_words;
  std::vector<UWORD16> dst(num_words + kGuard, 0xDEAD);

  if (config.arch != ARCH_NA) {
    MemsetFn ref_fn = GetFn(ARCH_NA);
    if (ref_fn) {
      std::vector<UWORD16> ref_dst = dst;
      std::vector<UWORD16> tst_dst = dst;
      ref_fn(ref_dst.data(), kValue, num_words);
      fn(tst_dst.data(), kValue, num_words);
      // The guard words are compared too
      if (ref_dst != tst_dst) {
        state.SkipWithError("Output mismatch between SIMD and C reference");
        return;
      }
    }
  }

  for (auto _ : state) {
    fn(dst.data(), kValue, num_words);
    benchmark::DoNotOptimize(dst.data());
    benchmark::ClobberMemory();
  }

  state.SetItemsProcessed(state.iterations() * num_words);
  state.SetBytesProcessed(state.iterations() * num_words * sizeof(UWORD16));
}

}  // namespace

void RegisterAllBenchmarks() {
  // 1123200 and 2246400 are the 1080p chroma and luma frame fills in the decoder,
  // (1920 + PAD_WD) * 1080 / 2 and (1920 + PAD_WD) * 1080
  const UWORD32 sizes[] = {64, 1024, 1123200, 2246400};

  const MemsetFn c_fn = GetFn(ARCH_NA);
  for (UWORD32 num_words : sizes) {
    for (auto arch : GetBenchmarkArchitectures()) {
      MemsetFn fn = GetFn(arch);
      // Skip arches that fall back to the C function
      if (arch != ARCH_NA && (!fn || fn == c_fn)) continue;
      std::string arch_name = GetArchName(arch);
      std::string name = "BM_Memset16Bit/" + std::to_string(num_words) + "/" + arch_name;

      MemsetBenchConfig cfg{num_words, arch};
      benchmark::RegisterBenchmark(name.c_str(), [cfg](benchmark::State& st) {
        BM_Memset(st, cfg);
      })->Unit(benchmark::kNanosecond);
    }
  }
}
