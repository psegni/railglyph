# Railglyph

Railglyph is a city-scale **transit graph telemetry** parser for tram/bus corridor overlays,
night maintenance windows, and route replay archives. The codebase models feed ingestion,
delta snapshots, symbol maps, compacted survivor walks, and timeline export pipelines.

## Why this repo is suitable

- Native C core with C++ libFuzzer harnesses.
- Multiple parser surfaces (`manifest`, `delta`, `symbol`, `archive`, `compact`, `replay`).
- Stateful paths where crashes require multi-step sequences instead of a single bad field.
- ClusterFuzzLite layout included under `.clusterfuzzlite/`.

## Build

```bash
make fuzzers
```

## Hard-task philosophy

Hard tasks are concentrated in staged compaction and replay/index mutation paths:

1. stage valid buffer
2. mutate with promote/merge
3. free or evict through another path
4. trigger deferred walk/finalize

This forces accumulated state and avoids trivial one-hop crashes.
