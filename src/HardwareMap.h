#pragma once

#include "ThingBotConfig.h"
#include "drivers/IPwmOutput.h"
#include "drivers/PCA9685Driver.h"
#include "drivers/PS2Driver.h"
#include "hardware/CRServo.h"
#include "hardware/DcMotor.h"
#include "hardware/Gamepad.h"
#include "hardware/IMU.h"
#include "hardware/MPU6050IMU.h"
#include "hardware/Servo.h"

#ifdef ARDUINO
#include <Wire.h>
#endif

namespace thingbot {

/**
 * @brief FTC-SDK-style central hardware registry for ThingBot (WT32C3-S5).
 *
 * Fixed device names:
 *  - DcMotor : "motor1", "motor2", "motor3", "motor4"
 *  - Servo   : "servo0" .. "servo7"
 *  - CRServo : "servo0" .. "servo7"
 *  - IMU     : "imu"
 *  - Gamepad : "gamepad1" (also accessible directly via hardwareMap.gamepad1)
 */
class HardwareMap {
public:
    HardwareMap() = default;

    Gamepad gamepad1;

#ifdef ARDUINO
    bool begin(const ThingBotConfig& config = ThingBotConfig{}, TwoWire& wire = Wire);
#else
    bool begin(const ThingBotConfig& config = ThingBotConfig{});
#endif

    /**
     * @brief Initialize HardwareMap with injected PWM/IMU backends (for testing or custom IMUs).
     */
    bool beginWithDrivers(const ThingBotConfig& config, IPwmOutput* pwm, IMU* customImu = nullptr);

    /**
     * @brief Poll PS2 controller, update IMU filter, and enforce disconnect fail-safe.
     * Call once at the start of loop().
     */
    void update();

    /**
     * @brief Immediately command all 4 DC motors to 0 power.
     */
    void stopAllMotors();

    /**
     * @brief Lookup a hardware device by its fixed name (no RTTI required).
     */
    template <typename T>
    T* get(const char* name);

    bool isPcaConnected() const { return pcaConnected_; }
    bool isImuConnected() const { return imu_ != nullptr && imu_->isInitialized(); }

private:
    ThingBotConfig config_;
    PCA9685Driver pca9685_;
    PS2Driver ps2_;
    MPU6050IMU defaultImu_;

    IPwmOutput* activePwm_ = nullptr;
    IMU* imu_ = nullptr;

    DcMotor motors_[4];
    Servo servos_[8];
    CRServo crServos_[8];

    bool pcaConnected_ = false;
    bool ps2WasConnected_ = false;

    void attachActuators(IPwmOutput* pwm);
    void applyPs2FailSafe(uint32_t nowMs, bool packetOk, const uint8_t packet9[9]);
};

template <> DcMotor* HardwareMap::get<DcMotor>(const char* name);
template <> Servo* HardwareMap::get<Servo>(const char* name);
template <> CRServo* HardwareMap::get<CRServo>(const char* name);
template <> IMU* HardwareMap::get<IMU>(const char* name);
template <> Gamepad* HardwareMap::get<Gamepad>(const char* name);

} // namespace thingbot
