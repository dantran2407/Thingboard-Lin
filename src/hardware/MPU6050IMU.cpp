#include "MPU6050IMU.h"

namespace thingbot {

#ifdef ARDUINO
bool MPU6050IMU::begin(TwoWire& wire, uint8_t i2cAddress) {
    return driver_.begin(wire, i2cAddress);
}
#endif

bool MPU6050IMU::update() {
#ifdef ARDUINO
    return driver_.update();
#else
    return false;
#endif
}

void MPU6050IMU::calibrate(uint16_t samples) {
#ifdef ARDUINO
    driver_.calibrate(samples);
#else
    (void)samples;
#endif
}

void MPU6050IMU::resetYaw() {
#ifdef ARDUINO
    driver_.resetYaw();
#endif
}

YawPitchRollAngles MPU6050IMU::getRobotYawPitchRollAngles() const {
    return YawPitchRollAngles{driver_.getYaw(), driver_.getPitch(), driver_.getRoll()};
}

} // namespace thingbot
