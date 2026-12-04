#include "motor.h"

/**
 * Stepper Motor Constructor
 * 
 * Function used to set the stepper motor variables.
 */
Motor::Motor() {
    engine = FastAccelStepperEngine();
    stepper = NULL;
}

/**
 * Stepper Motor Begin Function
 * 
 * Function used to assign pins for the stepper motor.
 */
void Motor::begin() {
    // Initiailise Stepper Motor
    engine.init();
    stepper = engine.stepperConnectToPin(STEP_PIN);
    if (stepper) {
        Serial.println("[Stepper Motor] Successfully setup step pin");
        stepper->setDirectionPin(DIR_PIN, false);
        stepper->setAutoEnable(true);
        stepper->setSpeedInHz(1000);
        stepper->setAcceleration(2000);
        Serial.println("[Stepper Motor] Setup complete");
    } else {
        Serial.println("[Stepper Motor] Setup failure");
    }
}

/**
 * Stepper Motor Move Forwards Function
 * 
 * Function used to drive the stepper motor forwards at a set frequency.
 * 
 * @param freq desired driving frequency
 */
void Motor::moveForwards(int freq) {
    Serial.printf("[Stepper Motor] Driving motor forwards at %dHz\n", freq);
    stepper->setSpeedInHz(freq);
    stepper->runForward();
}

/**
 * Stepper Motor Move Backwards Function
 * 
 * Function used to drive the stepper motor backwards at a set frequency.
 * 
 * @param freq desired driving frequency
 */
void Motor::moveBackwards(int freq) {
    Serial.printf("[Stepper Motor] Driving motor backwards at %dHz\n", freq);
    stepper->setSpeedInHz(freq);
    stepper->runBackward();
}

/**
 * Stepper Motor Stop Function
 * 
 * Function used to stop the stepper motor.
 */
void Motor::stop() { stepper->stopMove(); }

/**
 * Stepper Motor Update Function
 * 
 * Function used to update the stepper motor.
 * 
 * @return true if the motor is running
 */
bool Motor::update() { return stepper->isRunning(); }