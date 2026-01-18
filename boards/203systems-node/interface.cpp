#include "powerSave.h"
#include <TCA9555.h>
#include <Wire.h>
#include <interface.h>

#ifndef PCA9555_ADDR
#define PCA9555_ADDR 0x20
#endif
#ifndef PCA9555_AUDIO_MUX_DEFAULT
#define PCA9555_AUDIO_MUX_DEFAULT LOW
#endif
#ifndef PCA9555_PA_CTRL_DEFAULT
#define PCA9555_PA_CTRL_DEFAULT LOW
#endif

namespace {
PCA9555 ioExpander(PCA9555_ADDR, &Wire);
bool expanderReady = false;

inline bool validPin(uint8_t pin) { return pin < 16; }

bool configureOutputs() {
    bool ok = true;
#if defined(OUTPUT_AUDIO_MUX_SEL)
    if (validPin(OUTPUT_AUDIO_MUX_SEL)) {
        ok &= ioExpander.pinMode1(OUTPUT_AUDIO_MUX_SEL, OUTPUT);
        ok &= ioExpander.write1(OUTPUT_AUDIO_MUX_SEL, PCA9555_AUDIO_MUX_DEFAULT);
    }
#endif
#if defined(OUTPUT_PA_CTRL)
    if (validPin(OUTPUT_PA_CTRL)) {
        ok &= ioExpander.pinMode1(OUTPUT_PA_CTRL, OUTPUT);
        ok &= ioExpander.write1(OUTPUT_PA_CTRL, PCA9555_PA_CTRL_DEFAULT);
    }
#endif
    return ok;
}

bool isPressed(uint16_t inputs, uint8_t pin) {
    if (!validPin(pin)) return false;
    bool levelLow = ((inputs >> pin) & 0x1u) == 0;
    return (BTN_ACT == LOW) ? levelLow : !levelLow;
}
} // namespace

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
#if defined(POWER_EN_PIN) && POWER_EN_PIN >= 0
    pinMode(POWER_EN_PIN, OUTPUT);
    digitalWrite(POWER_EN_PIN, HIGH); // keep power rail enabled
#endif

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    Wire.setClock(400000);

    expanderReady = ioExpander.begin(INPUT);
    if (expanderReady) expanderReady = configureOutputs();
    if (!expanderReady) Serial.println("Failed to initialize PCA9555 IO expander");
}

/*********************************************************************
** Function: setBrightness
** location: settings.cpp
** set brightness value
**********************************************************************/
void _setBrightness(uint8_t brightval) {
    if (brightval == 0) {
        analogWrite(TFT_BL, brightval);
    } else {
        int bl = MINBRIGHT + round(((255 - MINBRIGHT) * brightval / 100));
        analogWrite(TFT_BL, bl);
    }
}

/*********************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) {
    static unsigned long tm = 0;
    if (millis() - tm < 200 && !LongPress) return;
    if (!expanderReady) {
        AnyKeyPress = false;
        return;
    }

    uint16_t inputs = ioExpander.read16();
    if (ioExpander.lastError() != TCA9555_OK) {
        AnyKeyPress = false;
        return;
    }

    bool up = isPressed(inputs, INPUT_UP);
    bool down = isPressed(inputs, INPUT_DOWN);
    bool left = isPressed(inputs, INPUT_LEFT);
    bool right = isPressed(inputs, INPUT_RIGHT);
    bool btnA = isPressed(inputs, INPUT_A);
    bool btnB = isPressed(inputs, INPUT_B);
    bool btnX = isPressed(inputs, INPUT_X);
    bool btnY = isPressed(inputs, INPUT_Y);
    bool start = isPressed(inputs, INPUT_START);
    bool select = isPressed(inputs, INPUT_SELECT);
    bool lb = isPressed(inputs, INPUT_LB);
    bool rb = isPressed(inputs, INPUT_RB);

    bool anyPressed =
        up || down || left || right || btnA || btnB || btnX || btnY || start || select || lb || rb;
    if (anyPressed) tm = millis();
    if (anyPressed && wakeUpScreen()) return;

    AnyKeyPress = anyPressed;
    PrevPress = left || lb;
    NextPress = right || rb;
    UpPress = up;
    DownPress = down;
    SelPress = btnA || btnX || start;
    EscPress = btnB || btnY || select;
}

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device (or try to)
**********************************************************************/
void powerOff() {
#if defined(POWER_EN_PIN) && POWER_EN_PIN >= 0
    digitalWrite(POWER_EN_PIN, LOW);
#endif
    esp_deep_sleep_start();
}

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to tornoff the device (name is odd btw)
**********************************************************************/
void checkReboot() {}
