#include <Arduino.h>
#include <ThingBotSDK.h>

// Cấu hình PS2 mặc định: CLK=6, CMD=2, ATT=10, DAT=7.
// Nếu đổi dây, sửa ThingBotConfig và truyền vào hardwareMap.begin(config).
HardwareMap hardwareMap;
uint32_t lastPrintMs = 0;
uint32_t lastWaitMs = 0;

void setup() {
    Serial.begin(115200);
    delay(500);

    hardwareMap.begin();
    hardwareMap.gamepad1.setJoystickDeadzone(0.08f);
    Serial.println("[OK] Dang cho tay cam PS2...");
}

void loop() {
    hardwareMap.update();  // Bắt buộc gọi đầu mỗi vòng loop.
    auto& gp = hardwareMap.gamepad1;

    if (gp.isConnected()) {
        // Bắt sườn nhấn: chỉ in một lần ngay khi nút vừa được nhấn.
        if (gp.wasJustPressed(GamepadButton::CROSS)) {
            Serial.println("[EVENT] Nhan nut X (CROSS)");
        }
        if (gp.wasJustPressed(GamepadButton::START)) {
            Serial.println("[EVENT] Nhan nut START");
        }

        if (millis() - lastPrintMs >= 200) {
            lastPrintMs = millis();
            // Trục Y: lên = -1.0, xuống = +1.0.
            Serial.printf("LX=%.2f LY=%.2f RX=%.2f RY=%.2f | X=%d O=%d []=%d /\\=%d\n",
                          gp.left_stick_x, gp.left_stick_y,
                          gp.right_stick_x, gp.right_stick_y,
                          gp.cross, gp.circle, gp.square, gp.triangle);
        }
    } else if (millis() - lastWaitMs >= 1000) {
        lastWaitMs = millis();
        Serial.println("[PS2] Dang cho ket noi tay cam...");
    }

    delay(10);
}
