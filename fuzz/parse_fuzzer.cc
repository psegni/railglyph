#include "railglyph.h"
#include <cstddef>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
  rg_frame f;
  rg_parse_frame(d, n, &f);
  rg_parse_route_snapshot(d, n);
  return 0;
}
