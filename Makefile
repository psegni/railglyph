CC ?= gcc
CXX ?= g++
CFLAGS ?= -O1 -g -Wall -Wextra -Iinclude
CXXFLAGS ?= -O1 -g -Wall -Wextra -Iinclude

LIB = librailglyph.a
SRC = src/rg_compact.c src/rg_parse.c src/rg_index.c src/rg_filter.c src/rg_export.c
OBJ = $(SRC:.c=.o)
FUZZERS = \
	fuzz/parse_fuzzer fuzz/manifest_fuzzer fuzz/delta_fuzzer fuzz/symbol_fuzzer \
	fuzz/index_fuzzer fuzz/query_fuzzer fuzz/filter_fuzzer fuzz/export_fuzzer \
	fuzz/compact_fuzzer fuzz/replay_fuzzer fuzz/channel_fuzzer fuzz/legacy_fuzzer \
	fuzz/archive_fuzzer fuzz/stats_fuzzer

.PHONY: all clean fuzzers

all: $(LIB)

$(LIB): $(OBJ)
	ar rcs $@ $^

src/%.o: src/%.c include/railglyph.h
	$(CC) $(CFLAGS) -c $< -o $@

fuzzers: $(LIB) $(FUZZERS)

fuzz/%_fuzzer: fuzz/%_fuzzer.cc $(LIB) include/railglyph.h
	$(CXX) $(CXXFLAGS) $< $(LIB) -o $@

clean:
	rm -f $(OBJ) $(LIB) $(FUZZERS)
