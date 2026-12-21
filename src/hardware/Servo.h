#pragma once

#include "../drivers/IPwmOutput.h"
#include <stdint.h>

namespace thingbot {

/**
 * @brief FTC-SDK-style positional RC Servo controller over PCA9685.
 */
class Servo {
public:
    enum class Direction {
        FORWARD,
        REVERSE
    };

    Servo() = default;

    void attach(IPwmOutput* pwm, uint8_t channel);

    void setDirection(Direction direction);
    Direction getDirection() const { return direction_; }

    /**
     * @brief Restrict normalized output range [minPosition, maxPosition] within [0.0, 1.0].
     */
    void scaleRange(double minPosition, double maxPosition);

    /**
     * @brief Customize physical pulse width bounds in microseconds (default 500..2500 us).
     */
    void setPulseRange(float minUs, float maxUs);

    /**
     * @brief Move servo to normalized position in [0.0, 1.0].
     */
    void setPosition(double position);
    double getPosition() const { return position_; }

    /**
     * @brief Convenience helper to command angle in degrees [0.0, 180.0].
     */
    void setAngle(double degrees);

private:
    IPwmOutput* pwm_ = nullptr;
    uint8_t channel_ = 0;
    Direction direction_ = Direction::FORWARD;
    double position_ = 0.5;
    double scaleMin_ = 0.0;
    double scaleMax_ = 1.0;
    float minPulseUs_ = 500.0f;
    float maxPulseUs_ = 2500.0f;
    bool hasCommanded_ = false;

    void applyOutput();
    static double clamp01(double value);
};

} // namespace thingbot
