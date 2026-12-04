#include "button.h"

/**
 * Button Constructor
 * 
 * Function used to intiialise the Button variables.
 */
Button::Button(uint8_t pin, String bType) :
    _pin(pin),
    _type(bType),
    _isDown(false),
    _pressedAt(0) {}

/**
 * Button Begin Function
 * 
 * Function used to set the pinMode of the button.
 */
void Button::begin() {
    pinMode(_pin, INPUT);
    Serial.printf("[%s Button] Setup Complete\n", _type.c_str());
}

/**
 * Button Update Function
 * 
 * Function used to distinguish a press from a long press.
 * 
 * @return button state
 */
ButtonState Button::update() {
    // Check if button has been released
    if (digitalRead(_pin) != LOW) {
        _isDown = false;
        return IDLE;
    }

    // Time the button press
    const unsigned long now = millis();

    // Check if button has been pressed
    if (!_isDown && digitalRead(_pin) == LOW) {
        _isDown = true;
        _pressedAt = now;
        Serial.printf("[%s Button] Pressed\n", _type.c_str());
        return PRESSED;
    }

    // Check if button has been held down for long press
    if (now - _pressedAt >= BUTTON_LONG_PRESS_MS && _isDown) {
        Serial.printf("[%s Button] Long Press\n", _type.c_str());
        return LONG;
    }

    return PRESSED;
}