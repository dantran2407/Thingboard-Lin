#include <unity.h>
#include "ThingBotSDK.h"

namespace {

class MockPwmOutput : public IPwmOutput {
public:
    uint16_t duties[16] = {};
    float pulsesUs[16] = {};

    bool setDuty(uint8_t channel, uint16_t duty0To4096) override {
        if (channel >= 16) return false;
        duties[channel] = duty0To4096;
        return true;
    }

    bool setPulseUs(uint8_t channel, float microseconds) override {
        if (channel >= 16) return false;
        pulsesUs[channel] = microseconds;
        return true;
    }
};

class MockIMU : public IMU {
public:
    bool initialized = true;
    YawPitchRollAngles angles{15.0f, 2.0f, -1.0f};

    bool update() override { return initialized; }
    void calibrate(uint16_t) override {}
    void resetYaw() override { angles.yaw = 0.0f; }
    YawPitchRollAngles getRobotYawPitchRollAngles() const override { return angles; }
    float getYaw() const override { return angles.yaw; }
    float getPitch() const override { return angles.pitch; }
    float getRoll() const override { return angles.roll; }
    void getAccel(float& ax, float& ay, float& az) const override { ax = 0.0f; ay = 0.0f; az = 1.0f; }
    void getGyro(float& gx, float& gy, float& gz) const override { gx = 0.0f; gy = 0.0f; gz = 0.0f; }
    bool isInitialized() const override { return initialized; }
};

} // namespace

void test_dc_motor_power_direction_and_brake() {
    MockPwmOutput pwm;
    DcMotor motor;
    motor.attach(&pwm, 0, 1, false);

    // Default BRAKE at 0 power
    TEST_ASSERT_EQUAL_UINT16(4096, pwm.duties[0]);
    TEST_ASSERT_EQUAL_UINT16(4096, pwm.duties[1]);

    motor.setPower(0.5);
    TEST_ASSERT_EQUAL_UINT16(2048, pwm.duties[0]);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[1]);

    motor.setPower(-0.25);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[0]);
    TEST_ASSERT_EQUAL_UINT16(1024, pwm.duties[1]);

    // Clamping > 1.0
    motor.setPower(2.5);
    TEST_ASSERT_DOUBLE_WITHIN(1e-6, 1.0, motor.getPower());
    TEST_ASSERT_EQUAL_UINT16(4096, pwm.duties[0]);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[1]);

    // Reverse direction flips active channel
    motor.setDirection(DcMotor::Direction::REVERSE);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[0]);
    TEST_ASSERT_EQUAL_UINT16(4096, pwm.duties[1]);

    // FLOAT zero power behavior
    motor.setZeroPowerBehavior(DcMotor::ZeroPowerBehavior::FLOAT);
    motor.setPower(0.0);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[0]);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[1]);
}

void test_servo_range_scale_and_reverse() {
    MockPwmOutput pwm;
    Servo servo;
    servo.attach(&pwm, 8);

    servo.setPosition(0.0);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 500.0f, pwm.pulsesUs[8]);

    servo.setAngle(90.0);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 1500.0f, pwm.pulsesUs[8]);

    servo.setPosition(1.0);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 2500.0f, pwm.pulsesUs[8]);

    servo.scaleRange(0.2, 0.8);
    servo.setPosition(0.0);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 900.0f, pwm.pulsesUs[8]);

    servo.setDirection(Servo::Direction::REVERSE);
    // Reversed 0.0 -> 1.0 -> scaled 0.8 -> 2100 us
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 2100.0f, pwm.pulsesUs[8]);
}

void test_cr_servo_power() {
    MockPwmOutput pwm;
    CRServo cr;
    cr.attach(&pwm, 9);

    cr.setPower(0.0);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 1500.0f, pwm.pulsesUs[9]);

    cr.setPower(1.0);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 2000.0f, pwm.pulsesUs[9]);

    cr.setPower(-1.0);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 1000.0f, pwm.pulsesUs[9]);

    cr.setDirection(CRServo::Direction::REVERSE);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 2000.0f, pwm.pulsesUs[9]);
}

void test_gamepad_ps2_decoding_deadzone_and_timeout() {
    Gamepad gp;
    gp.setJoystickDeadzone(0.1f);

    // Analog mode 0x73, ACK 0x5A, active-LOW buttons:
    // Press DPAD_UP (byte3 bit4 -> ~0x10 = 0xEF)
    // Press CROSS (byte4 bit6 -> ~0x40) and L1 (byte4 bit2 -> ~0x04) => ~(0x44) = 0xBB
    uint8_t pkt[9] = {0xFF, 0x73, 0x5A, 0xEF, 0xBB, 128, 128, 132, 0};
    gp.updateFromPacket(pkt, true, 100, 500);

    TEST_ASSERT_TRUE(gp.isConnected());
    TEST_ASSERT_TRUE(gp.dpad_up);
    TEST_ASSERT_TRUE(gp.cross);
    TEST_ASSERT_TRUE(gp.l1);
    TEST_ASSERT_FALSE(gp.circle);
    TEST_ASSERT_TRUE(gp.wasJustPressed(GamepadButton::CROSS));
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, gp.right_stick_x);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, gp.left_stick_x); // 132 is inside 0.1 deadzone
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -1.0f, gp.left_stick_y); // 0 -> -1.0 (up)

    // Next frame: release CROSS
    pkt[4] = 0xFB; // keep L1 pressed, release CROSS
    gp.updateFromPacket(pkt, true, 120, 500);
    TEST_ASSERT_FALSE(gp.cross);
    TEST_ASSERT_TRUE(gp.wasJustReleased(GamepadButton::CROSS));
    TEST_ASSERT_FALSE(gp.wasJustPressed(GamepadButton::L1));

    // Timeout after 500ms disconnects and resets state
    gp.updateFromPacket(pkt, false, 700, 500);
    TEST_ASSERT_FALSE(gp.isConnected());
    TEST_ASSERT_FALSE(gp.l1);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, gp.left_stick_y);
}

