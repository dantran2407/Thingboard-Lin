# ThingBotSDK

![PlatformIO](https://img.shields.io/badge/PlatformIO-Arduino-informational)
![MCU](https://img.shields.io/badge/MCU-ESP32--C3%20%2F%20WT32C3--S5-blue)
![Version](https://img.shields.io/badge/version-1.0.0-success)
![License](https://img.shields.io/badge/license-MIT-green)
[![Interactive Docs](https://img.shields.io/badge/docs-GitHub%20Pages-blue)](https://dantran2407.github.io/Thingboard-Lin/)

**Tiếng Việt** · [English](README.en.md)

Thư viện điều khiển robot cho bo mạch **ThingBot (ThingEdu / WT32C3-S5, ESP32-C3)**, lấy cảm hứng từ **FTC SDK**. Thư viện chạy trực tiếp trong `setup()` / `loop()` của Arduino, không yêu cầu thư viện bên ngoài ở thời gian chạy và hỗ trợ chạy unit test ngay trên máy tính mà không cần phần cứng.

📖 **[Mở tài liệu tương tác trực tuyến →](https://dantran2407.github.io/Thingboard-Lin/)**

## Tính năng chính

- **`HardwareMap`** — truy xuất thiết bị theo tên cố định, giống phong cách FTC: `motor1`..`motor4`, `servo0`..`servo7`, `imu`, `gamepad1`.
- **`DcMotor`** — điều khiển 4 động cơ DC qua PCA9685 (2 kênh PWM mỗi motor), `setPower(-1.0..1.0)`, `setDirection()`, `BRAKE` / `FLOAT`.
- **`Servo` & `CRServo`** — RC Servo góc (`setPosition(0..1)`, `setAngle(0..180°)`, `scaleRange()`) và Servo quay liên tục (`setPower(-1.0..1.0)`) trên cùng PCA9685 ở 50 Hz.
- **`Gamepad` (PS2)** — driver thuần GPIO ESP32-C3, ánh xạ đầy đủ nút PlayStation, deadzone cho cầu analog và tự động ngắt toàn bộ motor khi tay cầm mất kết nối.
- **`IMU` (`MPU6050IMU`)** — giao diện IMU trừu tượng qua I2C, kèm driver MPU6050 có hiệu chuẩn gyro, bộ lọc bù và `resetYaw()`.
- **Tài liệu HTML tương tác** — sơ đồ kiến trúc, sinh `ThingBotConfig`, mô phỏng DcMotor/Servo/PS2/IMU, API reference và 5 ví dụ.
- **Unit test native** — kiểm thử logic bằng framework Unity với `MockPwmOutput` và `MockIMU`; CI tự động chạy test và build firmware.

## Phần cứng mặc định

Các giá trị dưới đây được định nghĩa trong [`src/ThingBotConfig.h`](src/ThingBotConfig.h) và có thể thay đổi mà không cần sửa mã nguồn thư viện.

| Chức năng | Tên trong SDK | Kết nối mặc định |
| --- | --- | --- |
| I2C bus | dùng chung | `SDA = GPIO 8`, `SCL = GPIO 9`, 400 kHz |
| PCA9685 | địa chỉ `0x40` | PWM 12-bit, mặc định 50 Hz |
| MPU6050 | `"imu"` | địa chỉ I2C `0x68` |
| PS2 | `"gamepad1"` | `CLK = 6`, `CMD = 2`, `ATT = 10`, `DAT = 7` |
| Motor 1 | `"motor1"` | `IN1 = CH2`, `IN2 = CH3` |
| Motor 2 | `"motor2"` | `IN1 = CH4`, `IN2 = CH5` |
| Motor 3 | `"motor3"` | `IN1 = CH7`, `IN2 = CH6` |
| Motor 4 | `"motor4"` | `IN1 = CH1`, `IN2 = CH0` |
| Servo 0..7 | `"servo0"`..`"servo7"` | kênh PCA9685 `{12, 11, 10, 9, 8, 13, 14, 15}` |

> `"servo0"`..`"servo4"` tương ứng các cổng `SERVO_1`..`SERVO_5` trên mạch; `"servo5"`..`"servo7"` dùng các kênh dự phòng `13..15`.

## Cấu trúc dự án

```text
Thingboard-Lin/
├── docs/index.html          # Tài liệu HTML tương tác (một tệp, chạy offline)
├── examples/                # 5 ví dụ độc lập cho từng module
│   ├── 01_DcMotor/
│   ├── 02_Servo/
│   ├── 03_CRServo/
│   ├── 04_Gamepad/
│   └── 05_IMU/
├── src/                     # Mã nguồn thư viện ThingBotSDK
│   ├── ThingBotSDK.h        # Header gộp toàn bộ API
│   ├── ThingBotConfig.h     # Cấu hình chân, địa chỉ I2C và kênh PWM
│   ├── HardwareMap.h/.cpp   # Kho thiết bị trung tâm
│   ├── hardware/            # DcMotor, Servo, CRServo, Gamepad, IMU...
│   └── drivers/             # PCA9685Driver, PS2Driver, MPU6050Driver...
├── teamcode/src/main.cpp    # Điểm vào firmware hiện tại
├── test/test_native/        # Unit test Unity chạy trên host
├── platformio.ini           # Môi trường wt32c3 và native
├── library.json             # Manifest PlatformIO
├── library.properties       # Manifest Arduino
└── README.md / README.en.md # Tài liệu tiếng Việt / tiếng Anh
```

## Cài đặt và chạy nhanh

**Yêu cầu:** [PlatformIO Core](https://platformio.org/install/cli) 6.x hoặc tiện ích PlatformIO IDE cho VS Code; Python 3.10+.

```bash
git clone https://github.com/dantran2407/Thingboard-Lin.git
cd Thingboard-Lin

# Biên dịch, nạp firmware và mở Serial Monitor (115200 baud)
pio run -e wt32c3 -t upload -t monitor
```

Nếu cần chọn cổng nối tiếp thủ công, thêm `-p COMx` (Windows) hoặc `-p /dev/ttyUSB0` (Linux) vào lệnh `pio run`.

### Chạy một ví dụ

[`platformio.ini`](platformio.ini) đang trỏ tới firmware chính trong `teamcode/src`. Muốn chạy ví dụ, sửa `src_dir`:

```ini
[platformio]
; chọn một trong các giá trị dưới đây
src_dir = examples/01_DcMotor
; src_dir = examples/02_Servo
; src_dir = examples/03_CRServo
; src_dir = examples/04_Gamepad
; src_dir = examples/05_IMU
default_envs = wt32c3
```

Sau đó chạy lại `pio run -e wt32c3 -t upload -t monitor`.

### Khung chương trình tối thiểu

```cpp
#include <Arduino.h>
#include <ThingBotSDK.h>

HardwareMap hardwareMap;

void setup() {
    Serial.begin(115200);
    delay(500);                   // Chờ USB CDC và receiver PS2 ổn định nguồn
    hardwareMap.begin();          // Dùng ThingBotConfig mặc định
    hardwareMap.gamepad1.setJoystickDeadzone(0.08f);
}

void loop() {
    hardwareMap.update();         // Đọc PS2 + cập nhật IMU + fail-safe

    auto& gp = hardwareMap.gamepad1;
    if (gp.isConnected()) {
        DcMotor* motor1 = hardwareMap.get<DcMotor>("motor1");
        if (motor1 != nullptr) {
            motor1->setPower(-gp.left_stick_y);   // Trục Y hướng lên = -1.0
        }
    }

    delay(10);                    // Không đọc tay cầm PS2 quá dày
}
```

> Quan trọng với tay cầm PS2: luôn có `delay(10)` ở cuối `loop()`. Gọi `hardwareMap.update()` trong vòng lặp không nghỉ sẽ đọc receiver quá nhanh, khiến nó không kịp trả lời hoặc không vào được Analog mode. Driver đã tự giới hạn mỗi lần đọc cách nhau tối thiểu 10 ms, nhưng vẫn nên giữ nhịp `delay(10)` trong ứng dụng. Nếu receiver đang kẹt sau lần nạp trước, hãy ngắt nguồn tay cầm và cắm lại sau khi nạp firmware.

## Ví dụ

| Ví dụ | Module | Phần cứng mặc định | Chức năng |
| --- | --- | --- | --- |
| [`01_DcMotor`](examples/01_DcMotor/01_DcMotor.ino) | `DcMotor` | `"motor1"` | Quay thuận/nghịch, dừng bằng `BRAKE` |
| [`02_Servo`](examples/02_Servo/02_Servo.ino) | `Servo` | `"servo0"` | Giới hạn hành trình an toàn, quay 0° → 90° → 180° |
| [`03_CRServo`](examples/03_CRServo/03_CRServo.ino) | `CRServo` | `"servo1"` | Quay thuận, dừng ở xung trung tâm, quay nghịch |
| [`04_Gamepad`](examples/04_Gamepad/04_Gamepad.ino) | `Gamepad` | PS2 | Đọc analog, nút bấm và sự kiện `wasJustPressed()` |
| [`05_IMU`](examples/05_IMU/05_IMU.ino) | `IMU` | `"imu"` | Hiệu chuẩn MPU6050, đọc Yaw/Pitch/Roll, reset Yaw qua Serial |

Xem thêm [TeleOp mẫu trong tài liệu tương tác](https://dantran2407.github.io/Thingboard-Lin/#examples) để kết hợp tay cầm PS2 với động cơ DC và servo.

## Tài liệu API và tài liệu tương tác

- **Tài liệu tương tác trực tuyến:** [dantran2407.github.io/Thingboard-Lin](https://dantran2407.github.io/Thingboard-Lin/). Nguồn được lưu tại [`docs/index.html`](docs/index.html) và tự động triển khai lên GitHub Pages từ nhánh `main`; tệp HTML tự chứa CSS/JavaScript nên cũng có thể mở trực tiếp offline, không cần CDN hay máy chủ.
  - Kiến trúc 3 tầng có thể nhấp chọn từng thành phần.
  - Bảng chân phần cứng và công cụ sinh mã `ThingBotConfig`.
  - Mô phỏng DcMotor, Servo/CRServo, Gamepad PS2 (9-byte packet) và IMU.
  - Tra cứu API, xem 5 ví dụ kèm nút sao chép mã.
  - Tìm kiếm nhanh bằng `Ctrl+K`, chuyển giao diện sáng/tối.
- **API chính:** [`src/ThingBotSDK.h`](src/ThingBotSDK.h) gộp toàn bộ header và mở namespace `thingbot`.
- **Giao diện PWM thay thế được:** [`src/drivers/IPwmOutput.h`](src/drivers/IPwmOutput.h); IMU tùy biến kế thừa [`src/hardware/IMU.h`](src/hardware/IMU.h).

### Tùy chỉnh cấu hình chân

```cpp
ThingBotConfig config;
config.sdaPin = 8;
config.sclPin = 9;
config.ps2ClkPin = 6;
config.ps2CmdPin = 2;
config.ps2AttPin = 10;
config.ps2DatPin = 7;
config.pwmFrequencyHz = 50.0f;
config.motors[0].reversed = true;   // Đảo chiều motor1 nếu gắn ngược
config.stopMotorsOnPs2Disconnect = true;

hardwareMap.begin(config);
```

## Kiểm thử và kiểm tra chất lượng

```bash
# Unit test Unity chạy trên PC (native), không cần cắm mạch
pio test -e native

# Build firmware ESP32-C3
pio run -e wt32c3

# Build Arduino/PlatformIO library cục bộ (tùy chọn)
pio pkg pack
```

Bộ test hiện có 6 test case trong [`test/test_native/test_sdk.cpp`](test/test_native/test_sdk.cpp): chiều/power/brake của động cơ, `scaleRange` của servo, xung CRServo, giải mã PS2 + deadzone + timeout, tra cứu `HardwareMap` và ánh xạ chân/kênh mặc định. Workflow GitHub Actions tại [`.github/workflows/ci.yml`](.github/workflows/ci.yml) chạy cả test native và build `wt32c3` khi push/PR vào `main`.

## Lưu ý an toàn và giới hạn

- Luôn gọi `hardwareMap.update()` ở đầu mỗi vòng `loop()` để cập nhật PS2, bộ lọc IMU và fail-safe.
- Fail-safe mặc định dừng cả 4 động cơ khi tay cầm chuyển từ đã kết nối sang mất kết nối quá `ps2TimeoutMs` (500 ms). Nếu muốn chủ động dừng, gọi `hardwareMap.stopAllMotors()`.
- Các giá trị `setPower()` được clamp vào `[-1.0, 1.0]`; cơ chế `BRAKE`/`FLOAT` của `DcMotor` chỉ có tác dụng khi `setPower(0.0)`.
- `Servo::scaleRange()` chỉ giới hạn hành trình logic; hãy kiểm tra cơ khí và dải xung thực tế của servo trước khi cấp nguồn.
- `Yaw` của MPU6050 được tích phân từ gyro nên sẽ trôi dần theo thời gian; gọi `imu->resetYaw()` khi cần đặt lại mốc và gọi `imu->calibrate()` khi robot đứng yên.
- Thư viện không xuất xung PWM trực tiếp từ GPIO; cần cấp nguồn động cơ/servo đúng mức và nối chung mass với mạch ThingBot.

## Đóng góp và giấy phép

Mọi đóng góp đều được hoan nghênh — xem [CONTRIBUTING.md](CONTRIBUTING.md) trước khi mở pull request. Dự án phát hành theo giấy phép [MIT](LICENSE).

Tài liệu này cũng có bản [tiếng Anh](README.en.md).
