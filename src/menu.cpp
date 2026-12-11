#include "menu.h"

Display d;
Encoder e;

/**
 * Menu Constructor
 * 
 * Function used to initialise the Menu variables.
 */
Menu::Menu() : 
    _state(MenuState::BOOT),
    display(d),
    knob(e),
    selectButton(SELECT_BUTTON_PIN, "Select") {}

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
    selectButton.begin();
    Serial.println("[Menu] Setup Complete");
}

/**
 * Menu Command Function
 * 
 * Function used to send a command from the Controller.
 * 
 * @param cmd Controller Command
 */
void Menu::command(ControlCommand cmd) {
    // Update Count where required
    // TODO: create update count condition

    // Update Motor Homed where required
    // TODO: create update motor homed condition

    // Update Error
    if (cmd.error != "") { /* TODO: do something here */ }
}

/**
 * Menu Update Function
 * 
 * Function used to check user's screen selection.
 * 
 * @return Menu Update Result
 */
MenuCommand Menu::update() {
    display.update();
    int32_t knobPos = knob.update();
    if (knobPos != 0) {
        Serial.printf("[Menu] Knob Position: %ld\n", (long)knobPos);
    }

    // // Check Select Button
    // ButtonState selectState = selectButton.update();
    return _result;
}