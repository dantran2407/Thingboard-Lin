#pragma once

#include <stdint.h>

namespace thingbot {

/**
 * @brief Pure Arduino-ESP32 bit-banged PS2 controller driver (SPI Mode 3, LSB first).
 *
 * Avoids legacy AVR port registers so it compiles and runs reliably on ESP32-C3 (WT32C3-S5).
 */
class PS2Driver {
public:
    PS2Driver() = default;

    bool begin(int8_t clkPin, int8_t cmdPin, int8_t attPin, int8_t datPin);

    /**
     * @brief Poll the PS2 controller for a 9-byte state packet.
     * Calls are paced to at least 10 ms apart to avoid over-polling the receiver.
     * @param outPacket9 Output buffer of at least 9 bytes.
     * @return true if a valid digital/analog response frame (ACK 0x5A) was received.
     */
    bool readPacket(uint8_t outPacket9[9]);

    bool isInitialized() const { return initialized_; }

private:
    int8_t clkPin_ = -1;
    int8_t cmdPin_ = -1;
    int8_t attPin_ = -1;
    int8_t datPin_ = -1;
    bool initialized_ = false;
    uint32_t lastPollMs_ = 0;
    bool hasPolled_ = false;

    uint8_t transferByte(uint8_t byteOut);
    void sendCommand(const uint8_t* tx, uint8_t* rx, uint8_t len);
    void configureAnalogMode();
};

} // namespace thingbot
