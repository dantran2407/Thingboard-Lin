#pragma once

#include <stdint.h>

namespace thingbot {

/**
 * @brief Orientation angles in degrees matching FTC IMU convention.
 */
struct YawPitchRollAngles {
    float yaw;    // [-180, 180] degrees
    float pitch;  // degrees
    float roll;   // degrees

    YawPitchRollAngles() : yaw(0.0f), pitch(0.0f), roll(0.0f) {}
    YawPitchRollAngles(float y, float p, float r) : yaw(y), pitch(p), roll(r) {}
};

/**
 * @brief Abstract I2C IMU interface so MPU6050, BNO055, ICM20948, etc. can be swapped cleanly.
 */
class IMU {
public:
    virtual ~IMU() = default;

    virtual bool update() = 0;
    virtual void calibrate(uint16_t samples = 200) = 0;
    virtual void resetYaw() = 0;

    virtual YawPitchRollAngles getRobotYawPitchRollAngles() const = 0;
    virtual float getYaw() const = 0;
    virtual float getPitch() const = 0;
    virtual float getRoll() const = 0;

    virtual void getAccel(float& axG, float& ayG, float& azG) const = 0;
    virtual void getGyro(float& gxDps, float& gyDps, float& gzDps) const = 0;

    virtual bool isInitialized() const = 0;
};

} // namespace thingbot
