/* AFL++ harness for ArduPilot's MSP serial receive state machine. */
#include "msp.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include <vector>

int main(void)
{
    std::vector<uint8_t> input;
    uint8_t buffer[4096];
    size_t count;

    while ((count = fread(buffer, 1, sizeof(buffer), stdin)) != 0) {
        input.insert(input.end(), buffer, buffer + count);
    }
    if (ferror(stdin)) {
        return 1;
    }

    MSP::msp_port_t port{};
    port.c_state = MSP::MSP_IDLE;
    for (const uint8_t byte : input) {
        (void)MSP::msp_parse_received_data(&port, byte);
        if (port.c_state == MSP::MSP_COMMAND_RECEIVED) {
            assert(port.data_size <= MSP_PORT_INBUF_SIZE);
            assert(port.offset == port.data_size);
            assert(port.msp_version < MSP::MSP_VERSION_COUNT);
        }
    }
    return 0;
}
