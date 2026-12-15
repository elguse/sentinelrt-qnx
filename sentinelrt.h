#ifndef SENTINELRT_H
#define SENTINELRT_H

#include <stddef.h>
#include <stdint.h>

#define SRT_MAX_CHANNELS 8u

#define SRT_FAULT_NONE 0u
#define SRT_FAULT_STALE 1u
#define SRT_FAULT_RANGE 2u
#define SRT_FAULT_UNSEEN 4u

typedef struct {
  double min_value;
  double max_value;
  double last_value;
  uint64_t timeout_ms;
  uint64_t last_update_ms;
  int seen;
} srt_channel;

typedef struct {
  srt_channel channels[SRT_MAX_CHANNELS];
  size_t count;
} srt_watchdog;

void srt_init(srt_watchdog *watchdog);
int srt_add_channel(srt_watchdog *watchdog, double min_value,
                    double max_value, uint64_t timeout_ms);
int srt_update(srt_watchdog *watchdog, size_t channel, double value,
               uint64_t now_ms);
unsigned srt_channel_fault(const srt_watchdog *watchdog, size_t channel,
                           uint64_t now_ms);
unsigned srt_fault_mask(const srt_watchdog *watchdog, uint64_t now_ms);
int srt_healthy(const srt_watchdog *watchdog, uint64_t now_ms);

#endif
