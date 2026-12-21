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
