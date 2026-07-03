#!/bin/bash -eu
: "${SRC:=.}"
: "${OUT:?OUT must be set}"

cd "${SRC}"

for harness in fuzz/*_fuzzer.cc; do
  base="$(basename "${harness}" .cc)"
  compile_cpp_fuzzer "${harness}" \
    src/rg_compact.c src/rg_parse.c src/rg_index.c src/rg_filter.c src/rg_export.c \
    -Iinclude
done
