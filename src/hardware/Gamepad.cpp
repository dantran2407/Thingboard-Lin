#include "Gamepad.h"
#include <math.h>

namespace thingbot {

void Gamepad::setJoystickDeadzone(float deadzone) {
    if (deadzone < 0.0f) deadzone = 0.0f;
    if (deadzone > 0.9f) deadzone = 0.9f;
    deadzone_ = deadzone;
}

bool Gamepad::wasJustPressed(GamepadButton button) const {
    const uint16_t bit = static_cast<uint16_t>(button);
    return ((currentMask_ & bit) != 0) && ((previousMask_ & bit) == 0);
}

bool Gamepad::wasJustReleased(GamepadButton button) const {
    const uint16_t bit = static_cast<uint16_t>(button);
    return ((currentMask_ & bit) == 0) && ((previousMask_ & bit) != 0);
}

void Gamepad::reset() {
    left_stick_x = 0.0f;
    left_stick_y = 0.0f;
    right_stick_x = 0.0f;
    right_stick_y = 0.0f;
    previousMask_ = currentMask_;
    currentMask_ = 0;
    applyButtonMask(0);
}

void Gamepad::updateFromPacket(const uint8_t packet9[9], bool validPacket, uint32_t nowMs, uint32_t timeoutMs) {
    if (!validPacket) {
        if (connected_ && (nowMs - lastValidMs_) >= timeoutMs) {
            connected_ = false;
            reset();
        }
        return;
    }

    lastValidMs_ = nowMs;
    connected_ = true;

    // PS2 button bytes are active-LOW (0 = pressed, 1 = released)
    const uint16_t rawMask = static_cast<uint16_t>(
        (~packet9[3] & 0xFFU) | ((static_cast<uint16_t>(~packet9[4]) & 0xFFU) << 8)
    );

    previousMask_ = currentMask_;
    currentMask_ = rawMask;
    applyButtonMask(rawMask);

    // Analog stick bytes are valid in Analog (0x73) and DualShock2 (0x79) modes
    if (packet9[1] == 0x73 || packet9[1] == 0x79) {
        right_stick_x = normalizeAxis(packet9[5]);
        right_stick_y = normalizeAxis(packet9[6]);
        left_stick_x  = normalizeAxis(packet9[7]);
        left_stick_y  = normalizeAxis(packet9[8]);
    } else {
        right_stick_x = 0.0f;
        right_stick_y = 0.0f;
        left_stick_x  = 0.0f;
        left_stick_y  = 0.0f;
    }
}

float Gamepad::normalizeAxis(uint8_t rawByte) const {
    // Center is ~128 (0x80). 0 -> -1.0, 255 -> +1.0
    float v = (static_cast<float>(rawByte) - 128.0f) / 127.0f;
    if (v > 1.0f) v = 1.0f;
    if (v < -1.0f) v = -1.0f;

    const float absV = fabsf(v);
    if (absV <= deadzone_) {
        return 0.0f;
    }

    const float scaled = (absV - deadzone_) / (1.0f - deadzone_);
    return (v < 0.0f) ? -scaled : scaled;
}

void Gamepad::applyButtonMask(uint16_t mask) {
    select     = (mask & static_cast<uint16_t>(GamepadButton::SELECT)) != 0;
    l3         = (mask & static_cast<uint16_t>(GamepadButton::L3)) != 0;
    r3         = (mask & static_cast<uint16_t>(GamepadButton::R3)) != 0;
    start      = (mask & static_cast<uint16_t>(GamepadButton::START)) != 0;
    dpad_up    = (mask & static_cast<uint16_t>(GamepadButton::DPAD_UP)) != 0;
    dpad_right = (mask & static_cast<uint16_t>(GamepadButton::DPAD_RIGHT)) != 0;
    dpad_down  = (mask & static_cast<uint16_t>(GamepadButton::DPAD_DOWN)) != 0;
    dpad_left  = (mask & static_cast<uint16_t>(GamepadButton::DPAD_LEFT)) != 0;

    l2         = (mask & static_cast<uint16_t>(GamepadButton::L2)) != 0;
    r2         = (mask & static_cast<uint16_t>(GamepadButton::R2)) != 0;
    l1         = (mask & static_cast<uint16_t>(GamepadButton::L1)) != 0;
    r1         = (mask & static_cast<uint16_t>(GamepadButton::R1)) != 0;
    triangle   = (mask & static_cast<uint16_t>(GamepadButton::TRIANGLE)) != 0;
    circle     = (mask & static_cast<uint16_t>(GamepadButton::CIRCLE)) != 0;
    cross      = (mask & static_cast<uint16_t>(GamepadButton::CROSS)) != 0;
    square     = (mask & static_cast<uint16_t>(GamepadButton::SQUARE)) != 0;
}

} // namespace thingbot
