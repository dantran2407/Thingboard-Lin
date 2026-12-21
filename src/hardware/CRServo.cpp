#include "CRServo.h"
#include <math.h>

namespace thingbot {

void CRServo::attach(IPwmOutput* pwm, uint8_t channel) {
    pwm_ = pwm;
    channel_ = channel;
    power_ = 0.0;
    hasCommanded_ = false;
}

void CRServo::setDirection(Direction direction) {
    direction_ = direction;
    if (hasCommanded_) {
        applyOutput();
    }
}

void CRServo::setPulseRange(float minUs, float centerUs, float maxUs) {
    if (minUs > 0.0f && centerUs > minUs && maxUs > centerUs) {
        minPulseUs_ = minUs;
        centerPulseUs_ = centerUs;
        maxPulseUs_ = maxUs;
        if (hasCommanded_) {
            applyOutput();
        }
    }
}

void CRServo::setPower(double power) {
    if (power > 1.0) power = 1.0;
    if (power < -1.0) power = -1.0;
    if (fabs(power) < 1e-4) power = 0.0;

    power_ = power;
    hasCommanded_ = true;
    applyOutput();
}

void CRServo::applyOutput() {
    if (!pwm_) {
        return;
    }
    const double effective = (direction_ == Direction::REVERSE) ? -power_ : power_;
    float pulseUs = centerPulseUs_;
    if (effective > 0.0) {
        pulseUs = centerPulseUs_ + static_cast<float>(effective) * (maxPulseUs_ - centerPulseUs_);
    } else if (effective < 0.0) {
        pulseUs = centerPulseUs_ + static_cast<float>(effective) * (centerPulseUs_ - minPulseUs_);
    }
    pwm_->setPulseUs(channel_, pulseUs);
}

} // namespace thingbot
