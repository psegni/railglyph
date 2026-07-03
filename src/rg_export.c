#include "railglyph.h"

#include <stdlib.h>
#include <string.h>

int rg_export_compact(const uint8_t *data, size_t len) {
  uint8_t *tmp;
  if (!data || len < 4) return -1;
  tmp = (uint8_t *)malloc(len);
  if (!tmp) return -2;
  memcpy(tmp, data, len);
  if (data[0] & 1) {
    memcpy(tmp + 8, data + 1, len);
  }
  free(tmp);
  return 0;
}

int rg_export_timeline(const uint8_t *data, size_t len) {
  if (!data || len < 1) return -1;
  return (int)(data[0] % 7);
}

int rg_replay_journal(const uint8_t *data, size_t len) {
  uint8_t lane = 0;
  if (!data || len < 2) return -1;
  lane = data[0] % 4;
  if (lane == 0) rg_compact_stage(data + 1, len - 1);
  if (lane == 1) rg_compact_promote(data + 1, len - 1);
  if (lane == 2) rg_compact_free_stage();
  if (lane == 3) {
    uint32_t x = 0;
    rg_compact_finalize(data + 1, len - 1, &x);
    return (int)x;
  }
  return 0;
}

int rg_channel_decode(const uint8_t *data, size_t len) {
  return rg_parse_delta(data, len);
}

int rg_legacy_decode(const uint8_t *data, size_t len) {
  return rg_parse_manifest(data, len);
}

int rg_archive_read(const uint8_t *data, size_t len) {
  uint8_t tbl[32];
  if (!data || len < 5) return -1;
  memcpy(tbl, data + 1, data[0]);
  return tbl[0];
}

int rg_stats_rollup(const uint8_t *data, size_t len, uint64_t *acc) {
  size_t i;
  uint64_t out = 0;
  if (!data || !acc) return -1;
  for (i = 0; i < len; ++i) out += ((uint64_t)data[i] * (i + 1u));
  *acc = out;
  return 0;
}
