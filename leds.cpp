#include "leds.h"
#include "constants.h"
#include <Adafruit_NeoPXL8.h>

int8_t LED_PINS[8] = {
    LEFT_ARM_LED_PIN, LEFT_SIDE_LED_PIN, RIGHT_ARM_LED_PIN, RIGHT_SIDE_LED_PIN, 20, 21, 22, 23};

// Up to 65535
// 65535 / 8 => roughly 1 watt per meter
// 65535 / 4 => roughly 2 watts per meter
// 65535 / 2 => roughly 4 watts per meter
// So for the whole cosplay - 4 meters * max brightness power = 16 watts
// 16 watts at 5V is 3.2A - need at least 3.2A peak current, probably 5A to be safe
#define TRUE_LED_BRIGHTNESS 65535 / 2
#define LED_LOW_BRIGHTNESS_CLAMP 32

/// Note that we do not truly use the native brightness to control the LEDs
/// Instead, we set the native brightness to max, and use this for the HSV value
uint8_t currentLedBrightness = 128;

// Here's the global constructor as explained near the start:
Adafruit_NeoPXL8HDR leds(NUM_LEDS_PER_STRIP, LED_PINS, NEO_GRB + NEO_KHZ800);

uint32_t timeStart[4] = {0, 0, 0, 0};
uint32_t timeEnd[4] = {0, 0, 0, 0};

enum LedAnimationType currentAnimation = LedAnimationType::COLOR_PULSE;

void ledLoop1()
{
    leds.refresh();
}

bool setupLeds()
{
    // In Adafruit_NeoPXL8, begin() normally doesn't take arguments. The HDR
    // version has some extra flags to select frame blending, added "depth"
    // for temporal dithering, and whether to double-buffer DMA pixel writes:
    if (!leds.begin(true, 4, true))
    {
        // If begin() returns false, either an invalid pin list was provided,
        // or requested too many pixels for available memory (HDR requires
        // INORDINATE RAM). Blink onboard LED to indicate startup problem.
        pinMode(LED_BUILTIN, OUTPUT);
        for (;;)
            digitalWrite(LED_BUILTIN, (millis() / 500) & 1);
    }

    // NeoPXL8HDR can provide automatic gamma-correction, but it's disabled
    // by default; pixel values correlate to linear duty cycle. This is so
    // existing NeoPixel or NeoPXL8 code brought over to NeoPXL8HDR looks the
    // same, no surprises. When reworking a project for HDR, it's best to
    // enable, animation code then doesn't need to process this. Gamma curve
    // (2.6 in this example) is set at the same time as global brightness.
    // Notice the brightness uses a 16-bit value (0-65535), not 8-bit
    // (0-255) as in NeoPixel and NeoPXL8:
    leds.setBrightness(TRUE_LED_BRIGHTNESS, 2.6); // 1/8 max duty cycle, 2.6 gamma factor
    return true;
}

/// @brief Set LED brightness from 0-255
/// @param brightness The desired brightness
void setLedBrightness(uint8_t brightness)
{
    // leds.setBrightness(brightness * 128, 2.6);
    if (brightness < LED_LOW_BRIGHTNESS_CLAMP)
    {
        currentLedBrightness = 0;
    }
    else
    {
        currentLedBrightness = brightness;
    }
}

/// @brief Modify LED brightness by a change amount signed int
/// @param change The amount to change by, in (-255, 255)
/// @return True if the change succeeded, False if out of bounds
bool modifyLedBrightness(int16_t change)
{
#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.print("Modifying currentLedBrightness by ");
    DEBUG_SERIAL.print(change);
    DEBUG_SERIAL.print(" - currentBrightness=");
    DEBUG_SERIAL.print(currentLedBrightness);
#endif
    if (change + currentLedBrightness > UINT8_MAX || currentLedBrightness + change < 0)
    {
#ifdef DEBUG_SERIAL
        DEBUG_SERIAL.println(" out of bounds");
#endif
        setLedBrightness(change + currentLedBrightness > 128 ? UINT8_MAX : 0);
        return false;
    }
#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.print(" done - new brightness=");
#endif
    // Cover the edge case of the LEDS being fully off
    if (change > 0 && currentLedBrightness + change < LED_LOW_BRIGHTNESS_CLAMP)
    {
        setLedBrightness(LED_LOW_BRIGHTNESS_CLAMP);
    }
    else
    {
        setLedBrightness((uint8_t)currentLedBrightness + change);
    }
#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println(currentLedBrightness);
#endif
    return true;
}

