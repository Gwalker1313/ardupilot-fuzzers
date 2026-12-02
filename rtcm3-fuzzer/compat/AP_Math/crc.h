/* Minimal declaration used by ArduPilot's RTCM3 parser. */
#pragma once

#include <stdint.h>

uint32_t crc_crc24(const uint8_t *bytes, uint16_t len);
