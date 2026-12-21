#pragma once

#include <stdint.h>

namespace thingbot {

/**
 * @brief Minimal PWM output abstraction used by DcMotor, Servo, and CRServo.
 *
 * Decouples device logic from Wire.h so both real hardware (PCA9685Driver)
 * and native unit-test mocks can implement it cleanly.
 */
class IPwmOutput {
public:
    virtual ~IPwmOutput() = default;

    /**
     * @brief Set 12-bit PWM duty on a channel (0 = FULL OFF, 4096 = FULL ON).
     */
    virtual bool setDuty(uint8_t channel, uint16_t duty0To4096) = 0;

    /**
     * @brief Set pulse width in microseconds on a channel at the active frequency.
     */
    virtual bool setPulseUs(uint8_t channel, float microseconds) = 0;
};

} // namespace thingbot
