/*
 * AFL++ harness for ArduPilot's RTCMv3 stream parser.
 *
 * Each input is treated as one uninterrupted serial stream. A fresh parser
 * is used for every test case; accepted packets are checked against the
 * parser's documented framing and CRC invariants.
 */
#include "RTCM3_Parser.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <vector>

#include <AP_Math/crc.h>

static void check_packet(const RTCM3_Parser &parser)
{
    const uint8_t *packet = nullptr;
    const uint16_t length = parser.get_len(packet);

    assert(packet != nullptr);
    assert(length >= 6);
    assert(length <= RTCM3_MAX_PACKET_LEN);
    assert(packet[0] == 0xD3);

    const uint16_t payload_length = ((uint16_t(packet[1]) << 8) | packet[2]) & 0x03ff;
    assert(length == payload_length + 6);

    const uint32_t expected_crc = (uint32_t(packet[length - 3]) << 16) |
                                  (uint32_t(packet[length - 2]) << 8) |
                                  packet[length - 1];
    assert(crc_crc24(packet, length - 3) == expected_crc);
    assert(parser.get_id() == ((uint16_t(packet[3]) << 8 | packet[4]) >> 4));
}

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

    RTCM3_Parser parser{};
    for (const uint8_t byte : input) {
        if (parser.read(byte)) {
            check_packet(parser);
        }
    }
    return 0;
}
