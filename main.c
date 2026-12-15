#include "sentinelrt.h"

#include <stdio.h>

static void report(const srt_watchdog *watchdog, uint64_t now_ms,
                   const char *label) {
  printf("t=%4llums %-28s fault_mask=%u healthy=%s\n",
         (unsigned long long)now_ms, label,
         srt_fault_mask(watchdog, now_ms),
         srt_healthy(watchdog, now_ms) ? "yes" : "no");
}

int main(void) {
  srt_watchdog watchdog;
  int temperature;
  int pressure;

  srt_init(&watchdog);
  temperature = srt_add_channel(&watchdog, -40.0, 125.0, 500u);
  pressure = srt_add_channel(&watchdog, 80.0, 120.0, 500u);
  if (temperature < 0 || pressure < 0) {
    puts("SentinelRT: failed to configure channels");
    return 1;
  }

  puts("SentinelRT portable C11 sensor watchdog demo");
  puts("Host simulation only; not yet tested on QNX.");
  report(&watchdog, 0u, "before first samples");
  (void)srt_update(&watchdog, (size_t)temperature, 36.5, 0u);
  (void)srt_update(&watchdog, (size_t)pressure, 101.3, 0u);
  report(&watchdog, 0u, "fresh in-range samples");
  report(&watchdog, 600u, "samples now stale");
  (void)srt_update(&watchdog, (size_t)temperature, 150.0, 600u);
  (void)srt_update(&watchdog, (size_t)pressure, 101.0, 600u);
  report(&watchdog, 600u, "temperature out of range");
  (void)srt_update(&watchdog, (size_t)temperature, 37.0, 700u);
  (void)srt_update(&watchdog, (size_t)pressure, 100.9, 700u);
  report(&watchdog, 700u, "recovered");
  return srt_healthy(&watchdog, 700u) ? 0 : 1;
}
