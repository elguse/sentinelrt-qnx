#include "sentinelrt.h"

#include <string.h>

void srt_init(srt_watchdog *watchdog) {
  if (watchdog != NULL) {
    memset(watchdog, 0, sizeof(*watchdog));
  }
}

int srt_add_channel(srt_watchdog *watchdog, double min_value,
                    double max_value, uint64_t timeout_ms) {
  srt_channel *channel;
  if (watchdog == NULL || watchdog->count >= SRT_MAX_CHANNELS ||
      min_value != min_value || max_value != max_value ||
      min_value > max_value || timeout_ms == 0u) {
    return -1;
  }
  channel = &watchdog->channels[watchdog->count];
  channel->min_value = min_value;
  channel->max_value = max_value;
  channel->last_value = 0.0;
  channel->timeout_ms = timeout_ms;
  channel->last_update_ms = 0u;
  channel->seen = 0;
  return (int)watchdog->count++;
}

int srt_update(srt_watchdog *watchdog, size_t channel_index, double value,
               uint64_t now_ms) {
  srt_channel *channel;
  if (watchdog == NULL || channel_index >= watchdog->count ||
      value != value) {
    return -1;
  }
  channel = &watchdog->channels[channel_index];
  channel->last_value = value;
  channel->last_update_ms = now_ms;
  channel->seen = 1;
  return 0;
}

unsigned srt_channel_fault(const srt_watchdog *watchdog,
                           size_t channel_index, uint64_t now_ms) {
  const srt_channel *channel;
  unsigned fault = SRT_FAULT_NONE;
  uint64_t elapsed_ms;
  if (watchdog == NULL || channel_index >= watchdog->count) {
    return SRT_FAULT_UNSEEN;
  }
  channel = &watchdog->channels[channel_index];
  if (!channel->seen) {
    return SRT_FAULT_UNSEEN;
  }
  elapsed_ms = now_ms >= channel->last_update_ms
                   ? now_ms - channel->last_update_ms
                   : UINT64_MAX;
  if (elapsed_ms > channel->timeout_ms) {
    fault |= SRT_FAULT_STALE;
  }
  if (channel->last_value < channel->min_value ||
      channel->last_value > channel->max_value) {
    fault |= SRT_FAULT_RANGE;
  }
  return fault;
}

unsigned srt_fault_mask(const srt_watchdog *watchdog, uint64_t now_ms) {
  unsigned mask = SRT_FAULT_NONE;
  size_t i;
  if (watchdog == NULL || watchdog->count == 0u) {
    return SRT_FAULT_UNSEEN;
  }
  for (i = 0u; i < watchdog->count; i++) {
    mask |= srt_channel_fault(watchdog, i, now_ms);
  }
  return mask;
}

int srt_healthy(const srt_watchdog *watchdog, uint64_t now_ms) {
  return srt_fault_mask(watchdog, now_ms) == SRT_FAULT_NONE;
}
