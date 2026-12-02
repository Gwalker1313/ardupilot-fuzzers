# ArduPilot GPS NMEA detector fuzzer

This AFL++ harness uses fuzz input to generate sequences of NMEA-style
sentences. It calculates and emits each sentence's XOR checksum, so valid
generated records reach the success path in ArduPilot's `AP_GPS_NMEA::_detect()`
checksum state machine. Control bits also exercise bad-checksum and
truncated-sentence recovery.

The full `AP_GPS_NMEA` backend needs ArduPilot's complete HAL/GPS runtime,
which cannot be built from this checkout because its MAVLink submodule is
absent. `nmea_detector.cpp` is therefore a verbatim standalone extraction of
the upstream detector. It does not claim to fuzz NMEA field decoding.

```sh
make
make run
make asan
make triage
```
