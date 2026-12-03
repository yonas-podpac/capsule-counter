#include "menu.h"

Display d;
Encoder e;

/**
 * Menu Constructor
 * 
 * Function used to initialise the Menu variables.
 */
Menu::Menu() : display(d), knob(e) {}

/**
 * Menu Begin Function
 * 
 * Function used to set up menu variables.
 */
void Menu::begin() {
    display.begin();
    if (!knob.begin()) {
        Serial.println("[Menu] Failed to initialise knob");
        return;
    }
    Serial.println("[Menu] Setup Complete");
}

/**
 * Menu Update Function
 * 
 * Function used to check user's screen selection.
 */
void Menu::update() {
    display.update();
    int32_t knobPos = knob.update();
    if (knobPos != 0) {
        Serial.printf("[Menu] Knob Position: %ld\n", (long)knobPos);
    }
    delay(10);
}