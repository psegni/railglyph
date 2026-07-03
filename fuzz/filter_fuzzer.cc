#include "railglyph.h"
#include <cstddef>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
  uint32_t out = 0;
  rg_filter_compile(d, n);
  rg_filter_apply(d, n, &out);
  return 0;
}
