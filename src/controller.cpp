#include "controller.h"

Motor m;

/**
 * Controller Constructor
 * 
 * Function used to initialise the controller variables.
 */
Controller::Controller() :
    startButton(START_BUTTON_PIN, "Start"),
    stopButton(STOP_BUTTON_PIN, "Stop"),
    resetButton(RESET_BUTTON_PIN, "Reset"),
    motor(m),
    motorForwards(false),
    motorBackwards(false) {}

/**
 * Controller Begin Function
 * 
 * Function used to setup the associated sensors and motor.
 */
void Controller::begin() { 
    startButton.begin();
    stopButton.begin();
    resetButton.begin();
    pinMode(E_STOP_STATUS_PIN, INPUT);
    pinMode(GREEN_LAMP_PIN, OUTPUT);
    pinMode(AMBER_LAMP_PIN, OUTPUT);
    pinMode(IR_PIN, INPUT);
    pinMode(PROX_PIN, INPUT);
    motor.begin();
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
    // ButtonState startState = startButton.update();
    
    // Check Stop Button
    // ButtonState stopState = stopButton.update();

    // Check Reset Button
    // ButtonState resetState = resetButton.update();

    // Check if E Stop has been Pressed
    // if (digitalRead(E_STOP_STATUS_PIN) == LOW) Serial.println("[Controller] E-Stop Pressed!");

    // Check if IR Sensor is Triggered
    // if (digitalRead(IR_PIN) == HIGH) Serial.println("[Controller] IR Sensor State: HIGH");
    // if (digitalRead(IR_PIN) == LOW) Serial.println("[Controller] IR Sensor State: LOW");
    
    // Check if Proximity Sensor is Triggered
    // if (digitalRead(PROX_PIN) == HIGH) Serial.println("[Controller] Proximity Sensor State: HIGH");
    // if (digitalRead(PROX_PIN) == LOW) Serial.println("[Controller] Proximity Sensor State: LOW");

    if (!motorForwards) {
        Serial.println("[Controller] Driving motor forwards");
        motor.moveForwards(100);
        motorForwards = true;
    }
    
    return motor.update(); 
}