/*
 * AFL++ harness for AP_GPS_NMEA's production NMEA checksum detector.
 *
 * Fuzz data controls a sequence of sentence bodies. The harness repairs the
 * XOR checksum, ensuring that most inputs pass the detector's success path;
 * high control bits selectively create malformed checksums and truncations.
 */
#include "nmea_detector.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include <string>
#include <vector>

namespace {

constexpr char body_alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789,.-";
constexpr const char *headers[] = {"GPRMC,", "GPGGA,", "GPVTG,", "GNHDT,", "PHD,", "KSXT,"};

char hex_digit(uint8_t value)
{
    return value < 10 ? char('0' + value) : char('A' + value - 10);
}

bool feed(NMEA_detect_state &state, const std::string &stream)
{
    bool detected = false;
    for (const char byte : stream) {
        detected |= ap_gps_nmea_detect(state, uint8_t(byte));
    }
    return detected;
}

std::string make_sentence(const uint8_t *data, size_t length, uint8_t control)
{
    std::string body(headers[control % (sizeof(headers) / sizeof(headers[0]))]);
    for (size_t i = 0; i < length; i++) {
        body += body_alphabet[data[i] % (sizeof(body_alphabet) - 1)];
    }

    uint8_t checksum = 0;
    for (const char byte : body) {
        checksum ^= uint8_t(byte);
    }
    if (control & 0x40) {
        checksum ^= 1; // deliberately invalid checksum
    }

    std::string sentence = "$" + body + "*";
    sentence += hex_digit(checksum >> 4);
    sentence += hex_digit(checksum & 0x0f);
    if ((control & 0x80) == 0) {
        sentence += "\r\n";
    }
    return sentence;
}

} // namespace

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

    NMEA_detect_state state{};
    size_t position = 0;
    while (position < input.size()) {
        const uint8_t control = input[position++];
        const size_t field_length = control & 0x1f;
        const size_t available = input.size() - position;
        const size_t length = field_length < available ? field_length : available;
        const std::string sentence = make_sentence(input.data() + position, length, control);
        const bool detected = feed(state, sentence);

        // Valid, complete generated sentences must always be recognized.
        if ((control & 0xc0) == 0) {
            assert(detected);
        }
        position += length;
    }
    return 0;
}
