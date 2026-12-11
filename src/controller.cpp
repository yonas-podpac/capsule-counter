#include "controller.h"

IRSensor is;
Motor m;
ProximitySensor ps;

/**
 * Controller Constructor
 * 
 * Function used to initialise the controller variables.
 */
Controller::Controller() :
    _state(ControlState::BOOT),
    startButton(START_BUTTON_PIN, "Start"),
    stopButton(STOP_BUTTON_PIN, "Stop"),
    resetButton(RESET_BUTTON_PIN, "Reset"),
    ir(is),
    motor(m),
    prox(ps),
    motorForwards(false),
    motorBackwards(false) {}

/**
 * Controller Begin Function
 * 
 * Function used to setup the associated sensors and motor.
 */
void Controller::begin() { 
    // Assign Pins
    pinMode(POWER_SIGNAL_PIN, INPUT);
    pinMode(E_STOP_STATUS_PIN, INPUT);
    pinMode(GREEN_LAMP_PIN, OUTPUT);
    pinMode(AMBER_LAMP_PIN, OUTPUT);

    // Initialise Buttons
    startButton.begin();
    stopButton.begin();
    resetButton.begin();

    // Initialise Sensors
    ir.begin();
    prox.begin();

    // Initialise Motor
    motor.begin();
    Serial.println("[Controller] Setup Complete");
}

/**
 * Controller Command Function
 * 
 * Function used to send a command from the Menu.
 * 
 * @param cmd Menu Command
 */
void Controller::command(MenuCommand cmd) {
    // Set the new Count Limit and Activate IR & Prox Sensors
    if (cmd.limit > 0) { /* TODO: update the count limit and activate sensors */ }

    // Reset new Count Limit and Deactivate IR & Prox Sensors
    if (cmd.limit == 0) { /* TODO: zero count limit and deactivate sensors */ }

    // Home the Stepper Motor
    if (cmd.home) { /* TODO: home motor and activate prox sensor */ }
}

/**
 * Controller Update Function
 * 
 * Function used for updating the controller.
 * 
 * @return Controller Update Result
 */
ControlCommand Controller::update() {
    // Controller State Machine
    switch(_state) {
        // Handle Boot State
        case ControlState::BOOT:
            // Check 24V Connection
            // if (digitalRead(POWER_SIGNAL_PIN) == HIGH) {
            //     _result.error = "24V Power not connected";
            //     return _result;
            // }
            delay(10);

            // Check Start Button
            // if (startButton.update() != ButtonState::IDLE) {
            //     _result.error = "Start button error";
            //     return _result;
            // }
            delay(10);

            // Check Stop Button
            // if (stopButton.update() != ButtonState::IDLE) {
            //     _result.error = "Stop button error";
            //     return _result;
            // }
            delay(10);

            // Check Reset Button
            // if (resetButton.update() != ButtonState::IDLE) {
            //     _result.error = "Reset button error";
            //     return _result;
            // }
            delay(10);

            // Check E-Stop Button
            // if (digitalRead(E_STOP_STATUS_PIN) == LOW) {
            //     _result.error = "E-Stop Pressed";
            //     return _result;
            // }
            delay(10);

            // All Boot Conditions Passed
            _result.error = "";
            // TODO: change state
            return _result;
        default:
            return _result;
    };
    // Check 24V Signal
    // if (digitalRead(SIGNAL_24V) == LOW) Serial.println("[Controller] 24V singal present");
    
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

    // if (!motorForwards) {
    //     Serial.println("[Controller] Driving motor forwards");
    //     motor.moveForwards(100);
    //     motorForwards = true;
    // }
    
    // return motor.update(); 
}