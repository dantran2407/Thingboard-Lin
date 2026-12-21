#pragma once

#include "IMU.h"
#include "../drivers/MPU6050Driver.h"

namespace thingbot {

/**
 * @brief Concrete IMU implementation backed by MPU6050 over I2C.
 */
class MPU6050IMU : public IMU {
public:
    MPU6050IMU() = default;

#ifdef ARDUINO
    bool begin(TwoWire& wire, uint8_t i2cAddress = 0x68);
#endif

    bool update() override;
    void calibrate(uint16_t samples = 200) override;
    void resetYaw() override;

    YawPitchRollAngles getRobotYawPitchRollAngles() const override;
    float getYaw() const override { return driver_.getYaw(); }
    float getPitch() const override { return driver_.getPitch(); }
    float getRoll() const override { return driver_.getRoll(); }

    void getAccel(float& axG, float& ayG, float& azG) const override {
        driver_.getAccel(axG, ayG, azG);
    }

    void getGyro(float& gxDps, float& gyDps, float& gzDps) const override {
        driver_.getGyro(gxDps, gyDps, gzDps);
    }

    bool isInitialized() const override { return driver_.isInitialized(); }

private:
    MPU6050Driver driver_;
};

} // namespace thingbot
