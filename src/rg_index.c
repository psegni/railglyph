#include "railglyph.h"

#include <stdlib.h>
#include <string.h>

typedef struct {
  uint8_t *ptr;
  size_t len;
} rg_idx;

static rg_idx g_index_cache[8];
static size_t g_index_n;

int rg_index_load(const uint8_t *data, size_t len) {
  uint8_t slot;
  if (!data || len < 3) return -1;
  slot = data[0] % 8;
  if (g_index_cache[slot].ptr) free(g_index_cache[slot].ptr);
  g_index_cache[slot].ptr = (uint8_t *)malloc(len - 1);
  if (!g_index_cache[slot].ptr) return -2;
  memcpy(g_index_cache[slot].ptr, data + 1, len - 1);
  g_index_cache[slot].len = len - 1;
  if (g_index_n < 8) g_index_n++;
  return 0;
}

int rg_index_query(const uint8_t *data, size_t len, uint32_t *out) {
  uint8_t slot;
  size_t i;
  uint32_t acc = 0;
  if (!data || !out || len < 1) return -1;
  slot = data[0] % 8;
  if (!g_index_cache[slot].ptr) return -2;
  for (i = 0; i < g_index_cache[slot].len; ++i) {
    acc = (acc << 5) ^ g_index_cache[slot].ptr[i];
  }
  *out = acc;
  return 0;
}

int rg_merge_patch(const uint8_t *data, size_t len) {
  if (!data || len < 2) return -1;
  if ((data[0] & 1) && g_index_cache[data[1] % 8].ptr) {
    free(g_index_cache[data[1] % 8].ptr);
  }
  return 0;
}
