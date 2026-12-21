#pragma once

#include "../drivers/IPwmOutput.h"
#include <stdint.h>

namespace thingbot {

/**
 * @brief FTC-SDK-style Continuous Rotation Servo controller over PCA9685.
 */
class CRServo {
public:
    enum class Direction {
        FORWARD,
        REVERSE
    };

    CRServo() = default;

    void attach(IPwmOutput* pwm, uint8_t channel);

    void setDirection(Direction direction);
    Direction getDirection() const { return direction_; }

    /**
     * @brief Customize pulse range around neutral (default 1000..1500..2000 us).
     */
    void setPulseRange(float minUs, float centerUs, float maxUs);

    /**
     * @brief Set rotational power in [-1.0, 1.0]. 0.0 sends center (neutral) pulse.
     */
    void setPower(double power);
    double getPower() const { return power_; }

private:
    IPwmOutput* pwm_ = nullptr;
    uint8_t channel_ = 0;
    Direction direction_ = Direction::FORWARD;
    double power_ = 0.0;
    float minPulseUs_ = 1000.0f;
    float centerPulseUs_ = 1500.0f;
    float maxPulseUs_ = 2000.0f;
    bool hasCommanded_ = false;

    void applyOutput();
};

} // namespace thingbot
