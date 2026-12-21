#include <Arduino.h>
#include <ThingBotSDK.h>

// CRServo quay liên tục theo tốc độ; servo1 là SERVO_2, kênh PCA9685 số 11.
// Nếu đổi dây, sửa ThingBotConfig và truyền vào hardwareMap.begin(config).
HardwareMap hardwareMap;
CRServo* crServo = nullptr;

void setup() {
    Serial.begin(115200);
    delay(500);

    hardwareMap.begin();
    if (!hardwareMap.isPcaConnected()) {
        Serial.println("[LOI] Khong tim thay PCA9685 tren I2C.");
        return;
    }

    crServo = hardwareMap.get<CRServo>("servo1");
    if (crServo == nullptr) {
        Serial.println("[LOI] Khong tim thay CRServo servo1.");
        return;
    }

    // Tùy chọn: đổi chiều bằng setDirection(CRServo::Direction::REVERSE)
    // hoặc chỉnh setPulseRange(minUs, centerUs, maxUs) nếu servo hơi trôi.
    crServo->setPower(0.0);  // Xung trung tâm 1500 us: đứng yên.
    Serial.println("[OK] San sang dieu khien CRServo.");
}

void loop() {
    if (!hardwareMap.isPcaConnected() || crServo == nullptr) {
        delay(1000);
        return;
    }

    Serial.println("[CRServo] Quay thuan (0.6)");
    crServo->setPower(0.6);  // Giá trị trong [-1.0, 1.0].
    delay(2000);

    Serial.println("[CRServo] Dung (0.0)");
    crServo->setPower(0.0);
    delay(1500);

    Serial.println("[CRServo] Quay nghich (-0.6)");
    crServo->setPower(-0.6);
    delay(2000);

    Serial.println("[CRServo] Dung (0.0)");
    crServo->setPower(0.0);
    delay(1500);
}
