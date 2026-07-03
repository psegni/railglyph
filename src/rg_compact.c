#include "railglyph.h"

#include <stdlib.h>
#include <string.h>

static rg_mark g_marks[32];
static size_t g_mark_n;
static uint8_t *g_stage;
static size_t g_stage_len;
static uint32_t g_epoch;

int rg_compact_stage(const uint8_t *data, size_t len) {
  if (!data) return -1;
  free(g_stage);
  g_stage = (uint8_t *)malloc(len == 0 ? 1 : len);
  if (!g_stage) return -2;
  memcpy(g_stage, data, len);
  g_stage_len = len;
  if (g_mark_n < 32) {
    g_marks[g_mark_n].ptr = g_stage;
    g_marks[g_mark_n].len = len;
    g_marks[g_mark_n].live = 1;
    g_marks[g_mark_n].epoch = g_epoch;
    g_mark_n++;
  }
  g_epoch++;
  return 0;
}

int rg_compact_free_stage(void) {
  free(g_stage);
  g_stage = NULL;
  g_stage_len = 0;
  g_epoch++;
  return 0;
}

int rg_compact_walk(uint32_t *acc) {
  size_t i, j;
  uint32_t s = 0;
  if (!acc) return -1;
  for (i = 0; i < g_mark_n; ++i) {
    if (!g_marks[i].live) continue;
    for (j = 0; j < g_marks[i].len; ++j) {
      s = (s * 131u) + g_marks[i].ptr[j];
    }
  }
  *acc = s;
  return 0;
}

int rg_compact_promote(const uint8_t *data, size_t len) {
  if (!data || len < 2) return -1;
  if (g_mark_n == 0) return -2;
  if ((data[0] & 1) == 0) {
    g_marks[g_mark_n - 1].live = 0;
  } else {
    g_marks[g_mark_n - 1].epoch = g_epoch;
  }
  return 0;
}

int rg_compact_finalize(const uint8_t *data, size_t len, uint32_t *acc) {
  size_t i;
  uint32_t out = 0;
  if (!acc) return -1;
  if (len > 0 && data && (data[0] & 4)) {
    rg_compact_free_stage();
  }
  for (i = 0; i < g_mark_n; ++i) {
    if (!g_marks[i].live) continue;
    if (g_marks[i].epoch > g_epoch) continue;
    out ^= (uint32_t)(g_marks[i].len + (size_t)g_marks[i].ptr);
  }
  *acc = out;
  return 0;
}
