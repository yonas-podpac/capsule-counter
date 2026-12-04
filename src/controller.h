#include "config.h"
#include "button.h"
#include "motor.h"

// Controller Definitions
#define START_BUTTON_PIN 32
#define STOP_BUTTON_PIN 33
#define RESET_BUTTON_PIN 25
#define E_STOP_STATUS_PIN 13
#define GREEN_LAMP_PIN 27
#define AMBER_LAMP_PIN 14
#define IR_PIN 23
#define PROX_PIN 22

/**
 * Controller Class
 * 
 * Class object used to control hardware, including sensors & motor.
 */
class Controller {
    private:
        Button startButton;
        Button stopButton;
        Button resetButton;
        Motor motor;
        bool motorForwards;
        bool motorBackwards;
    public:
        Controller();
        void begin();
        bool update();
};