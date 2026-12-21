# Kế hoạch viết bộ Example cho ThingBotSDK

Tài liệu này là đặc tả chi tiết để triển khai lại toàn bộ thư mục `examples/` của thư viện **ThingBotSDK** (mạch ThingBot WT32C3-S5 / ESP32-C3, phong cách FTC SDK).

---

## 1. Mục tiêu & Phạm vi

- Xây dựng **5 bài example cơ bản, độc lập**, tương ứng 5 module phần cứng chính trong SDK:
  1. `01_DcMotor` — Điều khiển động cơ DC (`DcMotor`)
  2. `02_Servo` — Điều khiển RC Servo góc (`Servo`)
  3. `03_CRServo` — Điều khiển Servo quay liên tục (`CRServo`)
  4. `04_Gamepad` — Đọc tay cầm PS2 (`Gamepad`)
  5. `05_IMU` — Đọc cảm biến góc nghiêng/hướng MPU6050 (`IMU`)
- **Xóa 2 example cũ**: `examples/MotorTest/` và `examples/BasicPS2Robot/`.
- **Cập nhật `platformio.ini`**: đổi `src_dir = examples/MotorTest` thành `src_dir = examples/01_DcMotor`.

---

## 2. Quy ước viết code chung

- **Đối tượng đọc**: Học sinh / người mới làm quen lập trình robot.
- **Ngắn gọn, dễ hiểu**: Mỗi bài gồm **1 file `.ino` duy nhất**, dài khoảng **35–60 dòng**, tập trung đúng 1 module.
- **Ngôn ngữ**:
  - Comment trong code: **Tiếng Việt có dấu**, giải thích ngắn gọn từng bước.
  - Log `Serial`: **Tiếng Việt không dấu** (tránh lỗi font trên Serial Monitor), tốc độ `115200` baud.
- **Header & Namespace**:
  - Chỉ cần `#include <Arduino.h>` và `#include <ThingBotSDK.h>` (`ThingBotSDK.h` đã bao gồm toàn bộ lớp SDK và `using namespace thingbot;`).
- **Cấu hình phần cứng mặc định**:
  - Gọi `hardwareMap.begin()` không cần truyền tham số để dùng cấu hình mặc định trong `src/ThingBotConfig.h`:
    - I2C: `SDA = 8`, `SCL = 9`, `PCA9685 = 0x40`, `MPU6050 = 0x68`, PWM `50 Hz`
    - PS2: `CLK = 6`, `CMD = 2`, `ATT = 10`, `DAT = 7`
  - Có thể thêm 1 dòng comment nhắc người dùng sửa hoặc truyền `ThingBotConfig` vào `hardwareMap.begin(config)` nếu đổi chân.
- **Chất lượng biên dịch**:
  - Không có cảnh báo biên dịch dưới `-Wall -Wextra` (tránh biến không dùng, ép kiểu sai, thiếu kiểm tra `nullptr`).
  - Luôn kiểm tra con trỏ thiết bị (`!= nullptr`) hoặc trạng thái kết nối trước khi thao tác nếu cần an toàn.

---

## 3. Cấu trúc thư mục mục tiêu

```text
ThingBoard Lin/
├── platformio.ini                 (Sửa src_dir = examples/01_DcMotor)
└── examples/
    ├── 01_DcMotor/
    │   └── 01_DcMotor.ino
    ├── 02_Servo/
    │   └── 02_Servo.ino
    ├── 03_CRServo/
    │   └── 03_CRServo.ino
    ├── 04_Gamepad/
    │   └── 04_Gamepad.ino
    └── 05_IMU/
        └── 05_IMU.ino
```

---

## 4. Đặc tả chi tiết từng Example

### Bài 1: `examples/01_DcMotor/01_DcMotor.ino`
- **Mục tiêu**: Biết cách khởi tạo `HardwareMap`, lấy `DcMotor`, cấu hình chiều quay + chế độ dừng (`BRAKE` / `FLOAT`), và điều khiển tốc độ `setPower()`.
- **Phần cứng mặc định**: `"motor1"` (PCA9685 kênh `IN1=2`, `IN2=3`).
- **API SDK sử dụng**:
  - `HardwareMap hardwareMap;`
  - `hardwareMap.begin()`, `hardwareMap.isPcaConnected()`
  - `DcMotor* motor1 = hardwareMap.get<DcMotor>("motor1");`
  - `motor1->setDirection(DcMotor::Direction::FORWARD);` *(comment nhắc đổi sang `REVERSE` nếu gắn ngược chiều)*
  - `motor1->setZeroPowerBehavior(DcMotor::ZeroPowerBehavior::BRAKE);` *(comment nhắc tùy chọn `FLOAT` để thả trôi)*
  - `motor1->setPower(double power);` *(giá trị trong `[-1.0, 1.0]`)*
