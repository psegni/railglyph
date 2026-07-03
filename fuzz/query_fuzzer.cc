#include "railglyph.h"
#include <cstddef>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
  uint32_t out = 0;
  rg_index_query(d, n, &out);
  rg_merge_patch(d, n);
  return 0;
}
