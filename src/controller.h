#include "config.h"
#include "button.h"

#define START_BUTTON_PIN 32
#define STOP_BUTTON_PIN 33
#define RESET_BUTTON_PIN 25
#define SELECT_BUTTON_PIN 26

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
        Button selectButton;
    public:
        Controller();
        void begin();
        bool update();
};