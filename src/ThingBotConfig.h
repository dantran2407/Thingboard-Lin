#pragma once

#include <stdint.h>

namespace thingbot {

/**
 * @brief Pin mapping for one DC motor driven by two PCA9685 PWM channels
 * (IN1/IN2).
 */
struct MotorChannelConfig {
  uint8_t in1Channel;
  uint8_t in2Channel;
  bool reversed;
};

/**
 * @brief Complete hardware pinout and address configuration for ThingBot
 * (WT32C3-S5).
 *
 * All GPIO pins, I2C addresses, and PCA9685 channel mappings are centralized
 * here so users can adapt the library to their exact ThingBot board revision
 * without modifying any library internals.
 */
struct ThingBotConfig {
  // I2C Bus (shared by PCA9685 and IMU, ESP32-C3 default Wire pins)
  int8_t sdaPin = 8;
  int8_t sclPin = 9;
  uint32_t i2cClockHz = 400000;

  // I2C device addresses & PCA9685 shared PWM frequency
  uint8_t pca9685Address = 0x40;
  uint8_t imuAddress = 0x68;
  float pwmFrequencyHz = 50.0f; // 50 Hz required by RC servos (20 ms period)

  // PS2 Controller GPIO pins (bit-banged SPI Mode 3)
  int8_t ps2ClkPin = 6;  // PS2_CLK
  int8_t ps2CmdPin = 2;  // PS2_CMD (DOUT)
  int8_t ps2AttPin = 10; // PS2_SEL (CS / Attention, active LOW)
  int8_t ps2DatPin = 7;  // PS2_DAT (DIN)

  // 4 DC Motors (each uses 2 PCA9685 PWM channels: IN1, IN2)
  MotorChannelConfig motors[4] = {
      {2, 3, false}, // motor1 (M1: CH1=2, CH2=3)
      {4, 5, false}, // motor2 (M2: CH1=4, CH2=5)
      {7, 6, false}, // motor3 (M3: CH1=7, CH2=6)
      {1, 0, false}  // motor4 (M4: CH1=1, CH2=0)
  };

  // 8 RC/CR Servo channels on PCA9685 (servo0 .. servo7)
  // Port order matches SERVO_1..SERVO_5 (12..8), followed by spare
  // channels 13..15
  uint8_t servoChannels[8] = {12, 11, 10, 9, 8, 13, 14, 15};

  // Safety fail-safe
  bool stopMotorsOnPs2Disconnect = true;
  uint32_t ps2TimeoutMs = 500;
};

} // namespace thingbot
