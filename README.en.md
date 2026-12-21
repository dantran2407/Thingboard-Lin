# ThingBotSDK

![PlatformIO](https://img.shields.io/badge/PlatformIO-Arduino-informational)
![MCU](https://img.shields.io/badge/MCU-ESP32--C3%20%2F%20WT32C3--S5-blue)
![Version](https://img.shields.io/badge/version-1.0.0-success)
![License](https://img.shields.io/badge/license-MIT-green)
[![Interactive Docs](https://img.shields.io/badge/docs-GitHub%20Pages-blue)](https://dantran2407.github.io/Thingboard-Lin/)

[Tiếng Việt](README.md) · **English**

A robotics control library for the **ThingBot board (ThingEdu / WT32C3-S5, ESP32-C3)**, inspired by the **FTC SDK**. It runs directly inside Arduino's `setup()` / `loop()`, has no external runtime dependencies, and includes native host-side unit tests that do not require hardware.

📖 **[Open the live interactive documentation →](https://dantran2407.github.io/Thingboard-Lin/)**

## Highlights

- **`HardwareMap`** — FTC-style, name-based device lookup: `motor1`..`motor4`, `servo0`..`servo7`, `imu`, and `gamepad1`.
- **`DcMotor`** — controls four DC motors through a PCA9685 (two PWM channels per motor), with `setPower(-1.0..1.0)`, `setDirection()`, and `BRAKE` / `FLOAT` zero-power behavior.
- **`Servo` & `CRServo`** — positional RC servos (`setPosition(0..1)`, `setAngle(0..180°)`, `scaleRange()`) and continuous-rotation servos (`setPower(-1.0..1.0)`) share the PCA9685 at 50 Hz.
- **`Gamepad` (PS2)** — pure GPIO ESP32-C3 driver with PlayStation button names, joystick deadzones, edge detection, and automatic motor stop on controller disconnect.
- **`IMU` (`MPU6050IMU`)** — abstract I2C IMU interface plus an MPU6050 driver with gyro calibration, a complementary filter, and `resetYaw()`.
- **Interactive HTML documentation** — architecture explorer, `ThingBotConfig` generator, DcMotor/Servo/PS2/IMU simulators, API reference, and five examples.
- **Native unit tests** — Unity-based logic tests using `MockPwmOutput` and `MockIMU`; CI runs the tests and builds the firmware automatically.

## Default hardware mapping

These values live in [`src/ThingBotConfig.h`](src/ThingBotConfig.h). Change them there or pass a custom configuration to `hardwareMap.begin(config)` without editing library internals.

| Function | SDK name | Default connection |
| --- | --- | --- |
| I2C bus | shared | `SDA = GPIO 8`, `SCL = GPIO 9`, 400 kHz |
| PCA9685 | address `0x40` | 12-bit PWM, 50 Hz by default |
| MPU6050 | `"imu"` | I2C address `0x68` |
| PS2 controller | `"gamepad1"` | `CLK = 6`, `CMD = 2`, `ATT = 10`, `DAT = 7` |
| Motor 1 | `"motor1"` | `IN1 = CH2`, `IN2 = CH3` |
| Motor 2 | `"motor2"` | `IN1 = CH4`, `IN2 = CH5` |
| Motor 3 | `"motor3"` | `IN1 = CH7`, `IN2 = CH6` |
| Motor 4 | `"motor4"` | `IN1 = CH1`, `IN2 = CH0` |
| Servo 0..7 | `"servo0"`..`"servo7"` | PCA9685 channels `{12, 11, 10, 9, 8, 13, 14, 15}` |

> `"servo0"`..`"servo4"` correspond to the board's `SERVO_1`..`SERVO_5` ports; `"servo5"`..`"servo7"` use spare channels `13..15`.

## Project layout

```text
Thingboard-Lin/
├── docs/index.html          # Self-contained interactive HTML docs (works offline)
├── examples/                # Five standalone examples, one per module
│   ├── 01_DcMotor/
│   ├── 02_Servo/
│   ├── 03_CRServo/
│   ├── 04_Gamepad/
│   └── 05_IMU/
├── src/                     # ThingBotSDK library sources
│   ├── ThingBotSDK.h        # Umbrella header for the complete API
│   ├── ThingBotConfig.h     # Pins, I2C addresses and PWM channel mapping
│   ├── HardwareMap.h/.cpp   # Central hardware registry
│   ├── hardware/            # DcMotor, Servo, CRServo, Gamepad, IMU...
│   └── drivers/             # PCA9685Driver, PS2Driver, MPU6050Driver...
├── teamcode/src/main.cpp    # Current firmware entry point
├── test/test_native/        # Native Unity unit tests
├── platformio.ini           # wt32c3 and native environments
├── library.json             # PlatformIO manifest
├── library.properties       # Arduino manifest
└── README.md / README.en.md # Vietnamese / English documentation
```

## Quick start

**Requirements:** [PlatformIO Core](https://platformio.org/install/cli) 6.x (or the PlatformIO IDE extension for VS Code) and Python 3.10+.

```bash
git clone https://github.com/dantran2407/Thingboard-Lin.git
cd Thingboard-Lin

# Build, flash and open the Serial Monitor (115200 baud)
pio run -e wt32c3 -t upload -t monitor
```

To select a serial port manually, append `-p COMx` (Windows) or `-p /dev/ttyUSB0` (Linux) to the `pio run` command.

### Running an example

[`platformio.ini`](platformio.ini) currently points `src_dir` at the main firmware in `teamcode/src`. To run an example, update it:

```ini
[platformio]
; pick one of the values below
src_dir = examples/01_DcMotor
; src_dir = examples/02_Servo
; src_dir = examples/03_CRServo
; src_dir = examples/04_Gamepad
; src_dir = examples/05_IMU
default_envs = wt32c3
```

Then run `pio run -e wt32c3 -t upload -t monitor` again.

### Minimal sketch

```cpp
#include <Arduino.h>
#include <ThingBotSDK.h>

HardwareMap hardwareMap;

void setup() {
    Serial.begin(115200);
    delay(500);                   // Let USB CDC and the PS2 receiver power up
    hardwareMap.begin();          // Uses the default ThingBotConfig
    hardwareMap.gamepad1.setJoystickDeadzone(0.08f);
}

void loop() {
    hardwareMap.update();         // Poll PS2 + update IMU + fail-safe

    auto& gp = hardwareMap.gamepad1;
    if (gp.isConnected()) {
        DcMotor* motor1 = hardwareMap.get<DcMotor>("motor1");
        if (motor1 != nullptr) {
            motor1->setPower(-gp.left_stick_y);   // Y axis: up = -1.0
        }
    }

    delay(10);                    // Do not poll the PS2 receiver back-to-back
}
```

> Important for the PS2 controller: always keep `delay(10)` at the end of `loop()`. Calling `hardwareMap.update()` in a tight loop polls the receiver too quickly, so it cannot respond reliably or enter Analog mode. The driver now paces polls at least 10 ms apart, but applications should still keep the `delay(10)` rhythm. If the receiver was left stuck by an earlier flash, unplug and reconnect its power after flashing the fixed firmware.

## Examples

| Example | Module | Default hardware | What it demonstrates |
| --- | --- | --- | --- |
| [`01_DcMotor`](examples/01_DcMotor/01_DcMotor.ino) | `DcMotor` | `"motor1"` | Forward/reverse drive and `BRAKE` stop |
| [`02_Servo`](examples/02_Servo/02_Servo.ino) | `Servo` | `"servo0"` | Safe travel limits and 0° → 90° → 180° sweep |
| [`03_CRServo`](examples/03_CRServo/03_CRServo.ino) | `CRServo` | `"servo1"` | Forward, center-pulse stop, reverse |
| [`04_Gamepad`](examples/04_Gamepad/04_Gamepad.ino) | `Gamepad` | PS2 | Analog sticks, buttons, `wasJustPressed()` events |
| [`05_IMU`](examples/05_IMU/05_IMU.ino) | `IMU` | `"imu"` | MPU6050 calibration, Yaw/Pitch/Roll output, Serial Yaw reset |

See the [sample TeleOp in the interactive docs](https://dantran2407.github.io/Thingboard-Lin/#examples) for a PS2-controlled combination of DC motors and a servo.

## API and interactive documentation

- **Live interactive documentation:** [dantran2407.github.io/Thingboard-Lin](https://dantran2407.github.io/Thingboard-Lin/). The source lives in [`docs/index.html`](docs/index.html) and is automatically deployed to GitHub Pages from the `main` branch. The HTML is self-contained (CSS/JavaScript inline), so it also opens offline without a CDN or web server.
  - Clickable three-layer architecture.
  - Hardware pinout table and live `ThingBotConfig` generator.
  - Simulators for DcMotor, Servo/CRServo, PS2 Gamepad (9-byte packet), and IMU.
  - API reference, five examples, and copy buttons.
  - Quick search with `Ctrl+K` and light/dark themes.
- **Main API:** [`src/ThingBotSDK.h`](src/ThingBotSDK.h) includes every header and opens the `thingbot` namespace.
- **Extension points:** [`src/drivers/IPwmOutput.h`](src/drivers/IPwmOutput.h) for PWM backends and [`src/hardware/IMU.h`](src/hardware/IMU.h) for custom IMUs.

### Custom pin configuration

```cpp
ThingBotConfig config;
config.sdaPin = 8;
config.sclPin = 9;
config.ps2ClkPin = 6;
config.ps2CmdPin = 2;
config.ps2AttPin = 10;
config.ps2DatPin = 7;
config.pwmFrequencyHz = 50.0f;
config.motors[0].reversed = true;   // Flip motor1 if it is mounted backwards
config.stopMotorsOnPs2Disconnect = true;

hardwareMap.begin(config);
```

## Tests and quality checks

```bash
# Native Unity tests on the PC; no board required
pio test -e native

# Build the ESP32-C3 firmware
pio run -e wt32c3

# Optional: package the Arduino/PlatformIO library locally
pio pkg pack
```

There are six test cases in [`test/test_native/test_sdk.cpp`](test/test_native/test_sdk.cpp): motor power/direction/brake behavior, servo `scaleRange`, CRServo pulses, PS2 decoding + deadzone + timeout, `HardwareMap` lookups, and default pin/channel mapping. [`.github/workflows/ci.yml`](.github/workflows/ci.yml) runs native tests and the `wt32c3` build on pushes and pull requests to `main`.

## Safety notes and limitations

- Call `hardwareMap.update()` at the start of every `loop()` to poll the PS2 controller, run the IMU filter, and enforce fail-safe behavior.
- By default, fail-safe cuts all four motors when the controller transitions from connected to disconnected for more than `ps2TimeoutMs` (500 ms). To stop deliberately, call `hardwareMap.stopAllMotors()`.
- `setPower()` values are clamped to `[-1.0, 1.0]`; `DcMotor`'s `BRAKE`/`FLOAT` setting matters when `setPower(0.0)` is requested.
- `Servo::scaleRange()` only limits logical travel. Check the mechanism and the servo's actual pulse range before applying power.
- MPU6050 `Yaw` is integrated from the gyro and will drift over time. Call `imu->resetYaw()` to establish a new reference and `imu->calibrate()` while the robot is still.
- The library does not generate motor/servo power from GPIO. Use a suitably rated supply for actuators and share ground with the ThingBot board.

## Contributing and license

Contributions are welcome — please read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request. This project is released under the [MIT License](LICENSE).

This document is also available in [Vietnamese](README.md).
