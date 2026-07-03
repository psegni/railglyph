#include "railglyph.h"
#include <cstddef>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
  rg_parse_symbol_map(d, n);
  return 0;
}
