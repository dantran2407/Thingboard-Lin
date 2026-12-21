#include <Arduino.h>
#include <ThingBotSDK.h>

// Cấu hình mặc định: SDA=8, SCL=9, PCA9685=0x40 (servo0 ở kênh 12).
// Nếu đổi dây, sửa ThingBotConfig và truyền vào hardwareMap.begin(config).
HardwareMap hardwareMap;
Servo* servo = nullptr;

void setup() {
    Serial.begin(115200);
    delay(500);

    hardwareMap.begin();
    if (!hardwareMap.isPcaConnected()) {
        Serial.println("[LOI] Khong tim thay PCA9685 tren I2C.");
        return;
    }

    servo = hardwareMap.get<Servo>("servo0");
    if (servo == nullptr) {
        Serial.println("[LOI] Khong tim thay servo0.");
        return;
    }

    // Giới hạn hành trình an toàn 10%..90% để bảo vệ cơ khí.
    servo->scaleRange(0.1, 0.9);
    // Tùy chọn: thêm setDirection(Servo::Direction::REVERSE)
    // hoặc setPulseRange(minUs, maxUs) khi cần.
    servo->setPosition(0.5);  // Về vị trí giữa khi khởi động.
    Serial.println("[OK] San sang dieu khien servo0.");
}

void loop() {
    if (!hardwareMap.isPcaConnected() || servo == nullptr) {
        delay(1000);
        return;
    }

    servo->setAngle(0.0);  // 0.0 độ: đầu vùng an toàn.
    Serial.printf("Goc: %.1f do\n", servo->getPosition() * 180.0);
    delay(1500);

    servo->setAngle(90.0);  // 90.0 độ: giữa vùng an toàn.
    Serial.printf("Goc: %.1f do\n", servo->getPosition() * 180.0);
    delay(1500);

    servo->setAngle(180.0);  // 180.0 độ: cuối vùng an toàn.
    Serial.printf("Goc: %.1f do\n", servo->getPosition() * 180.0);
    delay(1500);
}
