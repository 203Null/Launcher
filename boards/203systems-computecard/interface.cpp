#include "powerSave.h"
#include <Keyboard_computecard.h>
#include <interface.h>

Keyboard_Class Keyboard;

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    //    Keyboard.begin();
    pinMode(0, INPUT_PULLUP);
    pinMode(5, OUTPUT);
    // Set GPIO5 HIGH for SD card compatibility (thx for the tip @bmorcelli & 7h30th3r0n3)
    digitalWrite(5, HIGH);
}
void _post_setup_gpio() { Keyboard.begin(); }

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

    if (digitalRead(0) == LOW) { // GPIO0 button, shoulder button
        Serial.println("[UI] BTN_PIN (GPIO0) pressed");
        tm = millis();
        AnyKeyPress = true;
        if (!wakeUpScreen()) yield();
        else return;
        SelPress = true;
        AnyKeyPress = true;
    }
    Keyboard.update();
    if (!Keyboard.isPressed()) {
        KeyStroke.Clear();
        LongPressTmp = false;
        return;
    }
    Serial.printf("[UI] Keys pressed: %d\n", Keyboard.isPressed());
    tm = millis();
    if (!wakeUpScreen()) yield();
    else return;
    AnyKeyPress = true;

    keyStroke key;
    Keyboard_Class::KeysState status = Keyboard.keysState();
    for (auto i : status.hid_keys) key.hid_keys.push_back(i);
    for (auto i : status.word) {
        key.word.push_back(i);
        if (i == '`') key.exit_key = true; // key pressed to try to exit
    }
    for (auto i : status.modifier_keys) key.modifier_keys.push_back(i);
    if (status.del) key.del = true;
    if (status.enter) key.enter = true;
    if (status.fn) key.fn = true;
    key.pressed = true;
    KeyStroke = key;
    if (Keyboard.isKeyPressed(',') || Keyboard.isKeyPressed(';')) {
        Serial.println("[UI] PrevPress");
        PrevPress = true;
    }
    if (Keyboard.isKeyPressed('`') || Keyboard.isKeyPressed(KEY_BACKSPACE)) {
        Serial.println("[UI] EscPress");
        EscPress = true;
    }
    if (Keyboard.isKeyPressed('/') || Keyboard.isKeyPressed('.')) {
        Serial.println("[UI] NextPress");
        NextPress = true;
    }
    if (Keyboard.isKeyPressed(KEY_ENTER)) {
        Serial.println("[UI] SelPress");
        SelPress = true;
    }
    if (!KeyStroke.pressed) return;
    String keyStr = "";
    for (auto i : KeyStroke.word) {
        if (keyStr != "") {
            keyStr = keyStr + "+" + i;
        } else {
            keyStr += i;
        }
    }
    // Serial.println(keyStr);
}

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device (or try to)
**********************************************************************/
void powerOff() {}

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to tornoff the device (name is odd btw)
**********************************************************************/
void checkReboot() {}
