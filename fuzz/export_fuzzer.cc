#include "railglyph.h"
#include <cstddef>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
  rg_export_compact(d, n);
  rg_export_timeline(d, n);
  return 0;
}
