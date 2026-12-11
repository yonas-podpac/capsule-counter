#include "config.h"
#include "button.h"
#include "ir-sensor.h"
#include "motor.h"
#include "prox-sensor.h"

// Controller Definitions
#define POWER_SIGNAL_PIN 35
#define START_BUTTON_PIN 32
#define STOP_BUTTON_PIN 33
#define RESET_BUTTON_PIN 25
#define E_STOP_STATUS_PIN 13
#define GREEN_LAMP_PIN 27
#define AMBER_LAMP_PIN 14

/* Controller States */
enum class ControlState {
    BOOT
};

/**
 * Controller Class
 * 
 * Class object used to control hardware, including sensors & motor.
 */
class Controller {
    private:
        ControlState _state;
        ControlCommand _result;
        Button startButton;
        Button stopButton;
        Button resetButton;
        IRSensor ir;
        Motor motor;
        ProximitySensor prox;
        bool motorForwards;
        bool motorBackwards;
    public:
        Controller();
        void begin();
        void command(MenuCommand);
        ControlCommand update();
};