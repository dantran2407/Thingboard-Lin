#include "PS2Driver.h"

#ifdef ARDUINO
#include <Arduino.h>

namespace thingbot {

namespace {
constexpr uint32_t CLK_HALF_PERIOD_US = 6;
constexpr uint32_t INTER_BYTE_DELAY_US = 16;
constexpr uint32_t ATT_SETUP_HOLD_US = 12;
constexpr uint32_t MIN_POLL_INTERVAL_MS = 10;
constexpr uint8_t STARTUP_PROBE_ATTEMPTS = 8;
constexpr uint32_t STARTUP_PROBE_DELAY_MS = 50;

bool isValidModeByte(uint8_t mode) {
    return mode == 0x41 || mode == 0x73 || mode == 0x79;
}
} // namespace

bool PS2Driver::begin(int8_t clkPin, int8_t cmdPin, int8_t attPin, int8_t datPin) {
    if (clkPin < 0 || cmdPin < 0 || attPin < 0 || datPin < 0) {
        return false;
    }

    clkPin_ = clkPin;
    cmdPin_ = cmdPin;
    attPin_ = attPin;
    datPin_ = datPin;

    pinMode(clkPin_, OUTPUT);
    pinMode(cmdPin_, OUTPUT);
    pinMode(attPin_, OUTPUT);
    pinMode(datPin_, INPUT_PULLUP);

    digitalWrite(clkPin_, HIGH);
    digitalWrite(cmdPin_, HIGH);
    digitalWrite(attPin_, HIGH);
    initialized_ = true;
    lastPollMs_ = 0;
    hasPolled_ = false;
    delay(20);

    // A PS2 receiver needs time to boot. Do not send analog-mode configuration
    // before it answers; an early configuration attempt can leave it unresponsive.
    // Retry plain polls instead. readPacket() switches it to analog mode once it
    // replies in digital mode (0x41).
    uint8_t probe[9] = {};
    for (uint8_t attempt = 0; attempt < STARTUP_PROBE_ATTEMPTS; ++attempt) {
        if (readPacket(probe)) {
            return true;
        }
        delay(STARTUP_PROBE_DELAY_MS);
    }
    return false;
}

uint8_t PS2Driver::transferByte(uint8_t byteOut) {
    uint8_t byteIn = 0;

    for (uint8_t bit = 0; bit < 8; ++bit) {
        digitalWrite(cmdPin_, (byteOut & (1U << bit)) ? HIGH : LOW);
        digitalWrite(clkPin_, LOW);
        delayMicroseconds(CLK_HALF_PERIOD_US);

        if (digitalRead(datPin_) == HIGH) {
            byteIn |= static_cast<uint8_t>(1U << bit);
        }

        digitalWrite(clkPin_, HIGH);
        delayMicroseconds(CLK_HALF_PERIOD_US);
    }

    digitalWrite(cmdPin_, HIGH);
    delayMicroseconds(INTER_BYTE_DELAY_US);
    return byteIn;
}

void PS2Driver::sendCommand(const uint8_t* tx, uint8_t* rx, uint8_t len) {
    digitalWrite(attPin_, LOW);
    delayMicroseconds(ATT_SETUP_HOLD_US);

    for (uint8_t i = 0; i < len; ++i) {
        const uint8_t inByte = transferByte(tx[i]);
        if (rx != nullptr) {
            rx[i] = inByte;
        }
    }

    digitalWrite(attPin_, HIGH);
    delayMicroseconds(ATT_SETUP_HOLD_US);
}

void PS2Driver::configureAnalogMode() {
    static const uint8_t pollShort[5] = {0x01, 0x42, 0x00, 0x00, 0x00};
    static const uint8_t enterConfig[5] = {0x01, 0x43, 0x00, 0x01, 0x00};
    static const uint8_t setAnalog[9] = {0x01, 0x44, 0x00, 0x01, 0x03, 0x00, 0x00, 0x00, 0x00};
    static const uint8_t exitConfig[9] = {0x01, 0x43, 0x00, 0x00, 0x5A, 0x5A, 0x5A, 0x5A, 0x5A};

    sendCommand(pollShort, nullptr, sizeof(pollShort));
    delay(2);
    sendCommand(enterConfig, nullptr, sizeof(enterConfig));
    delay(2);
    sendCommand(setAnalog, nullptr, sizeof(setAnalog));
    delay(2);
    sendCommand(exitConfig, nullptr, sizeof(exitConfig));
    delay(5);
}

bool PS2Driver::readPacket(uint8_t outPacket9[9]) {
    if (!initialized_ || outPacket9 == nullptr) {
        return false;
    }

    // Prevent tight-loop callers from polling the controller back-to-back.
    if (hasPolled_) {
        const uint32_t elapsedMs = millis() - lastPollMs_;
        if (elapsedMs < MIN_POLL_INTERVAL_MS) {
            delay(MIN_POLL_INTERVAL_MS - elapsedMs);
        }
    }
    lastPollMs_ = millis();
    hasPolled_ = true;

    static const uint8_t pollCmd[9] = {0x01, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    sendCommand(pollCmd, outPacket9, 9);

    // Byte 2 must be 0x5A (controller ready) and Byte 1 must be a recognized controller mode
    if (outPacket9[2] != 0x5A || !isValidModeByte(outPacket9[1])) {
        return false;
    }

    // Re-lock analog mode automatically if the receiver reset to Digital (0x41)
    if (outPacket9[1] == 0x41) {
        configureAnalogMode();
        sendCommand(pollCmd, outPacket9, 9);
        if (outPacket9[2] != 0x5A || !isValidModeByte(outPacket9[1])) {
            return false;
        }
    }

    return true;
}

} // namespace thingbot
#else
namespace thingbot {
bool PS2Driver::begin(int8_t, int8_t, int8_t, int8_t) { return false; }
bool PS2Driver::readPacket(uint8_t[9]) { return false; }
} // namespace thingbot
#endif // ARDUINO