- **Kịch bản hoạt động**:
  - `setup()`: Mở `Serial.begin(115200)`, gọi `hardwareMap.begin()`, kiểm tra `isPcaConnected()`, lấy `motor1`, cài `FORWARD` và `BRAKE`, đặt `setPower(0.0)`.
  - `loop()`:
    1. Quay thuận `0.5` trong `2000 ms`, in Serial: `[motor1] Quay thuan (0.5)`
    2. Dừng `0.0` trong `1000 ms`, in Serial: `[motor1] Dung (BRAKE)`
    3. Quay nghịch `-0.5` trong `2000 ms`, in Serial: `[motor1] Quay nghich (-0.5)`
    4. Dừng `0.0` trong `2000 ms`, in Serial: `[motor1] Nghi`

---

### Bài 2: `examples/02_Servo/02_Servo.ino`
- **Mục tiêu**: Biết cách điều khiển RC Servo theo góc (`setAngle`) hoặc vị trí chuẩn hóa (`setPosition`), và dùng `scaleRange` để bảo vệ cơ khí.
- **Phần cứng mặc định**: `"servo0"` (cổng `SERVO_1`, PCA9685 kênh `12`, dải xung mặc định `500..2500 us`).
- **API SDK sử dụng**:
  - `Servo* servo = hardwareMap.get<Servo>("servo0");`
  - `servo->scaleRange(0.1, 0.9);` *(giới hạn hành trình an toàn 10%..90%)*
  - `servo->setPosition(0.5);` *(đưa về vị trí giữa lúc khởi động)*
  - `servo->setAngle(double degrees);` *(nhận `0.0..180.0`, tự quy đổi theo dải đã `scaleRange`)*
  - Comment nhắc thêm `setDirection(Servo::Direction::REVERSE)` và `setPulseRange(minUs, maxUs)` khi cần.
- **Kịch bản hoạt động**:
  - `setup()`: Khởi tạo `hardwareMap.begin()`, kiểm tra `isPcaConnected()`, lấy `"servo0"`, cài `scaleRange(0.1, 0.9)`, đặt `setPosition(0.5)`.
  - `loop()`: Lần lượt quay đến góc `0.0°` -> `90.0°` -> `180.0°` (tương ứng min/mid/max trong vùng an toàn đã scale), mỗi mốc giữ `1500 ms` và in góc hiện tại ra Serial.

---

### Bài 3: `examples/03_CRServo/03_CRServo.ino`
- **Mục tiêu**: Hiểu sự khác nhau giữa `CRServo` (quay liên tục 360° theo tốc độ) và `Servo` góc, biết cách cho quay thuận, dừng ở điểm trung tâm và quay ngược.
- **Phần cứng mặc định**: `"servo1"` (cổng `SERVO_2`, PCA9685 kênh `11`, dải xung mặc định `1000..1500..2000 us`).
- **API SDK sử dụng**:
  - `CRServo* crServo = hardwareMap.get<CRServo>("servo1");`
  - `crServo->setPower(double power);` *(`[-1.0, 1.0]`, `0.0` là xung trung tâm `1500 us` để đứng yên)*
  - Comment nhắc có thể chỉnh `setDirection(CRServo::Direction::REVERSE)` hoặc `setPulseRange(minUs, centerUs, maxUs)` nếu servo vẫn hơi trôi khi đặt `0.0`.
- **Kịch bản hoạt động**:
  - `setup()`: Khởi tạo `hardwareMap.begin()`, kiểm tra `isPcaConnected()`, lấy `"servo1"`, đặt `setPower(0.0)`.
  - `loop()`:
    1. Quay thuận `0.6` trong `2000 ms`, in Serial: `[CRServo] Quay thuan (0.6)`
    2. Dừng `0.0` trong `1500 ms`, in Serial: `[CRServo] Dung (0.0)`
    3. Quay ngược `-0.6` trong `2000 ms`, in Serial: `[CRServo] Quay nghich (-0.6)`
    4. Dừng `0.0` trong `1500 ms`, in Serial: `[CRServo] Dung (0.0)`

---

