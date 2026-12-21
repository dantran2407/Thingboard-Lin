#include "Servo.h"

namespace thingbot {

double Servo::clamp01(double value) {
    if (value < 0.0) return 0.0;
    if (value > 1.0) return 1.0;
    return value;
}

void Servo::attach(IPwmOutput* pwm, uint8_t channel) {
    pwm_ = pwm;
    channel_ = channel;
    hasCommanded_ = false;
}

void Servo::setDirection(Direction direction) {
    direction_ = direction;
    if (hasCommanded_) {
        applyOutput();
    }
}

void Servo::scaleRange(double minPosition, double maxPosition) {
    minPosition = clamp01(minPosition);
    maxPosition = clamp01(maxPosition);
    if (minPosition > maxPosition) {
        const double tmp = minPosition;
        minPosition = maxPosition;
        maxPosition = tmp;
    }
    scaleMin_ = minPosition;
    scaleMax_ = maxPosition;
    if (hasCommanded_) {
        applyOutput();
    }
}

void Servo::setPulseRange(float minUs, float maxUs) {
    if (minUs > 0.0f && maxUs > minUs) {
        minPulseUs_ = minUs;
        maxPulseUs_ = maxUs;
        if (hasCommanded_) {
            applyOutput();
        }
    }
}

void Servo::setPosition(double position) {
    position_ = clamp01(position);
    hasCommanded_ = true;
    applyOutput();
}

void Servo::setAngle(double degrees) {
    if (degrees < 0.0) degrees = 0.0;
    if (degrees > 180.0) degrees = 180.0;
    setPosition(degrees / 180.0);
}

void Servo::applyOutput() {
    if (!pwm_) {
        return;
    }
    double normalized = (direction_ == Direction::REVERSE) ? (1.0 - position_) : position_;
    double scaled = scaleMin_ + normalized * (scaleMax_ - scaleMin_);
    const float pulseUs = minPulseUs_ + static_cast<float>(scaled) * (maxPulseUs_ - minPulseUs_);
    pwm_->setPulseUs(channel_, pulseUs);
}

} // namespace thingbot
