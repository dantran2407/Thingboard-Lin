#pragma once

#include <stdint.h>

namespace thingbot {

/**
 * @brief Button identifiers for edge-detection helpers on PlayStation-style Gamepad.
 */
enum class GamepadButton : uint16_t {
    SELECT     = 0x0001,
    L3         = 0x0002,
    R3         = 0x0004,
    START      = 0x0008,
    DPAD_UP    = 0x0010,
    DPAD_RIGHT = 0x0020,
    DPAD_DOWN  = 0x0040,
    DPAD_LEFT  = 0x0080,
    L2         = 0x0100,
    R2         = 0x0200,
    L1         = 0x0400,
    R1         = 0x0800,
    TRIANGLE   = 0x1000,
    CIRCLE     = 0x2000,
    CROSS      = 0x4000,
    SQUARE     = 0x8000
};

/**
 * @brief FTC-style Gamepad mapped from a PS2 controller using PlayStation button names.
 */
class Gamepad {
public:
    // Normalized analog sticks in [-1.0, 1.0]. Up on Y axis is -1.0, Down is +1.0 (FTC convention).
    float left_stick_x = 0.0f;
    float left_stick_y = 0.0f;
    float right_stick_x = 0.0f;
    float right_stick_y = 0.0f;

    // PlayStation face buttons
    bool cross = false;
    bool circle = false;
    bool square = false;
    bool triangle = false;

    // D-Pad
    bool dpad_up = false;
    bool dpad_down = false;
    bool dpad_left = false;
    bool dpad_right = false;

    // Shoulder & stick click buttons
    bool l1 = false;
    bool r1 = false;
    bool l2 = false;
    bool r2 = false;
    bool l3 = false;
    bool r3 = false;

    // Center buttons
    bool start = false;
    bool select = false;

    void setJoystickDeadzone(float deadzone);
    float getJoystickDeadzone() const { return deadzone_; }

    bool isConnected() const { return connected_; }

    bool wasJustPressed(GamepadButton button) const;
    bool wasJustReleased(GamepadButton button) const;

    /**
     * @brief Decode a 9-byte PS2 poll packet and update all button/stick fields.
     */
    void updateFromPacket(const uint8_t packet9[9], bool validPacket, uint32_t nowMs, uint32_t timeoutMs = 500);

    /**
     * @brief Reset all buttons and sticks to neutral/unpressed state.
     */
    void reset();

private:
    float deadzone_ = 0.05f;
    bool connected_ = false;
    uint32_t lastValidMs_ = 0;
    uint16_t currentMask_ = 0;
    uint16_t previousMask_ = 0;

    float normalizeAxis(uint8_t rawByte) const;
    void applyButtonMask(uint16_t mask);
};

} // namespace thingbot
