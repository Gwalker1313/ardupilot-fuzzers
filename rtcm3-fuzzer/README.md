# ArduPilot RTCM3 parser fuzzer

This AFL++ harness fuzzes ArduPilot's `RTCM3_Parser` with a complete raw RTCM
byte stream per input. It builds the production parser directly from the
adjacent `../ardupilot` checkout; the small `compat/` layer supplies only the
CRC-24 declaration that parser requires.

## Build and run

```sh
make
make run
```

`make seeds` creates `corpus/basic`, containing a valid minimal RTCM3 message
type 1005, a malformed length-bearing frame, and noise. The harness checks all
packets the parser accepts for preamble, length, message-ID, and CRC-24
invariants. AddressSanitizer and UBSan are available with `make asan`; use
`make triage` to replay and group AFL crash files.

## Layout

- `harness.cpp`: reads stdin as one serial stream and validates accepted packets.
- `crc24.cpp`: the production CRC-24 implementation, isolated to avoid a full
  ArduPilot board configuration.
- `compat/`: minimal include compatibility for the parser source.
- `triage.sh`: sanitizer replay and report generation, adapted from the
  littlefs fuzzer.

The parser remains in ArduPilot at
`libraries/AP_GPS/RTCM3_Parser.cpp`; update that checkout before rebuilding to
test a newer implementation.
