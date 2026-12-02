# ArduPilot fuzzers

Standalone AFL++ harnesses for selected ArduPilot parsing and protocol
boundaries. They are intended for sanitizer-backed crash discovery and
reproducible input triage, not flight testing.

| Directory | Target |
| --- | --- |
| `ap-json-fuzzer` | `AP_JSON` document parser and value model |
| `msp-fuzzer` | MSP v1/v2 serial-frame receive state machine |
| `rtcm3-fuzzer` | GPS RTCM3 correction-stream parser |
| `gps-nmea-fuzzer` | NMEA checksum detector with generated valid sentences |

Each fuzzer has its own corpus, `Makefile`, sanitizer build, and `triage.sh`.
Run one with `cd <fuzzer> && make run`; use `make asan` and `make triage` to
replay and group findings.

The JSON, MSP, and RTCM3 fuzzers compile production sources from the sibling
ArduPilot checkout at `../ardupilot`. The NMEA target is a documented
standalone extraction of the upstream checksum detector because a full backend
build needs unavailable ArduPilot submodules.
