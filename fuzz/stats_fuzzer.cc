#include "railglyph.h"
#include <cstddef>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
  uint64_t x = 0;
  rg_stats_rollup(d, n, &x);
  return 0;
}
