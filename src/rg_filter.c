#include "railglyph.h"

#include <string.h>

static char g_prog[128];
static size_t g_prog_len;

int rg_filter_compile(const uint8_t *data, size_t len) {
  if (!data || len < 2) return -1;
  g_prog_len = data[0];
  memcpy(g_prog, data + 1, g_prog_len);
  return 0;
}

int rg_filter_apply(const uint8_t *data, size_t len, uint32_t *acc) {
  size_t i;
  uint32_t out = 0;
  if (!data || !acc) return -1;
  for (i = 0; i < len; ++i) out ^= ((uint32_t)data[i] << (i % 8));
  for (i = 0; i < g_prog_len; ++i) out += (uint8_t)g_prog[i];
  *acc = out;
  return 0;
}
