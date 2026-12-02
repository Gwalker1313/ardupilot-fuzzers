# ArduPilot MSP serial-parser fuzzer

This AFL++ harness fuzzes the production MSP receive state machine in
`../../ardupilot/libraries/AP_MSP/msp.cpp`. Each input is an uninterrupted serial
stream. The harness begins with a clean `msp_port_t` and checks the accepted
command state for input-buffer, offset, and version invariants.

The small `compat/` directory provides only the platform declarations needed
to compile the receive parser outside a vehicle build. `msp_stubs.cpp` supplies
the production CRC-8/DVB-S2 algorithm and unused send-path link symbols.

The initial corpus includes valid MSP v1, MSP v2 native, and MSP v2-over-v1
frames plus malformed length and truncated-header cases.

```sh
make
make run
make asan
make triage
```