void pulseLeds(enum LedPosition position)
{
    uint32_t now = millis(); // Get time once at start of each frame

#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.print("Pulsing LEDs - pos=");
    DEBUG_SERIAL.print(position);
#endif
    if (now > timeEnd[position])
    {
#ifdef DEBUG_SERIAL
        DEBUG_SERIAL.print(" with 0 start");
#endif
        // If we are past time end, then reset everything
        timeStart[position] = now;
    }
    // Otherwise, just reset time end
    switch (currentAnimation)
    {
    case LedAnimationType::COLOR_PULSE:
        timeEnd[position] = now + PULSE_LENGTH * SPEED_FACTOR;
        break;
    case LedAnimationType::ERROR_PULSE:
        timeEnd[position] = now + PULSE_LENGTH * SPEED_FACTOR * 2;
        break;
    }

#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("");
#endif
}

void updateLeds(enum LedPosition position)
{
    uint32_t now = millis(); // Use millis to ensure if there is a delay, the animation runs just as fast
    uint32_t timeStartForThisPos = timeStart[position];
    uint32_t timeEndForThisPos = timeEnd[position];
    if (now - timeStartForThisPos < timeEndForThisPos)
    {
        uint32_t frame = (now - timeStartForThisPos) / SPEED_FACTOR;
        uint32_t endFrame = (timeEndForThisPos - timeStartForThisPos) / SPEED_FACTOR;
        for (int p = 0; p < NUM_LEDS_PER_STRIP; p++)
        {
            switch (currentAnimation)
            {
            case LedAnimationType::COLOR_PULSE:
            {
                uint16_t hue = (frame + p) * PULSE_LENGTH;
                uint8_t value = currentLedBrightness;
                if (frame + p < NUM_LEDS_PER_STRIP)
                {
                    value = 0; // Before the pulse
                }
                else if (frame + p > endFrame)
                {
                    value = 0; // After the pulse
                }
                leds.setPixelColor(position * NUM_LEDS_PER_STRIP + p, leds.ColorHSV(hue, 255, value));
                break;
            }
            case LedAnimationType::ERROR_PULSE:
            {
                uint8_t value = frame > endFrame ? 0 : (uint8_t)abs((long)((frame + 255) % 511) - 255) * currentLedBrightness / UINT8_MAX;
                leds.setPixelColor(position * NUM_LEDS_PER_STRIP + p, leds.ColorHSV(0, 255, value)); // Hue of 0 = Red
                break;
            }
            }
        }
        leds.show();
    }
}

/// @brief Run every update loop to give all LEDs the correct state
void updateLeds()
{
    for (int position = 0; position < 4; position++)
    {
        updateLeds((LedPosition)position);
    }
}

/// @brief Run LED pulse constantly
void startInfinitePulse()
{
    pulseLeds(LedPosition::LED_LEFT_ARM);
    pulseLeds(LedPosition::LED_RIGHT_ARM);
    pulseLeds(LedPosition::LED_LEFT_SIDE);
    pulseLeds(LedPosition::LED_RIGHT_SIDE);
    timeEnd[0] = UINT32_MAX;
    timeEnd[1] = UINT32_MAX;
    timeEnd[2] = UINT32_MAX;
    timeEnd[3] = UINT32_MAX;
}

/// @brief Stop the current animation
void stopAnimation()
{
    uint32_t now = millis();
    for (uint8_t i = 0; i < 4; i++)
    {
        if (timeEnd[i] > now)
        {
            timeEnd[i] = now + PULSE_LENGTH * SPEED_FACTOR;
        }
    }
}

/// @brief Check if the infinite pulse is running
/// @return Whether the infinite pulse is running
bool isInfinitePulseRunning()
{
    return timeEnd[0] == UINT32_MAX && timeEnd[1] == UINT32_MAX && timeEnd[2] == UINT32_MAX && timeEnd[3] == UINT32_MAX;
}

/// @brief Copy of pulseLed without param for callback passing
void pulseLedsLeftArm()
{
    pulseLeds(LedPosition::LED_LEFT_ARM);
}

/// @brief Copy of pulseLed without param for callback passing
void pulseLedsRightArm()
{
    pulseLeds(LedPosition::LED_RIGHT_ARM);
}

/// @brief Copy of pulseLed without param for callback passing
void pulseLedsLeftSide()
{
    pulseLeds(LedPosition::LED_LEFT_SIDE);
}

/// @brief Copy of pulseLed without param for callback passing
void pulseLedsRightSide()
{
    pulseLeds(LedPosition::LED_RIGHT_SIDE);
}

/// @brief Pulse all LED strips
void pulseAllLeds()
{
    pulseLeds(LedPosition::LED_LEFT_ARM);
    pulseLeds(LedPosition::LED_RIGHT_ARM);
    pulseLeds(LedPosition::LED_LEFT_SIDE);
    pulseLeds(LedPosition::LED_RIGHT_SIDE);
}

/// @brief Set the current LED animation type
/// @param animation The animation to play
void setLedAnimation(enum LedAnimationType animation)
{
    currentAnimation = animation;
}
