#include <Wire.h>
#include <math.h>

// GY6500 / MPU6500
#define SDA_PIN 21
#define SCL_PIN 22
#define MPU_ADDR 0x68

// MQ2
#define MQ2_PIN 33

// IR SENSOR
#define IR_PIN 18

// HC-12: ESP32 RX2=16, TX2=17
#define HC12_RX 16
#define HC12_TX 17
HardwareSerial HC12(2);

// Thresholds
#define CRASH_THRESHOLD 2.8
#define CRASH_COUNT_LIMIT 2
#define SMOKE_THRESHOLD 800

bool crashDetected = false;
bool smokeDetected = false;
bool previousHelmetWorn = false;
int crashCount = 0;

unsigned long lastStatusSend = 0;

void setup()
{
    Serial.begin(115200);

    Wire.begin(SDA_PIN, SCL_PIN);

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B);
    Wire.write(0x00);
    byte error = Wire.endTransmission();

    if (error == 0)
        Serial.println("GY6500 connected");
    else
        Serial.println("GY6500 not detected - check SDA/SCL");

    pinMode(MQ2_PIN, INPUT);
    pinMode(IR_PIN, INPUT);

    HC12.begin(9600, SERIAL_8N1, HC12_RX, HC12_TX);

    // Read initial IR state
    previousHelmetWorn = (digitalRead(IR_PIN) == LOW);

    Serial.println("SMART HELMET SENDER READY");
}

bool readMPU(float &ax, float &ay, float &az)
{
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);

    if (Wire.endTransmission(false) != 0)
        return false;

    if (Wire.requestFrom((uint8_t)MPU_ADDR,
                         (uint8_t)6,
                         (uint8_t)true) != 6)
        return false;

    int16_t AcX = (int16_t)((Wire.read() << 8) | Wire.read());
    int16_t AcY = (int16_t)((Wire.read() << 8) | Wire.read());
    int16_t AcZ = (int16_t)((Wire.read() << 8) | Wire.read());

    ax = AcX / 16384.0;
    ay = AcY / 16384.0;
    az = AcZ / 16384.0;

    return true;
}

void loop()
{
    // IR: LOW = black detected
    int irValue = digitalRead(IR_PIN);
    bool helmetWorn = (irValue == LOW);

    // Repeat status every 500 ms
    if (millis() - lastStatusSend >= 500)
    {
        HC12.println(helmetWorn ? "WORN" : "NOT_WORN");
        lastStatusSend = millis();
    }

    if (helmetWorn != previousHelmetWorn)
    {
        Serial.println(helmetWorn
                       ? "BLACK DETECTED - LEDs SHOULD STOP"
                       : "BLACK NOT DETECTED - LEDs SHOULD BLINK");

        previousHelmetWorn = helmetWorn;
    }

    Serial.print("IR = ");
    Serial.println(irValue);

    // Crash detection
    float ax, ay, az;

    if (readMPU(ax, ay, az))
    {
        float totalAcceleration =
            sqrt((ax * ax) + (ay * ay) + (az * az));

        Serial.print("Acceleration = ");
        Serial.println(totalAcceleration, 2);

        if (!crashDetected)
        {
            if (totalAcceleration > CRASH_THRESHOLD)
            {
                crashCount++;

                if (crashCount >= CRASH_COUNT_LIMIT)
                {
                    crashDetected = true;
                    HC12.println("CRASH");
                    Serial.println("CRASH DETECTED");
                }
            }
            else
            {
                crashCount = 0;
            }
        }
    }

    // Smoke detection
    int mq2Value = analogRead(MQ2_PIN);

    if (!smokeDetected && mq2Value > SMOKE_THRESHOLD)
    {
        smokeDetected = true;
        HC12.println("SMOKE");
        Serial.println("SMOKE DETECTED");
    }

    // Repeat alerts
    if (crashDetected)
        HC12.println("CRASH");

    if (smokeDetected)
        HC12.println("SMOKE");

    delay(100);
}
