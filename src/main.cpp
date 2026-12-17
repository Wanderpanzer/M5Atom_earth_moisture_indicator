#include <Adafruit_NeoPixel.h>

constexpr int ANALOG_PIN = 32;
constexpr int LED_PIN = 27;
constexpr int FAILURE_THRES_LOW = 999; //センサ電極間ショート時など異常に低い出力と判定する基準値
constexpr int FAILURE_THRES_HIGH =4094;//センサ脱落時など異常に高い出力と判定する基準値
constexpr int BLUE_THRESHOLD = 2345;//電極間が充分湿って導通が良好なときの出力がおよそこの値以下。この時点灯色を青にする。
constexpr int RED_THRESHOLD = 3800; //電極間が乾燥して導通が悪いときの出力がおよそこの値以上。この時点灯色を赤にする。
constexpr uint32_t BLINK_INTERVAL_ms = 250;
constexpr uint8_t  BRIGHTNESS = 64;

Adafruit_NeoPixel statusLed(1, LED_PIN, NEO_GRB + NEO_KHZ800);


void setLedColor(uint8_t red, uint8_t green, uint8_t blue)
{
    statusLed.setPixelColor(0, statusLed.Color(red, green, blue));
    statusLed.show();
}

// Function to set the LED color based on the analog value, mapping it to a hue between blue and red.
void setHue_fromAnalogVal(int value)
{
    // Clamp the value to the range of BLUE_THRESHOLD to RED_THRESHOLD.
    const int clampedValue = constrain(value, BLUE_THRESHOLD, RED_THRESHOLD);
    // Map the clamped value to a hue between 0 (red) and 43690 (blue) using the map function.
    const uint16_t hue = static_cast<uint16_t>(
        map(clampedValue, RED_THRESHOLD, BLUE_THRESHOLD, 0, 43690));
    // Set the color of the NeoPixel using the calculated hue value.
    statusLed.setPixelColor(0, statusLed.ColorHSV(hue));
    statusLed.show();

    Serial.print("Hue: ");
    Serial.println(hue);
}


void setup()
{
    pinMode(ANALOG_PIN, INPUT);

    Serial.begin(9600); //デバッグ・状態表示用シリアルモニタ

    statusLed.begin();
    statusLed.setBrightness(BRIGHTNESS);
    statusLed.clear();
    statusLed.show();
}


void loop()
{
    static bool isFailure = false;
    static bool blinkOn = true;
    static uint32_t lastBlink_ms = 0;

    const int analogValue = analogRead(ANALOG_PIN);
    const uint32_t now = millis();

    if (analogValue <= FAILURE_THRES_LOW || analogValue >= FAILURE_THRES_HIGH)
    {
        if (!isFailure)
        {
            isFailure = true;
            blinkOn = true;
            lastBlink_ms = now;
            setLedColor(255, 255, 255);
        }
        else if (now - lastBlink_ms >= BLINK_INTERVAL_ms)
        {
            lastBlink_ms = now;
            blinkOn = !blinkOn;
            const uint8_t ledval = blinkOn ? 255 : 0;
            setLedColor(ledval, ledval, ledval);
        }
    }
    else
    {
        isFailure = false;
        setHue_fromAnalogVal(analogValue);
    }

    Serial.print("  Analog Value: ");
    Serial.println(analogValue);

    delay(500);
}
