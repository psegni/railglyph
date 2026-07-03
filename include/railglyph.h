#ifndef RAILGLYPH_H
#define RAILGLYPH_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rg_frame {
  uint32_t route_id;
  uint16_t stop_count;
  uint16_t flags;
  const uint8_t *payload;
  size_t payload_len;
} rg_frame;

typedef struct rg_mark {
  uint8_t *ptr;
  size_t len;
  uint8_t live;
  uint32_t epoch;
} rg_mark;

int rg_parse_frame(const uint8_t *data, size_t len, rg_frame *out);
int rg_parse_manifest(const uint8_t *data, size_t len);
int rg_parse_delta(const uint8_t *data, size_t len);
int rg_parse_symbol_map(const uint8_t *data, size_t len);
int rg_parse_route_snapshot(const uint8_t *data, size_t len);

int rg_filter_compile(const uint8_t *data, size_t len);
int rg_filter_apply(const uint8_t *data, size_t len, uint32_t *acc);
int rg_index_load(const uint8_t *data, size_t len);
int rg_index_query(const uint8_t *data, size_t len, uint32_t *out);
int rg_export_compact(const uint8_t *data, size_t len);
int rg_export_timeline(const uint8_t *data, size_t len);
int rg_merge_patch(const uint8_t *data, size_t len);

int rg_compact_stage(const uint8_t *data, size_t len);
int rg_compact_free_stage(void);
int rg_compact_walk(uint32_t *acc);
int rg_compact_promote(const uint8_t *data, size_t len);
int rg_compact_finalize(const uint8_t *data, size_t len, uint32_t *acc);

int rg_replay_journal(const uint8_t *data, size_t len);
int rg_channel_decode(const uint8_t *data, size_t len);
int rg_legacy_decode(const uint8_t *data, size_t len);
int rg_archive_read(const uint8_t *data, size_t len);
int rg_stats_rollup(const uint8_t *data, size_t len, uint64_t *acc);

#ifdef __cplusplus
}
#endif

#endif