### Bài 4: `examples/04_Gamepad/04_Gamepad.ino`
- **Mục tiêu**: Đọc dữ liệu tay cầm PS2 qua `hardwareMap.gamepad1`, phân biệt giữ nút liên tục và bắt sự kiện nhấn 1 lần (`wasJustPressed`), làm quen quy ước trục joystick (`lên = -1.0`, `xuống = +1.0`).
- **Phần cứng mặc định**: Chân PS2 mặc định trong `ThingBotConfig` (`CLK=6, CMD=2, ATT=10, DAT=7`).
- **API SDK sử dụng**:
  - `hardwareMap.update();` *(bắt buộc gọi đầu mỗi vòng `loop()`)*
  - `auto& gp = hardwareMap.gamepad1;`
  - `gp.setJoystickDeadzone(0.08f);`
  - `gp.isConnected()`
  - Trục analog: `gp.left_stick_x`, `gp.left_stick_y`, `gp.right_stick_x`, `gp.right_stick_y`
  - Nút giữ: `gp.cross`, `gp.circle`, `gp.square`, `gp.triangle`, `gp.l1`, `gp.r1`, `gp.dpad_up`, ...
  - Bắt sườn nhấn: `gp.wasJustPressed(GamepadButton::CROSS)`, `gp.wasJustPressed(GamepadButton::START)`
- **Kịch bản hoạt động**:
  - `setup()`: Mở Serial, gọi `hardwareMap.begin()`, đặt `hardwareMap.gamepad1.setJoystickDeadzone(0.08f)`.
  - `loop()`:
    - Gọi `hardwareMap.update();`
    - Nếu `gp.isConnected()`:
      - Kiểm tra `wasJustPressed(GamepadButton::CROSS)` và `wasJustPressed(GamepadButton::START)` để in sự kiện nhấn ngay lập tức.
      - Dùng bộ đếm `millis()` mỗi `200 ms` in trạng thái 2 cần analog (`LX/LY/RX/RY`) và trạng thái nút nhấn (`X`, `O`, `[]`, `/\`).
    - Nếu chưa kết nối: mỗi `1000 ms` in thông báo chờ kết nối tay cầm PS2.
    - Cuối `loop()` gọi `delay(10);`.

---

### Bài 5: `examples/05_IMU/05_IMU.ino`
- **Mục tiêu**: Khởi tạo và hiệu chuẩn cảm biến MPU6050, đọc 3 góc `Yaw / Pitch / Roll`, và đặt lại mốc hướng `Yaw = 0` bằng `resetYaw()`.
- **Phần cứng mặc định**: `"imu"` (MPU6050 trên I2C địa chỉ `0x68`, chân `SDA=8`, `SCL=9`).
- **API SDK sử dụng**:
  - `IMU* imu = hardwareMap.get<IMU>("imu");`
  - `hardwareMap.isImuConnected()`
  - `imu->calibrate(200);` *(gọi trong `setup()` khi robot đứng yên)*
  - `imu->resetYaw();`
  - `hardwareMap.update();` *(cập nhật bộ lọc IMU trong `loop()`)*
  - `YawPitchRollAngles angles = imu->getRobotYawPitchRollAngles();` (`angles.yaw`, `angles.pitch`, `angles.roll`)
- **Kịch bản hoạt động**:
  - `setup()`: Mở Serial, gọi `hardwareMap.begin()`. Nếu `isImuConnected()` đúng thì in thông báo giữ yên mạch, gọi `imu->calibrate(200)` và `imu->resetYaw()`. Nếu không tìm thấy IMU thì báo lỗi rõ ràng.
  - `loop()`:
    - Gọi `hardwareMap.update();`
    - Nếu người dùng gửi `'r'` hoặc `'R'` qua Serial Monitor thì gọi `imu->resetYaw()` và in thông báo đã reset Yaw.
    - Mỗi `200 ms` (dùng `millis()`): nếu IMU đang kết nối, in `Yaw`, `Pitch`, `Roll` trên 1 dòng.
    - Cuối `loop()` gọi `delay(10);`.

---

## 5. Cập nhật `platformio.ini` & Tiêu chuẩn nghiệm thu

1. Sửa dòng `src_dir` trong `platformio.ini`:
   ```ini
   [platformio]
   src_dir = examples/01_DcMotor
   default_envs = wt32c3
   ```
2. Sau khi viết xong toàn bộ 5 file:
   - Chạy `pio test -e native` -> tất cả unit test phải **PASS**.
   - Biên dịch kiểm tra với môi trường `wt32c3` (`pio run -e wt32c3`) cho từng bài `01_DcMotor` .. `05_IMU` -> phải **SUCCESS** và không có warning mới.
