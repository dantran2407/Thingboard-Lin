#include <Arduino.h>
#include <ThingBotSDK.h>

// Cấu hình mặc định: MPU6050 tại 0x68, SDA=8, SCL=9.
// Nếu đổi dây, sửa ThingBotConfig và truyền vào hardwareMap.begin(config).
HardwareMap hardwareMap;
IMU* imu = nullptr;
uint32_t lastPrintMs = 0;

void setup() {
    Serial.begin(115200);
    delay(500);

    hardwareMap.begin();
    imu = hardwareMap.get<IMU>("imu");
    if (!hardwareMap.isImuConnected() || imu == nullptr) {
        Serial.println("[LOI] Khong tim thay IMU MPU6050 tren I2C!");
        return;
    }

    Serial.println("[IMU] Giu yen mach de hieu chuan...");
    imu->calibrate(200);  // Gọi khi robot đứng yên.
    imu->resetYaw();
    Serial.println("[OK] Da hieu chuan IMU. Gui 'r' de dat lai Yaw.");
}

void loop() {
    hardwareMap.update();  // Cập nhật bộ lọc IMU.

    // Gửi 'r' hoặc 'R' qua Serial Monitor để đặt lại mốc Yaw = 0.
    if (Serial.available() > 0) {
        const char cmd = static_cast<char>(Serial.read());
        if ((cmd == 'r' || cmd == 'R') && hardwareMap.isImuConnected() && imu != nullptr) {
            imu->resetYaw();
            Serial.println("[IMU] Da reset Yaw.");
        }
    }

    if (millis() - lastPrintMs >= 200) {
        lastPrintMs = millis();
        if (hardwareMap.isImuConnected() && imu != nullptr) {
            YawPitchRollAngles angles = imu->getRobotYawPitchRollAngles();
            Serial.printf("Yaw=%.1f Pitch=%.1f Roll=%.1f\n",
                          angles.yaw, angles.pitch, angles.roll);
        }
    }

    delay(10);
}
