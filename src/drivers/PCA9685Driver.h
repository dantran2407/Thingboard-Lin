#pragma once

#include "IPwmOutput.h"
#include <stdint.h>

#ifdef ARDUINO
#include <Wire.h>
#endif

namespace thingbot {

/**
 * @brief Lightweight Wire-based driver for the PCA9685 16-channel 12-bit PWM controller.
 */
class PCA9685Driver : public IPwmOutput {
public:
    PCA9685Driver() = default;

#ifdef ARDUINO
    bool begin(TwoWire& wire, uint8_t i2cAddress = 0x40, float pwmFreqHz = 50.0f);
#endif

    bool setPwmFrequency(float freqHz);
    bool setDuty(uint8_t channel, uint16_t duty0To4096) override;
    bool setPulseUs(uint8_t channel, float microseconds) override;
    void allOff();

    bool isInitialized() const { return initialized_; }
    float getFrequencyHz() const { return freqHz_; }

private:
#ifdef ARDUINO
    TwoWire* wire_ = nullptr;
#endif
    uint8_t address_ = 0x40;
    float freqHz_ = 50.0f;
    bool initialized_ = false;

    bool writeReg(uint8_t reg, uint8_t value);
    bool readReg(uint8_t reg, uint8_t& value);
    bool setPwmRaw(uint8_t channel, uint16_t onTick, uint16_t offTick);
};

} // namespace thingbot
