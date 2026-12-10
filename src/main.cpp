#include <Adafruit_NeoPixel.h>

constexpr int analogPin = 32;
constexpr int atomLedPin = 27;
constexpr int failureThreshold_low = 999; //センサ電極間ショート時など異常に低い出力と判定する基準値
constexpr int failureThreshold_high =4094;//断線、センサ脱落時など異常に高い出力と判定する基準値
constexpr int blueThreshold = 2345;//電極間が十分湿って導通が良好なときの出力がおよそこの値以下。この時点灯色は青。
constexpr int redThreshold = 3900; //電極間が乾燥して導通が悪いときの出力がおよそこの値以上。この時点灯色は赤。
constexpr uint32_t blinkIntervalMs = 250;
constexpr uint8_t ledBrightness = 64;

Adafruit_NeoPixel statusLed(1, atomLedPin, NEO_GRB + NEO_KHZ800);


void setLedColor(uint8_t red, uint8_t green, uint8_t blue)
{
    statusLed.setPixelColor(0, statusLed.Color(red, green, blue));
    statusLed.show();
}

// Function to set the LED color based on the analog value, mapping it to a hue between blue and red.
void setHueColor(int value)
{
    // Clamp the value to the range of blueThreshold to redThreshold.
    const int clampedValue = constrain(value, blueThreshold, redThreshold);
    // Map the clamped value to a hue between 0 (red) and 43690 (blue) using the map function.
    const uint16_t hue = static_cast<uint16_t>(
        map(clampedValue, redThreshold, blueThreshold, 0, 43690));
    // Set the color of the NeoPixel using the calculated hue value.
    statusLed.setPixelColor(0, statusLed.ColorHSV(hue));
    statusLed.show();

    Serial.print("Hue: ");
    Serial.println(hue);
}


void setup()
{
    pinMode(analogPin, INPUT);

    // デバッグ・状態表示用シリアルモニタ
    Serial.begin(9600);

    statusLed.begin();
    statusLed.setBrightness(ledBrightness);
    statusLed.clear();
    statusLed.show();
}


void loop()
{
    static bool isFailure = false;
    static bool blinkOn = true;
    static uint32_t lastBlinkMs = 0;

    const int analogValue = analogRead(analogPin);
    const uint32_t now = millis();

    if (analogValue < failureThreshold_low || analogValue > failureThreshold_high)
    {
        if (!isFailure)
        {
            isFailure = true;
            blinkOn = true;
            lastBlinkMs = now;
            setLedColor(255, 255, 255);
        }
        else if (now - lastBlinkMs >= blinkIntervalMs)
        {
            lastBlinkMs = now;
            blinkOn = !blinkOn;
            const uint8_t brightness = blinkOn ? 255 : 0;
            setLedColor(brightness, brightness, brightness);
        }
    }
    else
    {
        isFailure = false;
        setHueColor(analogValue);
    }

    Serial.print("  Analog Value: ");
    Serial.println(analogValue);

    delay(500);
}
