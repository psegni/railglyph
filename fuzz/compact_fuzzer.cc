#include "railglyph.h"
#include <cstddef>
#include <cstdint>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t len) {
  if (len < 8) return 0;
  size_t half = len / 2;
  rg_compact_stage(data, half);
  rg_compact_promote(data + half, len - half);
  rg_compact_free_stage();
  uint32_t acc = 0;
  rg_compact_walk(&acc);
  rg_compact_finalize(data, len, &acc);
  return 0;
}