void test_hardware_map_lookup_and_stop_all() {
    MockPwmOutput pwm;
    MockIMU mockImu;
    ThingBotConfig cfg;
    HardwareMap hw;

    TEST_ASSERT_TRUE(hw.beginWithDrivers(cfg, &pwm, &mockImu));

    DcMotor* m1 = hw.get<DcMotor>("motor1");
    DcMotor* m4 = hw.get<DcMotor>("motor4");
    TEST_ASSERT_NOT_NULL(m1);
    TEST_ASSERT_NOT_NULL(m4);
    TEST_ASSERT_NULL(hw.get<DcMotor>("motor0"));
    TEST_ASSERT_NULL(hw.get<DcMotor>("motor5"));

    TEST_ASSERT_NOT_NULL(hw.get<Servo>("servo0"));
    TEST_ASSERT_NOT_NULL(hw.get<Servo>("servo7"));
    TEST_ASSERT_NULL(hw.get<Servo>("servo8"));

    TEST_ASSERT_NOT_NULL(hw.get<CRServo>("servo3"));
    TEST_ASSERT_EQUAL_PTR(&mockImu, hw.get<IMU>("imu"));
    TEST_ASSERT_NULL(hw.get<IMU>("imu2"));
    TEST_ASSERT_EQUAL_PTR(&hw.gamepad1, hw.get<Gamepad>("gamepad1"));

    m1->setPower(0.75);
    m4->setPower(-0.5);
    hw.stopAllMotors();
    TEST_ASSERT_DOUBLE_WITHIN(1e-6, 0.0, m1->getPower());
    TEST_ASSERT_DOUBLE_WITHIN(1e-6, 0.0, m4->getPower());
}

void test_default_pin_map_channels() {
    MockPwmOutput pwm;
    MockIMU mockImu;
    ThingBotConfig cfg;
    HardwareMap hw;

    TEST_ASSERT_EQUAL_INT8(8, cfg.sdaPin);
    TEST_ASSERT_EQUAL_INT8(9, cfg.sclPin);
    TEST_ASSERT_EQUAL_INT8(6, cfg.ps2ClkPin);
    TEST_ASSERT_EQUAL_INT8(2, cfg.ps2CmdPin);
    TEST_ASSERT_EQUAL_INT8(10, cfg.ps2AttPin);
    TEST_ASSERT_EQUAL_INT8(7, cfg.ps2DatPin);

    TEST_ASSERT_TRUE(hw.beginWithDrivers(cfg, &pwm, &mockImu));

    hw.get<DcMotor>("motor1")->setPower(0.5);  // M1: CH2=2048, CH3=0
    hw.get<DcMotor>("motor2")->setPower(0.25); // M2: CH4=1024, CH5=0
    hw.get<DcMotor>("motor3")->setPower(0.5);  // M3: CH7=2048, CH6=0
    hw.get<DcMotor>("motor4")->setPower(0.25); // M4: CH1=1024, CH0=0

    TEST_ASSERT_EQUAL_UINT16(2048, pwm.duties[2]);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[3]);
    TEST_ASSERT_EQUAL_UINT16(1024, pwm.duties[4]);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[5]);
    TEST_ASSERT_EQUAL_UINT16(2048, pwm.duties[7]);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[6]);
    TEST_ASSERT_EQUAL_UINT16(1024, pwm.duties[1]);
    TEST_ASSERT_EQUAL_UINT16(0, pwm.duties[0]);

    hw.get<Servo>("servo0")->setAngle(90.0); // SERVO_1 -> CH12
    hw.get<Servo>("servo4")->setAngle(0.0);  // SERVO_5 -> CH8
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 1500.0f, pwm.pulsesUs[12]);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 500.0f, pwm.pulsesUs[8]);
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_dc_motor_power_direction_and_brake);
    RUN_TEST(test_servo_range_scale_and_reverse);
    RUN_TEST(test_cr_servo_power);
    RUN_TEST(test_gamepad_ps2_decoding_deadzone_and_timeout);
    RUN_TEST(test_hardware_map_lookup_and_stop_all);
    RUN_TEST(test_default_pin_map_channels);
    return UNITY_END();
}
