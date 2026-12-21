#include "PCA9685Driver.h"

#ifdef ARDUINO
#include <Arduino.h>
#include <math.h>

namespace thingbot {

namespace {
constexpr uint8_t REG_MODE1 = 0x00;
constexpr uint8_t REG_MODE2 = 0x01;
constexpr uint8_t REG_LED0_ON_L = 0x06;
constexpr uint8_t REG_ALL_LED_OFF_H = 0xFD;
constexpr uint8_t REG_PRE_SCALE = 0xFE;

constexpr uint8_t MODE1_ALLCALL = 0x01;
constexpr uint8_t MODE1_SLEEP = 0x10;
constexpr uint8_t MODE1_AI = 0x20;
constexpr uint8_t MODE1_RESTART = 0x80;
constexpr uint8_t MODE2_OUTDRV = 0x04;

constexpr float INTERNAL_OSC_HZ = 25000000.0f;
} // namespace

bool PCA9685Driver::begin(TwoWire& wire, uint8_t i2cAddress, float pwmFreqHz) {
    wire_ = &wire;
    address_ = i2cAddress;
    initialized_ = false;

    // Verify device responds on the I2C bus
    wire_->beginTransmission(address_);
    if (wire_->endTransmission() != 0) {
        return false;
    }

    // Configure totem-pole outputs and auto-increment register addressing
    if (!writeReg(REG_MODE2, MODE2_OUTDRV)) {
        return false;
    }
    if (!writeReg(REG_MODE1, MODE1_AI | MODE1_ALLCALL)) {
        return false;
    }
    delay(5);

    if (!setPwmFrequency(pwmFreqHz)) {
        return false;
    }

    initialized_ = true;
    allOff();
    return true;
}

bool PCA9685Driver::setPwmFrequency(float freqHz) {
    if (!wire_) {
        return false;
    }
    if (freqHz < 24.0f) freqHz = 24.0f;
    if (freqHz > 1526.0f) freqHz = 1526.0f;

    // Formula from PCA9685 datasheet section 7.3.5
    float prescaleFloat = roundf(INTERNAL_OSC_HZ / (4096.0f * freqHz)) - 1.0f;
    if (prescaleFloat < 3.0f) prescaleFloat = 3.0f;
    if (prescaleFloat > 255.0f) prescaleFloat = 255.0f;
    const uint8_t prescale = static_cast<uint8_t>(prescaleFloat);

    uint8_t oldMode = 0;
    if (!readReg(REG_MODE1, oldMode)) {
        return false;
    }

    const uint8_t sleepMode = (oldMode & ~MODE1_RESTART) | MODE1_SLEEP;
    if (!writeReg(REG_MODE1, sleepMode)) {
        return false;
    }
    if (!writeReg(REG_PRE_SCALE, prescale)) {
        return false;
    }
    if (!writeReg(REG_MODE1, (oldMode & ~MODE1_SLEEP) | MODE1_AI)) {
        return false;
    }
    delay(5);
    if (!writeReg(REG_MODE1, (oldMode & ~MODE1_SLEEP) | MODE1_AI | MODE1_RESTART)) {
        return false;
    }

    freqHz_ = freqHz;
    return true;
}

bool PCA9685Driver::setDuty(uint8_t channel, uint16_t duty0To4096) {
    if (!initialized_ || channel >= 16) {
        return false;
    }
    if (duty0To4096 == 0) {
        return setPwmRaw(channel, 0, 0x1000); // FULL OFF
    }
    if (duty0To4096 >= 4096) {
        return setPwmRaw(channel, 0x1000, 0); // FULL ON
    }
    return setPwmRaw(channel, 0, duty0To4096);
}

bool PCA9685Driver::setPulseUs(uint8_t channel, float microseconds) {
    if (!initialized_ || channel >= 16) {
        return false;
    }
    if (microseconds <= 0.0f) {
        return setDuty(channel, 0);
    }
    const float periodUs = 1000000.0f / freqHz_;
    float ticksFloat = (microseconds / periodUs) * 4096.0f;
    if (ticksFloat < 0.0f) ticksFloat = 0.0f;
    if (ticksFloat > 4095.0f) ticksFloat = 4095.0f;
    return setDuty(channel, static_cast<uint16_t>(roundf(ticksFloat)));
}

void PCA9685Driver::allOff() {
    if (!wire_) {
        return;
    }
    writeReg(REG_ALL_LED_OFF_H, 0x10);
}

bool PCA9685Driver::writeReg(uint8_t reg, uint8_t value) {
    wire_->beginTransmission(address_);
    wire_->write(reg);
    wire_->write(value);
    return wire_->endTransmission() == 0;
}

bool PCA9685Driver::readReg(uint8_t reg, uint8_t& value) {
    wire_->beginTransmission(address_);
    wire_->write(reg);
    if (wire_->endTransmission(false) != 0) {
        return false;
    }
    if (wire_->requestFrom(address_, static_cast<uint8_t>(1)) != 1) {
        return false;
    }
    value = wire_->read();
    return true;
}

bool PCA9685Driver::setPwmRaw(uint8_t channel, uint16_t onTick, uint16_t offTick) {
    const uint8_t baseReg = REG_LED0_ON_L + static_cast<uint8_t>(4 * channel);
    wire_->beginTransmission(address_);
    wire_->write(baseReg);
    wire_->write(static_cast<uint8_t>(onTick & 0xFF));
    wire_->write(static_cast<uint8_t>((onTick >> 8) & 0x1F));
    wire_->write(static_cast<uint8_t>(offTick & 0xFF));
    wire_->write(static_cast<uint8_t>((offTick >> 8) & 0x1F));
    return wire_->endTransmission() == 0;
}

} // namespace thingbot
#else
namespace thingbot {
bool PCA9685Driver::setPwmFrequency(float) { return false; }
bool PCA9685Driver::setDuty(uint8_t, uint16_t) { return false; }
bool PCA9685Driver::setPulseUs(uint8_t, float) { return false; }
void PCA9685Driver::allOff() {}
} // namespace thingbot
#endif // ARDUINO
