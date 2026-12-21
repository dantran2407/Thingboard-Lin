#include <Arduino.h>
#include <ThingBotSDK.h>

// Cấu hình mặc định: SDA=8, SCL=9, PCA9685=0x40.
// Nếu đổi dây, sửa ThingBotConfig và truyền vào hardwareMap.begin(config).
HardwareMap hardwareMap;
DcMotor* motor1 = nullptr;

void setup() {
    Serial.begin(115200);
    delay(500);

    hardwareMap.begin();
    if (!hardwareMap.isPcaConnected()) {
        Serial.println("[LOI] Khong tim thay PCA9685 tren I2C.");
        return;
    }

    motor1 = hardwareMap.get<DcMotor>("motor1");
    if (motor1 == nullptr) {
        Serial.println("[LOI] Khong tim thay motor1.");
        return;
    }

    // Đổi sang REVERSE nếu motor được gắn ngược chiều.
    motor1->setDirection(DcMotor::Direction::FORWARD);
    // Tùy chọn: đổi sang FLOAT để bánh xe thả trôi khi dừng thay vì hãm.
    motor1->setZeroPowerBehavior(DcMotor::ZeroPowerBehavior::BRAKE);
    motor1->setPower(0.0);  // Bắt đầu ở trạng thái an toàn.
    Serial.println("[OK] San sang dieu khien motor1.");
}

void loop() {
    if (!hardwareMap.isPcaConnected() || motor1 == nullptr) {
        delay(1000);
        return;
    }

    Serial.println("[motor1] Quay thuan (0.5)");
    motor1->setPower(0.5);  // Giá trị trong [-1.0, 1.0].
    delay(2000);

    Serial.println("[motor1] Dung (BRAKE)");
    motor1->setPower(0.0);
    delay(1000);

    Serial.println("[motor1] Quay nghich (-0.5)");
    motor1->setPower(-0.5);
    delay(2000);

    Serial.println("[motor1] Nghi");
    motor1->setPower(0.0);
    delay(2000);
}
