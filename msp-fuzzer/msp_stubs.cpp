/* Minimal production-equivalent CRC plus link stubs for unused send helpers. */
#include "msp.h"

#include <AP_Math/AP_Math.h>

uint8_t crc8_dvb_s2(uint8_t crc, uint8_t a)
{
    crc ^= a;
    for (uint8_t i = 0; i < 8; i++) {
        crc = (crc & 0x80) ? uint8_t((crc << 1) ^ 0xD5) : uint8_t(crc << 1);
    }
    return crc;
}

uint8_t crc8_dvb_s2_update(uint8_t crc, const void *data, uint32_t length)
{
    const uint8_t *bytes = static_cast<const uint8_t *>(data);
    while (length--) {
        crc = crc8_dvb_s2(crc, *bytes++);
    }
    return crc;
}

namespace MSP {

uint8_t *sbuf_ptr(sbuf_t *buffer)
{
    return buffer->ptr;
}

uint16_t sbuf_bytes_remaining(const sbuf_t *buffer)
{
    return uint16_t(buffer->end - buffer->ptr);
}

bool sbuf_check_bounds(const sbuf_t *buffer, const uint8_t length)
{
    return sbuf_bytes_remaining(buffer) >= length;
}

void sbuf_switch_to_reader(sbuf_t *buffer, uint8_t *base)
{
    buffer->end = buffer->ptr;
    buffer->ptr = base;
}

void sbuf_write_data(sbuf_t *, const void *, int) {}
uint8_t sbuf_read_u8(sbuf_t *) { return 0; }
uint16_t sbuf_read_u16(sbuf_t *) { return 0; }

} // namespace MSP
