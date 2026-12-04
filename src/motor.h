#include "config.h"
#include "FastAccelStepper.h"

// Stepper Motor Definitions
#define STEP_PIN 4
#define DIR_PIN 5
// #define ENABLE_PIN 5

/**
 * Stepper Motor Class
 * 
 * Class object usted to actuate the NEMA17 stepper motor via the A4988
 * motor driver, utilising the FastAccelStepper library.
 */
class Motor {
    private:
        FastAccelStepperEngine engine;
        FastAccelStepper *stepper;
    public:
        Motor();
        void begin();
        void moveForwards(int);
        void moveBackwards(int);
        void stop();
        bool update();
};