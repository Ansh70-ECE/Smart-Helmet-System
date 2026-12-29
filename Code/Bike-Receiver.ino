#include <Arduino.h>

// HC-12
#define HC12_RX 16
#define HC12_TX 17
HardwareSerial HC12(2);

// Receiver LEDs and outputs
#define RED_LED_PIN 18
#define GREEN_LED_PIN 19
#define CRASH_LED_PIN 32
#define RELAY_PIN 27
#define SMOKE_LED_PIN 25

String receivedCommand = "";

bool helmetWorn = false;
bool crashDetected = false;
bool smokeDetected = false;

unsigned long previousBlinkTime = 0;
const unsigned long blinkInterval = 300;
bool blinkState = false;

void setup()
{
    Serial.begin(115200);

    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(CRASH_LED_PIN, OUTPUT);
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(SMOKE_LED_PIN, OUTPUT);

    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(CRASH_LED_PIN, LOW);
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(SMOKE_LED_PIN, LOW);

    HC12.begin(9600, SERIAL_8N1, HC12_RX, HC12_TX);

    Serial.println("SMART HELMET RECEIVER READY");
    Serial.println("Waiting for sender...");
}

void processCommand(String command)
{
    command.trim();

    if (command.length() == 0)
        return;

    Serial.print("Received: ");
    Serial.println(command);

    if (command == "WORN")
    {
        helmetWorn = true;
        blinkState = false;

        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(GREEN_LED_PIN, LOW);

        Serial.println("BLACK DETECTED - LEDs OFF");
    }
    else if (command == "NOT_WORN")
    {
        helmetWorn = false;

        Serial.println("BLACK NOT DETECTED - BLINKING ENABLED");
    }
    else if (command == "CRASH")
    {
        if (!crashDetected)
        {
            crashDetected = true;

            digitalWrite(CRASH_LED_PIN, HIGH);
            digitalWrite(RELAY_PIN, HIGH);

            Serial.println("CRASH: D32 LED AND D27 RELAY ON");
        }
    }
    else if (command == "SMOKE")
    {
        if (!smokeDetected)
        {
            smokeDetected = true;
            digitalWrite(SMOKE_LED_PIN, HIGH);

            Serial.println("SMOKE: D25 LED ON");
        }
    }
}

void loop()
{
    // Read HC-12 messages
    while (HC12.available())
    {
        char c = HC12.read();

        if (c == '\n' || c == '\r')
        {
            if (receivedCommand.length() > 0)
            {
                processCommand(receivedCommand);
                receivedCommand = "";
            }
        }
        else if (receivedCommand.length() < 40)
        {
            receivedCommand += c;
        }
        else
        {
            receivedCommand = "";
        }
    }

    // Blink both LEDs when black is NOT detected
    if (!helmetWorn)
    {
        if (millis() - previousBlinkTime >= blinkInterval)
        {
            previousBlinkTime = millis();
            blinkState = !blinkState;

            digitalWrite(RED_LED_PIN, blinkState ? HIGH : LOW);
            digitalWrite(GREEN_LED_PIN, blinkState ? HIGH : LOW);
        }
    }
    else
    {
        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(GREEN_LED_PIN, LOW);
    }
}
