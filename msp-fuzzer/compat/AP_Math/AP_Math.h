#pragma once

#include <stdint.h>

uint8_t crc8_dvb_s2(uint8_t crc, uint8_t byte);
uint8_t crc8_dvb_s2_update(uint8_t crc, const void *data, uint32_t length);
