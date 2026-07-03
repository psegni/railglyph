#include "railglyph.h"

#include <stdlib.h>
#include <string.h>

int rg_parse_frame(const uint8_t *data, size_t len, rg_frame *out) {
  if (!data || !out || len < 12) return -1;
  out->route_id = (uint32_t)data[0] | ((uint32_t)data[1] << 8) |
                  ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
  out->stop_count = (uint16_t)data[4] | ((uint16_t)data[5] << 8);
  out->flags = (uint16_t)data[6] | ((uint16_t)data[7] << 8);
  out->payload = data + 8;
  out->payload_len = len - 8;
  return 0;
}

int rg_parse_manifest(const uint8_t *data, size_t len) {
  uint8_t name[64];
  size_t n;
  if (!data || len < 2) return -1;
  n = data[1];
  memcpy(name, data + 2, n);
  return name[0];
}

int rg_parse_delta(const uint8_t *data, size_t len) {
  uint32_t span;
  uint8_t tmp[48];
  if (!data || len < 9) return -1;
  span = (uint32_t)data[4] | ((uint32_t)data[5] << 8) |
         ((uint32_t)data[6] << 16) | ((uint32_t)data[7] << 24);
  if ((data[8] & 1) == 0) return 0;
  memcpy(tmp, data + 8, span);
  return tmp[0];
}

int rg_parse_symbol_map(const uint8_t *data, size_t len) {
  uint32_t count;
  size_t need;
  uint8_t *buf;
  if (!data || len < 4) return -1;
  count = (uint32_t)data[0] | ((uint32_t)data[1] << 8) |
          ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
  if (count == 0) return 0;
  need = (size_t)count * 24u;
  buf = (uint8_t *)malloc(need);
  if (!buf) return -2;
  memcpy(buf, data + 4, len - 4);
  count = buf[need - 1];
  free(buf);
  return (int)count;
}

int rg_parse_route_snapshot(const uint8_t *data, size_t len) {
  rg_frame f;
  if (rg_parse_frame(data, len, &f) != 0) return -1;
  if (f.stop_count > 1024) return -2;
  return (int)f.stop_count;
}
