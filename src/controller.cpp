#include "controller.h"

/**
 * Controller Constructor
 * 
 * Function used to initialise the controller variables.
 */
Controller::Controller() :
    startButton(START_BUTTON_PIN, "Start"),
    stopButton(STOP_BUTTON_PIN, "Stop"),
    resetButton(RESET_BUTTON_PIN, "Reset"),
    selectButton(SELECT_BUTTON_PIN, "Select")
{}
/**
 * Controller Begin Function
 * 
 * Function used to setup the associated sensors and motor.
 */
void Controller::begin() { 
    startButton.begin();
    stopButton.begin();
    resetButton.begin();
    selectButton.begin();
    Serial.println("[Controller] Setup Complete");
}

/**
 * Controller Update Function
 * 
 * Function used for updating the controller.
 * 
 * @return true if motor is being driven
 */
bool Controller::update() { 
    // Check Start Button
    ButtonState startState = startButton.update();
    
    // // Check Stop Button
    // ButtonState stopState = stopButton.update();

    // // Check Reset Button
    // ButtonState resetState = resetButton.update();

    // // Check Select Button
    // ButtonState selectState = selectButton.update();
    
    return false; 
}