#pragma once

#include "../drivers/IPwmOutput.h"
#include <stdint.h>

namespace thingbot {

/**
 * @brief FTC-SDK-style DC motor controller driven via 2 PCA9685 PWM channels (IN1/IN2).
 */
class DcMotor {
public:
    enum class Direction {
        FORWARD,
        REVERSE
    };

    enum class ZeroPowerBehavior {
        BRAKE,
        FLOAT
    };

    DcMotor() = default;

    void attach(IPwmOutput* pwm, uint8_t in1Channel, uint8_t in2Channel, bool reversed = false);

    void setDirection(Direction direction);
    Direction getDirection() const { return direction_; }

    void setZeroPowerBehavior(ZeroPowerBehavior behavior);
    ZeroPowerBehavior getZeroPowerBehavior() const { return zeroPowerBehavior_; }

    /**
     * @brief Set motor power in [-1.0, 1.0]. Values outside the range are clamped.
     */
    void setPower(double power);
    double getPower() const { return power_; }

private:
    IPwmOutput* pwm_ = nullptr;
    uint8_t in1Channel_ = 0;
    uint8_t in2Channel_ = 1;
    Direction direction_ = Direction::FORWARD;
    ZeroPowerBehavior zeroPowerBehavior_ = ZeroPowerBehavior::BRAKE;
    double power_ = 0.0;

    void applyOutput();
};

} // namespace thingbot
