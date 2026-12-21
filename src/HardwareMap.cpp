#include "HardwareMap.h"
#include <string.h>

#ifdef ARDUINO
#include <Arduino.h>
#endif

namespace thingbot {

namespace {
int parseIndexedName(const char* name, const char* prefix, int maxCount) {
    if (!name || !prefix) {
        return -1;
    }
    const size_t prefixLen = strlen(prefix);
    if (strncmp(name, prefix, prefixLen) != 0) {
        return -1;
    }
    const char* suffix = name + prefixLen;
    if (suffix[0] == '\0' || suffix[1] != '\0') {
        return -1;
    }
    if (suffix[0] < '0' || suffix[0] > '9') {
        return -1;
    }
    const int idx = suffix[0] - '0';
    return (idx >= 0 && idx < maxCount) ? idx : -1;
}
} // namespace

#ifdef ARDUINO
bool HardwareMap::begin(const ThingBotConfig& config, TwoWire& wire) {
    config_ = config;

    wire.begin(config_.sdaPin, config_.sclPin);
    wire.setClock(config_.i2cClockHz);

    pcaConnected_ = pca9685_.begin(wire, config_.pca9685Address, config_.pwmFrequencyHz);
    activePwm_ = &pca9685_;
    attachActuators(activePwm_);

    ps2_.begin(config_.ps2ClkPin, config_.ps2CmdPin, config_.ps2AttPin, config_.ps2DatPin);
    gamepad1.reset();
    ps2WasConnected_ = false;

    defaultImu_.begin(wire, config_.imuAddress);
    imu_ = &defaultImu_;

    return pcaConnected_;
}
#else
bool HardwareMap::begin(const ThingBotConfig& config) {
    return beginWithDrivers(config, nullptr, nullptr);
}
#endif

bool HardwareMap::beginWithDrivers(const ThingBotConfig& config, IPwmOutput* pwm, IMU* customImu) {
    config_ = config;
    activePwm_ = pwm;
    pcaConnected_ = (pwm != nullptr);
    attachActuators(activePwm_);

    gamepad1.reset();
    ps2WasConnected_ = false;
    imu_ = customImu ? customImu : &defaultImu_;
    return pcaConnected_;
}

void HardwareMap::attachActuators(IPwmOutput* pwm) {
    for (int i = 0; i < 4; ++i) {
        motors_[i].attach(
            pwm,
            config_.motors[i].in1Channel,
            config_.motors[i].in2Channel,
            config_.motors[i].reversed
        );
    }
    for (int i = 0; i < 8; ++i) {
        servos_[i].attach(pwm, config_.servoChannels[i]);
        crServos_[i].attach(pwm, config_.servoChannels[i]);
    }
}

void HardwareMap::update() {
#ifdef ARDUINO
    uint8_t packet[9] = {};
    const bool packetOk = ps2_.readPacket(packet);
    applyPs2FailSafe(millis(), packetOk, packet);

    if (imu_ && imu_->isInitialized()) {
        imu_->update();
    }
#endif
}

void HardwareMap::applyPs2FailSafe(uint32_t nowMs, bool packetOk, const uint8_t packet9[9]) {
    gamepad1.updateFromPacket(packet9, packetOk, nowMs, config_.ps2TimeoutMs);

    const bool connectedNow = gamepad1.isConnected();
    if (config_.stopMotorsOnPs2Disconnect && ps2WasConnected_ && !connectedNow) {
        stopAllMotors();
    }
    ps2WasConnected_ = connectedNow;
}

void HardwareMap::stopAllMotors() {
    for (int i = 0; i < 4; ++i) {
        motors_[i].setPower(0.0);
    }
}

template <>
DcMotor* HardwareMap::get<DcMotor>(const char* name) {
    // Fixed names: "motor1" .. "motor4" (1-based indexing matching ThingBot silkscreen)
    const int num = parseIndexedName(name, "motor", 5);
    if (num >= 1 && num <= 4) {
        return &motors_[num - 1];
    }
    return nullptr;
}

template <>
Servo* HardwareMap::get<Servo>(const char* name) {
    // Fixed names: "servo0" .. "servo7"
    const int idx = parseIndexedName(name, "servo", 8);
    return (idx >= 0) ? &servos_[idx] : nullptr;
}

template <>
CRServo* HardwareMap::get<CRServo>(const char* name) {
    const int idx = parseIndexedName(name, "servo", 8);
    return (idx >= 0) ? &crServos_[idx] : nullptr;
}

template <>
IMU* HardwareMap::get<IMU>(const char* name) {
    if (name && strcmp(name, "imu") == 0) {
        return imu_;
    }
    return nullptr;
}

template <>
Gamepad* HardwareMap::get<Gamepad>(const char* name) {
    if (name && strcmp(name, "gamepad1") == 0) {
        return &gamepad1;
    }
    return nullptr;
}

} // namespace thingbot
