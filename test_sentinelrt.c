#include "sentinelrt.h"

#include <stdio.h>
#include <string.h>

static int total;
static int failures;

#define CHECK(condition)                                                     \
  do {                                                                       \
    total++;                                                                 \
    if (!(condition)) {                                                      \
      failures++;                                                            \
      printf("FAIL line %d: %s\n", __LINE__, #condition);                   \
    }                                                                        \
  } while (0)

int main(void) {
  srt_watchdog watchdog;
  uint64_t nan_bits = UINT64_C(0x7ff8000000000000);
  double not_a_number;
  memcpy(&not_a_number, &nan_bits, sizeof(not_a_number));

  srt_init(&watchdog);
  CHECK(watchdog.count == 0u);                                    /* 1 */
  CHECK(srt_fault_mask(&watchdog, 0u) == SRT_FAULT_UNSEEN);       /* 2 */
  CHECK(!srt_healthy(&watchdog, 0u));                             /* 3 */
  CHECK(srt_add_channel(&watchdog, -40.0, 125.0, 500u) == 0);     /* 4 */
  CHECK(srt_add_channel(&watchdog, 80.0, 120.0, 500u) == 1);      /* 5 */
  CHECK(watchdog.count == 2u);                                    /* 6 */
  CHECK(srt_add_channel(&watchdog, 10.0, -10.0, 500u) == -1);     /* 7 */
  CHECK(srt_add_channel(&watchdog, 0.0, 1.0, 0u) == -1);          /* 8 */
  CHECK(srt_channel_fault(&watchdog, 0u, 0u) == SRT_FAULT_UNSEEN);/* 9 */
  CHECK(srt_update(&watchdog, 0u, 36.5, 0u) == 0);                /* 10 */
  CHECK(srt_channel_fault(&watchdog, 0u, 0u) == SRT_FAULT_NONE);  /* 11 */
  CHECK(srt_fault_mask(&watchdog, 0u) == SRT_FAULT_UNSEEN);       /* 12 */
  CHECK(srt_update(&watchdog, 1u, 101.3, 0u) == 0);               /* 13 */
  CHECK(srt_healthy(&watchdog, 0u));                              /* 14 */
  CHECK(srt_healthy(&watchdog, 500u));                            /* 15 */
  CHECK(srt_fault_mask(&watchdog, 501u) == SRT_FAULT_STALE);      /* 16 */
  CHECK(srt_channel_fault(&watchdog, 0u, 501u) == SRT_FAULT_STALE);/* 17 */
  CHECK(srt_update(&watchdog, 0u, 150.0, 600u) == 0);             /* 18 */
  CHECK(srt_update(&watchdog, 1u, 101.0, 600u) == 0);             /* 19 */
  CHECK(srt_fault_mask(&watchdog, 600u) == SRT_FAULT_RANGE);      /* 20 */
  CHECK(srt_update(&watchdog, 0u, not_a_number, 600u) == -1);     /* 21 */
  CHECK(srt_fault_mask(&watchdog, 600u) == SRT_FAULT_RANGE);      /* 22 */
  CHECK(srt_update(&watchdog, 0u, 37.0, 700u) == 0);              /* 23 */
  CHECK(srt_healthy(&watchdog, 700u));                            /* 24 */
  CHECK(srt_update(&watchdog, 99u, 1.0, 700u) == -1);             /* 25 */

  printf("SentinelRT host tests: %d checks, %d failures\n", total, failures);
  return failures == 0 && total == 25 ? 0 : 1;
}
