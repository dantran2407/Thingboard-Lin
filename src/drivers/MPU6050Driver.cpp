#include "MPU6050Driver.h"

#ifdef ARDUINO
#include <Arduino.h>
#include <math.h>

namespace thingbot {

namespace {
constexpr uint8_t REG_SMPLRT_DIV = 0x19;
constexpr uint8_t REG_CONFIG = 0x1A;
constexpr uint8_t REG_GYRO_CONFIG = 0x1B;
constexpr uint8_t REG_ACCEL_CONFIG = 0x1C;
constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;
constexpr uint8_t REG_PWR_MGMT_1 = 0x6B;
constexpr uint8_t REG_WHO_AM_I = 0x75;

constexpr float ACCEL_LSB_PER_G = 16384.0f;  // +/- 2g
constexpr float GYRO_LSB_PER_DPS = 65.5f;    // +/- 500 deg/s
constexpr float RAD_TO_DEG_F = 57.2957795f;
constexpr float COMPLEMENTARY_ALPHA = 0.98f;
} // namespace

bool MPU6050Driver::begin(TwoWire& wire, uint8_t i2cAddress) {
    wire_ = &wire;
    address_ = i2cAddress;
    initialized_ = false;

    wire_->beginTransmission(address_);
    if (wire_->endTransmission() != 0) {
        return false;
    }

    // Read WHO_AM_I to verify valid I2C slave response
    wire_->beginTransmission(address_);
    wire_->write(REG_WHO_AM_I);
    if (wire_->endTransmission(false) != 0 || wire_->requestFrom(address_, static_cast<uint8_t>(1)) != 1) {
        return false;
    }
    const uint8_t whoAmI = wire_->read();
    if (whoAmI == 0x00 || whoAmI == 0xFF) {
        return false;
    }

    // Wake up MPU6050 and select PLL with X-axis gyro reference
    if (!writeReg(REG_PWR_MGMT_1, 0x01)) return false;
    delay(10);
    if (!writeReg(REG_SMPLRT_DIV, 0x04)) return false;   // 200 Hz sample rate
    if (!writeReg(REG_CONFIG, 0x03)) return false;       // ~44 Hz DLPF
    if (!writeReg(REG_GYRO_CONFIG, 0x08)) return false;  // +/- 500 deg/s
    if (!writeReg(REG_ACCEL_CONFIG, 0x00)) return false; // +/- 2g

    initialized_ = true;
    lastUpdateUs_ = micros();
    update();
    return true;
}

void MPU6050Driver::calibrate(uint16_t samples) {
    if (!initialized_ || samples == 0) {
        return;
    }

    double sumX = 0.0, sumY = 0.0, sumZ = 0.0;
    uint16_t valid = 0;

    for (uint16_t i = 0; i < samples; ++i) {
        int16_t ax, ay, az, gx, gy, gz;
        if (readRawSensor(ax, ay, az, gx, gy, gz)) {
            sumX += static_cast<double>(gx) / GYRO_LSB_PER_DPS;
            sumY += static_cast<double>(gy) / GYRO_LSB_PER_DPS;
            sumZ += static_cast<double>(gz) / GYRO_LSB_PER_DPS;
            ++valid;
        }
        delay(2);
    }

    if (valid > 0) {
        gyroBiasX_ = static_cast<float>(sumX / valid);
        gyroBiasY_ = static_cast<float>(sumY / valid);
        gyroBiasZ_ = static_cast<float>(sumZ / valid);
    }

    lastUpdateUs_ = micros();
}

bool MPU6050Driver::update() {
    if (!initialized_) {
        return false;
    }

    int16_t rawAx, rawAy, rawAz, rawGx, rawGy, rawGz;
    if (!readRawSensor(rawAx, rawAy, rawAz, rawGx, rawGy, rawGz)) {
        return false;
    }

    const uint32_t nowUs = micros();
    float dt = static_cast<float>(nowUs - lastUpdateUs_) * 1e-6f;
    lastUpdateUs_ = nowUs;
    if (dt <= 0.0f || dt > 0.1f) {
        dt = 0.01f;
    }

    ax_ = static_cast<float>(rawAx) / ACCEL_LSB_PER_G;
    ay_ = static_cast<float>(rawAy) / ACCEL_LSB_PER_G;
    az_ = static_cast<float>(rawAz) / ACCEL_LSB_PER_G;

    gx_ = (static_cast<float>(rawGx) / GYRO_LSB_PER_DPS) - gyroBiasX_;
    gy_ = (static_cast<float>(rawGy) / GYRO_LSB_PER_DPS) - gyroBiasY_;
    gz_ = (static_cast<float>(rawGz) / GYRO_LSB_PER_DPS) - gyroBiasZ_;

    const float accelRoll = atan2f(ay_, az_) * RAD_TO_DEG_F;
    const float accelPitch = atan2f(-ax_, sqrtf(ay_ * ay_ + az_ * az_)) * RAD_TO_DEG_F;

    roll_ = COMPLEMENTARY_ALPHA * (roll_ + gx_ * dt) + (1.0f - COMPLEMENTARY_ALPHA) * accelRoll;
    pitch_ = COMPLEMENTARY_ALPHA * (pitch_ + gy_ * dt) + (1.0f - COMPLEMENTARY_ALPHA) * accelPitch;

    yawRaw_ += gz_ * dt;
    yaw_ = wrapAngle180(yawRaw_ - yawOffset_);
    return true;
}

void MPU6050Driver::resetYaw() {
    yawOffset_ = yawRaw_;
    yaw_ = 0.0f;
}

bool MPU6050Driver::writeReg(uint8_t reg, uint8_t value) {
    wire_->beginTransmission(address_);
    wire_->write(reg);
    wire_->write(value);
    return wire_->endTransmission() == 0;
}

bool MPU6050Driver::readRawSensor(int16_t& ax, int16_t& ay, int16_t& az,
                                  int16_t& gx, int16_t& gy, int16_t& gz) {
    wire_->beginTransmission(address_);
    wire_->write(REG_ACCEL_XOUT_H);
    if (wire_->endTransmission(false) != 0) {
        return false;
    }
    if (wire_->requestFrom(address_, static_cast<uint8_t>(14)) != 14) {
        return false;
    }

    auto read16 = [this]() -> int16_t {
        const uint8_t hi = wire_->read();
        const uint8_t lo = wire_->read();
        return static_cast<int16_t>((static_cast<uint16_t>(hi) << 8) | lo);
    };

    ax = read16();
    ay = read16();
    az = read16();
    (void)read16(); // temperature (unused)
    gx = read16();
    gy = read16();
    gz = read16();
    return true;
}

float MPU6050Driver::wrapAngle180(float angle) {
    while (angle > 180.0f) angle -= 360.0f;
    while (angle <= -180.0f) angle += 360.0f;
    return angle;
}

} // namespace thingbot
#else
namespace thingbot {
void MPU6050Driver::calibrate(uint16_t) {}
bool MPU6050Driver::update() { return false; }
void MPU6050Driver::resetYaw() {}
} // namespace thingbot
#endif // ARDUINO
