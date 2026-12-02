/*
 * AP_GPS_NMEA::_detect(), copied from
 * ardupilot/libraries/AP_GPS/AP_GPS_NMEA.cpp.
 *
 * The standalone form avoids the unavailable HAL, GCS, and MAVLink
 * submodules; keep this implementation synchronized with its source.
 */
#include "nmea_detector.h"

namespace {

char hexdigit(uint8_t value)
{
    return value > 9 ? char('A' + value - 10) : char('0' + value);
}

} // namespace

bool ap_gps_nmea_detect(NMEA_detect_state &state, uint8_t data)
{
    switch (state.step) {
    case 0:
        state.ck = 0;
        if ('$' == data) {
            state.step++;
        }
        break;
    case 1:
        if ('*' == data) {
            state.step++;
        } else {
            state.ck ^= data;
        }
        break;
    case 2:
        if (hexdigit(state.ck >> 4) == data) {
            state.step++;
        } else {
            state.step = 0;
        }
        break;
    case 3:
        if (hexdigit(state.ck & 0xF) == data) {
            state.step = 0;
            return true;
        }
        state.step = 0;
        break;
    }
    return false;
}
