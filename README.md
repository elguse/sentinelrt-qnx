# SentinelRT

SentinelRT is a small, portable C11 sensor watchdog designed for QNX-based systems software. It tracks up to eight sensor channels and reports a fault mask when a channel has never produced a sample, its newest sample is stale, or its value is outside the configured range.

## Honest status

- Solo project for the QNX Global Hackathon 2026, Systems Software category.
- The watchdog core uses only portable C11 and caller-supplied monotonic millisecond timestamps, so it can be integrated with a QNX timer or resource-manager loop without changing the core logic.
- **Host-tested only. It has not yet been built or run on QNX**, and this repository does not claim QNX testing, QNX SDP use, or hardware validation.
- The included host test suite contains 25 checks covering configuration validation, unseen/stale/out-of-range faults, NaN rejection, recovery, and invalid channel handling.

## Build and run on a host

Requirements: a C11 compiler and `make`.

```sh
make test
make sentinelrt
./sentinelrt
```

`make test` builds and runs `test_sentinelrt.c`. The demo in `main.c` simulates temperature and pressure channels, shows stale and out-of-range faults, and then shows recovery.

## Planned QNX integration

Target: QNX SDP 8.0 with the QNX C compiler (`qcc`) for the selected QNX target. This is a planned integration path, not a completed or tested QNX build:

```sh
qcc -std=c11 -Wall -Wextra -Werror -O2 -o sentinelrt main.c sentinelrt.c
./sentinelrt
```

On QNX, a production integration would feed `srt_update()` from sensor resource managers or message-passing clients and call `srt_fault_mask()` from a periodic timer handler. That QNX-specific glue is future work and is not present or validated in this submission.

## Files

- `sentinelrt.h` / `sentinelrt.c` — portable watchdog core
- `main.c` — host simulation demo
- `test_sentinelrt.c` — 25 host checks
- `Makefile` — host build, test, and clean targets
- `.github/workflows/ci.yml` — host CI

## License

MIT. See `LICENSE`.
