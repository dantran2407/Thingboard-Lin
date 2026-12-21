#include "DcMotor.h"
#include <math.h>

namespace thingbot {

void DcMotor::attach(IPwmOutput* pwm, uint8_t in1Channel, uint8_t in2Channel, bool reversed) {
    pwm_ = pwm;
    in1Channel_ = in1Channel;
    in2Channel_ = in2Channel;
    direction_ = reversed ? Direction::REVERSE : Direction::FORWARD;
    power_ = 0.0;
    applyOutput();
}

void DcMotor::setDirection(Direction direction) {
    if (direction_ != direction) {
        direction_ = direction;
        applyOutput();
    }
}

void DcMotor::setZeroPowerBehavior(ZeroPowerBehavior behavior) {
    if (zeroPowerBehavior_ != behavior) {
        zeroPowerBehavior_ = behavior;
        if (power_ == 0.0) {
            applyOutput();
        }
    }
}

void DcMotor::setPower(double power) {
    if (power > 1.0) power = 1.0;
    if (power < -1.0) power = -1.0;
    if (fabs(power) < 1e-4) power = 0.0;

    power_ = power;
    applyOutput();
}

void DcMotor::applyOutput() {
    if (!pwm_) {
        return;
    }

    double effective = (direction_ == Direction::REVERSE) ? -power_ : power_;

    if (effective == 0.0) {
        if (zeroPowerBehavior_ == ZeroPowerBehavior::BRAKE) {
            pwm_->setDuty(in1Channel_, 4096);
            pwm_->setDuty(in2Channel_, 4096);
        } else {
            pwm_->setDuty(in1Channel_, 0);
            pwm_->setDuty(in2Channel_, 0);
        }
        return;
    }

    const uint16_t duty = static_cast<uint16_t>(round(fabs(effective) * 4096.0));
    if (effective > 0.0) {
        pwm_->setDuty(in1Channel_, duty);
        pwm_->setDuty(in2Channel_, 0);
    } else {
        pwm_->setDuty(in1Channel_, 0);
        pwm_->setDuty(in2Channel_, duty);
    }
}

} // namespace thingbot
