#include "prox-sensor.h"

// Initial Prox Sensor Instance should be null-pointer
ProximitySensor* ProximitySensor::instance = nullptr;

/**
 * Proximity Sensor Constructor
 * 
 * Function used to initialise the Proximity Sensor Variables.
 */
ProximitySensor::ProximitySensor() : _lastState(-1), _active(false) {}

/**
 * Proximity Sensor Begin Function
 * 
 * Function used to setup the local instance and set the signal pin.
 */
void ProximitySensor::begin() {
    instance = this;
    pinMode(PROX_PIN, INPUT);
    Serial.println("[Proximity Sensor] Setup Complete");
}

/**
 * Proximity Sensor Activate Function
 * 
 * Function used to activate the Proximity Sensor.
 */
void ProximitySensor::activate() { _active = true; }

/**
 * Proximity Sensor Deactivate Function
 * 
 * Function used to deactivate the Proximity Sensor.
 */
void ProximitySensor::deactivate() { _active = false; }

/**
 * Proximity Sensor Is Triggered Function
 * 
 * Function used to check when the sensor has been triggered,
 * i.e. returning the following signal format:
 * High ^
 *      |       |---|
 *      |       |   |
 * Low  |-------|   |-------->
 * 
 * @return true if Proximity Sensor is triggered
 */
bool ProximitySensor::isTriggered() {
    // Check Current State and Compare to Last State
    int state = digitalRead(PROX_PIN);
    bool change = state != _lastState;

    // Handle Initialisation
    if (_lastState == -1) {
        _lastState = state;
        return false;
    }

    // Otherwise check if sensor has been triggered
    else if (change && state == LOW) {
        Serial.println("[Proximity Sensor] Triggered");
        _lastState = state;
    }
    
    return change && state == LOW;
}

/**
 * Proximity Sensor Update Function
 * 
 * Function used to check if the proximity sensor has been triggered.
 * 
 * @return true if sensor has been triggered
 */
bool ProximitySensor::update() { return isTriggered(); }