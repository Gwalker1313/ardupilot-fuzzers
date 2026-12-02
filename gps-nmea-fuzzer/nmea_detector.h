/*
 * Interface extracted from ArduPilot's AP_GPS_NMEA detector dependencies.
 */
#pragma once

#include <stdint.h>

struct NMEA_detect_state {
    uint8_t step;
    uint8_t ck;
};

bool ap_gps_nmea_detect(NMEA_detect_state &state, uint8_t data);
