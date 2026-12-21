#pragma once

#include <stdint.h>

#ifdef ARDUINO
#include <Wire.h>
#endif

namespace thingbot {

/**
 * @brief Lightweight Wire-based MPU6050 driver with gyro bias calibration and complementary filter.
 */
class MPU6050Driver {
public:
    MPU6050Driver() = default;

#ifdef ARDUINO
    bool begin(TwoWire& wire, uint8_t i2cAddress = 0x68);
#endif

    void calibrate(uint16_t samples = 200);
    bool update();
    void resetYaw();

    float getYaw() const { return yaw_; }
    float getPitch() const { return pitch_; }
    float getRoll() const { return roll_; }

    void getAccel(float& axG, float& ayG, float& azG) const {
        axG = ax_;
        ayG = ay_;
        azG = az_;
    }

    void getGyro(float& gxDps, float& gyDps, float& gzDps) const {
        gxDps = gx_;
        gyDps = gy_;
        gzDps = gz_;
    }

    bool isInitialized() const { return initialized_; }

private:
#ifdef ARDUINO
    TwoWire* wire_ = nullptr;
#endif
    uint8_t address_ = 0x68;
    bool initialized_ = false;

    float ax_ = 0.0f, ay_ = 0.0f, az_ = 1.0f;
    float gx_ = 0.0f, gy_ = 0.0f, gz_ = 0.0f;
    float gyroBiasX_ = 0.0f, gyroBiasY_ = 0.0f, gyroBiasZ_ = 0.0f;

    float roll_ = 0.0f, pitch_ = 0.0f, yaw_ = 0.0f;
    float yawRaw_ = 0.0f, yawOffset_ = 0.0f;
    uint32_t lastUpdateUs_ = 0;

    bool writeReg(uint8_t reg, uint8_t value);
    bool readRawSensor(int16_t& ax, int16_t& ay, int16_t& az,
                       int16_t& gx, int16_t& gy, int16_t& gz);
    static float wrapAngle180(float angle);
};

} // namespace thingbot
