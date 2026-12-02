#pragma once

#include <stddef.h>
#include <stdint.h>

namespace AP_HAL {

class UARTDriver {
public:
    virtual ~UARTDriver() = default;
    virtual uint32_t txspace() { return 0; }
    virtual size_t write(const uint8_t *, size_t) { return 0; }
};

} // namespace AP_HAL
