/*
 * CRC-24 implementation copied from ArduPilot libraries/AP_Math/crc.cpp.
 * It is kept here so the harness can compile the parser without a complete
 * ArduPilot board configuration.
 */
#include <stdint.h>

#include <AP_Math/crc.h>

uint32_t crc_crc24(const uint8_t *bytes, uint16_t len)
{
    static constexpr uint32_t POLYCRC24 = 0x1864CFB;
    uint32_t crc = 0;
    while (len--) {
        const uint8_t b = *bytes++;
        const uint8_t idx = (crc >> 16) ^ b;
        uint32_t crct = idx << 16;
        for (uint8_t j = 0; j < 8; j++) {
            crct <<= 1;
            if (crct & 0x1000000) {
                crct ^= POLYCRC24;
            }
        }
        crc = ((crc << 8) & 0xFFFFFF) ^ crct;
    }
    return crc;
}
