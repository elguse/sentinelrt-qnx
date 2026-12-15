CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2

all: sentinelrt test_sentinelrt

sentinelrt: main.c sentinelrt.c sentinelrt.h ; $(CC) $(CFLAGS) -o $@ main.c sentinelrt.c

test_sentinelrt: test_sentinelrt.c sentinelrt.c sentinelrt.h ; $(CC) $(CFLAGS) -o $@ test_sentinelrt.c sentinelrt.c

test: test_sentinelrt ; ./test_sentinelrt

clean: ; rm -f sentinelrt test_sentinelrt

.PHONY: all test clean
