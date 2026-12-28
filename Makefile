CFLAGS := -std=gnu23 -Wall -Wextra -g -I.
SRC := $(wildcard *.c common/*.c bench/*.c)
HDR := $(wildcard common/*.h bench/*.h)
GCS := $(basename $(wildcard *.c))

.PHONY: bench check $(GCS)

bench: build/bench
	@./build/bench

check: build/check
	@./build/check

$(GCS): build/bench
	@./build/bench $@

build/bench: $(SRC) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) -O2 $(SRC) -o $@

build/check: $(SRC) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) -fsanitize=address,undefined $(SRC) -o $@
